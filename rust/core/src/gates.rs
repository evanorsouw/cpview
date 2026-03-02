use crate::element::{Element, ElementData};
use crate::system::{System, WallClock};
use crate::wire::{Wire, WireState};
use rand::RngExt;
use std::cell::RefMut;

/// A NOT gate (inverter). Output is the logical complement of the input.
pub struct Not {
    system: System,
    element_id: u32,
}

impl Not {
    /// Construct a nameless Not instance.
    /// # Arguments
    /// * `input` the input wire
    pub fn new(input: impl Into<Wire>) -> Self {
        Self::named("", input)
    }

    /// Construct a named Not instance.
    /// # Arguments
    /// * `name` the name for this instance, primarily for diagnostic purposes.
    /// * `input` the input wire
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

    /// Get the assigned name for this element.
    pub fn get_name(&self) -> String {
        self.system.get_element_data(self.element_id).name.clone()
    }

    /// Get the output of this element.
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
        if current_state.logic_value() != next_state.logic_value() {
            let nextstable = WallClock::new(
                system.now().ticks()
                    + data.latency as i64
                    + (rand::rng().random_range(0..system.get_fluctuation().max(1)) as i64),
            );
            system.set_wirestate_timed(data.outputs[0], next_state, nextstable);
        }
    }
}

/// A 2-input AND gate. Output is high only when all inputs are high.
///
/// | i1 | i2 | Q |
/// |----|----|---|
/// |  0 |  0 | 0 |
/// |  0 |  1 | 0 |
/// |  1 |  0 | 0 |
/// |  1 |  1 | 1 |
pub struct And {
    system: System,
    element_id: u32,
}

impl And {
    /// Construct a nameless 2-input And instance.
    /// # Arguments
    /// * `i1` the first input wire
    /// * `i2` the second input wire
    pub fn new2(i1: impl Into<Wire>, i2: impl Into<Wire>) -> Self {
        Self::named2("", i1, i2)
    }

    /// Construct a named 2-input And instance.
    /// # Arguments
    /// * `name` the name for this instance, primarily for diagnostic purposes.
    /// * `i1` the first input wire
    /// * `i2` the second input wire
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

    /// Get the assigned name for this element.
    pub fn get_name(&self) -> String {
        self.system.get_element_data(self.element_id).name.clone()
    }

    /// Get the output of this element.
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
            next_state = next_state.anded(system.get_wirestate_by_id(data.inputs[i]), true);
            if !next_state.is_logic_high() {
                break;
            }
        }
        if current_state.logic_value() != next_state.logic_value() {
            let nextstable = WallClock::new(
                system.now().ticks()
                    + data.latency as i64
                    + (rand::rng().random_range(0..system.get_fluctuation().max(1)) as i64),
            );
            system.set_wirestate_timed(data.outputs[0], next_state, nextstable);
        }
    }
}

/// A 2-input OR gate. Output is high when at least one input is high.
///
/// | i1 | i2 | Q |
/// |----|----|---|
/// |  0 |  0 | 0 |
/// |  0 |  1 | 1 |
/// |  1 |  0 | 1 |
/// |  1 |  1 | 1 |
pub struct Or {
    system: System,
    element_id: u32,
}

impl Or {
    /// Construct a nameless 2-input Or instance.
    /// # Arguments
    /// * `i1` the first input wire
    /// * `i2` the second input wire
    pub fn new2(i1: impl Into<Wire>, i2: impl Into<Wire>) -> Self {
        Self::named2("", i1, i2)
    }

    /// Construct a named 2-input Or instance.
    /// # Arguments
    /// * `name` the name for this instance, primarily for diagnostic purposes.
    /// * `i1` the first input wire
    /// * `i2` the second input wire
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

    /// Get the assigned name for this element.
    pub fn get_name(&self) -> String {
        self.system.get_element_data(self.element_id).name.clone()
    }

    /// Get the output of this element.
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
        if current_state.logic_value() != next_state.logic_value() {
            let nextstable = WallClock::new(
                system.now().ticks()
                    + data.latency as i64
                    + (rand::rng().random_range(0..system.get_fluctuation().max(1)) as i64),
            );
            system.set_wirestate_timed(data.outputs[0], next_state, nextstable);
        }
    }
}

/// A 2-input XOR gate. Output is high when inputs differ.
///
/// | i1 | i2 | Q |
/// |----|----|---|
/// |  0 |  0 | 0 |
/// |  0 |  1 | 1 |
/// |  1 |  0 | 1 |
/// |  1 |  1 | 0 |
pub struct Xor {
    system: System,
    element_id: u32,
}

