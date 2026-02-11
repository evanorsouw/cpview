**INCOMPLETE YET**

# 1 Introduction

This library allows the creation of digital circuits from simple gates
to complete CPUs.
The basic block are gates (and, or, xor, not). From this anything can be 
created. 
For convenience, reasoning and performance additional basic components 
are also available like flipflops, muxes, latches and general memory 
elements.

With digital gates, 2 kinds of circuit can be created, combinatorial 
or clocked circuits. With a combinatorial circuit, changes in inputs
ripple through the various gates until all gates have reached their final
state. In real circuits each gate has a delay before the output reflects
changes in the input. The number of gates between inputs and
the used outputs varies. As a result a change in input will be reflected
on the outputs with different delays. This is often undesirable because
intermediate states will appear on the outputs before they all stabilize.
Clocked circuits solve this by capturing the state at a fixed moments in time.
During transitions, inputs may changes but after everything stabilizes
will the outputs be captured. Flip-flops are the basic clock elements.
Its input that is copied to its output at the rising edge of a clock 
signal transition. The propagation delay imposed by gates is also what limits
the rate of the maximum clockspeed. This also implies that more complex
will require more time to stabilize hence have lower maximum clock speed.

This library allows both combinatorial and clocked circuits.

## 1.1 Wires and outputs

Wires are the glue between digital elements. A wire represent the
output value of a gate. A wire connects an output with one or more inputs.
The wire gets the value/state that the output has.

Normally in a digital circuit the value of an output is either
**low** (0) or **high** (1). Because this library does not allow
connecting 2 wires is not possible to get into a situation
where a low and high wire are connected. It is however 
possible to leave an input unconnected. The state of that input
is then **undefined**. Anything derived from an **undefined**
also becomes **undefined**.

A wire cannot be explicitly created, it is always an output of 
a component. The only get a signal into the circuit is via 
the **input** component.

## 1.2 Input component

The input component allows entering an external value into 
the circuit.

## 1.3 Driver & Bus component  

Normally an output is **active** meaning the low or high states 
are actively driven using a [push-pull](https://en.wikipedia.org/wiki/Push%E2%80%93pull_output) 
output. It is not possible to directly connect 
wires to one-another due to short circuits when these wires
have conflicting states. An alternative is that outputs are 
**passive** where the output is either 
[pull-up](https://en.wikipedia.org/wiki/Pull-up_resistor) or 
[pull-down](https://en.wikipedia.org/wiki/Pull-up_resistor).
With pull-up the dominant active state is low.
With pull-down the dominant active state is high.
Passive outputs can safely be connected and in case of a conflicting
outputs the dominant state wins.

The ability to directly connect wires
is frequently used in busses. A bus is a economic 
way of connecting outputs from multiple devices to 
one-another where only 1 device is allowed access. Example of serial 
busses are [I2C](https://en.wikipedia.org/wiki/I2C) and 
[CAN](https://en.wikipedia.org/wiki/CAN_bus).
An example of a parallel bus is a CPU bus to connect
memory modules and io devices to the CPU.

The **driver** component allow to control
the state of a wire. It creates a new wire that has the same state
as its input but can be disabled via an additional input. A
disabled driver results in **open** (floting) output. Additionally when
creating the driver it is also possible to configure it passively
as **pullup** or **pulldown**.

The **bus** component allows you to connect multiple wires. The
output of a **bus** is a combined wire state.

The next image shows an example of placing 2 inputs
on a bus. The `sel` signal controls which signal ends up visible.

![bus-driver](images/bus_driver.jpg)

The associated code for this is:
```
sim::system sys;
sim::input in1(sys);
sim::input in2(sys);
sim::input sel(sys)
sim::driver drv1(in1, outputtype::PushPull);
sim::driver drv2(in2, outputtype::PushPull);
sim::bus bus(sys,1);
bus.connect(drv1).connect(drv2)
sim::output out1(bus)
```

## 1.4 Combining output types

The next table shows an overview:

| |AL|AH|PL|PH|UND|SHRT|OPN|
|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|
|AL|AL|SHRT|AL|AL|UND|SHRT|AL|
|AH|SHRT|AH|AH|AH|UND|SHRT|AH|
|PL|AL|AH|PL|UND|UND|SHRT|PL|
|PH|AL|AH|UND|PH|UND|SHRT|PH|
|UND|UND|UND|UND|UND|UND|UND|UND|
|SHRT|SHRT|SHRT|SHRT|SHRT|UND|SHRT|SHRT|
|OPN|AL|AH|PL|PH|UND|SHRT|OPN|

* **OPN** - open, unconnected, also called floating.
* **SHRT** - short circuit, the result of 2 conflicting outputs
* **UND** - undefined, the result of an indetermined logfic signal
because an input was either open or defined. Anything combined
with UND becomes UND.
* **AL** - active low, the output is strongly pulled low.
* **AH** - active high, the output is strongly pulled high.
* **PL** - passive low, the output is weakly pulled low.
* **PH** - passive high, the output is weakly pulled high.

**Logic level**  
The next table shows how all possible wire states are 
interpreted as logic level.

| |AL|AH|PL|PH|UND|SHRT|OPN|
|-|-|-|-|-|-|-|-|
|LOGIC|0|1|0|1|UND|UND|UND|

# 2 Components



# 3 Internal operation

