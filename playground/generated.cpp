
#include <cstdint>
#include <string>

uint8_t wires1[11];
uint8_t wires2[11];
uint8_t* wiresnow = wires1;
uint8_t* wiresnxt = wires2;
static bool stable;

static inline int get(uint16_t idx)
{
   return (wiresnow[idx / 4] >> ((idx & 3) * 2)) & 0b01;
}

static inline int isrising(uint16_t idx)
{
   return ((wiresnow[idx / 4] >> ((idx & 3) * 2)) & 0b11) == 0b01;
}

static inline int isfalling(uint16_t idx)
{
   return ((wiresnow[idx / 4] >> ((idx & 3) * 2)) & 0b11) == 0b10;
}

static inline void set(uint8_t *wirestore, uint16_t idx, int state)
{
   state = state ? 1 : 0;
   if (get(idx) != state)
   {
      stable = false;
      auto wnow = wirestore[idx / 4];
      wnow &= ~(0x3 << ((idx & 3) * 2));
      wnow |= (state << ((idx &3) * 2));
      wirestore[idx / 4] = wnow;
   }
}

static inline void set(uint16_t idx, int state)
{
   return set(wiresnxt, idx, state);
}


static void ds_step()
{
   // demux (unnamed0003)
   uint32_t selector3 = 0b00;
   if (get(5)) selector3 |= 0b10;
   if (get(4)) selector3 |= 0b01;
   switch (selector3)
   {
   case 0:
      set(6,1);
      set(7,0);
      set(8,0);
      set(9,1);
      set(10,0);
      set(11,0);
      set(12,0);
      set(13,0);
      set(14,0);
      set(15,0);
      set(16,0);
      set(17,0);
      set(18,0);
      set(19,0);
      set(20,0);
      set(21,0);
      break;
   case 1:
      set(6,0);
      set(7,0);
      set(8,0);
      set(9,0);
      set(10,1);
      set(11,0);
      set(12,0);
      set(13,1);
      set(14,0);
      set(15,0);
      set(16,0);
      set(17,0);
      set(18,0);
      set(19,0);
      set(20,0);
      set(21,0);
      break;
   case 2:
      set(6,0);
      set(7,0);
      set(8,0);
      set(9,0);
      set(10,0);
      set(11,0);
      set(12,0);
      set(13,0);
      set(14,1);
      set(15,0);
      set(16,0);
      set(17,1);
      set(18,0);
      set(19,0);
      set(20,0);
      set(21,0);
      break;
   case 3:
      set(6,0);
      set(7,0);
      set(8,0);
      set(9,0);
      set(10,0);
      set(11,0);
      set(12,0);
      set(13,0);
      set(14,0);
      set(15,0);
      set(16,0);
      set(17,0);
      set(18,1);
      set(19,0);
      set(20,0);
      set(21,1);
      break;
   }
}

static uint32_t ds_step_till_stable()
{
   uint32_t n = 0;     
   do
   {
      stable = true;
      for (size_t i = 0; i < sizeof(wires1); ++i)
      {
         auto cur = wiresnow[i] & 0b01010101;
         wiresnxt[i] = (cur << 1) | cur;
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
   // input (unnamed0001) init
   set(wiresnow,4,1);
   // input (unnamed0002) init
   set(wiresnow,5,1);
}

uint32_t ds_get_q0()
{
   uint32_t v = 0b0000;
   if (get(9)) v |= 0b1000;
   if (get(8)) v |= 0b0100;
   if (get(7)) v |= 0b0010;
   if (get(6)) v |= 0b0001;
   return v;
}

uint32_t ds_get_q1()
{
   uint32_t v = 0b0000;
   if (get(13)) v |= 0b1000;
   if (get(12)) v |= 0b0100;
   if (get(11)) v |= 0b0010;
   if (get(10)) v |= 0b0001;
   return v;
}

uint32_t ds_get_q2()
{
   uint32_t v = 0b0000;
   if (get(17)) v |= 0b1000;
   if (get(16)) v |= 0b0100;
   if (get(15)) v |= 0b0010;
   if (get(14)) v |= 0b0001;
   return v;
}

uint32_t ds_get_q3()
{
   uint32_t v = 0b0000;
   if (get(21)) v |= 0b1000;
   if (get(20)) v |= 0b0100;
   if (get(19)) v |= 0b0010;
   if (get(18)) v |= 0b0001;
   return v;
}

uint32_t ds_get_sel()
{
   uint32_t v = 0b00;
   if (get(5)) v |= 0b10;
   if (get(4)) v |= 0b01;
   return v;
}

