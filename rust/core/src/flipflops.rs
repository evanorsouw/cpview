use crate::element::{Element, ElementData};
use crate::system::{System, WallClock};
use crate::wire::{Wire, WireState};
use rand::RngExt;
use std::cell::RefMut;

#[derive(Clone)]
pub struct DFF {
    system: System,
    element_id: u32,
}

impl DFF {
    pub fn new(d: impl Into<Wire>, clk: impl Into<Wire>) -> Self {
        Self::named("", d, clk)
    }

    pub fn from_clock(clk: impl Into<Wire>) -> Self {
        let clk = clk.into();
        Self::named("", clk.get_system().low(), clk)
    }

    pub fn named_from_clock(name: &str, clk: impl Into<Wire>) -> Self {
        let clk = clk.into();
        Self::named(name, clk.get_system().low(), clk)
    }

    pub fn named(name: &str, d: impl Into<Wire>, clk: impl Into<Wire>) -> Self {
        let d = d.into();
        let clk = clk.into();
        let system = d.get_system();
        system.assert_same_system(clk.get_system());
        let q = system.create_wire_from_state(WireState::low(true));
        let nq = system.create_wire_from_state(WireState::high(true));

        let handlers = Box::new(DFFElement {});
        let id = system.add_element(
            ElementData {
                type_name: "dff".to_string(),
                name: name.to_string(),
                latency: 0,
                inputs: vec![d.get_id(), clk.get_id()],
                outputs: vec![q.get_id(), nq.get_id()],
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

    pub fn set_d(self, d: impl Into<Wire>) -> Self {
        let d = d.into();
        let system = self.system.clone();
        system.assert_same_system(d.get_system());
        let mut data = system.get_element_data(self.element_id);
        data.inputs[0] = d.get_id();
        drop(data);
        self.clone()
    }

    pub fn get_name(&self) -> String {
        self.system.get_element_data(self.element_id).name.clone()
    }

    pub fn q(&self) -> Wire {
        self.system
            .get_wire_by_index(self.system.get_element_data(self.element_id).outputs[0])
    }

    pub fn nq(&self) -> Wire {
        self.system
            .get_wire_by_index(self.system.get_element_data(self.element_id).outputs[1])
    }
}

impl Into<Wire> for DFF {
    fn into(self) -> Wire {
        self.q()
    }
}

struct DFFElement {}

impl Element for DFFElement {
    fn process(&mut self, system: &System, data: RefMut<ElementData>) {
        let clk = system.get_wirestate_by_id(data.inputs[1]);
        if clk.is_rising() {
            let mut d = system.get_wirestate_by_id(data.inputs[0]);
            if d.is_logic_undefined() {
                d = system.get_undefined_wirestate();
            }
            let current_q = system.get_wirestate_by_id(data.outputs[0]);
            if current_q.logic_value() != d.logic_value() {
                let nextstable = WallClock::new(
                    system.now().ticks()
                        + data.latency as i64
                        + (rand::rng().random_range(0..system.get_fluctuation().max(1)) as i64),
                );
                system.set_wirestate_timed(data.outputs[0], d, nextstable);
                system.set_wirestate_timed(data.outputs[1], d.inverted(true), nextstable);
            }
        }
    }
}

#[cfg(test)]
mod tests {
    mod flipflops {
        use std::{collections::HashSet, ops::Add};

        use crate::{
            clock_::Clock,
            flipflops::DFF,
            input::Input,
            system::{System, UndefinedBehavior},
            wire::WireState,
        };

        use super::*;
        use rstest::rstest;

        #[test]
        fn follow_input_on_rising_edge() {
            // arrange
            let mut system = System::new();
            let clock = Clock::new(&system, 2);
            let d = Clock::new(&system, 4);
            let ff = DFF::new(d, clock);

            let mut output = "".to_string();

            // act
            for i in 0..20 {
                system.step();
                output = output + &ff.q().get_value().to_string();
            }

            // assert
            assert_eq!(output, "00001100110011001100");
        }

        #[test]
        fn normal_and_inverted_output() {
            // arrange
            let mut system = System::new();
            let clock = Clock::new(&system, 4);
            let d = Input::new(&system, 0);
            let ff = DFF::new(d.q(), clock.q());

            let mut output = "".to_string();

            // act
            output = output + &format!("{}/{} ", &ff.q().get_value(), &ff.nq().get_value());
            d.set(1);
            system.step_until_stable();
            system.step_until_rising_edge(clock.q());
            system.step_until_stable();
            output = output + &format!("{}/{} ", &ff.q().get_value(), &ff.nq().get_value());

            // assert
            assert_eq!(output, "0/1 1/0 ");
        }

        #[test]
        fn set_d() {
            // arrange
            let mut system = System::new();
            let clock = Clock::new(&system, 2);
            let ff = DFF::new(system.low(), clock);

            let mut output = "".to_string();

            // act
            for i in 0..8 {
                if i == 3 {
                    ff.clone().set_d(system.high());
                }
                system.step();
                output = output + &ff.q().get_value().to_string();
            }

            // assert
            assert_eq!(output, "00001111");
        }

        #[test]
        fn d_undefined_with_undefined_behavior_random() {
            // arrange
            let mut system = System::new();
            system.set_undefined_behavior(UndefinedBehavior::Random);
            let clock = Clock::new(&system, 2);
            let ff = DFF::new(system.low(), clock);

            let mut outputs: HashSet<String> = HashSet::new();

            // act
            for _i in 0..20 {
                let mut output = "".to_string();
                for j in 0..8 {
                    if j == 3 {
                        ff.clone().set_d(system.undefined());
                    }
                    system.step();
                    output = output + &ff.q().get_value().to_string();
                }
                outputs.insert(output);
            }

            // assert
            assert!(outputs.len() > 1);
        }

        #[test]
        fn d_undefined_with_undefined_behavior_low() {
            // arrange
            let mut system = System::new();
            system.set_undefined_behavior(UndefinedBehavior::Low);
            let clock = Clock::new(&system, 2);
            let ff = DFF::new(system.low(), clock);

            let mut outputs: HashSet<String> = HashSet::new();

            // act
            for _i in 0..20 {
                let mut output = "".to_string();
                for j in 0..8 {
                    if j == 3 {
                        ff.clone().set_d(system.undefined());
                    }
                    system.step();
                    output = output + &ff.q().get_value().to_string();
                }
                outputs.insert(output);
            }

            // assert
            assert!(outputs.len() == 1);
            assert_eq!(outputs.iter().next().unwrap(), "00000000");
        }
    }
}
