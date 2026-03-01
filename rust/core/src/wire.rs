use crate::gates::{And, Not, Or, Xor};
use crate::system::{System, WallClock};
use std::cell::RefCell;
use std::fmt;
use std::ops::{BitAnd, BitOr, BitXor};
use std::rc::Rc;

#[derive(Clone)]
pub struct Wire {
    id: u32,
    system: System,
}

pub trait WireExtensions {}

impl Wire {
    pub(crate) fn new(system: System, id: u32) -> Self {
        Self { id, system }
    }

    pub fn get_id(&self) -> u32 {
        self.id
    }

    pub(crate) fn get_system(&self) -> System {
        self.system.clone()
    }

    pub fn get_state(&self) -> WireState {
        self.system.get_wirestate_by_id(self.id)
    }

    pub fn get_value(&self) -> i32 {
        self.get_state().get_value()
    }
}

impl fmt::Debug for Wire {
    fn fmt(&self, f: &mut fmt::Formatter<'_>) -> fmt::Result {
        write!(f, "{}:{}", self.id, self.get_value())
    }
}

impl std::ops::Not for Wire {
    type Output = Wire;
    fn not(self) -> Wire {
        Not::new(self.get_system().get_wire_by_index(self.id)).q()
    }
}

impl<T: Into<Wire>> std::ops::BitAnd<T> for Wire {
    type Output = Wire;
    fn bitand(self, rhs: T) -> Wire {
        And::new2(self, rhs.into()).q()
    }
}

impl<T: Into<Wire>> std::ops::BitOr<T> for Wire {
    type Output = Wire;
    fn bitor(self, rhs: T) -> Wire {
        Or::new2(self, rhs.into()).q()
    }
}

impl<T: Into<Wire>> std::ops::BitXor<T> for Wire {
    type Output = Wire;
    fn bitxor(self, rhs: T) -> Wire {
        Xor::new2(self, rhs.into()).q()
    }
}

const STATE_MASK: u32 = 0b00111;
const ZERO: u32 = 0b00001;
const ONE: u32 = 0b00010;
const SHORT: u32 = 0b00011;
const OPEN: u32 = 0b00000;
const UNDEFINED: u32 = 0b00100;
const ACTIVE: u32 = 0b01000;
const TRANSITION: u32 = 0b10000;

/// Captures the logic state of a wire: logic-0, logic-1, open, shorted,
/// combined with active/passive and a transition indicator.
#[derive(Clone, Copy, PartialEq, Eq, Debug)]
pub struct WireState {
    state: u32,
}

impl WireState {
    fn from_raw(state: u32) -> Self {
        Self { state }
    }

    /// Returns 0 for low, 1 for high, -1 for undefined.
    pub fn logic_state(&self) -> i32 {
        if self.is_logic_low() {
            0
        } else if self.is_logic_high() {
            1
        } else {
            -1
        }
    }

    /// Assign rhs to self, setting the transition flag when going from low→high or high→low.
    pub fn assign(&mut self, rhs: WireState) {
        if (self.is_logic_high() && rhs.is_logic_low())
            || (self.is_logic_low() && rhs.is_logic_high())
        {
            self.state = rhs.state | TRANSITION;
        } else {
            self.state = rhs.state & !TRANSITION;
        }
    }

    /// Clear the transition indicator.
    pub fn clear_transition(&mut self) -> &mut Self {
        self.state &= !TRANSITION;
        self
    }

    /// Combine the electrical state of two wires.
    /// - if either is undefined: undefined
    /// - if either is shorted: shorted
    /// - if either is open: return the other
    /// - if both active and opposite states: shorted
    /// - if both active and same state: that state
    /// - if both passive and opposite states: undefined
    /// - if both passive and same state: that state
    pub fn combine(&self, rhs: WireState) -> WireState {
        if self.is_undefined() || rhs.is_undefined() {
            return Self::undefined(true);
        }
        if self.is_short() || rhs.is_short() {
            return Self::shorted();
        }
        if self.is_open() {
            return rhs.with_transition_cleared();
        }
        if rhs.is_open() {
            return self.with_transition_cleared();
        }
        if self.is_active() {
            if !rhs.is_active() {
                return *self;
            }
            if self.is_logic_low() {
                return if rhs.is_logic_low() {
                    Self::low(true)
                } else {
                    Self::shorted()
                };
            }
            return if rhs.is_logic_high() {
                Self::high(true)
            } else {
                Self::shorted()
            };
        }
        if rhs.is_active() {
            return rhs.with_transition_cleared();
        }
        if self.is_logic_high() != rhs.is_logic_high() {
            return Self::undefined(true);
        }
        rhs
    }

