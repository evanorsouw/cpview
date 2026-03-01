use super::element::{Element, ElementData};
use super::wire::{TimedWireState, Wire, WireState};
use rand::RngExt;
use std::cell::{Cell, RefCell, RefMut};
use std::fmt;
use std::ops::{Add, AddAssign, Sub};
use std::rc::Rc;

/// Represents a moment in time. The unit is arbitrary (ticks, ns, us, etc.).
#[derive(Clone, Copy, Debug, PartialEq, Eq, PartialOrd, Ord)]
pub struct WallClock {
    value: i64,
}

impl WallClock {
    pub fn new(value: i64) -> Self {
        Self { value }
    }
    pub fn max() -> Self {
        Self { value: i64::MAX }
    }
    pub fn ticks(&self) -> i64 {
        self.value
    }
    pub fn as_string(&self) -> String {
        self.value.to_string()
    }
}

impl Default for WallClock {
    fn default() -> Self {
        Self { value: 0 }
    }
}

impl From<i64> for WallClock {
    fn from(value: i64) -> Self {
        Self { value }
    }
}

impl Add<i64> for WallClock {
    type Output = WallClock;
    fn add(self, rhs: i64) -> WallClock {
        WallClock::new(self.value + rhs)
    }
}

impl Add<i32> for WallClock {
    type Output = WallClock;
    fn add(self, rhs: i32) -> WallClock {
        WallClock::new(self.value + rhs as i64)
    }
}

impl Add<u32> for WallClock {
    type Output = WallClock;
    fn add(self, rhs: u32) -> WallClock {
        WallClock::new(self.value + rhs as i64)
    }
}

impl AddAssign<i64> for WallClock {
    fn add_assign(&mut self, rhs: i64) {
        self.value += rhs;
    }
}

impl AddAssign<i32> for WallClock {
    fn add_assign(&mut self, rhs: i32) {
        self.value += rhs as i64;
    }
}

impl AddAssign<u32> for WallClock {
    fn add_assign(&mut self, rhs: u32) {
        self.value += rhs as i64;
    }
}

impl Sub for WallClock {
    type Output = i64;
    fn sub(self, rhs: WallClock) -> i64 {
        self.value - rhs.value
    }
}

impl fmt::Display for WallClock {
    fn fmt(&self, f: &mut fmt::Formatter<'_>) -> fmt::Result {
        write!(f, "{}", self.value)
    }
}

#[derive(Clone, Debug)]
pub enum UndefinedBehavior {
    Low,
    Random,
}

// representing the overal state of a digital system, that is all
// elements and wires involved in it.
struct SystemState {
    element_data: RefCell<Vec<RefCell<ElementData>>>,
    element_handlers: RefCell<Vec<Box<dyn Element>>>,
    wire_states: RefCell<Vec<TimedWireState>>,
    clock_ids: RefCell<Vec<u32>>,
    now: Cell<WallClock>,
    fluctuation: u32,
    undefined_behavior: RefCell<UndefinedBehavior>,
    wire_exports: std::collections::HashMap<String, u32>,
    vector_exports: std::collections::HashMap<String, Vec<u32>>,
    wire_imports: std::collections::HashMap<String, u32>,
    memory_exports: std::collections::HashMap<String, (u32, u32, u32)>,
}

impl SystemState {
    const ID_LOW: u32 = 0;
    const ID_HIGH: u32 = 1;
    const ID_UNDEFINED: u32 = 2;
}

#[derive(Clone)]
pub struct System {
    pub(crate) state: Rc<SystemState>,
}

impl System {
    /// Creates a new system with no elements and no wires.
    pub fn new() -> Self {
        let state = SystemState {
            element_data: RefCell::new(Vec::new()),
            element_handlers: RefCell::new(Vec::new()),
            wire_states: RefCell::new(Vec::new()),
            clock_ids: RefCell::new(Vec::new()),
            now: Cell::new(WallClock::default()),
            fluctuation: 0,
            undefined_behavior: RefCell::new(UndefinedBehavior::Random),
            wire_exports: std::collections::HashMap::new(),
            vector_exports: std::collections::HashMap::new(),
            wire_imports: std::collections::HashMap::new(),
            memory_exports: std::collections::HashMap::new(),
        };
        state
            .wire_states
            .borrow_mut()
            .push(TimedWireState::from_wire_state(WireState::low(true)));
        state
            .wire_states
            .borrow_mut()
            .push(TimedWireState::from_wire_state(WireState::high(true)));
        state
            .wire_states
            .borrow_mut()
            .push(TimedWireState::from_wire_state(WireState::undefined(false)));
        Self {
            state: Rc::new(state),
        }
    }

