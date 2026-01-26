
#ifndef _MEMORY_H_
#define _MEMORY_H_

#include <cstring>
#include <iostream>
#include <string>

#include "element.h"
#include "uint128.h"
#include "wallclock.h"

namespace sim
{
   class system;

   /* @brief memory object that can have at most 64 datalines and 64 address lines
    * the total amount of memory may not exceed 16Mb.
    * The memory is addressed by address lines and controlled via the normal
    * CS, OE and WE lines.
    * |CS |OE |WE | ADDR | DATA |
    * +---+---+---+------+-----------------
    * | 0 | X | X | X    | open |
    * | 1 | 1 | 1 | X    | open |
    * | 1 | 0 | 1 |<addr>|<read>| read from memory
    * | 1 | 1 | 0 |<addr>|<data>| write to memory
    * | 1 | 0 | 0 | XXXX | XXX  | undefined
    * If during read/write the address and/or data lines are undefined,
    * then the undefined bits will get random values for these bits.
    * As with real memory chips, the datalines are either input, output or floating
    * depending on the control lines.
    */
   class memory : public element
   {
   private:
      struct memorydata : public elementdata
      {
         ~memorydata() { delete bytes; }
         uint32_t addresslines;
         uint32_t wordsize;
         uint32_t bytesperword;
         uint8_t* bytes;
      };

      struct addressinfo
      {
         uint64_t address;			// the address determined best effort
         uint64_t undefinedmask;		// the mask representing undefined address bits
      };

   public:
      memory(const memory& rhs) = default;
      memory(sim::system sys, uint32_t addresslines, uint32_t wordsize) : memory(sys, "", addresslines, wordsize) {}
      memory(sim::system sys, std::string name, uint32_t addresslines, uint32_t wordsize) : memory(name, addresslines, wordsize, sys.undefined(), sys.undefined(), sys.undefined()) {}

      /* @brief construct an instance with all connections specified  without name
       * @param addresslines the number of address lines this instance has
       * @param wordsize the number of bits in each word
       * @param oe the output enable wire
       * @param we the write-enable wire
       * @param cs the chip select wire
       */
      memory(uint32_t addresslines, uint32_t wordsize, const wire oe, const wire we, const wire cs) : memory("", addresslines, wordsize, oe, we, cs) {}

      /* @brief construct an instance with all connections specified with name
       * @param name the symbolic name for this instance for diagnostic purposes.
       * @param addresslines the number of address lines this instance has
       * @param wordsize the number of bits in each word
       * @param oe the output enable wire
       * @param we the write-enable wire
       * @param cs the chip select wire
       */
      memory(std::string name, uint32_t addresslines, uint32_t wordsize, const wire oe, const wire we, const wire cs);

      /* @returns the number of addresslines in this iunstance */
      uint32_t addresslines() const { return getelementdata<memorydata>()->addresslines; }

      /* @returns the number of bits in the stored words */
      uint32_t wordsize() const { return getelementdata<memorydata>()->wordsize; }

      void setword(uint32_t address, uint128_t word) { setword(address, { word }); }
      void setword(uint32_t address, uint128_t w1, uint128_t w2) { setword(address, { w1,w2 }); };
      void setword(uint32_t address, uint128_t w1, uint128_t w2, uint128_t w3) { setword(address, { w1,w2,w3 }); };
      void setword(uint32_t address, uint128_t w1, uint128_t w2, uint128_t w3, uint128_t w4) { setword(address, { w1,w2,w3,w4 }); };
      void setword(uint32_t address, uint128_t w1, uint128_t w2, uint128_t w3, uint128_t w4, uint128_t w5) { setword(address, { w1,w2,w3,w4,w5 }); };
      void setword(uint32_t address, std::initializer_list<uint128_t> words);
      uint128_t getword(uint32_t address) const { return _getword(getelementdata<memorydata>(), address); }

      /* @brief connect the active-low cs wire
       * @param cs when low, memory becomes active
       */
      memory& setcs(const wire cs) { _setinput(0, cs); return *this; }

      /* @returns the wire connected to the chip select */
      wire cs() { return _getinput(0); }

      /* @brief connect the active-low oe wire
       * @param oe when low, memory goes into read mode
       */
      memory& setoe(const wire oe) { _setinput(1, oe); return *this; }

      /* @returns the wire connected to the output enable */
      wire oe() { return _getinput(1); }

      /* @brief connect the active-low we wire
       * @param we when low, memory goes into write mode
       */
      memory& setwe(const wire we) { _setinput(2, we); return *this; }

      /* @returns the wire connected to the write-enable */
      wire we() { return _getinput(2); }

      /* @brief connect a vector for the address lines */
      memory& setaddress(vector address);

      /* @brief connect a fixed address to the address lines */
      memory& setaddress(uint32_t address);

      /* @brief connect vector to the datalines, this is typically from a bus */
      memory& setdata(const vector data);

      /* @brief get the data output of this memory as a vector. */
      vector q() const { return _getoutputvector(0, getnoutputs()); }

      /* @brief cast-way of getting to the data output */
      operator vector() const { return q(); }

      /* @returns the wordsize of this memory */
      std::uint32_t size() const { return getnoutputs(); }

      /* @param idx 0-based index of the data output
       * @returns the wire representing the selected outout of this memory
       */
      wire operator[](int idx) const { return _getoutput(idx); }

   private:
      std::function<void(systemstate*, const elementstate*)> process();

      static addressinfo _getaddress(memorydata* data, systemstate* sys, const elementstate* element);
      static uint128_t _getword(memorydata* data, uint64_t address);
      static void _setword(memorydata* data, uint64_t address, uint128_t word);
   };
}

