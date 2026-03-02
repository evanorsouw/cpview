use crate::element::{Element, ElementData};
use crate::gates::{And, Or, Xor};
use crate::system::{System, WallClock};
use crate::wire::{Wire, WireState};
use std::cell::RefMut;

/// A reset signal that is kept low for a specific number of clock cycles.
/// Once a reset goes high it will never go low again.
/// A reset element is used to bootstrap the system.
#[derive(Clone)]
pub struct Reset {
    system: System,
    element_id: u32,
}

impl Reset {
    /// Construct a nameless Reset instance
    /// # Arguments
    /// * `system` the system to which this instance will belong
    /// * `clock` the wire to serve as clock input, this can be any wire and does not have to
    /// be a clock element.
    /// * `clock_cycles` the number of rising edge that `clock` must make before the reset goes high.
    pub fn new(system: &System, clock: impl Into<Wire>, clock_cycles: u32) -> Self {
        Self::named(system, "", clock, clock_cycles)
    }

    /// Construct a named Reset instance
    /// # Arguments
    /// * `system` the system to which this instance will belong
    /// * `name` the name for this instance, primarily for diagnostic purposes.
    /// * `clock` the wire to serve as clock input, this can be any wire and does not have to
    /// be a clock element.
    /// * `clock_cycles` the number of rising edge that `clock` must make before the reset goes high.
    pub fn named(system: &System, name: &str, clock: impl Into<Wire>, clock_cycles: u32) -> Self {
        let clock_cycles = clock_cycles.max(2);
        let clock = clock.into();
        let output = system.create_wire_from_state(WireState::low(true));

        let handlers = Box::new(ResetElement { clock_cycles });
        let id = system.add_element(
            ElementData {
                type_name: "reset".to_string(),
                name: name.to_string(),
                latency: 1,
                inputs: vec![clock.get_id()],
                outputs: vec![output.get_id()],
                system: system.clone(),
                ..ElementData::default()
            },
            handlers,
        );
        Self {
            system: system.clone(),
            element_id: id,
        }
    }

    /// Get the assigned name for this element
    pub fn get_name(&self) -> String {
        self.system.get_element_data(self.element_id).name.clone()
    }

    /// Get the output of this element.
    pub fn q(&self) -> Wire {
        self.system
            .get_wire_by_index(self.system.get_element_data(self.element_id).outputs[0])
    }
}

struct ResetElement {
    clock_cycles: u32,
}

impl Element for ResetElement {
    fn process(&mut self, system: &System, data: RefMut<ElementData>) {
        let clock_state = system.get_wirestate_by_id(data.inputs[0]);
        if clock_state.is_rising() {
            if self.clock_cycles > 0 {
                self.clock_cycles -= 1;
            }
            let next = if self.clock_cycles == 0 {
                WireState::high(true)
            } else {
                WireState::low(true)
            };
            let current = system.get_wirestate_by_id(data.outputs[0]);
            if current.logic_value() != next.logic_value() {
                let next_stable = WallClock::new(system.now().ticks() + data.latency as i64);
                system.set_wirestate_timed(data.outputs[0], next, next_stable);
            }
        }
    }
}

impl Into<Wire> for Reset {
    fn into(self) -> Wire {
        self.q()
    }
}

impl<T: Into<Wire>> std::ops::BitAnd<T> for Reset {
    type Output = Wire;
    fn bitand(self, rhs: T) -> Wire {
        And::new2(self.q(), rhs.into()).q()
    }
}

impl<T: Into<Wire>> std::ops::BitOr<T> for Reset {
    type Output = Wire;
    fn bitor(self, rhs: T) -> Wire {
        Or::new2(self.q(), rhs.into()).q()
    }
}

impl<T: Into<Wire>> std::ops::BitXor<T> for Reset {
    type Output = Wire;
    fn bitxor(self, rhs: T) -> Wire {
        Xor::new2(self.q(), rhs.into()).q()
    }
}

#[cfg(test)]
mod tests {
    use super::*;
    use crate::clock_::Clock;
    use rstest::rstest;

    #[test]
    fn initial_state_is_low() {
        let system = System::new();
        let clock = Clock::new(&system, 2);
        let reset = Reset::new(&system, clock.q(), 2);

        assert!(reset.q().get_state().is_logic_low());
    }

