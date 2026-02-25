use super::element::ElementData;
use super::wire::{TimedWireState, Wire, WireState};
use std::cell::Cell;
use std::cell::RefCell;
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
    Exception,
    Ignore,
    Random,
}

// representing the overal state of a digital system, that is all
// elements and wires involved in it.
struct SystemState {
    elements: RefCell<Vec<ElementData>>,
    wire_states: RefCell<Vec<TimedWireState>>,
    now: Cell<WallClock>,
    fluctuation: u32,
    undefined_behavior: RefCell<UndefinedBehavior>,
    wire_exports: std::collections::HashMap<String, u32>,
    vector_exports: std::collections::HashMap<String, Vec<u32>>,
    wire_imports: std::collections::HashMap<String, u32>,
    memory_exports: std::collections::HashMap<String, (u32, u32, u32)>,
}

impl SystemState {
    const ID_LOW: i32 = 0;
    const ID_HIGH: i32 = 1;
    const ID_UNDEFINED: i32 = 2;
}

#[derive(Clone)]
pub struct System {
    pub state: Rc<SystemState>,
}

impl System {
    /// Creates a new system with no elements and no wires.
    pub fn new() -> Self {
        let mut state = SystemState {
            elements: RefCell::new(Vec::new()),
            wire_states: RefCell::new(Vec::new()),
            now: Cell::new(WallClock::default()),
            fluctuation: 0,
            undefined_behavior: RefCell::new(UndefinedBehavior::Exception),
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

    /// Check if this system is the same as another
    fn Equals(&self, other: &System) -> bool {
        Rc::ptr_eq(&self.state, &other.state)
    }

    /// returns a wire that is always logic 0
    fn low(&self) -> Wire {
        Wire::new(self.clone(), SystemState::ID_LOW)
    }

    /// returns a wire that is always logic 1
    fn high(&self) -> Wire {
        Wire::new(self.clone(), SystemState::ID_HIGH)
    }

    /// returns a wire that always has an undefined level.
    fn undefined(&self) -> Wire {
        Wire::new(self.clone(), SystemState::ID_UNDEFINED)
    }

    /// set the undefined behavior when running a system that encounters
    /// an input that is undefined (open/shorted).
    fn when_undefined(&self, behavior: UndefinedBehavior) {
        *self.state.undefined_behavior.borrow_mut() = behavior;
    }

    /// Creates a new wire with a defined initial state state.
    /// # Arguments
    /// * `initialstate` the initial state of the wire
    /// # Returns
    /// the allocated wire
    pub fn create_wire(&self, initialstate: WireState) -> Wire {
        let id = self.state.wire_states.borrow().len() as i32;
        self.state
            .wire_states
            .borrow_mut()
            .push(TimedWireState::from_wire_state(initialstate));
        Wire::new(self.clone(), id)
    }

    /// Creates a new wire initialized as undefined.
    fn create_wire_undefined(&self) -> Wire {
        self.create_wire(WireState::undefined(false))
    }

    /// Returns a wire by index.
    pub fn get_wire(&self, idx: u32) -> Wire {
        Wire::new(self.clone(), idx as i32)
    }

    /// Returns the state of a wire.
    pub fn get_wirestate(&self, wire: &Wire) -> WireState {
        self.state.wire_states.borrow()[wire.get_id() as usize].get()
    }

    /// Sets the state of a wire. Cannot change the state of fixed wires (id <= 2).
    /// # Arguments
    /// * `wire` the wire to set   
    /// * `state` the new state of the wire
    /// # Panics
    /// Panics if the wire is a fixed wire (id <= 2).
    fn set_wirestate(&self, wire: &Wire, state: WireState) {
        if wire.get_id() <= 2 {
            panic!("set_wirestate cannot change state of fixed wire");
        }
        self.state.wire_states.borrow_mut()[wire.get_id() as usize].set(state);
    }

    fn set_wirestate_with_latency(&self, wire: &Wire, state: WireState, latency: u32) {
        if wire.get_id() <= 2 {
            panic!("set_wirestate_with_latency cannot change state of fixed wire");
        }
        self.state.wire_states.borrow_mut()[wire.get_id() as usize]
            .set_when(state, self.state.now.get() + latency);
    }

    /// Returns the current time of the system.
    pub fn now(&self) -> WallClock {
        self.state.now.get()
    }

    pub fn step_until(&mut self, target_time: impl Into<WallClock>) {
        let target_time = target_time.into();
        loop {
            println!("Time: {}", self.now());
            self.update_wire_states_for_time();
            self.process_all_elements();
            let nextnow = self.find_time_when_any_wire_becomes_stable();
            if nextnow >= target_time {
                println!("Time: {} - break", self.now());
                break;
            }
            self.state.now.set(nextnow);
        }
        self.state.now.set(target_time);
    }

    fn update_wire_states_for_time(&self) {
        let now = self.now();
        for w in self.state.wire_states.borrow_mut().iter_mut() {
            w.update_for_time(now);
        }
    }

    fn process_all_elements(&self) {
        for element in self.state.elements.borrow_mut().iter_mut() {
            element
                .traits
                .process(self, &element.inputs, &element.outputs);
        }
    }

    /// Registers an element with the system.
    pub fn add_element(&self, mut element: ElementData) -> u32 {
        let id = self.state.elements.borrow().len() as u32;
        element.id = id;
        self.state.elements.borrow_mut().push(element);
        id
    }

    /// Returns the state of a wire by its ID.
    pub fn get_wirestate_by_id(&self, id: u32) -> WireState {
        self.state.wire_states.borrow()[id as usize].get()
    }

    /// Schedules a wire state change at an absolute time.
    pub fn set_wirestate_timed(&self, id: u32, state: WireState, when: WallClock) {
        if id <= 2 {
            return;
        }
        self.state.wire_states.borrow_mut()[id as usize].set_when(state, when);
    }

    fn find_time_when_any_wire_becomes_stable(&self) -> WallClock {
        let now = self.now();
        let mut next_stable = WallClock::max();
        for w in self.state.wire_states.borrow().iter() {
            let next = w.when_next();
            if next > now && next < next_stable {
                next_stable = next;
            }
        }
        next_stable
    }
}