    pub(crate) fn assert_same_system(&self, rhs: System) {
        if !self.equals(rhs) {
            panic!("cannot use 2 different systems");
        }
    }

    /// Check if this system is the same as another
    fn equals(&self, other: System) -> bool {
        Rc::ptr_eq(&self.state, &other.state)
    }

    /// Registers an element with the system.
    pub(crate) fn add_element(&self, mut data: ElementData, handlers: Box<dyn Element>) -> u32 {
        let mut element_data = self.state.element_data.borrow_mut();
        let id = element_data.len() as u32;
        data.id = id;
        data.latency = data.latency.max(1);
        if data.type_name == "clock" {
            self.state.clock_ids.borrow_mut().push(data.outputs[0]);
        }
        element_data.push(RefCell::new(data));
        self.state.element_handlers.borrow_mut().push(handlers);
        id
    }

    pub(crate) fn get_element_data(&self, element_id: u32) -> RefMut<ElementData> {
        RefMut::map(self.state.element_data.borrow_mut(), |v| {
            v[element_id as usize].get_mut()
        })
    }

    /// returns a wire that is always logic 0
    pub(crate) fn low(&self) -> Wire {
        Wire::new(self.clone(), SystemState::ID_LOW)
    }

    /// returns a wire that is always logic 1
    pub(crate) fn high(&self) -> Wire {
        Wire::new(self.clone(), SystemState::ID_HIGH)
    }

    /// returns a wire that always has an undefined level.
    pub(crate) fn undefined(&self) -> Wire {
        Wire::new(self.clone(), SystemState::ID_UNDEFINED)
    }

    /// set the undefined behavior when running a system that encounters
    /// an input that is undefined (open/shorted).
    pub fn set_undefined_behavior(&self, behavior: UndefinedBehavior) {
        *self.state.undefined_behavior.borrow_mut() = behavior;
    }

    pub(crate) fn get_fluctuation(&self) -> u32 {
        self.state.fluctuation
    }

    /// Returns the state of a wire by its id.
    /// # Arguments
    /// * `id` a wire id.
    /// # Returns
    /// The current [`WireState`] for selected wire.    
    pub(crate) fn get_wirestate_by_id(&self, id: u32) -> WireState {
        self.state.wire_states.borrow()[id as usize].get()
    }

    /// Force the output state of a wire to a specific value
    /// # Arguments
    /// * `id` the if of the wire to set
    /// * `value` the value of the wire;
    ///    * 0 => active low
    ///    * 1 => active high
    ///    * -1 => active undefined
    pub(crate) fn set_wirestate_from_value(&self, id: u32, value: i32) {
        if id <= 2 {
            return;
        }
        self.state.wire_states.borrow_mut()[id as usize]
            .set_when(WireState::from_value(value), WallClock::new(0));
    }

    /// Schedules a wire state change at an absolute time.
    /// # Arguments
    /// * `id` the if of the wire to set
    /// * `state` the new wirestate
    /// * `when` the time when the new state becomes valid
    pub(crate) fn set_wirestate_timed(&self, id: u32, state: WireState, when: WallClock) {
        if id <= 2 {
            return;
        }
        self.state.wire_states.borrow_mut()[id as usize].set_when(state, when);
    }

    /// Creates a new wire with a defined initial state state.
    /// # Arguments
    /// * `initialstate` the initial state of the wire
    /// # Returns
    /// the allocated wire
    pub(crate) fn create_wire_from_state(&self, initialstate: WireState) -> Wire {
        let id = self.state.wire_states.borrow().len() as u32;
        self.state
            .wire_states
            .borrow_mut()
            .push(TimedWireState::from_wire_state(initialstate));
        Wire::new(self.clone(), id)
    }

    /// Creates a new wire initialized.
    /// # Arguments
    /// * `initial_state` the initial state of this wire:
    ///   * 0 => active low
    ///   * 1 => active high
    ///   * -1 => active undefined
    /// # Returns
    /// Creates a new wire in this system that has the initial value of `undefined`.
    pub fn create_wire_from_value(&self, initial_state: i32) -> Wire {
        match initial_state {
            0 => self.create_wire_from_state(WireState::low(true)),
            1 => self.create_wire_from_state(WireState::high(true)),
            _ => self.create_wire_from_state(WireState::undefined(true)),
        }
    }