    #[test]
    fn new_assigns_empty_name() {
        let system = System::new();
        let clock = Clock::new(&system, 2);
        let reset = Reset::new(&system, clock.q(), 2);

        assert_eq!(reset.get_name(), "");
    }

    #[test]
    fn named_assigns_name() {
        let system = System::new();
        let clock = Clock::new(&system, 2);
        let reset = Reset::named(&system, "rst", clock.q(), 2);

        assert_eq!(reset.get_name(), "rst");
    }

    #[rstest]
    #[case(2, vec![0, 0, 0, 0, 1, 1, 1, 1])]
    #[case(3, vec![0, 0, 0, 0, 0, 0, 1, 1])]
    fn goes_high_after_clock_cycles(#[case] clock_cycles: u32, #[case] expected: Vec<i32>) {
        // arrange
        let mut system = System::new();
        let clock = Clock::new(&system, 2);
        let reset = Reset::new(&system, clock.q(), clock_cycles);
        let mut states: Vec<i32> = vec![];

        // act
        for _ in 0..8 {
            system.step();
            states.push(reset.q().get_value());
        }

        // assert
        assert_eq!(states, expected);
    }

    #[test]
    fn clock_cycles_clamped_to_minimum_of_2() {
        // arrange
        let mut system = System::new();
        let clock = Clock::new(&system, 2);
        let reset = Reset::new(&system, clock.q(), 1);
        let mut states: Vec<i32> = vec![];

        // act
        for _ in 0..8 {
            system.step();
            states.push(reset.q().get_value());
        }

        // assert
        assert_eq!(states, vec![0, 0, 0, 0, 1, 1, 1, 1]);
    }

    #[test]
    fn stays_high_once_high() {
        // arrange
        let mut system = System::new();
        let clock = Clock::new(&system, 2);
        let reset = Reset::new(&system, clock.q(), 2);

        // act
        for _ in 0..20 {
            system.step();
        }

        // assert
        assert!(reset.q().get_state().is_logic_high());
    }

    #[rstest]
    #[case(false, 0, 0)] // AND(low, low) = low
    #[case(false, 1, 0)] // AND(low, high) = low
    #[case(true, 0, 0)]  // AND(high, low) = low
    #[case(true, 1, 1)]  // AND(high, high) = high
    fn bitand_output(#[case] step_to_high: bool, #[case] in2: i32, #[case] expected: i32) {
        // arrange
        let mut system = System::new();
        let clock = Clock::new(&system, 2);
        let reset = Reset::new(&system, clock.q(), 2);
        if step_to_high {
            for _ in 0..6 {
                system.step();
            }
        }

        // act
        let out = reset & system.create_wire_from_value(in2);
        system.step_until_stable();

        // assert
        assert_eq!(out.get_value(), expected);
    }

    #[rstest]
    #[case(false, 0, 0)] // OR(low, low) = low
    #[case(false, 1, 1)] // OR(low, high) = high
    #[case(true, 0, 1)]  // OR(high, low) = high
    #[case(true, 1, 1)]  // OR(high, high) = high
    fn bitor_output(#[case] step_to_high: bool, #[case] in2: i32, #[case] expected: i32) {
        // arrange
        let mut system = System::new();
        let clock = Clock::new(&system, 2);
        let reset = Reset::new(&system, clock.q(), 2);
        if step_to_high {
            for _ in 0..6 {
                system.step();
            }
        }

        // act
        let out = reset | system.create_wire_from_value(in2);
        system.step_until_stable();

        // assert
        assert_eq!(out.get_value(), expected);
    }

    #[rstest]
    #[case(false, 0, 0)] // XOR(low, low) = low
    #[case(false, 1, 1)] // XOR(low, high) = high
    #[case(true, 0, 1)]  // XOR(high, low) = high
    #[case(true, 1, 0)]  // XOR(high, high) = low
    fn bitxor_output(#[case] step_to_high: bool, #[case] in2: i32, #[case] expected: i32) {
        // arrange
        let mut system = System::new();
        let clock = Clock::new(&system, 2);
        let reset = Reset::new(&system, clock.q(), 2);
        if step_to_high {
            for _ in 0..6 {
                system.step();
            }
        }

        // act
        let out = reset ^ system.create_wire_from_value(in2);
        system.step_until_stable();

        // assert
        assert_eq!(out.get_value(), expected);
    }
}
