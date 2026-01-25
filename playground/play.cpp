
#include <filesystem>
#include <functional>
#include <iostream>
#include <iomanip>
#include <iterator>
#include <sstream>
#include <algorithm>
#include <memory>
#include <fstream>

#include <assembler.h>
#include "digitalsim.h"
#include "cpu.h"

using namespace sim;
using namespace cpview;

std::string ashex(sim::vector v)
{
   std::stringstream ss;

   auto nibble = (v.size() + 3) / 4;
   while (nibble-- > 0)
   {
      auto bits = std::min(4u, (unsigned)(v.size() - nibble * 4));
      auto value = v.sub(nibble * 4, bits).getvalue();
      if (value.has_value())
      {
         ss << std::hex << std::uppercase << value.value();
      }
      else
      {
         ss << "?";
      }
   }
   return ss.str();
}

std::string asbin(sim::vector v)
{
   auto value = v.getvalue();
   std::stringstream ss;
   for (uint32_t i = v.size(); i-- > 0u;)
   {
      ss << v[i];
   }
   return ss.str();
}

void runCPU()
{
   auto ucode_filename = "../../../../cpu/ucode.json";
   std::ifstream uf(ucode_filename);
   std::string ucode((std::istreambuf_iterator<char>(uf)), {});

   sim::system sys;
   auto reset = sim::reset(sys, "RESET", 50);
   sim::clock clk(sys, "CLK", 40);
   auto irq = sim::input(sys, wirestate::high());

   // create CPU
   cpu cpu(sys, ucode);

   // connect control signals
   cpu.reset(reset).irq(irq).clk(clk);

   // connect 64K RAM
   memory ram(sys, "RAM", 16, 8);
   cpu.databus().connect(ram);
   ram.setaddress(cpu.addrbus());
   ram.setdata(cpu.databus());
   ram.setcs(sys.low());
   ram.setwe(lnot(cpu.wr()));
   ram.setoe(lnot(cpu.rd()));

   // load program
   auto assembly_filename = "../../../../cpu/test.asm";
   std::ifstream af(assembly_filename);
   std::string assembly((std::istreambuf_iterator<char>(af)), {});

   assembler::Assembler assembler(ucode);
   if (!assembler.assemble(assembly))
   {
      std::cout << assembler.errormsg() << "\n";
      throw std::runtime_error("assembly failed");
   }

   for (auto& section : assembler.sections())
   {
      uint32_t address = (uint32_t)section.offset();
      std::for_each(section.data().begin(), section.data().end(), [&](uint8_t b) {
         ram.setword(address++, b);
      });
   }

   for (;;)
   {
      std::cout
         << std::setw(6) << std::setfill(' ') << sys.now() << " " << ashex(cpu.cycles()) << " "
         << clk << reset << irq
         << " bus@" << ashex(cpu.addrbus()) << ":" << ashex(cpu.databus()) << " rw:" << cpu.rd() << cpu.wr()
         << " |"
         << " pc:" << ashex(cpu.pc())
         << " sp:" << ashex(cpu.sp())
         << " X:" << ashex(cpu.x())
         << " Y:" << ashex(cpu.y())
         << " A:" << ashex(cpu.a())
         << " T:" << ashex(cpu.t())
         << " flags:"
         << (cpu.flags()[5].state().isLogicHigh() ? "E" : (cpu.flags()[5].state().isLogicLow() ? "-" : "?"))
         << (cpu.flags()[4].state().isLogicHigh() ? "I" : (cpu.flags()[4].state().isLogicLow() ? "-" : "?"))
         << (cpu.flags()[3].state().isLogicHigh() ? "V" : (cpu.flags()[3].state().isLogicLow() ? "-" : "?"))
         << (cpu.flags()[2].state().isLogicHigh() ? "C" : (cpu.flags()[2].state().isLogicLow() ? "-" : "?"))
         << (cpu.flags()[1].state().isLogicHigh() ? "N" : (cpu.flags()[1].state().isLogicLow() ? "-" : "?"))
         << (cpu.flags()[0].state().isLogicHigh() ? "Z" : (cpu.flags()[0].state().isLogicLow() ? "-" : "?"))
         << " |"
         << " ALU:" << ashex(cpu.cin()) << "|" << ashex(cpu.alu()) << "|" << ashex(cpu.cout())
         << " ucode@" << ashex(cpu.udecoder().uaddr()) << "=>@" << ashex(cpu.udecoder().uaddrnext())
         << " M:" << ashex(cpu.udecoder()._addrmux.selector()) << " C:" << cpu.udecoder().cond()
         << " base:" << ashex(cpu.baseaddr()) << " off:" << ashex(cpu.addroff()) << " add:" << ashex(cpu.nextadd()) << " next:" << ashex(cpu.nextaddr())
         << std::endl;
      if (cpu.load())
      {
         auto pc = cpu.addrbus().getvalue(-1);
         assembler::Section section(pc);
         for (int i = 0; i < 3; ++i)
         {
            section.add((uint8_t)ram.getword(pc + i));
         }
         assembler.disassemble(section, pc, std::cout);
         std::cout << "\n";
      }
      irq = wirestate::high();
      if (cpu.cycles().getvalue<int>().has_value() && cpu.cycles().getvalue<int>() > 0)
      {
         irq = (cpu.cycles().getvalue<int>().value() % 38 < 3) ? wirestate::low() : wirestate::high();
      }
      sys.stepRisingEdges(clk);
      //sys.step(1);
   }
}

extern void step();
extern void init(std::function<bool()> clk_getter);

int main()
{
   //runCPU();

   int steps = 0;
   std::function<bool()> clock = [&]() { 
      return (steps++ %10) >= 5; 
   };
   
   init(clock);
   while (true)
   {
      step();
   }

   sim::system sys;
   sim::clock clk(sys, 20);

   jkff f1(clk, sys.high(), sys.high());
   jkff f2(clk, f1, f1);
   auto jk3 = f1 & f2;
   jkff f3(clk, jk3, jk3);
   auto jk4 = jk3 & f3;
   jkff f4(clk, jk4, jk4);

   auto count = vector(f4, f3, f2, f1);
   for (int i=0; i< 100; ++i)
   {
      std::cout << count << "\n";

      sys.stepRisingEdges(clk);
   }




}