    /// Returns a wire by index.
    /// # Arguments
    /// * `idx` the 0-based index of the wire as it is known in the system.
    /// # Returns
    /// The associated wire.
    pub(crate) fn get_wire_by_index(&self, idx: u32) -> Wire {
        Wire::new(self.clone(), idx)
    }

    /// Get a bit representing an undefined input.
    /// Depending on the configured system's undefined behavour via
    /// [`Self::set_undefined_behavior`].
    /// # Returns
    /// * [`UndefinedBehavior::Low`]` => always false
    /// * [`UndefinedBehavior::Random`] => randomly true or false
    /// random bit.
    pub(crate) fn get_undefined_bit(&self) -> bool {
        match &*self.state.undefined_behavior.borrow() {
            UndefinedBehavior::Low => false,
            UndefinedBehavior::Random => rand::rng().random::<bool>(),
        }
    }

    /// Get a bit representing an undefined input.
    /// Depending on the configure undefined behavour, you get either always low, or
    /// random state.
    pub(crate) fn get_undefined_wirestate(&self) -> WireState {
        if self.get_undefined_bit() {
            WireState::high(true)
        } else {
            WireState::low(false)
        }
    }

    /// Sets the state of a wire. Cannot change the state of fixed wires (id <= 2).
    /// # Arguments
    /// * `wire` the wire to set   
    /// * `state` the new state of the wire
    /// # Panics
    /// Panics if the wire is a fixed wire (id <= 2).
    pub fn set_wirestate(&self, wire_id: u32, state: WireState) {
        if wire_id <= 2 {
            panic!("set_wirestate cannot change state of fixed wire");
        }
        self.state.wire_states.borrow_mut()[wire_id as usize].set(state);
    }

    pub fn set_wirestate_with_latency(&self, wire_id: u32, state: WireState, latency: u32) {
        if wire_id <= 2 {
            panic!("set_wirestate_with_latency cannot change state of fixed wire");
        }
        self.state.wire_states.borrow_mut()[wire_id as usize]
            .set_when(state, self.state.now.get() + latency);
    }

    /// Returns the current time of the system.
    pub fn now(&self) -> WallClock {
        self.state.now.get()
    }

    /// Increment the system wallclock by 1 and update all element
    /// outputs accordingly.
    pub fn step(&mut self) {
        self.step_until(self.now() + 1)
    }

    /// Step the system until the wallclock reaches a specific moment.
    /// When this call returns the system wallclock has reached the
    /// given moment in time.
    /// # Arguments
    /// * `target_time` the moment in time to step to.
    pub fn step_until(&mut self, target_time: impl Into<WallClock>) {
        let target_time = target_time.into();
        loop {
            self.update_wire_states_for_time();
            self.process_all_elements();
            let nextnow = self.find_time_when_any_wire_becomes_stable();
            if nextnow >= target_time {
                break;
            }
            self.state.now.set(nextnow);
        }
        self.state.now.set(target_time);
    }

    /// Step until all outputs are stable or until 10_000 staps are made.
    /// Note that clocks elements are ignored since they never stabilize.
    /// If the system does not stabilize with 10_000 step() calls, then the combined
    /// combinatorial latency is longer than the clock interval.
    /// When the system returns the system wallclock has incremented to the
    /// moment in time that all outputs are stable.
    /// # Returns
    /// true when all output are stable, false when it did not stabilize.
    pub fn step_until_stable(&mut self) -> bool {
        let start = self.now();
        while self.now() - start < 10000 {
            self.update_wire_states_for_time();
            self.process_all_elements();
            let nextnow = self.find_time_when_any_wire_becomes_stable();
            if nextnow >= WallClock::max() {
                return true;
            }
            self.state.now.set(nextnow);
        }
        false
    }

    /// Step the system until the clock makes a rising transition then waits until
    /// all outputs stabilize.
    /// # Arguments
    /// * `clk` the output from a clock element.
    /// # Returns
    /// true when a rising edge was found and everything stabilized thereafter.
    /// false then `clk` was not a clock element or the system did not stabilize.
    pub fn step_until_stable_rising_edge(&mut self, clk: impl Into<Wire>) -> bool {
        if !self.step_until_rising_edge(clk) {
            return false;
        }
        return self.step_until_stable();
    }

