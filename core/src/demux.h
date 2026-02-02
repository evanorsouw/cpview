
#ifndef _DEMUX_H_
#define _DEMUX_H_

#include <iostream>
#include <string>

#include "element.h"
#include "systemstate.h"
#include "extensions.h"

namespace sim
{
   class system;

   /* @brief element that de-multiplexes a single input vector to 1 of many output
    * vectors. A selector input defines how many outputs are allowed (e.g. 2 bit selector = 4 inputs). 
    * The value of the selector states to which output the input is passed on.
    * Unselected outputs are all-low() vectors.
    */
   class demux : public element
   {
   public:
      struct muxdata : public elementdata {
         uint32_t nselector = 0;
      };
   public:
      demux(const demux& rhs) = default;

      /* @brief Construct a demultiplexer instance with a specified number of
       * input and outputs.
       * @param sys the clock system to use
       * @param n number of input bits
       * @param nselector number of selector bits
       */
      demux(const sim::system& sys, uint32_t n, uint32_t nselector) : demux(sys, "", n, nselector) {}

      /* @brief Construct a multiplexer instance with a specified number of
       * input and outputs and a name.
       * @param sys the clock system to use
       * @param name the symbolic name for this instance for reporting purposes
       * @param n number of input bits
       * @param nselector number of selector bits
       */
      demux(const sim::system& sys, const std::string& name, uint32_t n, uint32_t nselector);

      /* @brief Construct a multiplexer instance with a selector and a specified width.
       * @param selector the selector vector to use.
       * @param n te width of the multiplexer
       */
      demux(const vector& selector, uint32_t n) : demux("", selector, n) {}

      /* @brief Construct a named multiplexer instance with a selector and a specified width.
       * @param name the symbolic name for this instance for reporting purposes
       * @param selector the selector vector to use.
       * @param n te width of the multiplexer
       */
      demux(const std::string& name, const vector& selector, uint32_t n);

      /* @brief Connect the input vector.
       * @param input the input vector.
       * @return this
       */
      demux& setin(const vector &input);

      /* @brief get one of the available output vectors.
       * @param idx the output vector to return
       * @return the selected output vector.
       */
      vector operator[](uint32_t idx) { return _getoutputvector(idx * size(), size()); }

      /* @brief Set the selector vector to us
       * @param selector the vector used for input selection
       * @return this
       */
      demux& setselector(const vector& selector);

      /* @brief Set the selector vector to us
       * @param selector the vector used for input selection
       * @return this
       */
      vector selector() const { return _getinputvector(0, getelementdata<muxdata>()->nselector); }

      /* @returns the size of the mux input and outputs */
      std::uint32_t size() const { return getninputs() - getelementdata<muxdata>()->nselector; }

      /* @returns the number of outputs based on selector size (e.g. select = 3 bits then 8 outputs) */
      std::uint32_t noutputs() const { return 1u << getelementdata<muxdata>()->nselector; }

   private:
      std::function<void(systemstate*, elementstate*)> process() override;
      std::function<irdata(const sim::elementstate*)> generateC() const;
   };
}

inline sim::demux::demux(const sim::system& sys, const std::string& name, uint32_t n, uint32_t nselector)
   : element(sys.state(), name, 1, nselector + n, (n << nselector), "demux", process(), generateC())
{
   auto data = new muxdata();
   data->nselector = nselector;
   setelementdata(data);
}

inline sim::demux::demux(const std::string& name, const vector& selector,uint32_t n)
   : element(selector.system().state(), name, 1, selector.size() + n, (n << selector.size()), "demux", process(), generateC())
{
   auto data = new muxdata();
   data->nselector = selector.size();
   setelementdata(data);
   setselector(selector);
}

inline sim::demux& sim::demux::setin(const vector &inputs)
{
   if (inputs.size() != size())
      throw std::invalid_argument("input size='" + std::to_string(inputs.size()) + "' does not match excepted size='" + std::to_string(getnoutputs()) + "'");
   auto data = getelementdata<muxdata>();
   _setinputs(data->nselector, inputs);
   return *this;
}

inline sim::demux& sim::demux::setselector(const vector& selector)
{
   auto data = getelementdata<muxdata>();
   if (selector.size() != data->nselector)
      throw std::invalid_argument("selector size='" + std::to_string(selector.size()) + "' does not match excepted size='" + std::to_string(data->nselector) + "'");
   _setinputs(0, selector);
   return *this;
}

inline std::function<void(sim::systemstate*, sim::elementstate*)> sim::demux::process()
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
         auto nextstable = sys->now() + element->latency + rand() % sys->fluctuation();
         auto size = element->inputs.size() - data->nselector;
         for (auto iout = 1U << data->nselector; iout-->0;)
         {
            for (auto ibit = 0u; ibit < size; ++ibit)
            {
               auto nextstate = wirestate::undefined();
               if (sel == iout)
               {
                  nextstate = sys->getwirestate(element->inputs[data->nselector + ibit]);
               }
               else if (sel != -1)
               {
                  nextstate = wirestate::low();
               }
               auto ioutbit = iout * size + ibit;
               auto state = sys->getwirestate(element->outputs[ioutbit]);
               if (state.logicstate() != nextstate.logicstate())
               {
                  sys->setwirestate(element->outputs[ioutbit], nextstate, nextstable);
               }
            }
         }
      };
}

inline std::function<sim::irdata(const sim::elementstate*)> sim::demux::generateC() const
{
   return [](const sim::elementstate* element)
      {
         auto id = std::to_string(element->id);
         auto data = static_cast<const demux::muxdata*>(element->data);
         std::vector<uint32_t> selectorwires;
         for (auto i = 0u; i < data->nselector; i++)
         {
            selectorwires.push_back(element->inputs[i]);
         }
         auto selector = std::make_shared<codegen::getvaluenode>("selector" + id, selectorwires);

         auto size = element->inputs.size() - data->nselector;
         std::map<int, codegen::pnode> cases;
         for (auto i = 0u; i < 1llu << data->nselector; i++)
         {
            auto casenode = std::make_shared<codegen::blocknode>();
            cases[i] = casenode;
            for (auto j = 0u; j < element->outputs.size(); j++)
            {
               auto iin = j % size;
               auto isel = j / size;
               codegen::pnode value;
               if (isel == i)
               {
                  value = std::make_shared<codegen::getnode>(element->inputs[iin + data->nselector]);
               }
               else
               {
                  value = std::make_shared<codegen::constnode>(0);
               }
               casenode->add(std::make_shared<codegen::setnode>(element->outputs[j], value));
            }
         }
         auto fullswitch = std::make_shared<codegen::blocknode>(
            std::vector<codegen::pnode>({
               selector,
               std::make_shared<codegen::switchnode>("selector" + id, cases)
               }));
         return irdata().withcode(fullswitch);
      };
}


#endif
