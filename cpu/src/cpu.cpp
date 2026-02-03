
#include "tokenizer.h"

#include "alu.h"
#include "cpu.h"
#include "digitalsim.h"
#include "ucodeparser.h"

using namespace sim;

cpview::cpu::cpu(const sim::system& sys, const std::string ucode)
   : part(sys.state(), "", "cpu")
   , _addrbus(sys, 16)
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

   mux srcpch("MUXSRCPCH", _udecoder.srcpc(), 8);
   mux srcpcl("MUXSRCPCL", _udecoder.srcpc(), 8);
   mux srcsph("MUXSRCSPH", _udecoder.srcsp(), 8);
   mux srcspl("MUXSRCSPL", _udecoder.srcsp(), 8);
   mux srcxyh("MUXSRCXH", _udecoder.srcxy(), 8);
   mux srcxyl("MUXSRCXL", _udecoder.srcxy(), 8);
   mux srct2("MUXSRCT2", _udecoder.srct2(), 8);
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
   clockedlatch th1("TH1", srcah, clockenable(clk, _udecoder.enclkth1()));
   clockedlatch th2("TH2", srct2, clockenable(clk, _udecoder.enclkth2()));
   clockedlatch tl("TL", srcal, clockenable(clk, _udecoder.enclktl()));

   auto pc = pcl.append(pch);
   auto sp = spl.append(sph);
   auto x = xl.append(xh);
   auto y = yl.append(yh);
   auto t1 = tl.append(th1);
   auto t2 = tl.append(th2);

   cpview::alu alu(sys, "ALU", 8);

   mux emux("EMUX", _udecoder.srce(), { _udecoder.nxte(), _databus[5] });
   dff flge("E", clockenable(clk, _udecoder.enclke()), emux[0]);

   mux fmux("FMUX", _udecoder.srcf(), {
      alu.q()[7].append(alu.cout()).append(low()),//).append(alu.vout()),
      _databus.sub(1,3)
      });
   dff flgn("N", clockenable(clk, _udecoder.enclkn()), fmux[0]);
   dff flgc("C", clockenable(clk, _udecoder.enclkc()), fmux[1]);
   dff flgv("V", clockenable(clk, _udecoder.enclkv()), fmux[2]);

   mux zmux("ZMUX", _udecoder.srcz(), { !lor(alu), _databus[0], !lor(x), !lor(y) });
   dff flgz("Z", clockenable(clk, _udecoder.enclkz()), zmux[0]);

   vector flags = flgz.append(flgn).append(flgc).append(flgv).append(!_udecoder.irq()).append(flge).extend(8);
   _udecoder.setflags(flags);

   mux alulmux("ALUMUXL", _udecoder.alul(), { pch, pcl, sph, spl, xh, xl, yh, yl, a, flags, th2, high().signextend(8),low().extend(8), high().extend(8) });
   mux alucinmux("ALUCIN", _udecoder.carry(), { low(), high(), flgc.q(), flgn.q() });

   alu.setfunc(_udecoder.func());
   alu.setl(alulmux);
   alu.setr(_databus);
   alu.setcin(alucinmux[0]);

   driver aludriver("ALUDRV", alu);
   aludriver.setoe(_udecoder.aluoe());
   _databus.connect(aludriver);

   mux nextaddmux("NEXTADD", _udecoder.addrinc(), {
           vector::fromLiteral(sys, 8, 0),
           vector::fromLiteral(sys, 8, 1),
           vector::fromLiteral(sys, 8, 2),
           vector::fromLiteral(sys, 8, -1),
           vector::fromLiteral(sys, 8, -2),
           _databus
      });
   adder nextaddr(muxaddr, nextaddmux.signextend(16));
   mux addroffmux("ADDROFF", _udecoder.addroff(), {
           low().extend(16),
           _udecoder.ujmp().signextend(16),
           tl.signextend(16),
           tl.extend(16),
           t1,
           t2,
           x,
           y
      });
   mux baseaddrmux("BASEADDR", _udecoder.addr(), { pc, sp, x, y, t1, t2, low().extend(16) });
   auto addr = adder("ADDADR", baseaddrmux, addroffmux);
   _addrbus = driver("ADDR", addr);
   _addrbus.setoe(_udecoder.busrd() | _udecoder.buswr());
   muxaddr.setin({ baseaddrmux, addr });

   auto nextaddrh = nextaddr.q().sub(8, 8);
   auto nextaddrl = nextaddr.q().sub(0, 8);
   srcpch.setin({ nextaddrh, _databus });
   srcpcl.setin({ nextaddrl, _databus });
   srcsph.setin({ nextaddrh, _databus });
   srcspl.setin({ nextaddrl, _databus });
   srcxyh.setin({ nextaddrh, _databus, alu });
   srcxyl.setin({ nextaddrl, _databus, alu });
   srct2.setin({ _databus, alu });
   srcah.setin({ nextaddrh, _databus, alu });
   srcal.setin({ nextaddrl, _databus, alu });

   _internals.push_back(cycles);
   _internals.push_back(baseaddrmux);
   _internals.push_back(nextaddmux);
   _internals.push_back(nextaddr);
   _internals.push_back(addroffmux);
   _internals.push_back(alulmux);
   _internals.push_back(alu);
   _internals.push_back(alucinmux);
   _internals.push_back(alu.cout());
   _internals.push_back(alu.vout());
   _internals.push_back(pc);
   _internals.push_back(sp);
   _internals.push_back(t1);
   _internals.push_back(t2);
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