    /// Step the system until the clock makes a rising transition. At this
    /// moment, the clock's output is visible, but the effects of it may
    /// not have rippled through. Call [`Self::step_until_stable`] afterwards
    /// or use [`Self::step_until_stable_rising_edge`] to do this in one call.
    /// # Arguments
    /// * `clk` the output from a clock element.
    /// # Returns
    /// true when a rising edge was found and everything stabilized thereafter.
    /// false then `clk` was not a clock element or the system did not stabilize.
    pub fn step_until_rising_edge(&mut self, clk: impl Into<Wire>) -> bool {
        let clk = clk.into();
        let wire_id = clk.get_id();
        let is_clock = self.state.clock_ids.borrow().contains(&wire_id);
        if !is_clock {
            return false;
        }
        loop {
            let when_next = self.state.wire_states.borrow()[wire_id as usize].when_next();
            self.step_until(when_next);
            let clock_is_now_high = self.state.wire_states.borrow()[wire_id as usize]
                .get()
                .is_logic_high();
            if clock_is_now_high {
                self.step();
                return true;
            }
        }
    }

    /// Step the system until the clock makes a transition then waits until
    /// all outputs stabilize.
    /// # Arguments
    /// * `clk` the output from a clock element.
    /// # Returns
    /// true when an edge was found and everything stabilized thereafter.
    /// false when `clk` was not a clock element or the system did not stabilize.
    pub fn step_until_stable_edge(&mut self, clk: impl Into<Wire>) -> bool {
        if !self.step_until_edge(clk) {
            return false;
        }
        return self.step_until_stable();
    }

    /// Step the system until the clock makes a transition. At this
    /// moment, the clock's output is visible, but the effects of it may
    /// not have rippled through. Call [`Self::step_until_stable`] afterwards
    /// or use [`Self::step_until_stable_edge`] to do this in one call.
    /// # Arguments
    /// * `clk` the output from a clock element.
    /// # Returns
    /// true when an edge was found, false then `clk` was not a clock element.
    pub fn step_until_edge(&mut self, clk: impl Into<Wire>) -> bool {
        let clk = clk.into();
        let wire_id = clk.get_id();
        let is_clock = self.state.clock_ids.borrow().contains(&wire_id);
        if !is_clock {
            return false;
        }
        let when_next = self.state.wire_states.borrow()[wire_id as usize].when_next();
        self.step_until(when_next);
        self.step();
        return true;
    }

    fn update_wire_states_for_time(&self) {
        let now = self.now();
        for w in self.state.wire_states.borrow_mut().iter_mut() {
            w.update_for_time(now);
        }
    }

    fn process_all_elements(&self) {
        let count = self.state.element_data.borrow().len();
        for i in 0..count {
            let data = self.get_element_data(i as u32);
            let handler = &mut self.state.element_handlers.borrow_mut()[i];
            handler.process(self, data);
        }
    }

    /// Get the next wallclock time where all outputs have stabilized.
    /// This method ignores outputs from clock elements.
    /// # Returns
    /// The wallclock time when at least 1 output stabilizes.
    fn find_time_when_any_wire_becomes_stable(&self) -> WallClock {
        let now = self.now();
        let mut next_stable = WallClock::max();
        let n = self.state.wire_states.borrow().len();
        for i in 0..n {
            if self.state.clock_ids.borrow().contains(&(i as u32)) {
                continue;
            }
            let wire = &self.state.wire_states.borrow()[i];
            let next = wire.when_next();
            if next > now && next < next_stable {
                next_stable = next;
            }
        }
        next_stable
    }

    ///
    pub fn dump_elements(&self) -> String {
        let mut output = format!("@{}: ", self.state.now.get().ticks());
        let count = self.state.element_data.borrow().len();
        for i in 0..count {
            let data = self.get_element_data(i as u32);
            let state = self.get_wirestate_by_id(data.outputs[0]);
            if data.type_name == "dff" {
                let state2 = self.get_wirestate_by_id(data.outputs[1]);
                output = output + &format!("{}={}/{} ", data.name, state, state2);
            } else {
                output = output + &format!("{}={} ", data.name, state);
            }
        }
        output
    }
}
