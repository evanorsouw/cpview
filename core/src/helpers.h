#ifndef _HELPERS_H_
#define _HELPERS_H_

#include "uint128.h"

namespace sim
{
   inline std::string typeforsize(size_t size, size_t minsize)
   {
      if (size <= 8 && minsize <= 8)
         return "uint8_t";
      if (size <= 16 && minsize <= 16)
         return "uint16_t";
      if (size <= 32 && minsize <= 32)
         return "uint32_t";
      if (size <= 64 && minsize <= 64)
         return "uint64_t";
      return "uint128_t";
   }
};

#endif
