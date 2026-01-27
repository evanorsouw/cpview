
#ifndef _GENCDATA_H_
#define _GENCDATA_H_

#include <memory>
#include <string>

namespace sim
{
   namespace codegen { struct Stmt; }

   enum class genclass
   {
      TypeCode,      // type specific reusable code, is added at top level
      Vars,          // per element variable definitions, is added at top level
      InitCode,      // per element code to run once at start, is added to the ds_init() function
      Code,          // per element specific code, is added to the ds_step() function
   };

   struct gencdata
   {
      int clockid = 0;                            // when not 0, then this is the conditional clock signal
      std::string source;                         // legacy: C source code string
      std::shared_ptr<codegen::Stmt> ir;          // IR representation (preferred)

      // Legacy constructor for string-based code
      gencdata() = default;
      gencdata(int clk, const std::string& src) : clockid(clk), source(src) {}

      // IR-based constructor
      gencdata(int clk, std::shared_ptr<codegen::Stmt> stmt) : clockid(clk), ir(stmt) {}
   };
}

#endif
