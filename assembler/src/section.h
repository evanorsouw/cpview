
#ifndef _SECTION_H_
#define _SECTION_H_

#include <cstdint>
#include <vector>
#include <climits>

namespace assembler
{
   /* @brief class representing a contiguous chunk on data in a 64K addresspace */
   class Section
   {
   private:
      uint64_t _offset;
      uint64_t _maxaddr;
      std::vector<uint8_t> _data;

   public:
      /* @brief construct a section that contains the data from a specific address onward. 
       * @param offset the base address of tis section
       */
      Section(uint64_t offset, uint64_t maxaddress = std::numeric_limits<uint64_t>::max()) 
         : _offset(offset), _maxaddr(maxaddress) {}

      /* @brief add a byte to the section
       * @param b the byte to add
       * @return true if there is room left, false otherwise.
       */
      bool add(uint8_t b)
      {
         if (_offset + _data.size() >= _maxaddr)
            return false;
         _data.push_back(b);
         return true;
      }

      /* @returns the offset where this section starts */
      uint64_t offset() const { return _offset; }

      /* @returns the data placed at offset */
      const std::vector<uint8_t>& data() const { return _data; }

      /* @returns the next free addres in this section */
      uint64_t address() const { return _offset + _data.size(); }
   };

}

#endif
