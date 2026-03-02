use crate::element::{Element, ElementData};
use crate::gates::{And, Or, Xor};
use crate::system::{System, WallClock};
use crate::wire::{Wire, WireState};
use rand::RngExt;
use std::cell::RefMut;

/// A D flip-flop that captures the value of its D input on the rising edge of the clock.
/// Q tracks D one clock cycle at a time; nQ is always the complement of Q.
#[derive(Clone)]
pub struct DFF {
    system: System,
    element_id: u32,
}

impl DFF {
    /// Construct a nameless DFF instance.
    /// # Arguments
    /// * `d` the data input wire
    /// * `clk` the clock input wire; the flip-flop samples `d` on every rising edge
    pub fn new(d: impl Into<Wire>, clk: impl Into<Wire>) -> Self {
        Self::named("", d, clk)
    }

    /// Construct a nameless DFF with D wired to low, useful when the d wire is not
    /// yet available and is set at a later stage via [`Self::set_d`]
    /// # Arguments
    /// * `clk` the clock input wire
    pub fn from_clock(clk: impl Into<Wire>) -> Self {
        let clk = clk.into();
        Self::named("", clk.get_system().low(), clk)
    }

    /// Construct a nameless DFF with D wired to [`Self::nq`] so that the outputs
    /// toggle with each clock.
    /// # Arguments
    /// * `clk` the clock input wire
    pub fn as_toggle(clk: impl Into<Wire>) -> Self {
        let clk = clk.into();
        let dff = Self::named("", clk.get_system().low(), clk);
        let nq = dff.nq();
        dff.set_d(nq)
    }

    /// Construct a named DFF with D wired to low, useful as a counter seed.
    /// # Arguments
    /// * `name` the name for this instance, primarily for diagnostic purposes.
    /// * `clk` the clock input wire
    pub fn named_from_clock(name: &str, clk: impl Into<Wire>) -> Self {
        let clk = clk.into();
        Self::named(name, clk.get_system().low(), clk)
    }

    /// Construct a named DFF instance.
    /// # Arguments
    /// * `name` the name for this instance, primarily for diagnostic purposes.
    /// * `d` the data input wire
    /// * `clk` the clock input wire; the flip-flop samples `d` on every rising edge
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

    /// Replace the D input wire. Returns self to allow chaining.
    /// # Arguments
    /// * `d` the new data input wire
    pub fn set_d(self, d: impl Into<Wire>) -> Self {
        let d = d.into();
        let system = self.system.clone();
        system.assert_same_system(d.get_system());
        let mut data = system.get_element_data(self.element_id);
        data.inputs[0] = d.get_id();
        drop(data);
        self.clone()
    }

    /// Get the assigned name for this element.
    pub fn get_name(&self) -> String {
        self.system.get_element_data(self.element_id).name.clone()
    }

    /// Get the Q output of this element.
    pub fn q(&self) -> Wire {
        self.system
            .get_wire_by_index(self.system.get_element_data(self.element_id).outputs[0])
    }

