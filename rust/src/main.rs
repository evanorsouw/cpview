mod core;
use core::system::System;
use core::clock_::Clock;


fn main() {
    let mut system = System::new();
    let clk = Clock::new(system.clone(), "CLK", 40);

    system.step_until(1000);


    //    sim::clock clk(sys, "CLK", 40);
    //    auto reset = sim::reset("RESET", clk, 5);
    //    auto irq = sim::input(sys, wirestate::high()).importas("irq");

    println!("Hello, world!");
}