    pub fn transition_set(&self) -> WireState {
        Self::from_raw(self.state | TRANSITION)
    }

    pub fn with_transition_cleared(&self) -> WireState {
        Self::from_raw(self.state & !TRANSITION)
    }

    /// Returns the active or passive inverted version of this state.
    pub fn inverted(&self, active: bool) -> WireState {
        if self.is_logic_low() {
            Self::high(active)
        } else if self.is_logic_high() {
            Self::low(active)
        } else {
            Self::undefined(active)
        }
    }

    /// Returns the active or passive version of this state unchanged.
    pub fn normal(&self, active: bool) -> WireState {
        if self.is_logic_low() {
            Self::low(active)
        } else if self.is_logic_high() {
            Self::high(active)
        } else {
            Self::undefined(active)
        }
    }

    /// Returns the active or passive AND of two states; any undefined input yields undefined.
    pub fn anded(&self, rhs: WireState, active: bool) -> WireState {
        if self.is_logic_low() || rhs.is_logic_low() {
            Self::low(active)
        } else if self.is_logic_undefined() || rhs.is_logic_undefined() {
            Self::undefined(active)
        } else {
            Self::high(active)
        }
    }

    /// Returns the active or passive OR of two states; any undefined input yields undefined.
    pub fn ored(&self, rhs: WireState, active: bool) -> WireState {
        if self.is_logic_high() || rhs.is_logic_high() {
            Self::high(active)
        } else if self.is_logic_undefined() || rhs.is_logic_undefined() {
            Self::undefined(active)
        } else {
            Self::low(active)
        }
    }

    /// Returns the active or passive XOR of two states; any undefined input yields undefined.
    pub fn xored(&self, rhs: WireState, active: bool) -> WireState {
        if self.is_logic_high() {
            if rhs.is_logic_low() {
                return Self::high(active);
            }
            if rhs.is_logic_high() {
                return Self::low(active);
            }
        } else if self.is_logic_low() {
            if rhs.is_logic_low() {
                return Self::low(active);
            }
            if rhs.is_logic_high() {
                return Self::high(active);
            }
        }
        Self::undefined(active)
    }

    pub fn get_value(&self) -> i32 {
        if self.is_logic_low() {
            0
        } else if self.is_logic_high() {
            1
        } else {
            -1
        }
    }
    pub fn is_logic_undefined(&self) -> bool {
        !self.is_logic_low() && !self.is_logic_high()
    }
    pub fn is_logic_low(&self) -> bool {
        (self.state & STATE_MASK) == ZERO
    }
    pub fn is_logic_high(&self) -> bool {
        (self.state & STATE_MASK) == ONE
    }
    pub fn is_undefined(&self) -> bool {
        (self.state & STATE_MASK) == UNDEFINED
    }
    pub fn is_short(&self) -> bool {
        (self.state & STATE_MASK) == SHORT
    }
    pub fn is_open(&self) -> bool {
        (self.state & STATE_MASK) == OPEN
    }
    pub fn is_rising(&self) -> bool {
        (self.state & (TRANSITION | STATE_MASK)) == (TRANSITION | ONE)
    }
    pub fn is_falling(&self) -> bool {
        (self.state & (TRANSITION | STATE_MASK)) == (TRANSITION | ZERO)
    }
    pub fn is_active(&self) -> bool {
        (self.state & ACTIVE) == ACTIVE
    }

    /// Returns an active or passive state from an integer logic state (0=low, 1=high, else undefined).
    pub fn from_logic_state(logic_state: i32, active: bool) -> WireState {
        let base = if logic_state == 0 {
            ZERO
        } else if logic_state == 1 {
            ONE
        } else {
            UNDEFINED
        };
        Self::from_raw(base | if active { ACTIVE } else { 0 })
    }

