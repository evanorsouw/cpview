
#ifndef _TESTHELPER_H_
#define _TESTHELPER_H_

#include <string>
#include <vector>

#include "wirestate.h"
#include "system.h"
#include "vector.h"

namespace sim {

   std::vector<wirestate> stringToWirestate(std::string states, bool invert = false);

   std::string wirestateToString(std::vector<wirestate> wirestates, bool invert = false);

   vector stringToVector(sim::system sys, std::string wireStates);

   std::string vectorToString(sim::vector v);

}

#endif
