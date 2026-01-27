
#ifndef _ADDER_H_
#define _ADDER_H_

#include <iostream>
#include <string>

#include "element.h"

namespace sim
{
   class system;

   /**
     * @brief
     * Implements an n-bit adder with carry-in and carry-out support and
     * provides an overflow indication when the input is signed.
     *
     * internal element storage:
     * inputs: (2n+1): carryin, vector-a[n-1:0], vector-b[n-1:0]
     * outputs: (n+2): vector-q,carryout,overflow
     */
   class adder : public element
   {
   public:
      adder(const adder& rhs) = default;
      /* @brief Create an instance for an N bit adder.
       * @param width the number of bits this adder can add.
       */
      adder(const sim::system& sys, uint32_t width) : adder(sys, "", width) {}

      /* @brief Create an instance for an N bit adder with a name.
       * @param name the symbolic name of this instance for reporting.
       * @param width the number of bits this adder can add.
       */
      adder(const sim::system& sys, const std::string& name, uint32_t width) : adder(name, vector(sys, width), vector(sys, width)) {}

      /* @brief Create an instance from 2 vectors. The vectors must be the same size
       * and from the same system.
       * @param a the first vector
       * @param b the second vector
       */
      adder(const vector& a, const vector& b) : adder("", a, b) {}

      /* @brief Create an instance from 2 vectors with a name.
       * The vectors must be the same size and from the same system.
       * @param name the symbolic name of this instance for reporting.
       * @param a the first vector
       * @param b the second vector
       */
      adder(const std::string& name, const vector& a, const vector& b) : adder(name, a, b, a.system().low()) {}

      /* @brief Create an instance from 2 vectors and a carry bit (typically
       * from a previous adder instance).
       * The vectors must be the same size and from the same system.
       * @param a the first vector
       * @param b the second vector
       * @param carryin the carry bit added to the total result.
       */
      adder(const vector& a, const vector& b, const wire& carryin) : adder("", a, b, carryin) {}

      /* @brief Create an instance from 2 vectors and a carry bit (typically
       * from a previous adder instance) with a name.
       * The vectors must be the same size and from the same system.
       * @param name the symbolic name of this instance for reporting.
       * @param a the first vector
       * @param b the second vector
       * @param carryin the carry bit added to the total result.
       */
      adder(const std::string& name, const vector& a, const vector& b, const wire& carryin);

      adder& setcin(const wire& cin) { _setinput(0, cin);  return *this; }
      wire cin() const { return _getinput(0); }
      adder& seta(const vector& a) { _setinputs(1, a);  return *this; }
      vector a() const { return _getinputvector(1, size()); }
      adder& setb(const vector& b) { _setinputs(1 + size(), b);  return *this; }
      vector b() const { return _getinputvector(1 + size(), size()); }

      vector q() const { return _getoutputvector(0, size()); }
      operator vector() const { return q(); }
      uint32_t size() const { return getnoutputs() - 2; }
      wire operator[](uint32_t idx) const;

      wire cout() const { return _getoutput(getnoutputs() - 2); }
      wire overflow() const { return _getoutput(getnoutputs() - 1); }

   private:
      std::function<void(systemstate*, elementstate*)> process();
      std::function<gencdata(genclass, const sim::elementstate*)> generateC() const;
   };
}

inline sim::adder::adder(const std::string& name, const vector& a, const vector& b, const wire& carryin)
   : element(a.system().state(), name, 1, 1 + a.size() * 2, 2 + a.size(), "adder", process(), generateC())
{
   if (a.size() != b.size())
      throw std::runtime_error("operand for add must be same size");
   setcin(carryin);
   seta(a);
   setb(b);
}

inline sim::wire sim::adder::operator[](uint32_t idx) const
{
   if (idx >= size())
      throw std::invalid_argument("adder output index='" + std::to_string(idx) + "' is out of range");
   return _getoutput(idx);
}

inline std::function<void(sim::systemstate*, sim::elementstate*)> sim::adder::process()
{
   return [](sim::systemstate* sys, sim::elementstate* element)
      {
         auto n = (uint32_t)(element->outputs.size() - 2);
         uint64_t c = sys->getwirestate(element->inputs[0]).logicstate();
         uint64_t a = 0;
         uint64_t b = 0;
         uint64_t sum = 0;
         wirestate v;
         for (auto i = n; i-- > 0;)
         {
            auto wa = sys->getwirestate(element->inputs[1 + i]).logicstate();
            auto wb = sys->getwirestate(element->inputs[1 + n + i]).logicstate();
            if (wa == -1 || wb == -1)
            {
               sum = -1;
               v = wirestate::undefined();
               break;
            }
            a = (a << 1) | wa;
            b = (b << 1) | wb;
         }
         if (sum == 0)
         {
            sum = a + b + c;
            int signbit = 1 << (n - 1);
            int overflow =
               ((a & signbit) == (b & signbit)) &&
               ((a & signbit) != (sum & signbit));
            v = wirestate::logicstate(overflow);
         }

         auto nextstable = sys->now() + element->latency + rand() % sys->fluctuation();
         // set all sum bits, use 1 extra bit which represent the carry out
         for (auto i = 0u; i < (n + 1); i++)
         {
            auto nextstate = (sum & 1) ? wirestate::high() : wirestate::low();
            if (sum == -1)
            {
               nextstate = wirestate::undefined();
            }
            else
            {
               sum >>= 1;
            }
            auto state = sys->getwirestate(element->outputs[i]);
            if (state.logicstate() != nextstate.logicstate())
            {
               sys->setwirestate(element->outputs[i], nextstate, nextstable);
            }
         }
         sys->setwirestate(element->outputs[n + 1], v, nextstable);
      };
}

inline std::function<sim::gencdata(sim::genclass, const sim::elementstate*)> sim::adder::generateC() const
{
   return [](genclass gen, const sim::elementstate* element) {
      switch (gen)
      {
      case genclass::InitCode:
      case genclass::Vars:
         return gencdata{};
      case genclass::TypeCode:
         return gencdata{0, "uint64_t a;\nuint64_t b;\nuint64_t sum;\nuint64_t c;\nint sign;\nint overflow;\n\n"};
      case genclass::Code:
         {
            auto n = (uint32_t)(element->outputs.size() - 2);
            std::string source;
            source += "a = 0;\n";
            source += "b = 0;\n";
            source += "sum = 0;\n";
            source += "c = get(" + std::to_string(element->inputs[0]) + ");\n";
            for (auto i = 0u; i < n; i++)
            {
               source += "a = (a<<1)|get(" + std::to_string(element->inputs[1 + n - 1 - i]) + ");\n";
            }
            for (auto i = 0u; i < n; i++)
            {
               source += "b = (b<<1)|get(" + std::to_string(element->inputs[1 + n + n - 1 - i]) + ");\n";
            }
            source += "sum = a+b+c;\n";
            for (auto i = 0u; i < (n + 1); i++)
            {
               source += "set(" + std::to_string(element->outputs[i]) + ",(sum&1));\n";
               source += "sum >>= 1;\n";
            }
            source += "sign = 1<<" + std::to_string(n - 1) + ";\n";
            source += "overflow = (((a&sign)==(b&sign)) && ( (a&sign)!=(sum&sign)));\n";
            source += "set(" + std::to_string(element->outputs[n + 1]) + ", overflow);\n";
            return gencdata{0, source};
         }
      }
      return gencdata{};
   };
}


#endif
