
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

std::string asbin(uint64_t v)
{
   std::stringstream ss;
   for (uint32_t i = 64; i-- > 0u;)
   {
      ss << (v & (1llu<<i)?1:0);
   }
   return ss.str();
}


extern void ds_init();
extern uint32_t ds_clock();

void runCPU()
{
   auto ucode_filename = "../../../../cpu/ucode.json";
   std::ifstream uf(ucode_filename);
   std::string ucode((std::istreambuf_iterator<char>(uf)), {});

   sim::system sys;
   sim::clock clk(sys, "CLK", 40);
   auto reset = sim::reset("RESET", clk, 5);
   auto irq = sim::input(sys, wirestate::high()).importas("irq");

   sys.createwire();
   // create CPU
   cpu cpu(sys, ucode);

   // connect control signals
   cpu.setreset(reset).setirq(irq).setclk(clk);

   // connect 64K RAM
   memory ram(sys, "RAM", 16, 8);
   cpu.databus().connect(ram);
   ram.setaddress(cpu.addrbus());
   ram.setdata(cpu.databus());
   ram.setcs(sys.low());
   ram.setwe(!cpu.wr());
   ram.setoe(!cpu.rd());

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

   cpu.cycles().exportas("cycles");
   cpu.pc().exportas("PC");
   cpu.sp().exportas("SP");
   cpu.x().exportas("X");
   cpu.y().exportas("Y");
   cpu.a().exportas("A");
   cpu.t1().exportas("T1");
   cpu.t2().exportas("T2");
   cpu.flags().exportas("flags");
   cpu.irq().exportas("irq");
   cpu.clk().exportas("clk");
   cpu.reset().exportas("reset");
   cpu.udecoder().ucode().exportas("ucode");
   cpu.udecoder().uaddr().exportas("ucodeaddr");
   cpu.udecoder().uaddrnext().exportas("ucodenext");
   cpu.addrbus().exportas("busaddr");
   cpu.databus().exportas("busdata");
   cpu.rd().exportas("busrd");
   cpu.wr().exportas("buswr");
   cpu.udecoder().load().exportas("load");

   ram.exportaccessors("ram");

   std::ofstream gen("c:/data/projects/digitalsim2/playground/generated.cpp");
   sys.generateC(gen, clk, true);
   gen.close();

   extern uint32_t ds_get_cycles();
   extern uint32_t ds_get_PC();
   extern uint32_t ds_get_SP();
   extern uint32_t ds_get_X();
   extern uint32_t ds_get_Y();
   extern uint32_t ds_get_A();
   extern uint32_t ds_get_T1();
   extern uint32_t ds_get_T2();
   extern uint32_t ds_get_flags();
   extern uint64_t ds_get_ucode();
   extern uint32_t ds_get_ucodeaddr();
   extern uint32_t ds_get_ucodenext();
   extern int ds_get_clk();
   extern int ds_get_reset();
   extern int ds_get_irq();
   extern uint32_t ds_get_busaddr();
   extern uint32_t ds_get_busdata();
   extern int ds_get_busrd();
   extern int ds_get_buswr();
   extern int ds_get_load();
   extern void ds_set_irq(int s);

   auto cb = [](uint32_t address, uint8_t data)
      {
         // do something with memory write (update screen memory)
      };
   extern void ds_intercept_ram(void(*)(uint32_t address, uint8_t data));

#if 1
   ds_intercept_ram(cb);
   ds_init();
   for (;;)
   {
      ds_set_irq((ds_get_cycles() % 40) < 5 ? 0 : 1);
      ds_clock();
      std::cout << std::uppercase << std::setfill('0')
         << std::setw(6) << ds_get_cycles() << " "
         << std::hex << ds_get_reset() << ds_get_irq()
         << " bus@" << std::setw(4) << ds_get_busaddr() << ":" << std::setw(2) << ds_get_busdata() << " rw:" << ds_get_busrd() << ds_get_buswr()
         << " PC:" << std::setw(4) << ds_get_PC()
         << " SP:" << std::setw(4) << ds_get_SP()
         << " X:" << std::setw(4) << ds_get_X()
         << " Y:" << std::setw(4) << ds_get_Y()
         << " A:" << std::setw(2) << ds_get_A()
         << " T1:" << std::setw(4) << ds_get_T1()
         << " T2:" << std::setw(4) << ds_get_T2()
         << " flags:"
         << ((ds_get_flags() & 0b100000) ? "E" : "-")
         << ((ds_get_flags() & 0b010000) ? "I" : "-")
         << ((ds_get_flags() & 0b001000) ? "V" : "-")
         << ((ds_get_flags() & 0b000100) ? "C" : "-")
         << ((ds_get_flags() & 0b000010) ? "N" : "-")
         << ((ds_get_flags() & 0b000001) ? "Z" : "-")
         << " ucode@" << ds_get_ucodeaddr() << "=>@" << ds_get_ucodenext() << "=>" << asbin(ds_get_ucode())
         << "\n";
      if (ds_get_load())
      {
         auto pc = ds_get_busaddr();
         assembler::Section section(pc);
         for (int i = 0; i < 3; ++i)
         {
            section.add((uint8_t)ram.getword(pc + i));
         }
         assembler.disassemble(section, pc, std::cout);
         std::cout << "\n";
      }
   }
#else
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
         << " T1:" << ashex(cpu.t1())
         << " T2:" << ashex(cpu.t2())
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
#endif
}

