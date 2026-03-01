use super::system::System;
use std::cell::RefMut;

pub trait Element {
    fn process(&mut self, system: &System, element: RefMut<ElementData>);
}

/// Captures the common state of an element.
pub struct ElementData {
    pub(crate) system: System,

    /// The unique id for this element
    pub(crate) id: u32,

    /// The type of this element (e.g. "clock", "and", "mux").
    pub(crate) type_name: String,

    /// Symbolic name of this instance, used for reporting purposes.
    pub(crate) name: String,

    /// The type of part this element implements (E.,g. 7413, 74LS00, etc.)
    /// Maybe empty when trhe element is not a known part.
    pub(crate) part_type: String,

    /// How many clock cycles before input changes are visible at the output.
    pub(crate) latency: u32,

    /// Ids of input wires.
    pub(crate) inputs: Vec<u32>,

    /// Ids of output wires.
    pub(crate) outputs: Vec<u32>,
}

impl Default for ElementData {
    fn default() -> Self {
        Self {
            system: System::new(),
            type_name: String::new(),
            name: String::new(),
            id: u32::MAX,
            part_type: String::new(),
            latency: 0,
            inputs: Vec::new(),
            outputs: Vec::new(),
        }
    }
}