    pub fn high(active: bool) -> WireState {
        Self::from_raw(ONE | if active { ACTIVE } else { 0 })
    }
    pub fn low(active: bool) -> WireState {
        Self::from_raw(ZERO | if active { ACTIVE } else { 0 })
    }
    pub fn undefined(active: bool) -> WireState {
        Self::from_raw(UNDEFINED | if active { ACTIVE } else { 0 })
    }
    pub fn shorted() -> WireState {
        Self::from_raw(SHORT | ACTIVE)
    }
    pub fn open() -> WireState {
        Self::from_raw(OPEN)
    }
}

impl Default for WireState {
    fn default() -> Self {
        Self::low(true)
    }
}

impl From<bool> for WireState {
    fn from(state: bool) -> Self {
        if state {
            Self::high(true)
        } else {
            Self::low(true)
        }
    }
}

impl From<WireState> for u32 {
    fn from(ws: WireState) -> u32 {
        ws.state
    }
}

impl BitAnd for WireState {
    type Output = WireState;
    fn bitand(self, rhs: WireState) -> WireState {
        self.anded(rhs, true)
    }
}

impl BitOr for WireState {
    type Output = WireState;
    fn bitor(self, rhs: WireState) -> WireState {
        self.ored(rhs, true)
    }
}

impl BitXor for WireState {
    type Output = WireState;
    fn bitxor(self, rhs: WireState) -> WireState {
        self.xored(rhs, true)
    }
}