void run4bitcounter()
{
   sim::system sys;
   sim::clock clk(sys, 20);

   jkff f1("ff1", clk, sys.high(), sys.high());
   jkff f2("ff2", clk, f1, f1);
   auto jk3 = f1 & f2;
   jkff f3("ff3", clk, jk3, jk3);
   auto jk4 = jk3 & f3;
   jkff f4("ff4", clk, jk4, jk4);

   vector(f4, f3, f2, f1).exportas("counter");
   f1.q().exportas("q0");
   f2.q().exportas("q1");
   f3.q().exportas("q2");
   f4.q().exportas("q3");
   jk3.exportas("a1");
   jk4.exportas("a2");

   extern uint32_t ds_get_counter();
   extern int ds_get_q0();
   extern int ds_get_q1();
   extern int ds_get_q2();
   extern int ds_get_q3();
   extern int ds_get_a1();
   extern int ds_get_a2();

#if 1
   std::ofstream gen("c:/data/projects/digitalsim2/playground/generated.cpp");
   sys.generateC(gen, clk);
   gen.close();
#else
   ds_init();
   for (;;)
   {
      auto n = ds_clock();
      std::cout << n 
         << ":Q=" << ds_get_q0() << ds_get_q1() << ds_get_q2() << ds_get_q3() 
         << ":A=" << ds_get_a1() << ds_get_a2()
         << " =>" << ds_get_counter() << "\n";
   }
#endif
}

void runDemux()
{
   sim::system sys;
   sim::clock clk(sys, 20);

   auto v1 = sim::vector::fromLiteral(sys, 4, 0b1001);

   sim::input s0(sys, 0);
   sim::input s1(sys, 0);
   auto selector = s0.append(s1);
   auto dem = sim::demux(selector, 4);
   dem.setin(v1);

   selector.exportas("sel");
   dem[0].exportas("q0");
   dem[1].exportas("q1");
   dem[2].exportas("q2");
   dem[3].exportas("q3");

#if 1
   std::ofstream gen("c:/data/projects/digitalsim2/playground/generated.cpp");
   sys.generateC(gen, clk, true);
   gen.close();
#else
   ds_init();
   for (;;)
   {
      auto n = ds_clock();
      std::cout << n
         << ":sel=" << ds_get_sel()
         << ":Q0=" << ds_get_q0()
         << ":Q1=" << ds_get_q1()
         << ":Q2=" << ds_get_q2()
         << ":Q3=" << ds_get_q3()
         << "\n";
   }
#endif
}

int main()
{
   runCPU();
   //run4bitcounter();
   //runDemux();
}