impl Xor {
    /// Construct a nameless 2-input Xor instance.
    /// # Arguments
    /// * `i1` the first input wire
    /// * `i2` the second input wire
    pub fn new2(i1: impl Into<Wire>, i2: impl Into<Wire>) -> Self {
        Self::named2("", i1, i2)
    }

    /// Construct a named 2-input Xor instance.
    /// # Arguments
    /// * `name` the name for this instance, primarily for diagnostic purposes.
    /// * `i1` the first input wire
    /// * `i2` the second input wire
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

    /// Get the assigned name for this element.
    pub fn get_name(&self) -> String {
        self.system.get_element_data(self.element_id).name.clone()
    }

    /// Get the output of this element.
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
        if current_state.logic_value() != next_state.logic_value() {
            let nextstable = WallClock::new(
                system.now().ticks()
                    + data.latency as i64
                    + (rand::rng().random_range(0..system.get_fluctuation().max(1)) as i64),
            );
            system.set_wirestate_timed(data.outputs[0], next_state, nextstable);
        }
    }
}

/// A 2-input NAND gate. Output is low only when all inputs are high.
///
/// | i1 | i2 | Q |
/// |----|----|---|
/// |  0 |  0 | 1 |
/// |  0 |  1 | 1 |
/// |  1 |  0 | 1 |
/// |  1 |  1 | 0 |
pub struct Nand {
    system: System,
    element_id: u32,
}

impl Nand {
    /// Construct a nameless 2-input Nand instance.
    /// # Arguments
    /// * `i1` the first input wire
    /// * `i2` the second input wire
    pub fn new2(i1: impl Into<Wire>, i2: impl Into<Wire>) -> Self {
        Self::named2("", i1, i2)
    }