impl fmt::Display for WireState {
    fn fmt(&self, f: &mut fmt::Formatter<'_>) -> fmt::Result {
        if self.is_logic_high() {
            write!(f, "1")
        } else if self.is_logic_low() {
            write!(f, "0")
        } else if self.is_short() {
            write!(f, "x")
        } else if self.is_open() {
            write!(f, "-")
        } else {
            write!(f, "?")
        }
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn default_is_active_low() {
        let ws = WireState::default();
        assert!(ws.is_logic_low());
        assert!(ws.is_active());
    }

    #[test]
    fn from_bool_true_is_high() {
        let ws = WireState::from(true);
        assert!(ws.is_logic_high());
    }

    #[test]
    fn from_bool_false_is_low() {
        let ws = WireState::from(false);
        assert!(ws.is_logic_low());
    }

    #[test]
    fn high_is_logic_high_and_active() {
        let ws = WireState::high(true);
        assert!(ws.is_logic_high());
        assert!(ws.is_active());
    }

    #[test]
    fn high_passive_is_logic_high_and_not_active() {
        let ws = WireState::high(false);
        assert!(ws.is_logic_high());
        assert!(!ws.is_active());
    }

    #[test]
    fn low_is_logic_low_and_active() {
        let ws = WireState::low(true);
        assert!(ws.is_logic_low());
        assert!(ws.is_active());
    }

    #[test]
    fn open_is_open_and_not_active() {
        let ws = WireState::open();
        assert!(ws.is_open());
        assert!(!ws.is_active());
    }

    #[test]
    fn shorted_is_short_and_active() {
        let ws = WireState::shorted();
        assert!(ws.is_short());
        assert!(ws.is_active());
    }

    #[test]
    fn undefined_is_undefined() {
        let ws = WireState::undefined(true);
        assert!(ws.is_undefined());
        assert!(ws.is_logic_undefined());
    }

    #[test]
    fn assign_high_to_low_sets_falling() {
        // arrange
        let mut ws = WireState::high(true);
        // act
        ws.assign(WireState::low(true));
        // assert
        assert!(ws.is_logic_low());
        assert!(ws.is_falling());
    }

    #[test]
    fn assign_low_to_high_sets_rising() {
        // arrange
        let mut ws = WireState::low(true);
        // act
        ws.assign(WireState::high(true));
        // assert
        assert!(ws.is_logic_high());
        assert!(ws.is_rising());
    }

    #[test]
    fn assign_same_state_clears_transition() {
        // arrange
        let mut ws = WireState::high(true);
        // act
        ws.assign(WireState::high(true));
        // assert
        assert!(!ws.is_rising());
        assert!(!ws.is_falling());
    }

    #[test]
    fn logic_state_low_is_0() {
        assert_eq!(WireState::low(true).logic_state(), 0);
    }

    #[test]
    fn logic_state_high_is_1() {
        assert_eq!(WireState::high(true).logic_state(), 1);
    }

    #[test]
    fn logic_state_undefined_is_minus1() {
        assert_eq!(WireState::undefined(true).logic_state(), -1);
    }

    #[test]
    fn and_high_high_is_high() {
        let result = WireState::high(true) & WireState::high(true);
        assert!(result.is_logic_high());
    }

    #[test]
    fn and_high_low_is_low() {
        let result = WireState::high(true) & WireState::low(true);
        assert!(result.is_logic_low());
    }

    #[test]
    fn and_low_low_is_low() {
        let result = WireState::low(true) & WireState::low(true);
        assert!(result.is_logic_low());
    }

    #[test]
    fn and_undefined_high_is_undefined() {
        let result = WireState::undefined(true) & WireState::high(true);
        assert!(result.is_logic_undefined());
    }

    #[test]
    fn or_low_low_is_low() {
        let result = WireState::low(true) | WireState::low(true);
        assert!(result.is_logic_low());
    }

    #[test]
    fn or_high_low_is_high() {
        let result = WireState::high(true) | WireState::low(true);
        assert!(result.is_logic_high());
    }

    #[test]
    fn or_undefined_low_is_undefined() {
        let result = WireState::undefined(true) | WireState::low(true);
        assert!(result.is_logic_undefined());
    }

    #[test]
    fn xor_high_high_is_low() {
        let result = WireState::high(true) ^ WireState::high(true);
        assert!(result.is_logic_low());
    }

    #[test]
    fn xor_high_low_is_high() {
        let result = WireState::high(true) ^ WireState::low(true);
        assert!(result.is_logic_high());
    }

    #[test]
    fn xor_low_low_is_low() {
        let result = WireState::low(true) ^ WireState::low(true);
        assert!(result.is_logic_low());
    }

    #[test]
    fn xor_undefined_any_is_undefined() {
        let result = WireState::undefined(true) ^ WireState::high(true);
        assert!(result.is_logic_undefined());
    }

    #[test]
    fn inverted_high_is_low() {
        let result = WireState::high(true).inverted(true);
        assert!(result.is_logic_low());
    }

    #[test]
    fn inverted_low_is_high() {
        let result = WireState::low(true).inverted(true);
        assert!(result.is_logic_high());
    }

    #[test]
    fn inverted_undefined_is_undefined() {
        let result = WireState::undefined(true).inverted(true);
        assert!(result.is_logic_undefined());
    }

    #[test]
    fn combine_open_with_high_returns_high() {
        // arrange
        let open = WireState::open();
        let high = WireState::high(true);
        // act
        let result = open.combine(high);
        // assert
        assert!(result.is_logic_high());
    }

    #[test]
    fn combine_high_with_open_returns_high() {
        // arrange
        let high = WireState::high(true);
        let open = WireState::open();
        // act
        let result = high.combine(open);
        // assert
        assert!(result.is_logic_high());
    }

    #[test]
    fn combine_two_active_same_state_returns_that_state() {
        // arrange
        let a = WireState::high(true);
        let b = WireState::high(true);
        // act
        let result = a.combine(b);
        // assert
        assert!(result.is_logic_high());
    }

    #[test]
    fn combine_two_active_opposite_states_returns_shorted() {
        // arrange
        let high = WireState::high(true);
        let low = WireState::low(true);
        // act
        let result = high.combine(low);
        // assert
        assert!(result.is_short());
    }

    #[test]
    fn combine_undefined_with_any_returns_undefined() {
        // arrange
        let undef = WireState::undefined(true);
        let high = WireState::high(true);
        // act
        let result = undef.combine(high);
        // assert
        assert!(result.is_undefined());
    }

    #[test]
    fn combine_shorted_with_any_returns_shorted() {
        // arrange
        let short = WireState::shorted();
        let high = WireState::high(true);
        // act
        let result = short.combine(high);
        // assert
        assert!(result.is_short());
    }

    #[test]
    fn combine_active_with_passive_same_returns_active() {
        // arrange
        let active = WireState::high(true);
        let passive = WireState::high(false);
        // act
        let result = active.combine(passive);
        // assert
        assert!(result.is_logic_high());
        assert!(result.is_active());
    }

    #[test]
    fn transition_set_sets_transition_bit() {
        // arrange
        let ws = WireState::low(true);
        // act
        let result = ws.transition_set();
        // assert
        assert!(result.is_logic_low());
        assert!(result.is_falling());
    }

    #[test]
    fn transition_cleared_clears_transition_bit() {
        // arrange
        let mut ws = WireState::low(true);
        ws.assign(WireState::high(true)); // sets rising
        // act
        let result = ws.with_transition_cleared();
        // assert
        assert!(!result.is_rising());
    }

    #[test]
    fn display_high_shows_1() {
        assert_eq!(format!("{}", WireState::high(true)), "1");
    }

    #[test]
    fn display_low_shows_0() {
        assert_eq!(format!("{}", WireState::low(true)), "0");
    }

    #[test]
    fn display_shorted_shows_x() {
        assert_eq!(format!("{}", WireState::shorted()), "x");
    }

    #[test]
    fn display_open_shows_dash() {
        assert_eq!(format!("{}", WireState::open()), "-");
    }

    #[test]
    fn display_undefined_shows_question_mark() {
        assert_eq!(format!("{}", WireState::undefined(true)), "?");
    }

    #[test]
    fn u32_conversion_high_active() {
        // arrange
        let ws = WireState::high(true);
        // act
        let val: u32 = ws.into();
        // assert
        assert_eq!(val, ONE | ACTIVE);
    }

    #[test]
    fn from_logic_state_0_is_low() {
        let ws = WireState::from_logic_state(0, true);
        assert!(ws.is_logic_low());
    }

    #[test]
    fn from_logic_state_1_is_high() {
        let ws = WireState::from_logic_state(1, true);
        assert!(ws.is_logic_high());
    }

    #[test]
    fn from_logic_state_other_is_undefined() {
        let ws = WireState::from_logic_state(-1, true);
        assert!(ws.is_undefined());
    }
}

#[derive(Debug)]
struct TimedData {
    state: WireState,
    next_state: WireState,
    when_next: WallClock,
    has_next: bool,
}

impl Default for TimedData {
    fn default() -> Self {
        Self {
            state: WireState::low(true),
            next_state: WireState::low(true),
            when_next: WallClock::default(),
            has_next: false,
        }
    }
}

/// Wrapper for WireState that adds a delay to mimic latency.
/// Cloning shares the underlying data.
#[derive(Clone, Debug)]
pub struct TimedWireState {
    data: Rc<RefCell<TimedData>>,
}

impl TimedWireState {
    pub fn new() -> Self {
        Self {
            data: Rc::new(RefCell::new(TimedData::default())),
        }
    }

