
#include <string>

uint8_t wires1[7];
uint8_t wires2[7];
uint8_t* wiresnow = wires1;
uint8_t* wiresnxt = wires2;
static bool stable;

static inline int get(uint16_t idx)
{
   auto wires = wiresnow[idx / 2];
   if (idx & 1)
      return (wires & 0x20) ? 1 : 0;
   return (wires & 0x02) ? 1 : 0;
}

static inline int isrising(uint16_t idx)
{
   auto wires = wiresnow[idx / 2];
   if (idx & 1)
      return ((wires & 0xA0) == 0x20) ? 1 : 0;
   return ((wires & 0x0A) == 0x02) ? 1 : 0;
}

static inline int isfalling(uint16_t idx)
{
   auto wires = wiresnow[idx / 2];
   if (idx & 1)
      return ((wires & 0xA0) == 0x80) ? 1 : 0;
   return ((wires & 0x0A) == 0x08) ? 1 : 0;
}

static inline void set(uint8_t *wirestore, uint16_t idx, int state)
{
   uint8_t wires = wirestore[idx / 2];
   uint8_t wires2;
   if (idx & 1)
   {
      wires2 = (wires & (~0x30)) | (state ? 0x20 : 0);
   }
   else
   {
      wires2 = (wires & (~0x03)) | (state ? 0x02 : 0);
   }
   if (wires2 != wires)
   {
      stable = false;
      wirestore[idx / 2] = wires2;
   }
}

static inline void set(uint16_t idx, int state)
{
   return set(wiresnxt, idx, state);
}

static inline void setstate(uint16_t idx, uint8_t state)
{
   if (idx & 1)
   {
      wiresnxt[idx] = (wiresnxt[idx] & (~0x03)) | (state << 4);
   }
   else
   {
      wiresnxt[idx] = (wiresnxt[idx] & (~0x30)) | state;
   }
}

static inline void jkff_unclocked(uint16_t j, uint16_t k, uint16_t q, uint16_t nq)
{
   auto s = get(q);
   if (get(j))
   {
      if (get(k))
      {
         set(q, !s);
         set(nq, s);
      }
      else
      {
         set(q, true);
         set(nq, false);
      }
   }
   else if (get(k))
   {
      set(q, false);
      set(nq, true);
   }
}

static void ds_step()
{
   set(8,get(4)&get(6));
   set(11,get(8)&get(9));
   if (isrising(3))
   {
      jkff_unclocked(1,1,4,5);
      jkff_unclocked(4,4,6,7);
      jkff_unclocked(8,8,9,10);
      jkff_unclocked(11,11,12,13);
   }
}

static uint32_t ds_step_till_stable()
{
   uint32_t n = 0;     
   do
   {
      stable = true;
      for (auto i = sizeof(wires1); i-- > 0; )
      {
         auto cur = wiresnow[i] & 0x33;
         wiresnxt[i] = (cur << 2) | cur;
      }
      ds_step();
      auto tmp = wiresnow;
      wiresnow = wiresnxt;
      wiresnxt = tmp;
      n++;
   } 
   while (!stable);
   return n;  
}

uint32_t ds_clock()
{
   set(wiresnow, 3, 0);
   auto n = ds_step_till_stable();
   set(wiresnow, 3, 1);
   n += ds_step_till_stable();
   return n;
}

void ds_init()
{
   wiresnow = wires1;
   wiresnxt = wires2;
   memset(wires1, 0, sizeof(wires1));
   set(wiresnow, 0, 0);
   set(wiresnow, 1, 1);
}