    /// Construct a named 2-input Nand instance.
    /// # Arguments
    /// * `name` the name for this instance, primarily for diagnostic purposes.
    /// * `i1` the first input wire
    /// * `i2` the second input wire
    pub fn named2(name: &str, i1: impl Into<Wire>, i2: impl Into<Wire>) -> Self {
        let i1 = i1.into();
        let i2 = i2.into();
        let system = i1.get_system();
        system.assert_same_system(i2.get_system());
        let output = system.create_wire_from_state(WireState::low(true));

        let handlers = Box::new(NandElement {});
        let id = system.add_element(
            ElementData {
                type_name: "nand".to_string(),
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

    /// Get the assigned name for this element.
    pub fn get_name(&self) -> String {
        self.system.get_element_data(self.element_id).name.clone()
    }

    /// Get the output of this element.
    pub fn q(&self) -> Wire {
        self.system
            .get_wire_by_index(self.system.get_element_data(self.element_id).outputs[0])
    }
}

impl Into<Wire> for Nand {
    fn into(self) -> Wire {
        self.q()
    }
}

struct NandElement {}

impl Element for NandElement {
    fn process(&mut self, system: &System, data: RefMut<ElementData>) {
        let current_state = system.get_wirestate_by_id(data.outputs[0]);
        let mut next_state = system.get_wirestate_by_id(data.inputs[0]);
        for i in 1..data.inputs.len() {
            next_state = next_state.anded(system.get_wirestate_by_id(data.inputs[i]), true);
            if !next_state.is_logic_high() {
                break;
            }
        }
        let next_state = next_state.inverted(true);
        if current_state.logic_value() != next_state.logic_value() {
            let nextstable = WallClock::new(
                system.now().ticks()
                    + data.latency as i64
                    + (rand::rng().random_range(0..system.get_fluctuation().max(1)) as i64),
            );
            system.set_wirestate_timed(data.outputs[0], next_state, nextstable);
        }
    }
}

/// A 2-input NOR gate. Output is high only when all inputs are low.
///
/// | i1 | i2 | Q |
/// |----|----|---|
/// |  0 |  0 | 1 |
/// |  0 |  1 | 0 |
/// |  1 |  0 | 0 |
/// |  1 |  1 | 0 |
pub struct Nor {
    system: System,
    element_id: u32,
}

impl Nor {
    /// Construct a nameless 2-input Nor instance.
    /// # Arguments
    /// * `i1` the first input wire
    /// * `i2` the second input wire
    pub fn new2(i1: impl Into<Wire>, i2: impl Into<Wire>) -> Self {
        Self::named2("", i1, i2)
    }

    /// Construct a named 2-input Nor instance.
    /// # Arguments
    /// * `name` the name for this instance, primarily for diagnostic purposes.
    /// * `i1` the first input wire
    /// * `i2` the second input wire
    pub fn named2(name: &str, i1: impl Into<Wire>, i2: impl Into<Wire>) -> Self {
        let i1 = i1.into();
        let i2 = i2.into();
        let system = i1.get_system();
        system.assert_same_system(i2.get_system());
        let output = system.create_wire_from_state(WireState::low(true));

        let handlers = Box::new(NorElement {});
        let id = system.add_element(
            ElementData {
                type_name: "nor".to_string(),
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

    /// Get the assigned name for this element.
    pub fn get_name(&self) -> String {
        self.system.get_element_data(self.element_id).name.clone()
    }

    /// Get the output of this element.
    pub fn q(&self) -> Wire {
        self.system
            .get_wire_by_index(self.system.get_element_data(self.element_id).outputs[0])
    }
}

impl Into<Wire> for Nor {
    fn into(self) -> Wire {
        self.q()
    }
}

struct NorElement {}

impl Element for NorElement {
    fn process(&mut self, system: &System, data: RefMut<ElementData>) {
        let current_state = system.get_wirestate_by_id(data.outputs[0]);
        let mut next_state = system.get_wirestate_by_id(data.inputs[0]);
        for i in 1..data.inputs.len() {
            if !next_state.is_logic_low() {
                break;
            }
            next_state = next_state.ored(system.get_wirestate_by_id(data.inputs[i]), true);
        }
        let next_state = next_state.inverted(true);
        if current_state.logic_value() != next_state.logic_value() {
            let nextstable = WallClock::new(
                system.now().ticks()
                    + data.latency as i64
                    + (rand::rng().random_range(0..system.get_fluctuation().max(1)) as i64),
            );
            system.set_wirestate_timed(data.outputs[0], next_state, nextstable);
        }
    }
}

/// A 2-input XNOR gate. Output is high when inputs are equal.
///
/// | i1 | i2 | Q |
/// |----|----|---|
/// |  0 |  0 | 1 |
/// |  0 |  1 | 0 |
/// |  1 |  0 | 0 |
/// |  1 |  1 | 1 |
pub struct Xnor {
    system: System,
    element_id: u32,
}

impl Xnor {
    /// Construct a nameless 2-input Xnor instance.
    /// # Arguments
    /// * `i1` the first input wire
    /// * `i2` the second input wire
    pub fn new2(i1: impl Into<Wire>, i2: impl Into<Wire>) -> Self {
        Self::named2("", i1, i2)
    }

    /// Construct a named 2-input Xnor instance.
    /// # Arguments
    /// * `name` the name for this instance, primarily for diagnostic purposes.
    /// * `i1` the first input wire
    /// * `i2` the second input wire
    pub fn named2(name: &str, i1: impl Into<Wire>, i2: impl Into<Wire>) -> Self {
        let i1 = i1.into();
        let i2 = i2.into();
        let system = i1.get_system();
        system.assert_same_system(i2.get_system());
        let output = system.create_wire_from_state(WireState::low(true));

        let handlers = Box::new(XnorElement {});
        let id = system.add_element(
            ElementData {
                type_name: "xnor".to_string(),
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

    /// Get the assigned name for this element.
    pub fn get_name(&self) -> String {
        self.system.get_element_data(self.element_id).name.clone()
    }

    /// Get the output of this element.
    pub fn q(&self) -> Wire {
        self.system
            .get_wire_by_index(self.system.get_element_data(self.element_id).outputs[0])
    }
}

impl Into<Wire> for Xnor {
    fn into(self) -> Wire {
        self.q()
    }
}

struct XnorElement {}

impl Element for XnorElement {
    fn process(&mut self, system: &System, data: RefMut<ElementData>) {
        let current_state = system.get_wirestate_by_id(data.outputs[0]);
        let mut next_state = system.get_wirestate_by_id(data.inputs[0]);
        for i in 1..data.inputs.len() {
            if next_state.is_logic_undefined() {
                break;
            }
            next_state = next_state.xored(system.get_wirestate_by_id(data.inputs[i]), true);
        }
        let next_state = next_state.inverted(true);
        if current_state.logic_value() != next_state.logic_value() {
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

    mod and {
        use super::super::*;
        use rstest::rstest;

        #[test]
        fn new2() {
            let system = System::new();
            let w1 = system.create_wire_from_value(1);
            let w2 = system.create_wire_from_value(1);
            let gate = And::new2(w1, w2);
            assert_eq!(gate.get_name(), "");
        }

        #[test]
        fn named() {
            let system = System::new();
            let w1 = system.create_wire_from_value(1);
            let w2 = system.create_wire_from_value(1);
            let gate = And::named2("abc", w1, w2);
            assert_eq!(gate.get_name(), "abc");
        }

        #[rstest]
        #[case(0, 0, 0)]    // just a few cases, the rest is test exhaustive in WireState
        #[case(1, 1, 1)]
        #[case(-1, 1,-1)]
        fn process_and_operator(
            #[case] input_value2: i32,
            #[case] input_value1: i32,
            #[case] expected_value: i32,
        ) {
            // arrange
            let mut system = System::new();
            let w1 = system.create_wire_from_value(input_value1);
            let w2 = system.create_wire_from_value(input_value2);

            // act
            let gate = w1 & w2;
            system.step_until_stable();

            // assert
            assert_eq!(gate.get_value(), expected_value);
        }

        #[rstest]
        #[case(0, 0, 0)]
        #[case(1, 1, 1)]
        #[case(-1, 1,-1)]
        fn process_newed(
            #[case] input_value1: i32,
            #[case] input_value2: i32,
            #[case] expected_value: i32,
        ) {
            // arrange
            let mut system = System::new();
            let w1 = system.create_wire_from_value(input_value1);
            let w2 = system.create_wire_from_value(input_value2);

            // act
            let gate = And::new2(w1, w2);
            system.step_until_stable();

            // assert
            assert_eq!(gate.q().get_value(), expected_value);
        }
    }

    mod or {
        use super::super::*;
        use rstest::rstest;

        #[test]
        fn new2() {
            let system = System::new();
            let w1 = system.create_wire_from_value(1);
            let w2 = system.create_wire_from_value(1);
            let gate = Or::new2(w1, w2);
            assert_eq!(gate.get_name(), "");
        }

        #[test]
        fn named() {
            let system = System::new();
            let w1 = system.create_wire_from_value(1);
            let w2 = system.create_wire_from_value(1);
            let gate = Or::named2("abc", w1, w2);
            assert_eq!(gate.get_name(), "abc");
        }

        #[rstest]
        #[case(0, 0, 0)]    // just a few cases, the rest is tested exhaustive in WireState
        #[case(1, 1, 1)]
        #[case(-1, 0, -1)]
        fn process_or_operator(
            #[case] input_value1: i32,
            #[case] input_value2: i32,
            #[case] expected_value: i32,
        ) {
            // arrange
            let mut system = System::new();
            let w1 = system.create_wire_from_value(input_value1);
            let w2 = system.create_wire_from_value(input_value2);

            // act
            let gate = w1 | w2;
            system.step_until_stable();

            // assert
            assert_eq!(gate.get_value(), expected_value);
        }

        #[rstest]
        #[case(0, 0, 0)]
        #[case(1, 1, 1)]
        #[case(-1, 0, -1)]
        fn process_newed(
            #[case] input_value1: i32,
            #[case] input_value2: i32,
            #[case] expected_value: i32,
        ) {
            // arrange
            let mut system = System::new();
            let w1 = system.create_wire_from_value(input_value1);
            let w2 = system.create_wire_from_value(input_value2);

            // act
            let gate = Or::new2(w1, w2);
            system.step_until_stable();

            // assert
            assert_eq!(gate.q().get_value(), expected_value);
        }
    }

    mod xor {
        use super::super::*;
        use rstest::rstest;

        #[test]
        fn new2() {
            let system = System::new();
            let w1 = system.create_wire_from_value(1);
            let w2 = system.create_wire_from_value(1);
            let gate = Xor::new2(w1, w2);
            assert_eq!(gate.get_name(), "");
        }

        #[test]
        fn named() {
            let system = System::new();
            let w1 = system.create_wire_from_value(1);
            let w2 = system.create_wire_from_value(1);
            let gate = Xor::named2("abc", w1, w2);
            assert_eq!(gate.get_name(), "abc");
        }

        #[rstest]
        #[case(0, 0, 0)]    // just a few cases, the rest is tested exhaustive in WireState
        #[case(1, 1, 0)]
        #[case(0, 1, 1)]
        fn process_xor_operator(
            #[case] input_value1: i32,
            #[case] input_value2: i32,
            #[case] expected_value: i32,
        ) {
            // arrange
            let mut system = System::new();
            let w1 = system.create_wire_from_value(input_value1);
            let w2 = system.create_wire_from_value(input_value2);

            // act
            let gate = w1 ^ w2;
            system.step_until_stable();

            // assert
            assert_eq!(gate.get_value(), expected_value);
        }

        #[rstest]
        #[case(0, 0, 0)]
        #[case(1, 1, 0)]
        #[case(0, 1, 1)]
        fn process_newed(
            #[case] input_value1: i32,
            #[case] input_value2: i32,
            #[case] expected_value: i32,
        ) {
            // arrange
            let mut system = System::new();
            let w1 = system.create_wire_from_value(input_value1);
            let w2 = system.create_wire_from_value(input_value2);

            // act
            let gate = Xor::new2(w1, w2);
            system.step_until_stable();

            // assert
            assert_eq!(gate.q().get_value(), expected_value);
        }
    }

    mod nand {
        use super::super::*;
        use rstest::rstest;

        #[test]
        fn new2() {
            let system = System::new();
            let w1 = system.create_wire_from_value(1);
            let w2 = system.create_wire_from_value(1);
            let gate = Nand::new2(w1, w2);
            assert_eq!(gate.get_name(), "");
        }

        #[test]
        fn named() {
            let system = System::new();
            let w1 = system.create_wire_from_value(1);
            let w2 = system.create_wire_from_value(1);
            let gate = Nand::named2("abc", w1, w2);
            assert_eq!(gate.get_name(), "abc");
        }

        #[rstest]
        #[case(0, 0, 1)]    // just a few cases, the rest is tested exhaustive in WireState
        #[case(1, 1, 0)]
        #[case(-1, 1, -1)]
        fn process_newed(
            #[case] input_value1: i32,
            #[case] input_value2: i32,
            #[case] expected_value: i32,
        ) {
            // arrange
            let mut system = System::new();
            let w1 = system.create_wire_from_value(input_value1);
            let w2 = system.create_wire_from_value(input_value2);

            // act
            let gate = Nand::new2(w1, w2);
            system.step_until_stable();

            // assert
            assert_eq!(gate.q().get_value(), expected_value);
        }
    }

    mod nor {
        use super::super::*;
        use rstest::rstest;

        #[test]
        fn new2() {
            let system = System::new();
            let w1 = system.create_wire_from_value(0);
            let w2 = system.create_wire_from_value(0);
            let gate = Nor::new2(w1, w2);
            assert_eq!(gate.get_name(), "");
        }

        #[test]
        fn named() {
            let system = System::new();
            let w1 = system.create_wire_from_value(0);
            let w2 = system.create_wire_from_value(0);
            let gate = Nor::named2("abc", w1, w2);
            assert_eq!(gate.get_name(), "abc");
        }

        #[rstest]
        #[case(0, 0, 1)]    // just a few cases, the rest is tested exhaustive in WireState
        #[case(1, 1, 0)]
        #[case(-1, 0, -1)]
        fn process_newed(
            #[case] input_value1: i32,
            #[case] input_value2: i32,
            #[case] expected_value: i32,
        ) {
            // arrange
            let mut system = System::new();
            let w1 = system.create_wire_from_value(input_value1);
            let w2 = system.create_wire_from_value(input_value2);

            // act
            let gate = Nor::new2(w1, w2);
            system.step_until_stable();

            // assert
            assert_eq!(gate.q().get_value(), expected_value);
        }
    }

    mod xnor {
        use super::super::*;
        use rstest::rstest;

        #[test]
        fn new2() {
            let system = System::new();
            let w1 = system.create_wire_from_value(0);
            let w2 = system.create_wire_from_value(0);
            let gate = Xnor::new2(w1, w2);
            assert_eq!(gate.get_name(), "");
        }

        #[test]
        fn named() {
            let system = System::new();
            let w1 = system.create_wire_from_value(0);
            let w2 = system.create_wire_from_value(0);
            let gate = Xnor::named2("abc", w1, w2);
            assert_eq!(gate.get_name(), "abc");
        }

        #[rstest]
        #[case(0, 0, 1)]    // just a few cases, the rest is tested exhaustive in WireState
        #[case(1, 1, 1)]
        #[case(0, 1, 0)]
        fn process_newed(
            #[case] input_value1: i32,
            #[case] input_value2: i32,
            #[case] expected_value: i32,
        ) {
            // arrange
            let mut system = System::new();
            let w1 = system.create_wire_from_value(input_value1);
            let w2 = system.create_wire_from_value(input_value2);

            // act
            let gate = Xnor::new2(w1, w2);
            system.step_until_stable();

            // assert
            assert_eq!(gate.q().get_value(), expected_value);
        }
    }
}
