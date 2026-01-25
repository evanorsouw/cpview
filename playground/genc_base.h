
#ifndef _GENC_BASE_H_
#define _GENC_BASE_H_

#include <cstdint>

#define OLD2MSK    0xC0
#define CUR2MSK	   0x30
#define LOGIC2     0x20
#define CUR2TMSK   0xA0
#define CUR2RISE   0x20
#define CUR2FALL   0x80
#define OLD1MSK    0x0C
#define CUR1MSK	   0x03
#define LOGIC1     0x02
#define CUR1TMSK   0x0A
#define CUR1RISE   0x02
#define CUR1FALL   0x08

#define LOG0       0b01
#define LOG1       0b10
#define LOGX       0b11
#define LOG_       0b00

uint8_t* wires1;
uint8_t* wires2;
uint8_t* wiresnow = wires1;
uint8_t* wiresnxt = wires2;

bool stable;

inline bool getwire(uint16_t idx)
{
   auto wires = wiresnow[idx / 2];
   return (idx & 1) ? (wires & 0x20) : (wires & 0x02);
}

inline bool isrising(uint16_t idx)
{
   auto wires = wiresnow[idx / 2];
   return (idx & 1) ? ((wires & 0xA0) == 0x20) : ((wires & 0x0A) == 0x02);
}

inline bool isfalling(uint16_t idx)
{
   auto wires = wiresnow[idx / 2];
   return (idx & 1) ? ((wires & 0xA0) == 0x80) : ((wires & 0x0A) == 0x08);
}

inline void set(uint8_t *wirestore, uint16_t idx, bool state)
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

inline void set(uint16_t idx, bool state)
{
   return set(wiresnxt, idx, state);
}

inline void set(uint16_t idx, uint8_t state)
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

inline void jkff(uint16_t clk, uint16_t j, uint16_t k, uint16_t q, uint16_t nq)
{
   if (!isrising(clk))
      return;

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

inline void land(uint16_t in1, uint16_t in2, uint16_t out)
{
   auto sin1 = get(in1);
   auto sin2 = get(in2);
   set(out, (bool)(sin1 & sin2));
}

#define WLOW     0
#define WHIGH    1
#define WCLK     2
#define WF1_Q    3
#define WF1_NQ   4
#define WF2_Q    5
#define WF2_NQ   6
#define WF3_Q    7
#define WF3_NQ   8
#define WF4_Q    9
#define WF4_NQ   10
#define WAND1    11
#define WAND2    12

std::function<bool()> clk_getter;

void init(std::function<bool()> clock_getter)
{
   clk_getter = clock_getter;
   now = wires1;
   nxt = wires2;
   memset(wires1, 0, sizeof(wires1));
   set(now, 0, false);
   set(now,1, true);
}

void step()
{
   do
   {
      stable = true;
      for (auto i = 0u; i < NWIRES / 2; ++i)
      {
	 auto cur = now[i] & (CUR1MSK | CUR2MSK);
	 nxt[i] = (cur << 2) | cur;
      }
      set(WCLK, clk_getter());
      std::cout << "0x" << std::hex << (int)(now[WCLK / 2] & 0x0F);

      jkff(WCLK, WHIGH, WHIGH, WF1_Q, WF1_NQ);
      jkff(WCLK, WF1_Q, WF1_Q, WF2_Q, WF2_NQ);
      jkff(WCLK, WAND1, WAND1, WF3_Q, WF3_NQ);
      jkff(WCLK, WAND2, WAND2, WF4_Q, WF4_NQ);
      land(WF1_Q, WF2_Q, WAND1);
      land(WAND1, WF3_Q, WAND2);

      std::cout << " " << get(WF4_Q) << get(WF3_Q) << get(WF2_Q) << get(WF1_Q) << "\n";
      now = nxt;
      nxt = (nxt == wires1) ? wires2 : wires1;
   }
   while (!stable);
}









/*
-------------------------------------------
loop
  logic(set1) => set2
  logic(set2) => set1
logic must assure that all values are updated

-------------------------------------------
logic
00 => 0 (open driver output, when combined interpreted as low 01)
01 => 0
10 => 1
11 => 1(short, only possible when combining 2 drivers - when combined interpreted as high 10)

- and -
01 & xx => 01
10 & 00 => 10 & 01 => 01
10 & 10 => 10
10 & 11 => 10 & 10 => 10

- or -
01 | 00 => 01 | 01 => 01
01 | 01 => 01
01 | 11 => 01 | 10 => 10
10 | xx => 10 | 10 => 10

- xor -
01 ^ 00 => 01 ^ 01 => 01
01 ^ 01 => 01
01 ^ 10 => 10
01 ^ 11 => 01 ^ 10 => 10
10 ^ 10 => 01
11 ^ 11 => 10 ^ 10 => 01

bitstore => 4 bits per wire
bit3  => previous logic value
bit2  => current logic value
bit10 => current bit state

*/