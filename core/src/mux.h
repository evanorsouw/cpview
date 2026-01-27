
#ifndef _MUX_H_
#define _MUX_H_

#include <iostream>
#include <string>

#include "element.h"
#include "systemstate.h"
#include "extensions.h"

namespace sim
{
   class system;

   /* @brief element that multiplexes multiple input vectors onto 1 output vector.
    * Inputs are 2 or more input vectors with identical size. A selector input
    * defines how many inputs are allowed (e.g. 2 bit selector = 4 inputs). The
    * value of the selector states which input is passed on to the output.
    */
   class mux : public element
   {
   public:
      struct muxdata : public elementdata {
         uint32_t nselector = 0;
      };
   public:
      mux(const mux& rhs) = default;

      /* @brief Construct a multiplexer instance with a specified number of
       * input and outputs.
       * @param sys the clock system to use
       * @param n number of input bits
       * @param nselector number of selector bits
       */
      mux(const sim::system& sys, uint32_t n, uint32_t nselector) : mux(sys, "", n, nselector) {}

      /* @brief Construct a multiplexer instance with a specified number of
       * input and outputs and a name.
       * @param sys the clock system to use
       * @param name the symbolic name for this instance for reporting purposes
       * @param n number of input bits
       * @param nselector number of selector bits
       */
      mux(const sim::system& sys, const std::string& name, uint32_t n, uint32_t nselector);

      /* @brief Construct a multiplexer instance with a selector and a specified width.
       * @param selector the selector vector to use.
       * @param n te width of the multiplexer
       */
      mux(const vector& selector, uint32_t n) : mux("", selector, n) {}

      /* @brief Construct a named multiplexer instance with a selector and a specified width.
       * @param name the symbolic name for this instance for reporting purposes
       * @param selector the selector vector to use.
       * @param n te width of the multiplexer
       */
      mux(const std::string& name, const vector& selector, uint32_t n);

      mux(const wire& selector, const vector& input0, const vector& input1) : mux("", selector, { input0, input1 }) {}
      mux(const std::string& name, const wire& selector, const vector& input0, const vector& input1) : mux(name, selector, { input0, input1 }) {}
      mux(const vector& selector, const vector& input0, const vector& input1) : mux("", selector, { input0, input1 }) {}
      mux(const std::string& name, const vector& selector, const vector& input0, const vector& input1) : mux(name, selector, { input0, input1 }) {}
      mux(const vector& selector, const vector& input0, const vector& input1, const vector& input2) : mux("", selector, { input0, input1, input2 }) {}
      mux(const std::string& name, const vector& selector, const vector& input0, const vector& input1, const vector& input2) : mux(name, selector, { input0, input1, input2 }) {}
      mux(const vector& selector, const vector& input0, const vector& input1, const vector& input2, const vector& input3) : mux("", selector, { input0, input1, input2,input3 }) {}
      mux(const std::string& name, const vector& selector, const vector& input0, const vector& input1, const vector& input2, const vector& input3) : mux(name, selector, { input0, input1, input2,input3 }) {}
      mux(const wire& selector, std::initializer_list<vector>& inputs) : mux("", vector(selector), inputs) {}
      mux(const std::string& name, const wire& selector, std::initializer_list<vector>& inputs) : mux(name, vector(selector), inputs) {}
      mux(const vector& selector, const std::initializer_list<vector>& inputs) : mux("", selector, inputs) {}
      mux(const std::string& name, const vector& selector, const std::initializer_list<vector>& inputs);

      /* @brief Connect all input vectors to the multiplexer.
       * if inputs contains too many vector an exception is raised, if there
       * are too few, the remainder is undefined.
       * @param inputs the input vectors to connect to this mux.
       * @return this
       */
      mux& setin(std::initializer_list<vector> inputs);

      /* @brief Connect an input vector to 1 multiplexer input
       * @param idx the multiplexer input to assign
       * @param inputs the input vector to connect to this input.
       * @return this
       */
      mux& setin(uint32_t idx, const vector& inputs);

      /* @brief Retrieve the vector connected to a multiplexer input.
       * @param idx the multiplexer input to retrieve
       * @return the connected input vector.
       */
      vector getin(uint32_t idx) const;

      /* @brief Set the selector vector to us
       * @param selector the vector used for input selection
       * @return this
       */
      mux& setselector(const vector& selector);

      /* @brief Set the selector vector to us
       * @param selector the vector used for input selection
       * @return this
       */
      vector selector() const { return _getinputvector(0, getelementdata<muxdata>()->nselector); }

      /* @return The output vector of this multiplexer. */
      vector q() const { return _getoutputvector(0, getnoutputs()); }

      /* @brief cast-way to get the output of this mux */
      operator vector() const { return q(); }

      /* @returns the size of the mux */
      std::uint32_t size() const { return getnoutputs(); }

      /* @param idx 0-based index of the output
       * @returns the wire representing the selected outout of this mux
       */
      wire operator[](int idx) const { return _getoutput(idx); }

      VECTOR_EXTENSIONS_DECL();

   private:
      std::function<void(systemstate*, elementstate*)> process() override;
      std::function<gencdata(genclass, const sim::elementstate*)> generateC() const;
      std::uint32_t getMuxWidth(const std::initializer_list<vector>& inputs);
   };
}

