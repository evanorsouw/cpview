use std::thread;
use std::time::Duration;

use digicore::clock_::Clock;
use digicore::flipflops::DFF;
use digicore::gates::{And, Nand, Nor, Not, Or, Xnor, Xor};
use digicore::input::Input;
use digicore::reset::Reset;
use digicore::system::System;

fn main() {
    let mut system = System::new();
    let clk = Clock::named(&system, "CLK", 40);
    let irq = Input::named(&system, "IRQ", 1);
    irq.set(0);
    //irq.set(1);

    let ff1 = DFF::as_toggle(clk.clone());

    let reset = Reset::named(&system, "res", clk.q(), 10);

    let x = ff1 & reset;
    
    loop {
        system.step_until_edge(clk.q());
        println!("{}", system.dump_elements());
        thread::sleep(Duration::from_millis(200));
    }
    println!("Done!");
}
