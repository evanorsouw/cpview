
#ifndef _UCODE_CPU_H_
#define _UCODE_CPU_H_

#include "ucode.h"

namespace cpview
{

ucode ucode_reset();
ucode ucode_irq();
ucode ucode_see();
ucode ucode_cle();
ucode ucode_nop();
ucode ucode_rti();
ucode ucode_mov_sp_immediate();

}

#endif