inline sim::mux::mux(const sim::system& sys, const std::string& name, uint32_t n, uint32_t nselector)
   : element(sys.state(), name, 1, nselector + (n << nselector), n, "mux", process(), generateC())
{
   auto data = new muxdata();
   data->nselector = nselector;
   setelementdata(data);
}

inline sim::mux::mux(const std::string& name, const vector& selector, uint32_t n)
   : element(selector.system().state(), name, 1, (selector.size() + (n << selector.size())), n, "mux", process(), generateC())
{
   auto data = new muxdata();
   data->nselector = selector.size();
   setelementdata(data);
   setselector(selector);
}

inline sim::mux::mux(const std::string& name, const vector& selector, const std::initializer_list<vector>& inputs)
   : element(selector.system().state(), name, 1, (selector.size() + getMuxWidth(inputs) * (1 << selector.size())), getMuxWidth(inputs), "mux", process(), generateC())
{
   auto data = new muxdata();
   data->nselector = selector.size();
   setelementdata(data);
   setselector(selector);
   setin(inputs);
}

inline sim::mux& sim::mux::setin(std::initializer_list<vector> inputs)
{
   auto i = 0;
   for (auto vec : inputs)
   {
      setin(i++, vec);
   }
   return *this;
}


inline sim::mux& sim::mux::setin(uint32_t idx, const vector& inputs)
{
   if (inputs.size() != getnoutputs())
      throw std::invalid_argument("input size='" + std::to_string(inputs.size()) + "' does not match excepted size='" + std::to_string(getnoutputs()) + "'");
   auto data = getelementdata<muxdata>();
   for (auto i = 0u; i < getnoutputs(); ++i)
   {
      _setinput(data->nselector + idx * getnoutputs() + i, inputs[i]);
   }
   return *this;
}

inline sim::vector sim::mux::getin(uint32_t idx) const
{
   auto data = getelementdata<muxdata>();
   return _getinputvector(data->nselector + idx * getnoutputs(), getnoutputs());
}

inline sim::mux& sim::mux::setselector(const vector& selector)
{
   auto data = getelementdata<muxdata>();
   if (selector.size() != data->nselector)
      throw std::invalid_argument("selector size='" + std::to_string(selector.size()) + "' does not match excepted size='" + std::to_string(data->nselector) + "'");
   for (auto i = 0u; i < data->nselector; ++i)
   {
      _setinput(i, selector[i]);
   }
   return *this;
}

inline std::function<void(sim::systemstate*, sim::elementstate*)> sim::mux::process()
{
   return [](systemstate* sys, elementstate* element)
      {
         uint32_t sel = 0;
         auto data = (muxdata*)(element->data);
         for (auto i = data->nselector; i-- > 0;)
         {
            auto state = sys->getwirestate(element->inputs[i]).logicstate();
            if (state == -1)
            {
               sel = -1;
               break;
            }
            sel = (sel << 1) | state;
         }
         auto idx = data->nselector + sel * element->outputs.size();
         auto nextstable = sys->now() + element->latency + rand() % sys->fluctuation();
         for (auto i = element->outputs.size(); i-- > 0; )
         {
            auto nextstate = sel == -1 ? wirestate::undefined() : sys->getwirestate(element->inputs[idx + i]);
            auto state = sys->getwirestate(element->outputs[i]);
            if (state.logicstate() != nextstate.logicstate())
            {
               sys->setwirestate(element->outputs[i], nextstate, nextstable);
            }
         }
      };
}

inline std::function<sim::gencdata(sim::genclass, const sim::elementstate*)> sim::mux::generateC() const
{
   return [](genclass gen, const sim::elementstate* element) {
      auto selectorname = "selector" + std::to_string(element->id);
      switch (gen)
      {
      case genclass::InitCode:
      case genclass::TypeCode:
         return gencdata{};
      case genclass::Vars:
         return gencdata{ 0, "size_t " + selectorname + ";" };
      case genclass::Code:
         {
            auto data = static_cast<const mux::muxdata*>(element->data);
            std::string source = "uint32_t  inputs" + std::to_string(element->id) + "[] = {";
            for (auto i = data->nselector; i < element->inputs.size(); ++i)
            {
               if (i > data->nselector) source += ",";
               source += std::to_string(element->inputs[i]);
            }
            source += "};\n" + selectorname + " = 0;\n";
            for (auto i = data->nselector; i-- > 0; )
            {
               source += selectorname + " = (" + selectorname + " << 1) | get(" + std::to_string(element->inputs[i]) + ");\n";
            }
            for (auto i = 0u; i < element->outputs.size(); ++i)
            {
               source += "set(" + std::to_string(element->outputs[i])
                  + ", get(inputs" + std::to_string(element->id) + "[" + selectorname + " * " + std::to_string(element->outputs.size()) + " + " + std::to_string(i) + "]));\n";
            }
            return gencdata{0, source};
         }
      }
      return gencdata{};
   };
}

inline std::uint32_t sim::mux::getMuxWidth(const std::initializer_list<vector>& inputs)
{
   if (inputs.size() == 0)
      throw std::invalid_argument("inputs may not be an empty list");
   return inputs.begin()->size();
}

VECTOR_EXTENSIONS_IMPL(sim::mux);

#endif
