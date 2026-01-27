
#ifndef _GENCDATA_H_
#define _GENCDATA_H_

#include <string>

namespace sim
{
   enum class genclass 
   {
      TypeCode,      // type specific reusable code, is added at top level
      Vars,          // per element variable definitions, is added at top level
      InitCode,      // per element code to run once at start, is added to the ds_init() function
      Code,          // per element specific code, is added to the ds_step() function
   };

   struct gencdata 
   {
      int clockid = 0;      // when not 0, then this is the conditional clock signal
      std::string source;   // the C source code for this element
   };
}

#endif
