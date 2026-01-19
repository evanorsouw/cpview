
#ifndef _OUTPUTTYPE_H_
#define _OUTPUTTYPE_H_

namespace sim
{
   enum class outputtype
   {
      /* @brief Both high and low states are active dominant */
      PushPull,
      /* @brief Low state is active dominant. High state is passive meaning that an active low will override it. */
      PullUp,
      /* @brief High state is active dominant. Low state is passive meaning that an active high will override it. */
      PullDown
   };
}

#endif

