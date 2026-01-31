
#ifndef _IRDATA_H_
#define _IRDATA_H_

#include <memory>
#include <string>
#include "codegen.h"

namespace sim
{
   struct irdata
   {
      int clockid = 0;            // when not 0, then this is the conditional clock signal
      codegen::pnode vars;        // IR representation of variable definitions
      codegen::pnode init;        // IR representation of initialization code
      codegen::pnode code;        // IR representation of runtime code

      irdata() = default;
      irdata &clk(int clk) { clockid = clk; return *this; }
      irdata &withcode(codegen::pnode code) { this->code = code; return *this; }
      irdata &withvars(codegen::pnode vars) { this->vars = vars; return *this; }
      irdata &withinitcode(codegen::pnode init) { this->init = init; return *this; }
   };
}

#endif
