
#include "addressingmode.h"

using namespace assemble;

addressingMode addressingMode::Implied(1);
addressingMode addressingMode::Literal(2);
addressingMode addressingMode::Address(3);
addressingMode addressingMode::PCRelative(2);

