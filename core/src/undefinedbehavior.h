
#ifndef _UNDEFINEDBEHAVIOR_H_
#define _UNDEFINEDBEHAVIOR_H_

namespace sim
{
   enum class undefinedbehavior
   {
      /* @brief an undefined input get random low/high state each time it is queried. */
      random,
      /* @brief an undefined input gets low state. */
      low,
      /* @brief throw exception when an undefined input is used. */
      exception
   };
}

#endif