inline sim::memory::memory(std::string name, uint32_t addresslines, uint32_t wordsize, const wire oe, const wire we, const wire cs)
   : element(oe.system().state(), name, 1, addresslines + wordsize + 3, wordsize, "memory", process(), generateC())
{
   if (wordsize < 1 || wordsize > 128)
      throw std::invalid_argument("memory wordsize='" + std::to_string(wordsize) + "' is out of range [1,128]");
   if (addresslines < 1 || addresslines > 64)
      throw std::invalid_argument("memory wordsize='" + std::to_string(wordsize) + "' is out of range [1,64]");
   auto data = new memorydata();
   data->addresslines = addresslines;
   data->wordsize = wordsize;
   data->bytesperword = (wordsize + 7) / 8;
   auto space = data->bytesperword * (1ll << addresslines);
   if (space > 16 * 1024 * 1024)
      throw std::runtime_error("memory exceed 16Mb");
   data->bytes = new uint8_t[space];
   memset(data->bytes, 0, space);
   setelementdata(data);
   _setinput(0, cs);
   _setinput(1, oe);
   _setinput(2, we);
}

inline void sim::memory::setword(uint32_t address, std::initializer_list<uint128_t> words)
{
   for (auto w : words)
   {
      _setword(getelementdata<memorydata>(), address++, w);
   }
}

inline std::function<void(sim::systemstate*, const sim::elementstate*)> sim::memory::process()
{
   return [](systemstate* sys, const sim::elementstate* element)
      {
         auto readstable = sys->now() + element->latency + rand() % sys->fluctuation();
         auto data = (memorydata*)element->data;
         auto cs = sys->getwirestate(element->inputs[0]);
         auto oe = sys->getwirestate(element->inputs[1]);
         auto we = sys->getwirestate(element->inputs[2]);
         auto setOpenState = true;
         if (cs.isLogicLow() && oe.isLogicLow() && we.isLogicHigh())
         {	// read
            auto addrinfo = _getaddress(data, sys, element);
            auto word = _getword(data, addrinfo.address);
            for (auto i = 0u; i < data->wordsize; i++)
            {
               auto mask = uint128_t(1) << i;
               auto bit = word & mask;
               sys->setwirestate(element->outputs[i], bit ? wirestate::high() : wirestate::low(), readstable);
            }
            setOpenState = false;
         }
         else if (cs.isLogicLow() && we.isLogicLow())
         {	// write
            auto addrinfo = _getaddress(data, sys, element);
            uint128_t word;
            for (auto i = 0u; i < data->wordsize; i++)
            {
               auto state = sys->getwirestate(element->inputs[(uint32_t)(3 + data->addresslines + i)]);
               if (state.isLogicHigh() || (state.isUndefined() && sys->randombit()))
               {
                  word |= uint128_t(1) << i;
               }
            }
            _setword(data, addrinfo.address, word);
         }
         if (setOpenState)
         {
            for (auto i = 0u; i < element->outputs.size(); i++)
            {
               sys->setwirestate(element->outputs[i], wirestate::open(), readstable);
            }
         }
      };
}

inline sim::memory::addressinfo sim::memory::_getaddress(memorydata* data, systemstate* sys, const elementstate* element)
{
   addressinfo info = { 0, 0 };
   for (uint64_t i = 0u; i < data->addresslines; i++)
   {
      auto state = sys->getwirestate(element->inputs[(uint32_t)(3 + i)]);
      if (state.isLogicUndefined())
      {
         info.undefinedmask |= 1ull << i;
         if (sys->randombit())
         {
            info.address |= 1ull << i;
         }
      }
      else if (state.isLogicHigh())
      {
         info.address |= 1ull << i;
      }
   }
   return info;
}

inline sim::uint128_t sim::memory::_getword(memorydata* data, uint64_t address)
{
   auto maxaddress = 1 << data->addresslines;
   address = address % maxaddress;
   address *= data->bytesperword;

   uint128_t word = 0;
   for (auto i = 0u; i < data->bytesperword; i++)
   {
      word = word << 8;
      word = word | data->bytes[address + i];
   }
   auto mask = ~(uint128_t(-1) << data->wordsize);
   return word & mask;
}

inline void sim::memory::_setword(memorydata* data, uint64_t address, uint128_t word)
{
   auto maxaddress = 1 << data->addresslines;
   address = address % maxaddress;
   address *= data->bytesperword;

   for (int i = data->bytesperword; i-- > 0;)
   {
      data->bytes[address + i] = (uint8_t)(word & (uint128_t)0xFF);
      word >>= 8;
   }
}

inline sim::memory& sim::memory::setaddress(vector address)
{
   if (address.size() != addresslines())
      throw std::invalid_argument("address vector size='" + std::to_string(address.size()) + "' does not match addresslines='" + std::to_string(addresslines()) + "'");

   for (auto i = 0u; i < address.size(); ++i)
   {
      _setinput(3 + i, address[i]);
   }
   return *this;
}

inline sim::memory& sim::memory::setaddress(uint32_t address)
{
   auto data = getelementdata<memorydata>();
   for (auto i = 0u; i < data->addresslines; ++i)
   {
      _setinput(3 + i, address & (1u << i) ? high() : low());
   }
   return *this;
}

inline sim::memory& sim::memory::setdata(vector word)
{
   auto data = getelementdata<memorydata>();
   if (word.size() != data->wordsize)
      throw std::invalid_argument("vector size='" + std::to_string(word.size()) + "' does not match wordsize='" + std::to_string(data->wordsize) + "'");

   auto sys = getsystemstate();
   for (auto i = 0u; i < data->wordsize; ++i)
   {
      _setinput(3 + data->addresslines + i, word[i]);
   }
   return *this;
}

#endif
