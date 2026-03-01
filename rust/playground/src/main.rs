use digicore::clock_::Clock;
use digicore::gates::{And, Not, Or, Xor};
use digicore::input::Input;
use digicore::system::System;

fn main() {
    let mut system = System::new();
    let clk = Clock::named(&system, "CLK", 40);
    let irq = Input::named(&system, "IRQ", 1);
    irq.set(0);
    //irq.set(1);
    //let g1 = Not::named("N1", clk.clone());
    let g5 = Or::named2("ox", clk.q(), irq.q());
    let g6 = And::named2("ax", clk.q(), irq.q());
    let g7 = Xor::named2("xx", clk, irq);

    // loop {
    //     system.step();
    //}
    system.step_until(150);
    system.dump_elements();
    system.step_until_stable();
    system.dump_elements();

    println!("Hello, world!");
}
