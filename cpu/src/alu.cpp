
#include "digitalsim.h"
#include "alu.h"
#include "adder.h"
#include "extensions.h"

using namespace sim;

cpview::alu::alu(const std::string& name, const sim::vector& left, const sim::vector& right, const sim::wire& cin, const sim::vector& func)
   : part(left.system(), "alu", name)
   , _out(left.system(), "alu", 8, 4)
   , _cout(left.system(), "aluc", 1, 4)
   , _vout(left.system(), "aluv", 1, 4)
   , _left(left)
   , _right(right)
   , _cin(cin)
{
   verifySameSystem(right);
   verifySameSystem(cin);
   verifySameSystem(func);

   if (func.size() != 4)
      throw std::invalid_argument("func vector must have size 4");

   auto adc = adder("ALUADC", _left, _right, _cin);
   auto sbc = adder("ALUSBC", _left, !_right, !_cin);
   auto rlc = _cin.append(_left);
   auto rrc = _left.append(_cin);

   _out.setin({
           _left,                   // 0000
           _right,                  // 0001
           _left & _right,          // 0010
           _left | _right ,         // 0011
           _left ^ _right ,         // 0100
           !_left,                  // 0101
           adc.q(),                 // 0110
           sbc.q(),                 // 0111
           rlc.sub(0,_left.size()), // 1000
           rrc.sub(1,_left.size())  // 1001
      });
   _cout.setin({
           low(),               // 0000
           low(),               // 0001
           low(),               // 0010
           low(),               // 0011
           low(),               // 0100
           low(),               // 0101
           adc.cout(),          // 0110
           sbc.cout(),          // 0111
           rlc[_left.size()],   // 1000
           rrc[0]               // 1001
      });
   _vout.setin({
           low(),               // 0000
           low(),               // 0001
           low(),               // 0010
           low(),               // 0011
           low(),               // 0100
           low(),               // 0101
           adc.overflow(),      // 0110
           sbc.overflow(),      // 0111
           low(),               // 1000
           low()                // 1001
      });
}

cpview::alu& cpview::alu::setl(const sim::vector& l)
{
   _left = l;
   return *this;
}

cpview::alu& cpview::alu::setr(const sim::vector& r)
{
   _right = r;
   return *this;
}

cpview::alu& cpview::alu::setcin(const sim::wire& cin)
{
   _cin = cin;
   return *this;
}

cpview::alu& cpview::alu::setfunc(const sim::vector& func)
{
   _out.setselector(func);
   _cout.setselector(func);
   _vout.setselector(func);
   return *this;
}
