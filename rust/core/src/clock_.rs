use crate::element::{Element, ElementData};
use crate::gates::{And, Or, Xor};
use crate::system::{System, WallClock};
use crate::wire::{Wire, WireState};
use std::cell::RefMut;

// Note: the file is names clock_.rs because clock.rs causes issues with the editor's module system.
// The trailing underscore is a workaround.

/// A clock whose output toggles periodically based on its interval.
/// An interval of 100 means a full cycle every 100 ticks: 50 low, 50 high.
/// An odd interval results in the high phase being 1 tick longer than low.
#[derive(Clone)]
pub struct Clock {
    system: System,
    element_id: u32,
}

impl Clock {
    /// Construct a nameless Clock instance
    /// # Arguments
    /// * `system` the system to which this instance will belong
    /// * `interval` the number of ticks for a full clock cycle, the minimum interval is 2
    pub fn new(system: &System, interval: u32) -> Self {
        Self::named(system, "", interval)
    }

    /// Construct a named Clock instance
    /// # Arguments
    /// * `system` the system to which this instance will belong
    /// * `name` the name for this instance, primarily for diagnostic purposes.
    /// * `interval` the number of ticks for a full clock cycle, the minimum interval is 2.
    pub fn named(system: &System, name: &str, interval: u32) -> Self {
        let interval = interval.max(2);
        let output = system.create_wire_from_state(WireState::low(true));

        let handlers = Box::new(ClockElement { interval });
        let id = system.add_element(
            ElementData {
                type_name: "clock".to_string(),
                name: name.to_string(),
                latency: interval,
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

struct ClockElement {
    interval: u32,
}

impl Element for ClockElement {
    fn process(&mut self, system: &System, data: RefMut<ElementData>) {
        let now = system.now();
        let ticks_inside = now.ticks() % self.interval as i64;
        let phase_high = ticks_inside >= (self.interval / 2) as i64;
        let next_state = if phase_high {
            WireState::low(true)
        } else {
            WireState::high(true)
        };

        let current = system.get_wirestate_by_id(data.outputs[0]);
        if current.logic_value() != next_state.logic_value() {
            let nextstable = WallClock::new(
                now.ticks() - ticks_inside
                    + if phase_high {
                        self.interval as i64
                    } else {
                        (self.interval / 2) as i64
                    },
            );
            system.set_wirestate_timed(data.outputs[0], next_state, nextstable);
        }
    }
}

impl Into<Wire> for Clock {
    fn into(self) -> Wire {
        self.q()
    }
}

impl<T: Into<Wire>> std::ops::BitAnd<T> for Clock {
    type Output = Wire;
    fn bitand(self, rhs: T) -> Wire {
        And::new2(self.q(), rhs.into()).q()
    }
}

impl<T: Into<Wire>> std::ops::BitOr<T> for Clock {
    type Output = Wire;
    fn bitor(self, rhs: T) -> Wire {
        Or::new2(self.q(), rhs.into()).q()
    }
}

impl<T: Into<Wire>> std::ops::BitXor<T> for Clock {
    type Output = Wire;
    fn bitxor(self, rhs: T) -> Wire {
        Xor::new2(self.q(), rhs.into()).q()
    }
}

#[cfg(test)]
mod tests {
    use super::*;
    use crate::input::Input;
    use rstest::rstest;

    #[test]
    fn initial_state_is_low() {
        let system = System::new();
        let clock = Clock::new(&system, 4);

        assert!(clock.q().get_state().is_logic_low());
    }

    #[test]
    fn output_state_at_incremental_steps_odd_interval3() {
        // arrange
        let mut system = System::new();
        let clock = Clock::new(&system, 3);
        let mut states: Vec<i32> = vec![];

        // act
        for i in 0..10 {
            system.step();
            states.push(clock.q().get_value());
        }

        // assert
        assert_eq!(states, vec![0, 1, 1, 0, 1, 1, 0, 1, 1, 0]);
    }

    #[test]
    fn output_state_at_incremental_steps_even_interval4() {
        // arrange
        let mut system = System::new();
        let clock = Clock::new(&system, 4);
        let mut states: Vec<i32> = vec![];

        // act
        for i in 0..10 {
            system.step();
            states.push(clock.q().get_value());
        }

        // assert
        assert_eq!(states, vec![0, 0, 1, 1, 0, 0, 1, 1, 0, 0]);
    }

    #[test]
    fn interval_clamped_to_minimum_of_2() {
        // arrange
        let mut system = System::new();
        let clock = Clock::new(&system, 1);
        let mut states: Vec<i32> = vec![];

        // act
        for i in 0..10 {
            system.step();
            states.push(clock.q().get_value());
        }

        // assert
        assert_eq!(states, vec![0, 1, 0, 1, 0, 1, 0, 1, 0, 1]);
    }

    #[rstest]
    #[case(0, 0, 0)] // AND(low, low) = low
    #[case(0, 1, 0)] // AND(low, high) = low
    #[case(1, 0, 0)] // AND(high, low) = low
    #[case(1, 1, 1)] // AND(high, high) = high
    fn bitand_output(#[case] in1: i32, #[case] in2: i32, #[case] expected: i32) {
        // arrange
        let mut system = System::new();
        let clock = Input::new(&system, in1);

        // act
        let out = clock & system.create_wire_from_value(in2);
        system.step_until_stable();

        // assert
        assert_eq!(out.get_value(), expected);
    }

    #[rstest]
    #[case(0, 0, 0)] // OR(low, low) = low
    #[case(0, 1, 1)] // OR(low, high) = high
    #[case(1, 0, 1)] // OR(high, low) = high
    #[case(1, 1, 1)] // OR(high, high) = high
    fn bitor_output(#[case] in1: i32, #[case] in2: i32, #[case] expected: i32) {
        // arrange
        let mut system = System::new();
        let clock = Input::new(&system, in1);

        // act
        let out = clock | system.create_wire_from_value(in2);
        system.step_until_stable();

        // assert
        assert_eq!(out.get_value(), expected);
    }

    #[rstest]
    #[case(0, 0, 0)] // XOR(low, low) = low
    #[case(0, 1, 1)] // XOR(low, high) = high
    #[case(1, 0, 1)] // XOR(high, low) = high
    #[case(1, 1, 0)] // XOR(high, high) = low
    fn bitxor_output(#[case] in1: i32, #[case] in2: i32, #[case] expected: i32) {
        // arrange
        let mut system = System::new();
        let clock = Input::new(&system, in1);

        // act
        let out = clock ^ system.create_wire_from_value(in2);
        system.step_until_stable();

        // assert
        assert_eq!(out.get_value(), expected);
    }
}