    pub fn from_wire_state(state: WireState) -> Self {
        let mut shared = TimedData::default();
        shared.next_state.assign(state);
        let next = shared.next_state;
        shared.state.assign(next);
        Self {
            data: Rc::new(RefCell::new(shared)),
        }
    }

    pub fn get(&self) -> WireState {
        self.data.borrow().state
    }

    pub fn when_next(&self) -> WallClock {
        self.data.borrow().when_next
    }

    /// Sets the state unconditionally and instantly.
    pub fn set(&mut self, state: WireState) {
        let mut d = self.data.borrow_mut();
        d.next_state.assign(state);
        let next = d.next_state;
        d.state.assign(next);
        d.when_next = WallClock::new(0);
        d.has_next = true;
    }

    /// Sets the new state and the time when it becomes visible.
    /// Setting to the same state (ignoring transition) is a no-op.
    pub fn set_when(&mut self, state: WireState, when: WallClock) {
        let mut d = self.data.borrow_mut();
        if state.with_transition_cleared() != d.next_state.with_transition_cleared() {
            d.next_state.assign(state);
            d.when_next = when;
            d.has_next = true;
        }
    }

    /// Advances state based on the current time.
    pub fn update_for_time(&mut self, now: WallClock) {
        let mut d = self.data.borrow_mut();
        if d.has_next && now >= d.when_next {
            let next = d.next_state;
            d.state.assign(next);
            d.has_next = false;
        } else {
            d.state.clear_transition();
        }
    }
}

impl Default for TimedWireState {
    fn default() -> Self {
        Self::new()
    }
}
