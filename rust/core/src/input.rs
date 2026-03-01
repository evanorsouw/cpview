use crate::element::{Element, ElementData};
use crate::gates::{And, Or, Xor};
use crate::system::System;
use crate::wire::{Wire, WireState};
use std::cell::RefMut;

#[derive(Clone)]
pub struct Input {
    system: System,
    element_id: u32,
}

impl Input {
    pub fn new(system: &System, initial_value: i32) -> Self {
        Self::named(system, "", initial_value)
    }
    pub fn named(system: &System, name: &str, initial_value: i32) -> Self {
        let latency = 0;
        let output =
            system.create_wire_from_state(WireState::from_logic_state(initial_value, true));
        let id = system.add_element(
            ElementData {
                type_name: "input".to_string(),
                name: name.to_string(),
                latency,
                outputs: vec![output.get_id() as u32],
                system: system.clone(),
                ..ElementData::default()
            },
            Box::new(InputElement {}),
        );
        Self {
            system: system.clone(),
            element_id: id,
        }
    }

    pub fn set(&self, value: i32) {
        let wire_id = self.system.get_element_data(self.element_id).outputs[0];
        let next_state = WireState::from_logic_state(value, true);
        self.system.set_wirestate(wire_id, next_state);
    }

    pub fn q(&self) -> Wire {
        self.system
            .get_wire_by_index(self.system.get_element_data(self.element_id).outputs[0])
    }
}

impl Into<Wire> for Input {
    fn into(self) -> Wire {
        self.q()
    }
}

impl std::ops::Not for Input {
    type Output = Wire;
    fn not(self) -> Wire {
        !self.q()
    }
}

impl<T: Into<Wire>> std::ops::BitAnd<T> for Input {
    type Output = Wire;
    fn bitand(self, rhs: T) -> Wire {
        And::new2(self.q(), rhs.into()).q()
    }
}

impl<T: Into<Wire>> std::ops::BitOr<T> for Input {
    type Output = Wire;
    fn bitor(self, rhs: T) -> Wire {
        Or::new2(self.q(), rhs.into()).q()
    }
}

impl<T: Into<Wire>> std::ops::BitXor<T> for Input {
    type Output = Wire;
    fn bitxor(self, rhs: T) -> Wire {
        Xor::new2(self.q(), rhs.into()).q()
    }
}

struct InputElement {}

impl Element for InputElement {
    fn process(&mut self, system: &System, data: RefMut<ElementData>) {}
}
