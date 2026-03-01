use super::element::{Element, ElementData};
use super::system::{System, WallClock};
use super::wire::{Wire, WireState};
use rand::RngExt;
use std::cell::RefMut;

pub struct Not {
    system: System,
    element_id: u32,
}

impl Not {
    pub fn new(input: impl Into<Wire>) -> Self {
        Self::named("", input)
    }
    pub fn named(name: &str, input: impl Into<Wire>) -> Self {
        let input = input.into();
        let system = input.get_system();
        let output = system.create_wire_from_state(WireState::low(true));

        let handlers = Box::new(NotElement {});
        let id = system.add_element(
            ElementData {
                type_name: "not".to_string(),
                name: name.to_string(),
                latency: 0,
                inputs: vec![input.get_id() as u32],
                outputs: vec![output.get_id() as u32],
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
    pub fn get_name(&self) -> String {
        self.system.get_element_data(self.element_id).name.clone()
    }

    pub fn q(&self) -> Wire {
        let id = self.system.get_element_data(self.element_id).outputs[0];
        self.system.get_wire_by_index(id)
    }
}

impl Into<Wire> for Not {
    fn into(self) -> Wire {
        self.q()
    }
}

struct NotElement {}

impl Element for NotElement {
    fn process(&mut self, system: &System, data: RefMut<ElementData>) {
        let next_state = system.get_wirestate_by_id(data.inputs[0]).inverted(true);
        let current_state = system.get_wirestate_by_id(data.outputs[0]);
        if current_state.logic_state() != next_state.logic_state() {
            let nextstable = WallClock::new(
                system.now().ticks()
                    + data.latency as i64
                    + (rand::rng().random_range(0..system.get_fluctuation().max(1)) as i64),
            );
            system.set_wirestate_timed(data.outputs[0], next_state, nextstable);
        }
    }
}

#[cfg(test)]
mod tests {
    mod not {
        use crate::input;

        use super::super::*;
        use rstest::rstest;

        #[test]
        fn new() {
            let system = System::new();
            let w = system.create_wire_from_value(1);
            let gate = Not::new(w);
            assert_eq!(gate.get_name(), "");
        }

        #[test]
        fn named() {
            let system = System::new();
            let w = system.create_wire_from_value(1);
            let gate = Not::named("abc", w);
            assert_eq!(gate.get_name(), "abc");
        }

        #[rstest]
        #[case(0, 1)]
        #[case(1, 0)]
        #[case(-1,-1)]
        fn process_not_operator(#[case] input_value: i32, #[case] expected_value: i32) {
            // arrange
            let mut system = System::new();
            let w = system.create_wire_from_value(input_value);

            // act
            let gate = !w;
            system.step_until_stable();

            // assert
            assert_eq!(gate.get_value(), expected_value);
        }

        #[rstest]
        #[case(0, 1)]
        #[case(1, 0)]
        #[case(-1,-1)]
        fn process_newed(#[case] input_value: i32, #[case] expected_value: i32) {
            // arrange
            let mut system = System::new();
            let w = system.create_wire_from_value(input_value);

            // act
            let gate = Not::new(w);
            system.step_until_stable();

            // assert
            assert_eq!(gate.q().get_value(), expected_value);
        }
    }
}

pub struct And {
    system: System,
    element_id: u32,
}

impl And {
    pub fn new2(i1: impl Into<Wire>, i2: impl Into<Wire>) -> Self {
        Self::named2("", i1, i2)
    }
    pub fn named2(name: &str, i1: impl Into<Wire>, i2: impl Into<Wire>) -> Self {
        let i1 = i1.into();
        let i2 = i2.into();
        let system = i1.get_system();
        system.assert_same_system(i2.get_system());
        let output = system.create_wire_from_state(WireState::low(true));

        let handlers = Box::new(AndElement {});
        let id = system.add_element(
            ElementData {
                type_name: "and".to_string(),
                name: name.to_string(),
                latency: 0,
                inputs: vec![i1.get_id(), i2.get_id()],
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

    pub fn q(&self) -> Wire {
        self.system
            .get_wire_by_index(self.system.get_element_data(self.element_id).outputs[0])
    }
}

impl Into<Wire> for And {
    fn into(self) -> Wire {
        self.q()
    }
}

struct AndElement {}

impl Element for AndElement {
    fn process(&mut self, system: &System, data: RefMut<ElementData>) {
        let current_state = system.get_wirestate_by_id(data.outputs[0]);
        let mut next_state = system.get_wirestate_by_id(data.inputs[0]);
        for i in 1..data.inputs.len() {
            if !next_state.is_logic_high() {
                break;
            }
            next_state = next_state.anded(system.get_wirestate_by_id(data.inputs[i]), true);
        }
        if current_state.logic_state() != next_state.logic_state() {
            let nextstable = WallClock::new(
                system.now().ticks()
                    + data.latency as i64
                    + (rand::rng().random_range(0..system.get_fluctuation().max(1)) as i64),
            );
            system.set_wirestate_timed(data.outputs[0], next_state, nextstable);
        }
    }
}

pub struct Or {
    system: System,
    element_id: u32,
}

impl Or {
    pub fn new2(i1: impl Into<Wire>, i2: impl Into<Wire>) -> Self {
        Self::named2("", i1, i2)
    }
    pub fn named2(name: &str, i1: impl Into<Wire>, i2: impl Into<Wire>) -> Self {
        let i1 = i1.into();
        let i2 = i2.into();
        let system = i1.get_system();
        system.assert_same_system(i2.get_system());
        let output = system.create_wire_from_state(WireState::low(true));

        let handlers = Box::new(OrElement {});
        let id = system.add_element(
            ElementData {
                type_name: "or".to_string(),
                name: name.to_string(),
                latency: 0,
                inputs: vec![i1.get_id(), i2.get_id()],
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

    pub fn q(&self) -> Wire {
        self.system
            .get_wire_by_index(self.system.get_element_data(self.element_id).outputs[0])
    }
}

impl Into<Wire> for Or {
    fn into(self) -> Wire {
        self.q()
    }
}

struct OrElement {}

impl Element for OrElement {
    fn process(&mut self, system: &System, data: RefMut<ElementData>) {
        let current_state = system.get_wirestate_by_id(data.outputs[0]);
        let mut next_state = system.get_wirestate_by_id(data.inputs[0]);
        for i in 1..data.inputs.len() {
            if !next_state.is_logic_low() {
                break;
            }
            next_state = next_state.ored(system.get_wirestate_by_id(data.inputs[i]), true);
        }
        if current_state.logic_state() != next_state.logic_state() {
            let nextstable = WallClock::new(
                system.now().ticks()
                    + data.latency as i64
                    + (rand::rng().random_range(0..system.get_fluctuation().max(1)) as i64),
            );
            system.set_wirestate_timed(data.outputs[0], next_state, nextstable);
        }
    }
}

pub struct Xor {
    system: System,
    element_id: u32,
}

impl Xor {
    pub fn new2(i1: impl Into<Wire>, i2: impl Into<Wire>) -> Self {
        Self::named2("", i1, i2)
    }
    pub fn named2(name: &str, i1: impl Into<Wire>, i2: impl Into<Wire>) -> Self {
        let i1 = i1.into();
        let i2 = i2.into();
        let system = i1.get_system();
        system.assert_same_system(i2.get_system());
        let output = system.create_wire_from_state(WireState::low(true));

        let handlers = Box::new(XorElement {});
        let id = system.add_element(
            ElementData {
                type_name: "xor".to_string(),
                name: name.to_string(),
                latency: 0,
                inputs: vec![i1.get_id(), i2.get_id()],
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

    pub fn q(&self) -> Wire {
        self.system
            .get_wire_by_index(self.system.get_element_data(self.element_id).outputs[0])
    }
}

impl Into<Wire> for Xor {
    fn into(self) -> Wire {
        self.q()
    }
}

struct XorElement {}

impl Element for XorElement {
    fn process(&mut self, system: &System, data: RefMut<ElementData>) {
        let current_state = system.get_wirestate_by_id(data.outputs[0]);
        let mut next_state = system.get_wirestate_by_id(data.inputs[0]);
        for i in 1..data.inputs.len() {
            if next_state.is_logic_undefined() {
                break;
            }
            next_state = next_state.xored(system.get_wirestate_by_id(data.inputs[i]), true);
        }
        if current_state.logic_state() != next_state.logic_state() {
            let nextstable = WallClock::new(
                system.now().ticks()
                    + data.latency as i64
                    + (rand::rng().random_range(0..system.get_fluctuation().max(1)) as i64),
            );
            system.set_wirestate_timed(data.outputs[0], next_state, nextstable);
        }
    }
}
