use super::system::System;


pub trait Element {
    fn process(&mut self, system: &System, inputs: &[u32], outputs: &[u32]);   
}

/// Captures the common state of an element.
pub struct ElementData {
    pub system: System,

    /// The type of this element (e.g. "clock", "and", "mux").
    pub type_name: String,

    /// Symbolic name of this instance.
    pub name: String,

    pub id: u32,

    pub part_type: String,

    /// How many clock cycles before input changes are visible at the output.
    pub latency: u32,

    /// Ids of input wires.
    pub inputs: Vec<u32>,

    /// Ids of output wires.
    pub outputs: Vec<u32>,

    /// Called to propagate inputs to outputs.
    pub traits: Box<dyn Element>,
}

impl ElementData {
    pub fn process(&mut self, system: &System) {
        self.traits.process(system, &self.inputs, &self.outputs);
    }
}

struct NoOp;
impl Element for NoOp {
    fn process(&mut self, system: &System, inputs: &[u32], outputs: &[u32]) {}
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
            traits: Box::new(NoOp),
        }
    }
}
