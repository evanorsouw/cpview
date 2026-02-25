use super::element::{Element, ElementData};
use super::system::{System, WallClock};
use super::wire::{Wire, WireState};

/// Note: the file is names clock_.rs because clock.rs causes issues with the editor's module system. 
/// The trailing underscore is a workaround.

/// A clock whose output toggles periodically based on its interval.
/// An interval of 100 means a full cycle every 100 ticks: 50 low, 50 high.
/// An odd interval results in the high phase being 1 tick longer than low.
pub struct Clock {
    system: System,
    id : u32,
}

impl Clock {
    pub fn new(system: System, name: &str, interval: u32) -> Self {
        let interval = interval.max(2);
        let output = system.create_wire(WireState::low(true));

        let id = system.add_element(ElementData {
            type_name: "clock".to_string(),
            name: name.to_string(),
            latency: interval,
            outputs: vec![output.get_id() as u32],
            traits: Box::new(ClockProcess { interval }),
            system: system.clone(),
            ..ElementData::default()
        });
        Self { system, id }
    }

    pub fn q(&self) -> Wire {
        self.system.get_wire(self.id)
    }
}

struct ClockProcess {
    interval: u32,
}

impl Element for ClockProcess {
    fn process(&mut self, system: &System, _inputs: &[u32], outputs: &[u32]) {
        let now = system.now();
        let ticks_inside = now.ticks() % self.interval as i64;
        let phase_high = ticks_inside >= (self.interval / 2) as i64;
        let next_state = if phase_high {
            WireState::low(true)
        } else {
            WireState::high(true)
        };

        let current = system.get_wirestate_by_id(outputs[0]);
        if current.logic_state() != next_state.logic_state() {
            let nextstable = WallClock::new(
                now.ticks() - ticks_inside
                    + if phase_high {
                        self.interval as i64
                    } else {
                        (self.interval / 2) as i64
                    },
            );
            system.set_wirestate_timed(outputs[0], next_state, nextstable);
        }
    }
}