    /// Get the inverted Q output of this element.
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

impl<T: Into<Wire>> std::ops::BitAnd<T> for DFF {
    type Output = Wire;
    fn bitand(self, rhs: T) -> Wire {
        And::new2(self.q(), rhs.into()).q()
    }
}

impl<T: Into<Wire>> std::ops::BitOr<T> for DFF {
    type Output = Wire;
    fn bitor(self, rhs: T) -> Wire {
        Or::new2(self.q(), rhs.into()).q()
    }
}

impl<T: Into<Wire>> std::ops::BitXor<T> for DFF {
    type Output = Wire;
    fn bitxor(self, rhs: T) -> Wire {
        Xor::new2(self.q(), rhs.into()).q()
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

/// A T (toggle) flip-flop whose output toggles on the rising clock edge when T is high,
/// holds when T is low.
/// nQ is always the complement of Q.
#[derive(Clone)]
pub struct TFF {
    system: System,
    element_id: u32,
}

impl TFF {
    /// Construct a nameless TFF instance.
    /// # Arguments
    /// * `clk` the clock input wire; output is sampled on every rising edge
    /// * `t` the toggle input wire; high toggles, low holds
    pub fn new(clk: impl Into<Wire>, t: impl Into<Wire>) -> Self {
        Self::named("", clk, t)
    }

    /// Construct a nameless TFF with T wired to undefined.
    /// # Arguments
    /// * `clk` the clock input wire
    pub fn from_clock(clk: impl Into<Wire>) -> Self {
        let clk = clk.into();
        let t = clk.get_system().undefined();
        Self::named("", clk, t)
    }

    /// Construct a named TFF with T wired to undefined.
    /// # Arguments
    /// * `name` the name for this instance, primarily for diagnostic purposes.
    /// * `clk` the clock input wire
    pub fn named_from_clock(name: &str, clk: impl Into<Wire>) -> Self {
        let clk = clk.into();
        let t = clk.get_system().undefined();
        Self::named(name, clk, t)
    }

    /// Construct a named TFF instance.
    /// # Arguments
    /// * `name` the name for this instance, primarily for diagnostic purposes.
    /// * `clk` the clock input wire; output is sampled on every rising edge
    /// * `t` the toggle input wire; high toggles, low holds
    pub fn named(name: &str, clk: impl Into<Wire>, t: impl Into<Wire>) -> Self {
        let clk = clk.into();
        let t = t.into();
        let system = clk.get_system();
        system.assert_same_system(t.get_system());
        let q = system.create_wire_from_state(WireState::low(true));
        let nq = system.create_wire_from_state(WireState::high(true));

        let handlers = Box::new(TFFElement {});
        let id = system.add_element(
            ElementData {
                type_name: "tff".to_string(),
                name: name.to_string(),
                latency: 0,
                inputs: vec![clk.get_id(), t.get_id()],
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

    /// Replace the T input wire. Returns self to allow chaining.
    /// # Arguments
    /// * `t` the new toggle input wire
    pub fn set_t(self, t: impl Into<Wire>) -> Self {
        let t = t.into();
        let system = self.system.clone();
        system.assert_same_system(t.get_system());
        let mut data = system.get_element_data(self.element_id);
        data.inputs[1] = t.get_id();
        drop(data);
        self.clone()
    }

    /// Get the Q output of this element.
    pub fn q(&self) -> Wire {
        self.system
            .get_wire_by_index(self.system.get_element_data(self.element_id).outputs[0])
    }

    /// Get the inverted Q output of this element.
    pub fn nq(&self) -> Wire {
        self.system
            .get_wire_by_index(self.system.get_element_data(self.element_id).outputs[1])
    }
}

impl Into<Wire> for TFF {
    fn into(self) -> Wire {
        self.q()
    }
}

impl<T: Into<Wire>> std::ops::BitAnd<T> for TFF {
    type Output = Wire;
    fn bitand(self, rhs: T) -> Wire {
        And::new2(self.q(), rhs.into()).q()
    }
}

impl<T: Into<Wire>> std::ops::BitOr<T> for TFF {
    type Output = Wire;
    fn bitor(self, rhs: T) -> Wire {
        Or::new2(self.q(), rhs.into()).q()
    }
}

impl<T: Into<Wire>> std::ops::BitXor<T> for TFF {
    type Output = Wire;
    fn bitxor(self, rhs: T) -> Wire {
        Xor::new2(self.q(), rhs.into()).q()
    }
}

struct TFFElement {}

impl Element for TFFElement {
    fn process(&mut self, system: &System, data: RefMut<ElementData>) {
        let clk = system.get_wirestate_by_id(data.inputs[0]);
        if clk.is_rising() {
            let current_q = system.get_wirestate_by_id(data.outputs[0]);
            let mut t = system.get_wirestate_by_id(data.inputs[1]);
            if t.is_logic_undefined() {
                t = system.get_undefined_wirestate();
            }
            let next_q = if t.is_logic_high() {
                current_q.inverted(true)
            } else if t.is_logic_low() {
                current_q
            } else {
                WireState::undefined(true)
            };
            if current_q.logic_value() != next_q.logic_value() {
                let nextstable = WallClock::new(
                    system.now().ticks()
                        + data.latency as i64
                        + (rand::rng().random_range(0..system.get_fluctuation().max(1)) as i64),
                );
                system.set_wirestate_timed(data.outputs[0], next_q, nextstable);
                system.set_wirestate_timed(data.outputs[1], next_q.inverted(true), nextstable);
            }
        }
    }
}

/// A JK flip-flop. nQ is always the complement of Q.
///
/// | J | K | Q      |
/// |---|---|--------|
/// | 0 | 0 | hold   |
/// | 0 | 1 | reset  |
/// | 1 | 0 | set    |
/// | 1 | 1 | toggle |
#[derive(Clone)]
pub struct JKFF {
    system: System,
    element_id: u32,
}

impl JKFF {
    /// Construct a nameless JKFF instance.
    /// # Arguments
    /// * `clk` the clock input wire; inputs are sampled on every rising edge of this clock
    /// * `j` the J (set) input wire
    /// * `k` the K (reset) input wire
    pub fn new(clk: impl Into<Wire>, j: impl Into<Wire>, k: impl Into<Wire>) -> Self {
        Self::named("", clk, j, k)
    }

    /// Construct a nameless JKFF with J and K wired to undefined.
    /// # Arguments
    /// * `clk` the clock input wire
    pub fn from_clock(clk: impl Into<Wire>) -> Self {
        let clk = clk.into();
        let j = clk.get_system().undefined();
        let k = clk.get_system().undefined();
        Self::named("", clk, j, k)
    }

    /// Construct a named JKFF with J and K wired to undefined.
    /// # Arguments
    /// * `name` the name for this instance, primarily for diagnostic purposes.
    /// * `clk` the clock input wire
    pub fn named_from_clock(name: &str, clk: impl Into<Wire>) -> Self {
        let clk = clk.into();
        let j = clk.get_system().undefined();
        let k = clk.get_system().undefined();
        Self::named(name, clk, j, k)
    }

    /// Construct a named JKFF instance.
    /// # Arguments
    /// * `name` the name for this instance, primarily for diagnostic purposes.
    /// * `clk` the clock input wire; inputs are sampled on every rising edge
    /// * `j` the J (set) input wire
    /// * `k` the K (reset) input wire
    pub fn named(name: &str, clk: impl Into<Wire>, j: impl Into<Wire>, k: impl Into<Wire>) -> Self {
        let clk = clk.into();
        let j = j.into();
        let k = k.into();
        let system = clk.get_system();
        system.assert_same_system(j.get_system());
        system.assert_same_system(k.get_system());
        let q = system.create_wire_from_state(WireState::low(true));
        let nq = system.create_wire_from_state(WireState::high(true));

        let handlers = Box::new(JKFFElement {});
        let id = system.add_element(
            ElementData {
                type_name: "jkff".to_string(),
                name: name.to_string(),
                latency: 0,
                inputs: vec![clk.get_id(), j.get_id(), k.get_id()],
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

    /// Replace the J input wire. Returns self to allow chaining.
    /// # Arguments
    /// * `j` the new J (set) input wire
    pub fn set_j(self, j: impl Into<Wire>) -> Self {
        let j = j.into();
        let system = self.system.clone();
        system.assert_same_system(j.get_system());
        let mut data = system.get_element_data(self.element_id);
        data.inputs[1] = j.get_id();
        drop(data);
        self.clone()
    }

    /// Replace the K input wire. Returns self to allow chaining.
    /// # Arguments
    /// * `k` the new K (reset) input wire
    pub fn set_k(self, k: impl Into<Wire>) -> Self {
        let k = k.into();
        let system = self.system.clone();
        system.assert_same_system(k.get_system());
        let mut data = system.get_element_data(self.element_id);
        data.inputs[2] = k.get_id();
        drop(data);
        self.clone()
    }

    /// Get the Q output of this element.
    pub fn q(&self) -> Wire {
        self.system
            .get_wire_by_index(self.system.get_element_data(self.element_id).outputs[0])
    }

    /// Get the inverted Q output of this element.
    pub fn nq(&self) -> Wire {
        self.system
            .get_wire_by_index(self.system.get_element_data(self.element_id).outputs[1])
    }
}

impl Into<Wire> for JKFF {
    fn into(self) -> Wire {
        self.q()
    }
}

impl<T: Into<Wire>> std::ops::BitAnd<T> for JKFF {
    type Output = Wire;
    fn bitand(self, rhs: T) -> Wire {
        And::new2(self.q(), rhs.into()).q()
    }
}

impl<T: Into<Wire>> std::ops::BitOr<T> for JKFF {
    type Output = Wire;
    fn bitor(self, rhs: T) -> Wire {
        Or::new2(self.q(), rhs.into()).q()
    }
}

impl<T: Into<Wire>> std::ops::BitXor<T> for JKFF {
    type Output = Wire;
    fn bitxor(self, rhs: T) -> Wire {
        Xor::new2(self.q(), rhs.into()).q()
    }
}

struct JKFFElement {}

impl Element for JKFFElement {
    fn process(&mut self, system: &System, data: RefMut<ElementData>) {
        let clk = system.get_wirestate_by_id(data.inputs[0]);
        if clk.is_rising() {
            let current_q = system.get_wirestate_by_id(data.outputs[0]);
            let mut j = system.get_wirestate_by_id(data.inputs[1]);
            let mut k = system.get_wirestate_by_id(data.inputs[2]);
            if j.is_logic_undefined() {
                j = system.get_undefined_wirestate();
            }
            if k.is_logic_undefined() {
                k = system.get_undefined_wirestate();
            }
            let next_q = if j.is_logic_high() {
                if k.is_logic_high() {
                    current_q.inverted(true) // J=1, K=1: toggle
                } else if k.is_logic_low() {
                    WireState::high(true) // J=1, K=0: set
                } else {
                    WireState::undefined(true)
                }
            } else if j.is_logic_low() {
                if k.is_logic_high() {
                    WireState::low(true) // J=0, K=1: reset
                } else if k.is_logic_low() {
                    current_q // J=0, K=0: hold
                } else {
                    WireState::undefined(true)
                }
            } else {
                WireState::undefined(true)
            };
            if current_q.logic_value() != next_q.logic_value() {
                let nextstable = WallClock::new(
                    system.now().ticks()
                        + data.latency as i64
                        + (rand::rng().random_range(0..system.get_fluctuation().max(1)) as i64),
                );
                system.set_wirestate_timed(data.outputs[0], next_q, nextstable);
                system.set_wirestate_timed(data.outputs[1], next_q.inverted(true), nextstable);
            }
        }
    }
}

#[cfg(test)]
mod tests {
    mod dff {
        use std::{collections::HashSet, ops::Add};

        use crate::{
            clock_::Clock,
            flipflops::{DFF, TFF},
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

    mod tff {
        use std::collections::HashSet;

        use crate::clock_::Clock;
        use crate::flipflops::TFF;
        use crate::system::{System, UndefinedBehavior};

        #[test]
        fn toggle_on_rising_edge() {
            // arrange
            let mut system = System::new();
            let clock = Clock::new(&system, 2);
            let ff = TFF::new(clock.q(), system.high());

            let mut output = "".to_string();

            // act
            output = output + &ff.q().get_value().to_string();
            system.step_until_stable_rising_edge(clock.q());
            output = output + &ff.q().get_value().to_string();
            system.step_until_stable_rising_edge(clock.q());
            output = output + &ff.q().get_value().to_string();

            // assert
            assert_eq!(output, "010");
        }

        #[test]
        fn hold_when_t_low() {
            // arrange
            let mut system = System::new();
            let clock = Clock::new(&system, 2);
            let ff = TFF::new(clock.q(), system.low());

            let mut output = "".to_string();

            // act
            output = output + &ff.q().get_value().to_string();
            system.step_until_stable_rising_edge(clock.q());
            output = output + &ff.q().get_value().to_string();
            system.step_until_stable_rising_edge(clock.q());
            output = output + &ff.q().get_value().to_string();

            // assert
            assert_eq!(output, "000");
        }

        #[test]
        fn normal_and_inverted_output() {
            // arrange
            let mut system = System::new();
            let clock = Clock::new(&system, 4);
            let ff = TFF::new(clock.q(), system.high());

            let mut output = "".to_string();

            // act
            output = output + &format!("{}/{} ", ff.q().get_value(), ff.nq().get_value());
            system.step_until_rising_edge(clock.q());
            system.step_until_stable();
            output = output + &format!("{}/{} ", ff.q().get_value(), ff.nq().get_value());

            // assert
            assert_eq!(output, "0/1 1/0 ");
        }

        #[test]
        fn set_t() {
            // arrange
            let mut system = System::new();
            let clock = Clock::new(&system, 2);
            let ff = TFF::new(clock.q(), system.high());

            let mut output = "".to_string();

            // act
            for i in 0..20 {
                if i == 11 {
                    ff.clone().set_t(system.low());
                }
                system.step();
                output = output + &ff.q().get_value().to_string();
            }

            // assert
            assert_eq!(output, "00110011001111111111");
        }

        #[test]
        fn t_undefined_with_undefined_behavior_random() {
            // arrange
            let mut system = System::new();
            system.set_undefined_behavior(UndefinedBehavior::Random);
            let clock = Clock::new(&system, 2);
            let ff = TFF::new(clock.q(), system.undefined());

            let mut outputs: HashSet<String> = HashSet::new();

            // act
            for _ in 0..20 {
                let mut output = "".to_string();
                for _ in 0..8 {
                    system.step();
                    output = output + &ff.q().get_value().to_string();
                }
                outputs.insert(output);
            }

            // assert: random T produces varied outputs
            assert!(outputs.len() > 1);
        }

        #[test]
        fn t_undefined_with_undefined_behavior_low() {
            // arrange
            let mut system = System::new();
            system.set_undefined_behavior(UndefinedBehavior::Low);
            let clock = Clock::new(&system, 2);
            let ff = TFF::new(clock.q(), system.undefined());

            let mut outputs: HashSet<String> = HashSet::new();

            // act
            for _ in 0..20 {
                let mut output = "".to_string();
                for _ in 0..8 {
                    system.step();
                    output = output + &ff.q().get_value().to_string();
                }
                outputs.insert(output);
            }

            // assert: undefined T treated as low means no toggle, Q stays 0
            assert_eq!(outputs.len(), 1);
            assert_eq!(outputs.iter().next().unwrap(), "00000000");
        }
    }

    mod jkff {
        use std::collections::HashSet;

        use rstest::rstest;

        use crate::clock_::Clock;
        use crate::flipflops::JKFF;
        use crate::system::{System, UndefinedBehavior};
        use crate::wire::WireState;

        #[rstest]
        #[case(0, 0, 0, "00000000000000000000")]
        #[case(1, 0, 0, "11111111111111111111")]
        #[case(0, 1, 0, "00111111111111111111")]
        #[case(0, 0, 1, "00000000000000000000")]
        #[case(0, 1, 1, "00110011001100110011")]
        fn follow_jk_on_rising_edge(
            #[case] initial_q: i32,
            #[case] j: i32,
            #[case] k: i32,
            #[case] expected: &str,
        ) {
            // arrange
            let mut system = System::new();
            let clock = Clock::new(&system, 2);
            let ff = JKFF::new(
                clock.q(),
                system.create_wire_from_value(j),
                system.create_wire_from_value(k),
            );
            system.set_wirestate_from_value(ff.q().get_id(), initial_q);

            let mut output = "".to_string();

            // act
            for i in 0..20 {
                system.step();
                output = output + &ff.q().get_value().to_string();
            }

            // assert
            assert_eq!(output, expected);
        }

        #[test]
        fn normal_and_inverted_output() {
            // arrange
            let mut system = System::new();
            let clock = Clock::new(&system, 4);
            let ff = JKFF::new(clock.q(), system.high(), system.low());

            let mut output = "".to_string();

            // act
            output = output + &format!("{}/{} ", ff.q().get_value(), ff.nq().get_value());
            system.step_until_rising_edge(clock.q());
            system.step_until_stable();
            output = output + &format!("{}/{} ", ff.q().get_value(), ff.nq().get_value());

            // assert
            assert_eq!(output, "0/1 1/0 ");
        }

        #[rstest]
        #[case(0, "00000000000000000000")]
        #[case(1, "11111111111111111111")]
        fn jk_undefined_with_undefined_behavior_low(
            #[case] initial_q: i32,
            #[case] expected: &str,
        ) {
            // arrange
            let mut system = System::new();
            system.set_undefined_behavior(UndefinedBehavior::Low);
            let clock = Clock::new(&system, 2);
            let ff = JKFF::new(clock.q(), system.undefined(), system.undefined());
            system.set_wirestate_from_value(ff.q().get_id(), initial_q);

            let mut output = "".to_string();

            // act
            for i in 0..20 {
                system.step();
                output = output + &ff.q().get_value().to_string();
            }

            // assert
            assert_eq!(output, expected);
        }

        #[test]
        fn jk_undefined_with_undefined_behavior_random() {
            // arrange
            let mut system = System::new();
            system.set_undefined_behavior(UndefinedBehavior::Random);
            let clock = Clock::new(&system, 2);
            let ff = JKFF::new(clock.q(), system.undefined(), system.undefined());

            let mut outputs: HashSet<String> = HashSet::new();

            // act
            for _i in 0..20 {
                let mut output = "".to_string();
                for j in 0..8 {
                    system.step();
                    output = output + &ff.q().get_value().to_string();
                }
                outputs.insert(output);
            }

            // assert
            assert!(outputs.len() > 1);
        }
    }
}
