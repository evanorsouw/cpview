
#ifndef _UCODE_CPU_H_
#define _UCODE_CPU_H_

#include "ucode.h"

namespace cpview
{

ucode ucode_reset();
ucode ucode_irq();
ucode ucode_nop();
ucode ucode_rti();

}

#endif
