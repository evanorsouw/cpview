
#include <tokenizer.h>

#include "alu.h"
#include "cpu.h"
#include "digitalsim.h"
#include "ucodeparser.h"
#include "ucodeparser.h"

using namespace sim;

cpview::cpu::cpu(const sim::system& sys, const std::string ucode)
   : part(sys.state(), "", "cpu")
   , _addrbus(sys, 0)
   , _udecoder(sys)
   , _databus(sys, "databus", 8)
   , _rd(undefined())
   , _wr(undefined())
   , _clk(undefined())
{
   buildCPULogic();
   addUCode(ucode);
}

void cpview::cpu::buildCPULogic()
{
   _udecoder.setdatabus(_databus);

   auto reset = _udecoder.reset();
   auto clk = _udecoder.clk();
   auto irq = _udecoder.irq();
   auto sys = system();

   _rd = _udecoder.busrd();
   _wr = _udecoder.buswr();

   clockedlatch cycles("CYCLES", vector(sys, 16), clk);
   cycles.setin(mux("CYCLEMUX", reset, vector::fromLiteral(sys, 16, 0), adder("CYCLEADD", cycles, vector::fromLiteral(sys, 16, 1))));

   auto zero8 = sim::vector::fromLiteral(sys, 8, 0);

   mux srcpch("MUXSRCPCH", _udecoder.srcpc(), 8);
   mux srcpcl("MUXSRCPCL", _udecoder.srcpc(), 8);
   mux srcsph("MUXSRCSPH", _udecoder.srcsp(), 8);
   mux srcspl("MUXSRCSPL", _udecoder.srcsp(), 8);
   mux srcxyh("MUXSRCXH", _udecoder.srcxy(), 8);
   mux srcxyl("MUXSRCXL", _udecoder.srcxy(), 8);
   mux srcah("MUXSRCAH", _udecoder.srcat(), 8);
   mux srcal("MUXSRCAL", _udecoder.srcat(), 8);
   mux muxaddr("MUXADDR", _udecoder.srcnext(), 16);

   clockedlatch pch("PCH", srcpch, clockenable(clk, _udecoder.enclkpch()));
   clockedlatch pcl("PCL", srcpcl, clockenable(clk, _udecoder.enclkpcl()));
   clockedlatch sph("SPH", srcsph, clockenable(clk, _udecoder.enclksph()));
   clockedlatch spl("SPL", srcspl, clockenable(clk, _udecoder.enclkspl()));
   clockedlatch xh("XH", srcxyh, clockenable(clk, _udecoder.enclkxh()));
   clockedlatch xl("XL", srcxyl, clockenable(clk, _udecoder.enclkxl()));
   clockedlatch yh("YH", srcxyh, clockenable(clk, _udecoder.enclkyh()));
   clockedlatch yl("YL", srcxyl, clockenable(clk, _udecoder.enclkyl()));
   clockedlatch a("A", srcal, clockenable(clk, _udecoder.enclka()));
   clockedlatch th("TH", srcah, clockenable(clk, _udecoder.enclkth()));
   clockedlatch tl("TL", srcal, clockenable(clk, _udecoder.enclktl()));

   auto pc = pcl.append(pch);
   auto sp = spl.append(sph);
   auto x = xl.append(xh);
   auto y = yl.append(yh);
   auto t = tl.append(th);

   mux flagsmux("FLAGSMUX", _udecoder.srcf(), 8);
   clockedlatch flagsz("Z", flagsmux.q().sub(0, 1), clockenable(clk, _udecoder.enclkz()));
   clockedlatch flagsn("N", flagsmux.q().sub(1, 1), clockenable(clk, _udecoder.enclkn()));
   clockedlatch flagsc("C", flagsmux.q().sub(2, 1), clockenable(clk, _udecoder.enclkc()));
   clockedlatch flagsv("V", flagsmux.q().sub(3, 1), clockenable(clk, _udecoder.enclkv()));

   mux emux("EMUX", _udecoder.srce(), { _udecoder.nexte(), _databus[5] });
   jkff flagse("EFF", clockenable(clk, _udecoder.enclke()), emux.q()[0], !emux.q()[0]);

   vector flags = flagsz.append(flagsn).append(flagsc).append(flagsv).append(!_udecoder.irq()).append(flagse).extend(8);
   _udecoder.setflags(flags);

   mux muxalul("ALUMUXL", _udecoder.alul(), { pch, pcl, sph, spl, xh, xl, yh, yl, a, flags });
   mux muxalur("ALUMUXR", _udecoder.alur(), {
           _databus,
           vector::fromLiteral(sys, 8, 0),
           vector::fromLiteral(sys, 8, 1),
           vector::fromLiteral(sys, 8, 255)
      });

   mux alucin("ALUCIN", _udecoder.carry(), { low(), high(), flagsc.q() });

   cpview::alu alu("ALU", muxalul, muxalur, alucin.q()[0], _udecoder.func());
   driver aludriver("ALUDRV", alu);
   aludriver.setoe(_udecoder.aluoe());
   _databus.connect(aludriver);

   mux nextadd("NEXTADD", _udecoder.addrinc(), {
           vector::fromLiteral(sys, 8, 0),
           vector::fromLiteral(sys, 8, 1),
           vector::fromLiteral(sys, 8, 2),
           vector::fromLiteral(sys, 8, -1),
           vector::fromLiteral(sys, 8, -2),
           _databus
      });
   adder nextaddr(muxaddr, nextadd.signextend(16));
   mux addroff("ADDROFF", _udecoder.addroff(), {
           low().extend(16),
           _udecoder.ujmp().signextend(16),
           tl.signextend(16),
           t,
           x,
           y
      });
   mux baseaddr("BASEADDR", _udecoder.addr(), { vector::fromLiteral(sys,16,0), pc, sp, x, y, t });
   _addrbus = adder("ADDADR", baseaddr, addroff);
   muxaddr.setin({ baseaddr, _addrbus });

   auto nextaddrh = nextaddr.q().sub(8, 8);
   auto nextaddrl = nextaddr.q().sub(0, 8);
   srcpch.setin({ nextaddrh, _databus });
   srcpcl.setin({ nextaddrl, _databus });
   srcsph.setin({ nextaddrh, _databus });
   srcspl.setin({ nextaddrl, _databus });
   srcxyh.setin({ nextaddrh, _databus, alu });
   srcxyl.setin({ nextaddrl, _databus, alu });
   srcah.setin({ nextaddrh, _databus, alu });
   srcal.setin({ nextaddrl, _databus, alu });

   auto aluflags =
      lnot(lor(alu))   	      // Z
      .append(alu.q()[7])     // N
      .append(alu.cout())     // C
      .append(alu.vout())     // V
      .extend(8);
   flagsmux.setin({ aluflags, _databus });

   _internals.push_back(cycles);
   _internals.push_back(baseaddr);
   _internals.push_back(nextadd);
   _internals.push_back(nextaddr);
   _internals.push_back(addroff);
   _internals.push_back(muxalul);
   _internals.push_back(muxalur);
   _internals.push_back(alu);
   _internals.push_back(alucin);
   _internals.push_back(alu.cout());
   _internals.push_back(alu.vout());
   _internals.push_back(pc);
   _internals.push_back(sp);
   _internals.push_back(t);
   _internals.push_back(x);
   _internals.push_back(y);
   _internals.push_back(a);
   _internals.push_back(flags);
}

void cpview::cpu::addUCode(const std::string json)
{
   UCodeParser parser;
   if (!parser.parse(json))
      throw std::runtime_error("failed to process ucode: " + parser.errormsg());

   for (auto& fixed : parser.fixeducodes())
   {
      _udecoder.addUcodeAddress(fixed.ucode, (uint32_t)fixed.offset);
   }

   for (auto& instruction : parser.instructions())
   {
      _udecoder.addUcodeOpcode(instruction.ucode, instruction.opcode);
   }
}