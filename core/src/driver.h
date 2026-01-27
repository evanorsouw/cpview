
#ifndef _DRIVER_H_
#define _DRIVER_H_

#include <memory>

#include "codegen.h"
#include "element.h"
#include "outputtype.h"
#include "vector.h"

namespace sim
{
   /* @brief Class that controls the active state of a wire or vectors by an
    * external output-enable control. When the output is enabled, the drivers
    * input signal is passed on. When the output is disabled, the drivers
    * output is 'open'.
    * The output of a driver can be PushPull, PullUp or PullDown.
    */
   class driver : public element
   {
   public:
      struct driverdata : public elementdata {
         outputtype type = outputtype::PullUp;
      };

   public:
      driver(const driver& rhs) = default;

      /* @brief Construct an unconnected driver with a specific size
       * @param sys the system to attach to
       * @param size the size of the driver in bits
       * @param type the driver output type
       */
      driver(const sim::system &sys, uint32_t size, outputtype type = outputtype::PushPull) : driver(sys, "", size, type) {}

      /* @brief Construct an unconnected driver with a specific size
       * @param sys the system to attach to
       * @param name the symbolic name for diagnostic purposes
       * @param size the size of the driver in bits
       * @param type the driver output type
       */
      driver(const sim::system &sys, const std::string &name, uint32_t size, outputtype type = outputtype::PushPull);

      /* @brief Construct a driver for a single wire
       * @param input the input to buffer
       * @param type the driver output type
       */
      driver(const wire& input, outputtype type = outputtype::PushPull) : driver("", input, type) {}

      /* @brief Construct a driver for a single wire with a name
       * @param name the name of this instance for reporting purposes
       * @param input the input to buffer
       * @param type the driver output type
       */
      driver(const std::string& name, const wire& input, outputtype type = outputtype::PushPull) : driver(name, vector({ input }), type) {}

      /* @brief Construct a driver for a vector
       * @param input the input vector to buffer
       * @param type the driver output type
       */
      driver(const vector& input, outputtype type = outputtype::PushPull) : driver("", input, type) {}

      /* @brief Construct a driver for a vector with a name
       * @param name the name of this instance for reporting purposes
       * @param input the input vector buffer
       * @param type the driver output type
       */
      driver(const std::string& name, const vector& inputs, outputtype type = outputtype::PushPull);

      /* @brief control the output state of this driver.
       * @param oe the wire that controls the output state of this driver
       * @returns this
       */
      driver& setoe(const wire& oe) { _setinput(0, oe); return *this; }

      /* @returns the OE wire that controls if the driver output is active or open. */
      wire oe() const { return _getinput(0); }

      /* @brief get the output of this latch as a vector. */
      vector q() const { return _getoutputvector(0, getnoutputs()); }

      /* @returns the number of bits in this driver */
      operator vector() const { return q(); }

      /* @returns the number of inputs on this driver */
      std::uint32_t size() const { return getnoutputs(); }

      /* @param idx 0-based index of the output
       * @returns the wire representing the selected output of this driver
       */
      wire operator[](int idx) const { return _getoutput(idx); }

   private:
      std::function<void(systemstate*, elementstate*)> process();
      std::function<gencdata(genclass, const sim::elementstate*)> generateC() const;
      static sim::gencdata generateIRTree(const sim::elementstate* element);
   };
}

inline sim::driver::driver(const sim::system &sys, const std::string &name, uint32_t size, outputtype type)
   : element(sys.state(), name, 0, size + 1, size, "driver", process(), generateC())
{
   auto data = new driverdata();
   data->type = type;
}

inline sim::driver::driver(const std::string& name, const vector& inputs, outputtype type)
   : element(inputs.system().state(), name, 0, inputs.size() + 1, inputs.size(), "driver", process(), generateC())
{
   _setinputs(1, inputs);
   auto data = new driverdata();
   data->type = type;
   setelementdata(data);
}

inline std::function<void(sim::systemstate*, sim::elementstate*)> sim::driver::process()
{
   return [](sim::systemstate* sys, sim::elementstate* element)
      {
         auto oe = sys->getwirestate(element->inputs[0]);
         auto data = (driverdata*)(element->data);
         auto newstable = sys->now() + element->latency + rand() % sys->fluctuation();
         for (int i = 0; i < element->outputs.size(); ++i)
         {
            auto nextstate = wirestate::undefined();
            if (oe.isLogicHigh())
            {
               nextstate = sys->getwirestate(element->inputs[i + 1]);
               if (data->type == outputtype::PullDown && nextstate.isLogicLow())
               {
                  nextstate = wirestate::low(false);
               }
               else if (data->type == outputtype::PullUp && nextstate.isLogicHigh())
               {
                  nextstate = wirestate::high(false);
               }
            }
            else if (oe.isLogicLow())
            {
               nextstate = wirestate::open();
            }
            sys->setwirestate(element->outputs[i], nextstate, newstable);
         }
      };
}

inline std::function<sim::gencdata(sim::genclass, const sim::elementstate*)> sim::driver::generateC() const
{
   return [](genclass gen, const sim::elementstate* element) {
      if (gen == genclass::Code)
         return generateIRTree(element);
      return gencdata{};
   };
}

inline sim::gencdata sim::driver::generateIRTree(const sim::elementstate* element)
{
   std::vector<codegen::StmtPtr> passonStmts;
   std::vector<codegen::StmtPtr> disableStmts;
   for (auto i = element->outputs.size(); i-- > 0;)
   {
      passonStmts.push_back(std::make_shared<codegen::SetStmt>(
         element->outputs[i], std::make_shared<codegen::GetExpr>(element->inputs[1 + i])));
      disableStmts.push_back(std::make_shared<codegen::SetStmt>(
         element->outputs[i], std::make_shared<codegen::ConstExpr>(0)));
   }
   auto passonBlock = std::make_shared<codegen::Block>(passonStmts);
   auto disableBlock = std::make_shared<codegen::Block>(disableStmts);

   auto oeCond = std::make_shared<codegen::GetExpr>(element->inputs[0]);
   auto stmt = std::make_shared<codegen::IfStmt>(oeCond, passonBlock, disableBlock);

   return gencdata{0, stmt};
}

inline std::ostream& operator <<(std::ostream& s, const sim::driver& rhs)
{
   for (auto i = rhs.size(); i-- > 0; )
   {
      s << rhs[i].state();
   }
   return s;
}

#endif

