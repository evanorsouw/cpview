use std::thread;
use std::time::Duration;

use digicore::clock_::Clock;
use digicore::flipflops::DFF;
use digicore::gates::{And, Nand, Nor, Not, Or, Xnor, Xor};
use digicore::input::Input;
use digicore::system::System;

fn main() {
    let mut system = System::new();
    let clk = Clock::named(&system, "CLK", 40);
    let irq = Input::named(&system, "IRQ", 1);
    irq.set(0);
    //irq.set(1);
    //let g1 = Not::named("N1", clk.clone());
    let g1 = Nor::named2("g1", clk.q(), irq.q());
    let g2 = Nand::named2("g2", clk.q(), irq.q());
    let g3 = Xnor::named2("g3", clk.q(), irq);

    let ff1 = DFF::named_from_clock("ff", clk.clone());
    let d = ff1.nq();
    ff1.set_d(d);

    loop {
        system.step_rising_edge(clk.q());
        system.dump_elements();
        thread::sleep(Duration::from_secs(1));
    }
    println!("Done!");
}
