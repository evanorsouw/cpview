
#include <cstdint>
#include <string>

uint8_t wires1[353];
uint8_t wires2[353];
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

static inline uint64_t mem_read(uint8_t* mem, uint32_t addr, int bytesperword)
{
   uint64_t word = 0;
   for (int i = 0; i < bytesperword; i++)
      word = (word << 8) | mem[addr + i];
   return word;
}

static inline void mem_write(uint8_t* mem, uint64_t addr, uint64_t word, int bytesperword)
{
   for (int i = bytesperword; i-- > 0; )
   {
      mem[addr + i] = word & 0xFF;
      word >>= 8;
   }
}

static inline void mem_output(uint64_t word, int wordsize, uint16_t* outputs)
{
   for (int i = 0; i < wordsize; i++)
      set(outputs[i], (word >> i) & 1);
}

uint64_t a;
uint64_t b;
uint64_t sum;
uint64_t c;
int sign;
int overflow;

size_t selector8;
static uint8_t mem13[512];
static uint8_t mem14[8192];
size_t selector22;
size_t selector23;
size_t selector31;
size_t selector37;
size_t selector38;
size_t selector39;
size_t selector40;
size_t selector41;
size_t selector42;
size_t selector43;
size_t selector44;
size_t selector45;
size_t selector46;
size_t selector107;
size_t selector108;
size_t selector109;
size_t selector156;
size_t selector162;
size_t selector184;
size_t selector191;
size_t selector192;
size_t selector194;
size_t selector196;
size_t selector197;
static uint8_t mem201[65536];

static void ds_step()
{
   // vectorconnector (unnamed0006)
   set(6,get(111));
   set(7,get(112));
   set(8,get(113));
   set(9,get(114));
   set(10,get(115));
   set(11,get(116));
   set(12,get(117));
   set(13,get(118));
   // vectorconnector (unnamed0007)
   set(14,get(71));
   set(15,get(72));
   set(16,get(73));
   set(17,get(74));
   // mux (unnamed0008)
   uint32_t  inputs8[] = {0,6,19,7,20,8,21,8,22,8,2,2,2,2,2,2};
   selector8 = 0;
   selector8 = (selector8 << 1) | get(17);
   selector8 = (selector8 << 1) | get(16);
   selector8 = (selector8 << 1) | get(15);
   selector8 = (selector8 << 1) | get(14);
   set(18, get(inputs8[selector8 * 1 + 0]));
   // not (unnamed0009)
   set(19,(1-get(6)));
   // not (unnamed0010)
   set(20,(1-get(7)));
   // not (unnamed0011)
   set(21,(1-get(8)));
   // not (unnamed0012)
   set(22,(1-get(8)));
   // memory (UCODEADDRSTORE)
   static uint16_t mem13_out[] = {23,24,25,26,27,28,29,30,31,32};
   {
      uint32_t addr = 0;
      addr = (addr << 1) | get(110);
      addr = (addr << 1) | get(109);
      addr = (addr << 1) | get(108);
      addr = (addr << 1) | get(107);
      addr = (addr << 1) | get(106);
      addr = (addr << 1) | get(105);
      addr = (addr << 1) | get(104);
      addr = (addr << 1) | get(103);
      addr *= 2;
      if (!get(0) && !get(0) && get(1))
      {
         mem_output(mem_read(mem13, addr, 2), 10, mem13_out);
      }
      else if (!get(0) && !get(1))
      {
         uint64_t word = 0;
         word = (word << 1) | get(2);
         word = (word << 1) | get(2);
         word = (word << 1) | get(2);
         word = (word << 1) | get(2);
         word = (word << 1) | get(2);
         word = (word << 1) | get(2);
         word = (word << 1) | get(2);
         word = (word << 1) | get(2);
         word = (word << 1) | get(2);
         word = (word << 1) | get(2);
         mem_write(mem13, addr, word, 2);
      }
   }
   // memory (UCODESTORE)
   static uint16_t mem14_out[] = {33,34,35,36,37,38,39,40,41,42,43,44,45,46,47,48,49,50,51,52,53,54,55,56,57,58,59,60,61,62,63,64,65,66,67,68,69,70,71,72,73,74,75,76,77,78,79,80,81,82,83,84,85,86,87,88,89,90,91,92};
   {
      uint32_t addr = 0;
      addr = (addr << 1) | get(102);
      addr = (addr << 1) | get(101);
      addr = (addr << 1) | get(100);
      addr = (addr << 1) | get(99);
      addr = (addr << 1) | get(98);
      addr = (addr << 1) | get(97);
      addr = (addr << 1) | get(96);
      addr = (addr << 1) | get(95);
      addr = (addr << 1) | get(94);
      addr = (addr << 1) | get(93);
      addr *= 8;
      if (!get(0) && !get(0) && get(1))
      {
         mem_output(mem_read(mem14, addr, 8), 60, mem14_out);
      }
      else if (!get(0) && !get(1))
      {
         uint64_t word = 0;
         word = (word << 1) | get(2);
         word = (word << 1) | get(2);
         word = (word << 1) | get(2);
         word = (word << 1) | get(2);
         word = (word << 1) | get(2);
         word = (word << 1) | get(2);
         word = (word << 1) | get(2);
         word = (word << 1) | get(2);
         word = (word << 1) | get(2);
         word = (word << 1) | get(2);
         word = (word << 1) | get(2);
         word = (word << 1) | get(2);
         word = (word << 1) | get(2);
         word = (word << 1) | get(2);
         word = (word << 1) | get(2);
         word = (word << 1) | get(2);
         word = (word << 1) | get(2);
         word = (word << 1) | get(2);
         word = (word << 1) | get(2);
         word = (word << 1) | get(2);
         word = (word << 1) | get(2);
         word = (word << 1) | get(2);
         word = (word << 1) | get(2);
         word = (word << 1) | get(2);
         word = (word << 1) | get(2);
         word = (word << 1) | get(2);
         word = (word << 1) | get(2);
         word = (word << 1) | get(2);
         word = (word << 1) | get(2);
         word = (word << 1) | get(2);
         word = (word << 1) | get(2);
         word = (word << 1) | get(2);
         word = (word << 1) | get(2);
         word = (word << 1) | get(2);
         word = (word << 1) | get(2);
         word = (word << 1) | get(2);
         word = (word << 1) | get(2);
         word = (word << 1) | get(2);
         word = (word << 1) | get(2);
         word = (word << 1) | get(2);
         word = (word << 1) | get(2);
         word = (word << 1) | get(2);
         word = (word << 1) | get(2);
         word = (word << 1) | get(2);
         word = (word << 1) | get(2);
         word = (word << 1) | get(2);
         word = (word << 1) | get(2);
         word = (word << 1) | get(2);
         word = (word << 1) | get(2);
         word = (word << 1) | get(2);
         word = (word << 1) | get(2);
         word = (word << 1) | get(2);
         word = (word << 1) | get(2);
         word = (word << 1) | get(2);
         word = (word << 1) | get(2);
         word = (word << 1) | get(2);
         word = (word << 1) | get(2);
         word = (word << 1) | get(2);
         word = (word << 1) | get(2);
         word = (word << 1) | get(2);
         mem_write(mem14, addr, word, 8);
      }
   }
   // vectorconnector (unnamed0016)
   set(103,get(166));
   set(104,get(167));
   set(105,get(168));
   set(106,get(169));
   set(107,get(170));
   set(108,get(171));
   set(109,get(172));
   set(110,get(173));
   // vectorconnector (unnamed0017)
   set(111,get(583));
   set(112,get(558));
   set(113,get(564));
   set(114,get(570));
   set(115,get(585));
   set(116,get(549));
   set(117,get(0));
   set(118,get(0));
   // wireconnector (unnamed0018)
   set(119,get(4));
   // wireconnector (unnamed0019)
   set(120,get(3));
   // wireconnector (unnamed0020)
   set(121,get(5));
   // wireconnector (unnamed0021)
   set(122,get(141));
   // mux (ADDRMUX)
   uint32_t  inputs22[] = {154,155,156,157,158,159,160,161,162,163,23,24,25,26,27,28,29,30,31,32,144,145,146,147,148,149,150,151,152,153,2,2,2,2,2,2,2,2,2,2};
   selector22 = 0;
   selector22 = (selector22 << 1) | get(141);
   selector22 = (selector22 << 1) | get(143);
   set(123, get(inputs22[selector22 * 10 + 0]));
   set(124, get(inputs22[selector22 * 10 + 1]));
   set(125, get(inputs22[selector22 * 10 + 2]));
   set(126, get(inputs22[selector22 * 10 + 3]));
   set(127, get(inputs22[selector22 * 10 + 4]));
   set(128, get(inputs22[selector22 * 10 + 5]));
   set(129, get(inputs22[selector22 * 10 + 6]));
   set(130, get(inputs22[selector22 * 10 + 7]));
   set(131, get(inputs22[selector22 * 10 + 8]));
   set(132, get(inputs22[selector22 * 10 + 9]));
   // mux (JMPMUX)
   uint32_t  inputs23[] = {1,0,0,0,67,68,69,70};
   selector23 = 0;
   selector23 = (selector23 << 1) | get(18);
   set(133, get(inputs23[selector23 * 4 + 0]));
   set(134, get(inputs23[selector23 * 4 + 1]));
   set(135, get(inputs23[selector23 * 4 + 2]));
   set(136, get(inputs23[selector23 * 4 + 3]));
   // not (unnamed0024)
   set(137,(1-get(121)));
   // and (unnamed0025)
   set(138,(get(116)&get(137)));
   // and (unnamed0026)
   set(139,(get(138)&get(75)));
   // not (unnamed0027)
   set(140,(1-get(119)));
   // or (unnamed0028)
   set(141,(get(140)|get(139)));
   // not (unnamed0029)
   set(142,(1-get(141)));
   // and (unnamed0030)
   set(143,(get(75)&get(142)));
   // mux (HWVECTORMUX)
   uint32_t  inputs31[] = {0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0};
   selector31 = 0;
   selector31 = (selector31 << 1) | get(119);
   set(144, get(inputs31[selector31 * 10 + 0]));
   set(145, get(inputs31[selector31 * 10 + 1]));
   set(146, get(inputs31[selector31 * 10 + 2]));
   set(147, get(inputs31[selector31 * 10 + 3]));
   set(148, get(inputs31[selector31 * 10 + 4]));
   set(149, get(inputs31[selector31 * 10 + 5]));
   set(150, get(inputs31[selector31 * 10 + 6]));
   set(151, get(inputs31[selector31 * 10 + 7]));
   set(152, get(inputs31[selector31 * 10 + 8]));
   set(153, get(inputs31[selector31 * 10 + 9]));
   // adder (UADDR)
   a = 0;
   b = 0;
   sum = 0;
   c = get(0);
   a = (a<<1)|get(102);
   a = (a<<1)|get(101);
   a = (a<<1)|get(100);
   a = (a<<1)|get(99);
   a = (a<<1)|get(98);
   a = (a<<1)|get(97);
   a = (a<<1)|get(96);
   a = (a<<1)|get(95);
   a = (a<<1)|get(94);
   a = (a<<1)|get(93);
   b = (b<<1)|get(136);
   b = (b<<1)|get(136);
   b = (b<<1)|get(136);
   b = (b<<1)|get(136);
   b = (b<<1)|get(136);
   b = (b<<1)|get(136);
   b = (b<<1)|get(136);
   b = (b<<1)|get(135);
   b = (b<<1)|get(134);
   b = (b<<1)|get(133);
   sum = a+b+c;
   set(154,(sum&1));
   sum >>= 1;
   set(155,(sum&1));
   sum >>= 1;
   set(156,(sum&1));
   sum >>= 1;
   set(157,(sum&1));
   sum >>= 1;
   set(158,(sum&1));
   sum >>= 1;
   set(159,(sum&1));
   sum >>= 1;
   set(160,(sum&1));
   sum >>= 1;
   set(161,(sum&1));
   sum >>= 1;
   set(162,(sum&1));
   sum >>= 1;
   set(163,(sum&1));
   sum >>= 1;
   set(164,(sum&1));
   sum >>= 1;
   sign = 1<<9;
   overflow = (((a&sign)==(b&sign)) && ( (a&sign)!=(sum&sign)));
   set(165, overflow);
   // bus (databus)
   set(166,(get(696)|get(595)));
   set(167,(get(697)|get(596)));
   set(168,(get(698)|get(597)));
   set(169,(get(699)|get(598)));
   set(170,(get(700)|get(599)));
   set(171,(get(701)|get(600)));
   set(172,(get(702)|get(601)));
   set(173,(get(703)|get(602)));
   // driver (unnamed0034)
   if (get(2))
   {
      set(189,get(2));
      set(188,get(2));
      set(187,get(2));
      set(186,get(2));
      set(185,get(2));
      set(184,get(2));
      set(183,get(2));
      set(182,get(2));
      set(181,get(2));
      set(180,get(2));
      set(179,get(2));
      set(178,get(2));
      set(177,get(2));
      set(176,get(2));
      set(175,get(2));
      set(174,get(2));
   }
   else
   {
      set(189,0);
      set(188,0);
      set(187,0);
      set(186,0);
      set(185,0);
      set(184,0);
      set(183,0);
      set(182,0);
      set(181,0);
      set(180,0);
      set(179,0);
      set(178,0);
      set(177,0);
      set(176,0);
      set(175,0);
      set(174,0);
   }
   // adder (CYCLEADD)
   a = 0;
   b = 0;
   sum = 0;
   c = get(0);
   a = (a<<1)|get(205);
   a = (a<<1)|get(204);
   a = (a<<1)|get(203);
   a = (a<<1)|get(202);
   a = (a<<1)|get(201);
   a = (a<<1)|get(200);
   a = (a<<1)|get(199);
   a = (a<<1)|get(198);
   a = (a<<1)|get(197);
   a = (a<<1)|get(196);
   a = (a<<1)|get(195);
   a = (a<<1)|get(194);
   a = (a<<1)|get(193);
   a = (a<<1)|get(192);
   a = (a<<1)|get(191);
   a = (a<<1)|get(190);
   b = (b<<1)|get(0);
   b = (b<<1)|get(0);
   b = (b<<1)|get(0);
   b = (b<<1)|get(0);
   b = (b<<1)|get(0);
   b = (b<<1)|get(0);
   b = (b<<1)|get(0);
   b = (b<<1)|get(0);
   b = (b<<1)|get(0);
   b = (b<<1)|get(0);
   b = (b<<1)|get(0);
   b = (b<<1)|get(0);
   b = (b<<1)|get(0);
   b = (b<<1)|get(0);
   b = (b<<1)|get(0);
   b = (b<<1)|get(1);
   sum = a+b+c;
   set(206,(sum&1));
   sum >>= 1;
   set(207,(sum&1));
   sum >>= 1;
   set(208,(sum&1));
   sum >>= 1;
   set(209,(sum&1));
   sum >>= 1;
   set(210,(sum&1));
   sum >>= 1;
   set(211,(sum&1));
   sum >>= 1;
   set(212,(sum&1));
   sum >>= 1;
   set(213,(sum&1));
   sum >>= 1;
   set(214,(sum&1));
   sum >>= 1;
   set(215,(sum&1));
   sum >>= 1;
   set(216,(sum&1));
   sum >>= 1;
   set(217,(sum&1));
   sum >>= 1;
   set(218,(sum&1));
   sum >>= 1;
   set(219,(sum&1));
   sum >>= 1;
   set(220,(sum&1));
   sum >>= 1;
   set(221,(sum&1));
   sum >>= 1;
   set(222,(sum&1));
   sum >>= 1;
   sign = 1<<15;
   overflow = (((a&sign)==(b&sign)) && ( (a&sign)!=(sum&sign)));
   set(223, overflow);
   // mux (CYCLEMUX)
   uint32_t  inputs37[] = {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,206,207,208,209,210,211,212,213,214,215,216,217,218,219,220,221};
   selector37 = 0;
   selector37 = (selector37 << 1) | get(119);
   set(224, get(inputs37[selector37 * 16 + 0]));
   set(225, get(inputs37[selector37 * 16 + 1]));
   set(226, get(inputs37[selector37 * 16 + 2]));
   set(227, get(inputs37[selector37 * 16 + 3]));
   set(228, get(inputs37[selector37 * 16 + 4]));
   set(229, get(inputs37[selector37 * 16 + 5]));
   set(230, get(inputs37[selector37 * 16 + 6]));
   set(231, get(inputs37[selector37 * 16 + 7]));
   set(232, get(inputs37[selector37 * 16 + 8]));
   set(233, get(inputs37[selector37 * 16 + 9]));
   set(234, get(inputs37[selector37 * 16 + 10]));
   set(235, get(inputs37[selector37 * 16 + 11]));
   set(236, get(inputs37[selector37 * 16 + 12]));
   set(237, get(inputs37[selector37 * 16 + 13]));
   set(238, get(inputs37[selector37 * 16 + 14]));
   set(239, get(inputs37[selector37 * 16 + 15]));
   // mux (MUXSRCPCH)
   uint32_t  inputs38[] = {619,620,621,622,623,624,625,626,166,167,168,169,170,171,172,173};
   selector38 = 0;
   selector38 = (selector38 << 1) | get(44);
   set(240, get(inputs38[selector38 * 8 + 0]));
   set(241, get(inputs38[selector38 * 8 + 1]));
   set(242, get(inputs38[selector38 * 8 + 2]));
   set(243, get(inputs38[selector38 * 8 + 3]));
   set(244, get(inputs38[selector38 * 8 + 4]));
   set(245, get(inputs38[selector38 * 8 + 5]));
   set(246, get(inputs38[selector38 * 8 + 6]));
   set(247, get(inputs38[selector38 * 8 + 7]));
   // mux (MUXSRCPCL)
   uint32_t  inputs39[] = {611,612,613,614,615,616,617,618,166,167,168,169,170,171,172,173};
   selector39 = 0;
   selector39 = (selector39 << 1) | get(44);
   set(248, get(inputs39[selector39 * 8 + 0]));
   set(249, get(inputs39[selector39 * 8 + 1]));
   set(250, get(inputs39[selector39 * 8 + 2]));
   set(251, get(inputs39[selector39 * 8 + 3]));
   set(252, get(inputs39[selector39 * 8 + 4]));
   set(253, get(inputs39[selector39 * 8 + 5]));
   set(254, get(inputs39[selector39 * 8 + 6]));
   set(255, get(inputs39[selector39 * 8 + 7]));
   // mux (MUXSRCSPH)
   uint32_t  inputs40[] = {619,620,621,622,623,624,625,626,166,167,168,169,170,171,172,173};
   selector40 = 0;
   selector40 = (selector40 << 1) | get(45);
   set(256, get(inputs40[selector40 * 8 + 0]));
   set(257, get(inputs40[selector40 * 8 + 1]));
   set(258, get(inputs40[selector40 * 8 + 2]));
   set(259, get(inputs40[selector40 * 8 + 3]));
   set(260, get(inputs40[selector40 * 8 + 4]));
   set(261, get(inputs40[selector40 * 8 + 5]));
   set(262, get(inputs40[selector40 * 8 + 6]));
   set(263, get(inputs40[selector40 * 8 + 7]));
   // mux (MUXSRCSPL)
   uint32_t  inputs41[] = {611,612,613,614,615,616,617,618,166,167,168,169,170,171,172,173};
   selector41 = 0;
   selector41 = (selector41 << 1) | get(45);
   set(264, get(inputs41[selector41 * 8 + 0]));
   set(265, get(inputs41[selector41 * 8 + 1]));
   set(266, get(inputs41[selector41 * 8 + 2]));
   set(267, get(inputs41[selector41 * 8 + 3]));
   set(268, get(inputs41[selector41 * 8 + 4]));
   set(269, get(inputs41[selector41 * 8 + 5]));
   set(270, get(inputs41[selector41 * 8 + 6]));
   set(271, get(inputs41[selector41 * 8 + 7]));
   // mux (MUXSRCXH)
   uint32_t  inputs42[] = {619,620,621,622,623,624,625,626,166,167,168,169,170,171,172,173,456,457,458,459,460,461,462,463,2,2,2,2,2,2,2,2};
   selector42 = 0;
   selector42 = (selector42 << 1) | get(47);
   selector42 = (selector42 << 1) | get(46);
   set(272, get(inputs42[selector42 * 8 + 0]));
   set(273, get(inputs42[selector42 * 8 + 1]));
   set(274, get(inputs42[selector42 * 8 + 2]));
   set(275, get(inputs42[selector42 * 8 + 3]));
   set(276, get(inputs42[selector42 * 8 + 4]));
   set(277, get(inputs42[selector42 * 8 + 5]));
   set(278, get(inputs42[selector42 * 8 + 6]));
   set(279, get(inputs42[selector42 * 8 + 7]));
   // mux (MUXSRCXL)
   uint32_t  inputs43[] = {611,612,613,614,615,616,617,618,166,167,168,169,170,171,172,173,456,457,458,459,460,461,462,463,2,2,2,2,2,2,2,2};
   selector43 = 0;
   selector43 = (selector43 << 1) | get(47);
   selector43 = (selector43 << 1) | get(46);
   set(280, get(inputs43[selector43 * 8 + 0]));
   set(281, get(inputs43[selector43 * 8 + 1]));
   set(282, get(inputs43[selector43 * 8 + 2]));
   set(283, get(inputs43[selector43 * 8 + 3]));
   set(284, get(inputs43[selector43 * 8 + 4]));
   set(285, get(inputs43[selector43 * 8 + 5]));
   set(286, get(inputs43[selector43 * 8 + 6]));
   set(287, get(inputs43[selector43 * 8 + 7]));
   // mux (MUXSRCAH)
   uint32_t  inputs44[] = {619,620,621,622,623,624,625,626,166,167,168,169,170,171,172,173,456,457,458,459,460,461,462,463,2,2,2,2,2,2,2,2};
   selector44 = 0;
   selector44 = (selector44 << 1) | get(49);
   selector44 = (selector44 << 1) | get(48);
   set(288, get(inputs44[selector44 * 8 + 0]));
   set(289, get(inputs44[selector44 * 8 + 1]));
   set(290, get(inputs44[selector44 * 8 + 2]));
   set(291, get(inputs44[selector44 * 8 + 3]));
   set(292, get(inputs44[selector44 * 8 + 4]));
   set(293, get(inputs44[selector44 * 8 + 5]));
   set(294, get(inputs44[selector44 * 8 + 6]));
   set(295, get(inputs44[selector44 * 8 + 7]));
   // mux (MUXSRCAL)
   uint32_t  inputs45[] = {611,612,613,614,615,616,617,618,166,167,168,169,170,171,172,173,456,457,458,459,460,461,462,463,2,2,2,2,2,2,2,2};
   selector45 = 0;
   selector45 = (selector45 << 1) | get(49);
   selector45 = (selector45 << 1) | get(48);
   set(296, get(inputs45[selector45 * 8 + 0]));
   set(297, get(inputs45[selector45 * 8 + 1]));
   set(298, get(inputs45[selector45 * 8 + 2]));
   set(299, get(inputs45[selector45 * 8 + 3]));
   set(300, get(inputs45[selector45 * 8 + 4]));
   set(301, get(inputs45[selector45 * 8 + 5]));
   set(302, get(inputs45[selector45 * 8 + 6]));
   set(303, get(inputs45[selector45 * 8 + 7]));
   // mux (MUXADDR)
   uint32_t  inputs46[] = {645,646,647,648,649,650,651,652,653,654,655,656,657,658,659,660,661,662,663,664,665,666,667,668,669,670,671,672,673,674,675,676};
   selector46 = 0;
   selector46 = (selector46 << 1) | get(50);
   set(304, get(inputs46[selector46 * 16 + 0]));
   set(305, get(inputs46[selector46 * 16 + 1]));
   set(306, get(inputs46[selector46 * 16 + 2]));
   set(307, get(inputs46[selector46 * 16 + 3]));
   set(308, get(inputs46[selector46 * 16 + 4]));
   set(309, get(inputs46[selector46 * 16 + 5]));
   set(310, get(inputs46[selector46 * 16 + 6]));
   set(311, get(inputs46[selector46 * 16 + 7]));
   set(312, get(inputs46[selector46 * 16 + 8]));
   set(313, get(inputs46[selector46 * 16 + 9]));
   set(314, get(inputs46[selector46 * 16 + 10]));
   set(315, get(inputs46[selector46 * 16 + 11]));
   set(316, get(inputs46[selector46 * 16 + 12]));
   set(317, get(inputs46[selector46 * 16 + 13]));
   set(318, get(inputs46[selector46 * 16 + 14]));
   set(319, get(inputs46[selector46 * 16 + 15]));
   // not (unnamed0047)
   set(320,(1-get(122)));
   // and (unnamed0048)
   set(321,(get(76)&get(320)));
   // not (unnamed0050)
   set(323,(1-get(120)));
   // gatedlatch (unnamed0051)
   if (get(0))
   {
      set(324,0);
   }
   else
   {
      if (get(323))
      {
         set(324,get(321));
      }
   }
   // and (unnamed0052)
   set(325,(get(324)&get(120)));
   // not (unnamed0054)
   set(334,(1-get(122)));
   // and (unnamed0055)
   set(335,(get(77)&get(334)));
   // not (unnamed0057)
   set(337,(1-get(120)));
   // gatedlatch (unnamed0058)
   if (get(0))
   {
      set(338,0);
   }
   else
   {
      if (get(337))
      {
         set(338,get(335));
      }
   }
   // and (unnamed0059)
   set(339,(get(338)&get(120)));
   // not (unnamed0062)
   set(349,(1-get(120)));
   // gatedlatch (unnamed0063)
   if (get(0))
   {
      set(350,0);
   }
   else
   {
      if (get(349))
      {
         set(350,get(78));
      }
   }
   // and (unnamed0064)
   set(351,(get(350)&get(120)));
   // not (unnamed0067)
   set(361,(1-get(120)));
   // gatedlatch (unnamed0068)
   if (get(0))
   {
      set(362,0);
   }
   else
   {
      if (get(361))
      {
         set(362,get(79));
      }
   }
   // and (unnamed0069)
   set(363,(get(362)&get(120)));
   // not (unnamed0072)
   set(373,(1-get(120)));
   // gatedlatch (unnamed0073)
   if (get(0))
   {
      set(374,0);
   }
   else
   {
      if (get(373))
      {
         set(374,get(80));
      }
   }
   // and (unnamed0074)
   set(375,(get(374)&get(120)));
   // not (unnamed0077)
   set(385,(1-get(120)));
   // gatedlatch (unnamed0078)
   if (get(0))
   {
      set(386,0);
   }
   else
   {
      if (get(385))
      {
         set(386,get(81));
      }
   }
   // and (unnamed0079)
   set(387,(get(386)&get(120)));
   // not (unnamed0082)
   set(397,(1-get(120)));
   // gatedlatch (unnamed0083)
   if (get(0))
   {
      set(398,0);
   }
   else
   {
      if (get(397))
      {
         set(398,get(82));
      }
   }
   // and (unnamed0084)
   set(399,(get(398)&get(120)));
   // not (unnamed0087)
   set(409,(1-get(120)));
   // gatedlatch (unnamed0088)
   if (get(0))
   {
      set(410,0);
   }
   else
   {
      if (get(409))
      {
         set(410,get(83));
      }
   }
   // and (unnamed0089)
   set(411,(get(410)&get(120)));
   // not (unnamed0092)
   set(421,(1-get(120)));
   // gatedlatch (unnamed0093)
   if (get(0))
   {
      set(422,0);
   }
   else
   {
      if (get(421))
      {
         set(422,get(84));
      }
   }
   // and (unnamed0094)
   set(423,(get(422)&get(120)));
   // not (unnamed0097)
   set(433,(1-get(120)));
   // gatedlatch (unnamed0098)
   if (get(0))
   {
      set(434,0);
   }
   else
   {
      if (get(433))
      {
         set(434,get(85));
      }
   }
   // and (unnamed0099)
   set(435,(get(434)&get(120)));
   // not (unnamed0102)
   set(445,(1-get(120)));
   // gatedlatch (unnamed0103)
   if (get(0))
   {
      set(446,0);
   }
   else
   {
      if (get(445))
      {
         set(446,get(86));
      }
   }
   // and (unnamed0104)
   set(447,(get(446)&get(120)));
   // mux (alu)
   uint32_t  inputs107[] = {466,467,468,469,470,471,472,473,474,475,476,477,478,479,480,481,512,513,514,515,516,517,518,519,520,521,522,523,524,525,526,527,528,529,530,531,532,533,534,535,536,537,538,539,540,541,542,543,483,484,485,486,487,488,489,490,502,503,504,505,506,507,508,509,482,466,467,468,469,470,471,472,467,468,469,470,471,472,473,482,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2};
   selector107 = 0;
   selector107 = (selector107 << 1) | get(56);
   selector107 = (selector107 << 1) | get(55);
   selector107 = (selector107 << 1) | get(54);
   selector107 = (selector107 << 1) | get(53);
   set(456, get(inputs107[selector107 * 8 + 0]));
   set(457, get(inputs107[selector107 * 8 + 1]));
   set(458, get(inputs107[selector107 * 8 + 2]));
   set(459, get(inputs107[selector107 * 8 + 3]));
   set(460, get(inputs107[selector107 * 8 + 4]));
   set(461, get(inputs107[selector107 * 8 + 5]));
   set(462, get(inputs107[selector107 * 8 + 6]));
   set(463, get(inputs107[selector107 * 8 + 7]));
   // mux (aluc)
   uint32_t  inputs108[] = {0,0,0,0,0,0,491,510,473,466,2,2,2,2,2,2};
   selector108 = 0;
   selector108 = (selector108 << 1) | get(56);
   selector108 = (selector108 << 1) | get(55);
   selector108 = (selector108 << 1) | get(54);
   selector108 = (selector108 << 1) | get(53);
   set(464, get(inputs108[selector108 * 1 + 0]));
   // mux (aluv)
   uint32_t  inputs109[] = {0,0,0,0,0,0,492,511,0,0,2,2,2,2,2,2};
   selector109 = 0;
   selector109 = (selector109 << 1) | get(56);
   selector109 = (selector109 << 1) | get(55);
   selector109 = (selector109 << 1) | get(54);
   selector109 = (selector109 << 1) | get(53);
   set(465, get(inputs109[selector109 * 1 + 0]));
   // vectorconnector (unnamed0110)
   set(466,get(586));
   set(467,get(587));
   set(468,get(588));
   set(469,get(589));
   set(470,get(590));
   set(471,get(591));
   set(472,get(592));
   set(473,get(593));
   // vectorconnector (unnamed0111)
   set(474,get(166));
   set(475,get(167));
   set(476,get(168));
   set(477,get(169));
   set(478,get(170));
   set(479,get(171));
   set(480,get(172));
   set(481,get(173));
   // wireconnector (unnamed0112)
   set(482,get(594));
   // adder (ALUADC)
   a = 0;
   b = 0;
   sum = 0;
   c = get(482);
   a = (a<<1)|get(473);
   a = (a<<1)|get(472);
   a = (a<<1)|get(471);
   a = (a<<1)|get(470);
   a = (a<<1)|get(469);
   a = (a<<1)|get(468);
   a = (a<<1)|get(467);
   a = (a<<1)|get(466);
   b = (b<<1)|get(481);
   b = (b<<1)|get(480);
   b = (b<<1)|get(479);
   b = (b<<1)|get(478);
   b = (b<<1)|get(477);
   b = (b<<1)|get(476);
   b = (b<<1)|get(475);
   b = (b<<1)|get(474);
   sum = a+b+c;
   set(483,(sum&1));
   sum >>= 1;
   set(484,(sum&1));
   sum >>= 1;
   set(485,(sum&1));
   sum >>= 1;
   set(486,(sum&1));
   sum >>= 1;
   set(487,(sum&1));
   sum >>= 1;
   set(488,(sum&1));
   sum >>= 1;
   set(489,(sum&1));
   sum >>= 1;
   set(490,(sum&1));
   sum >>= 1;
   set(491,(sum&1));
   sum >>= 1;
   sign = 1<<7;
   overflow = (((a&sign)==(b&sign)) && ( (a&sign)!=(sum&sign)));
   set(492, overflow);
   // not (unnamed0114)
   set(493,(1-get(482)));
   // not (unnamed0115)
   set(494,(1-get(474)));
   // not (unnamed0116)
   set(495,(1-get(475)));
   // not (unnamed0117)
   set(496,(1-get(476)));
   // not (unnamed0118)
   set(497,(1-get(477)));
   // not (unnamed0119)
   set(498,(1-get(478)));
   // not (unnamed0120)
   set(499,(1-get(479)));
   // not (unnamed0121)
   set(500,(1-get(480)));
   // not (unnamed0122)
   set(501,(1-get(481)));
   // adder (ALUSBC)
   a = 0;
   b = 0;
   sum = 0;
   c = get(493);
   a = (a<<1)|get(473);
   a = (a<<1)|get(472);
   a = (a<<1)|get(471);
   a = (a<<1)|get(470);
   a = (a<<1)|get(469);
   a = (a<<1)|get(468);
   a = (a<<1)|get(467);
   a = (a<<1)|get(466);
   b = (b<<1)|get(501);
   b = (b<<1)|get(500);
   b = (b<<1)|get(499);
   b = (b<<1)|get(498);
   b = (b<<1)|get(497);
   b = (b<<1)|get(496);
   b = (b<<1)|get(495);
   b = (b<<1)|get(494);
   sum = a+b+c;
   set(502,(sum&1));
   sum >>= 1;
   set(503,(sum&1));
   sum >>= 1;
   set(504,(sum&1));
   sum >>= 1;
   set(505,(sum&1));
   sum >>= 1;
   set(506,(sum&1));
   sum >>= 1;
   set(507,(sum&1));
   sum >>= 1;
   set(508,(sum&1));
   sum >>= 1;
   set(509,(sum&1));
   sum >>= 1;
   set(510,(sum&1));
   sum >>= 1;
   sign = 1<<7;
   overflow = (((a&sign)==(b&sign)) && ( (a&sign)!=(sum&sign)));
   set(511, overflow);
   // and (unnamed0124)
   set(512,(get(466)&get(474)));
   // and (unnamed0125)
   set(513,(get(467)&get(475)));
   // and (unnamed0126)
   set(514,(get(468)&get(476)));
   // and (unnamed0127)
   set(515,(get(469)&get(477)));
   // and (unnamed0128)
   set(516,(get(470)&get(478)));
   // and (unnamed0129)
   set(517,(get(471)&get(479)));
   // and (unnamed0130)
   set(518,(get(472)&get(480)));
   // and (unnamed0131)
   set(519,(get(473)&get(481)));
   // or (unnamed0132)
   set(520,(get(466)|get(474)));
   // or (unnamed0133)
   set(521,(get(467)|get(475)));
   // or (unnamed0134)
   set(522,(get(468)|get(476)));
   // or (unnamed0135)
   set(523,(get(469)|get(477)));
   // or (unnamed0136)
   set(524,(get(470)|get(478)));
   // or (unnamed0137)
   set(525,(get(471)|get(479)));
   // or (unnamed0138)
   set(526,(get(472)|get(480)));
   // or (unnamed0139)
   set(527,(get(473)|get(481)));
   // xor (unnamed0140)
   set(528,(get(466)^get(474)));
   // xor (unnamed0141)
   set(529,(get(467)^get(475)));
   // xor (unnamed0142)
   set(530,(get(468)^get(476)));
   // xor (unnamed0143)
   set(531,(get(469)^get(477)));
   // xor (unnamed0144)
   set(532,(get(470)^get(478)));
   // xor (unnamed0145)
   set(533,(get(471)^get(479)));
   // xor (unnamed0146)
   set(534,(get(472)^get(480)));
   // xor (unnamed0147)
   set(535,(get(473)^get(481)));
   // not (unnamed0148)
   set(536,(1-get(466)));
   // not (unnamed0149)
   set(537,(1-get(467)));
   // not (unnamed0150)
   set(538,(1-get(468)));
   // not (unnamed0151)
   set(539,(1-get(469)));
   // not (unnamed0152)
   set(540,(1-get(470)));
   // not (unnamed0153)
   set(541,(1-get(471)));
   // not (unnamed0154)
   set(542,(1-get(472)));
   // not (unnamed0155)
   set(543,(1-get(473)));
   // mux (EMUX)
   uint32_t  inputs156[] = {63,171};
   selector156 = 0;
   selector156 = (selector156 << 1) | get(62);
   set(544, get(inputs156[selector156 * 1 + 0]));
   // not (unnamed0158)
   set(546,(1-get(120)));
   // gatedlatch (unnamed0159)
   if (get(0))
   {
      set(547,0);
   }
   else
   {
      if (get(546))
      {
         set(547,get(91));
      }
   }
   // and (unnamed0160)
   set(548,(get(547)&get(120)));
   // mux (FMUX)
   uint32_t  inputs162[] = {463,464,0,167,168,169};
   selector162 = 0;
   selector162 = (selector162 << 1) | get(64);
   set(551, get(inputs162[selector162 * 3 + 0]));
   set(552, get(inputs162[selector162 * 3 + 1]));
   set(553, get(inputs162[selector162 * 3 + 2]));
   // not (unnamed0164)
   set(555,(1-get(120)));
   // gatedlatch (unnamed0165)
   if (get(0))
   {
      set(556,0);
   }
   else
   {
      if (get(555))
      {
         set(556,get(87));
      }
   }
   // and (unnamed0166)
   set(557,(get(556)&get(120)));
   // not (unnamed0169)
   set(561,(1-get(120)));
   // gatedlatch (unnamed0170)
   if (get(0))
   {
      set(562,0);
   }
   else
   {
      if (get(561))
      {
         set(562,get(89));
      }
   }
   // and (unnamed0171)
   set(563,(get(562)&get(120)));
   // not (unnamed0174)
   set(567,(1-get(120)));
   // gatedlatch (unnamed0175)
   if (get(0))
   {
      set(568,0);
   }
   else
   {
      if (get(567))
      {
         set(568,get(90));
      }
   }
   // and (unnamed0176)
   set(569,(get(568)&get(120)));
   // or (unnamed0178)
   set(572,(get(456)|get(457)|get(458)|get(459)|get(460)|get(461)|get(462)|get(463)));
   // not (unnamed0179)
   set(573,(1-get(572)));
   // or (unnamed0180)
   set(574,(get(388)|get(389)|get(390)|get(391)|get(392)|get(393)|get(394)|get(395)|get(376)|get(377)|get(378)|get(379)|get(380)|get(381)|get(382)|get(383)));
   // not (unnamed0181)
   set(575,(1-get(574)));
   // or (unnamed0182)
   set(576,(get(412)|get(413)|get(414)|get(415)|get(416)|get(417)|get(418)|get(419)|get(400)|get(401)|get(402)|get(403)|get(404)|get(405)|get(406)|get(407)));
   // not (unnamed0183)
   set(577,(1-get(576)));
   // mux (ZMUX)
   uint32_t  inputs184[] = {573,166,575,577};
   selector184 = 0;
   selector184 = (selector184 << 1) | get(66);
   selector184 = (selector184 << 1) | get(65);
   set(578, get(inputs184[selector184 * 1 + 0]));
   // not (unnamed0186)
   set(580,(1-get(120)));
   // gatedlatch (unnamed0187)
   if (get(0))
   {
      set(581,0);
   }
   else
   {
      if (get(580))
      {
         set(581,get(88));
      }
   }
   // and (unnamed0188)
   set(582,(get(581)&get(120)));
   // not (unnamed0190)
   set(585,(1-get(121)));
   // mux (ALUMUXL)
   uint32_t  inputs191[] = {326,327,328,329,330,331,332,333,340,341,342,343,344,345,346,347,352,353,354,355,356,357,358,359,364,365,366,367,368,369,370,371,376,377,378,379,380,381,382,383,388,389,390,391,392,393,394,395,400,401,402,403,404,405,406,407,412,413,414,415,416,417,418,419,424,425,426,427,428,429,430,431,583,558,564,570,585,549,0,0,0,0,0,0,0,0,0,0,1,1,1,1,1,1,1,1,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2};
   selector191 = 0;
   selector191 = (selector191 << 1) | get(61);
   selector191 = (selector191 << 1) | get(60);
   selector191 = (selector191 << 1) | get(59);
   selector191 = (selector191 << 1) | get(58);
   set(586, get(inputs191[selector191 * 8 + 0]));
   set(587, get(inputs191[selector191 * 8 + 1]));
   set(588, get(inputs191[selector191 * 8 + 2]));
   set(589, get(inputs191[selector191 * 8 + 3]));
   set(590, get(inputs191[selector191 * 8 + 4]));
   set(591, get(inputs191[selector191 * 8 + 5]));
   set(592, get(inputs191[selector191 * 8 + 6]));
   set(593, get(inputs191[selector191 * 8 + 7]));
   // mux (ALUCIN)
   uint32_t  inputs192[] = {0,1,564,558};
   selector192 = 0;
   selector192 = (selector192 << 1) | get(52);
   selector192 = (selector192 << 1) | get(51);
   set(594, get(inputs192[selector192 * 1 + 0]));
   // driver (ALUDRV)
   if (get(57))
   {
      set(602,get(463));
      set(601,get(462));
      set(600,get(461));
      set(599,get(460));
      set(598,get(459));
      set(597,get(458));
      set(596,get(457));
      set(595,get(456));
   }
   else
   {
      set(602,0);
      set(601,0);
      set(600,0);
      set(599,0);
      set(598,0);
      set(597,0);
      set(596,0);
      set(595,0);
   }
   // mux (NEXTADD)
   uint32_t  inputs194[] = {0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,1,1,1,1,1,1,1,1,0,1,1,1,1,1,1,1,166,167,168,169,170,171,172,173,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2};
   selector194 = 0;
   selector194 = (selector194 << 1) | get(40);
   selector194 = (selector194 << 1) | get(39);
   selector194 = (selector194 << 1) | get(38);
   set(603, get(inputs194[selector194 * 8 + 0]));
   set(604, get(inputs194[selector194 * 8 + 1]));
   set(605, get(inputs194[selector194 * 8 + 2]));
   set(606, get(inputs194[selector194 * 8 + 3]));
   set(607, get(inputs194[selector194 * 8 + 4]));
   set(608, get(inputs194[selector194 * 8 + 5]));
   set(609, get(inputs194[selector194 * 8 + 6]));
   set(610, get(inputs194[selector194 * 8 + 7]));
   // adder (unnamed0195)
   a = 0;
   b = 0;
   sum = 0;
   c = get(0);
   a = (a<<1)|get(319);
   a = (a<<1)|get(318);
   a = (a<<1)|get(317);
   a = (a<<1)|get(316);
   a = (a<<1)|get(315);
   a = (a<<1)|get(314);
   a = (a<<1)|get(313);
   a = (a<<1)|get(312);
   a = (a<<1)|get(311);
   a = (a<<1)|get(310);
   a = (a<<1)|get(309);
   a = (a<<1)|get(308);
   a = (a<<1)|get(307);
   a = (a<<1)|get(306);
   a = (a<<1)|get(305);
   a = (a<<1)|get(304);
   b = (b<<1)|get(610);
   b = (b<<1)|get(610);
   b = (b<<1)|get(610);
   b = (b<<1)|get(610);
   b = (b<<1)|get(610);
   b = (b<<1)|get(610);
   b = (b<<1)|get(610);
   b = (b<<1)|get(610);
   b = (b<<1)|get(610);
   b = (b<<1)|get(609);
   b = (b<<1)|get(608);
   b = (b<<1)|get(607);
   b = (b<<1)|get(606);
   b = (b<<1)|get(605);
   b = (b<<1)|get(604);
   b = (b<<1)|get(603);
   sum = a+b+c;
   set(611,(sum&1));
   sum >>= 1;
   set(612,(sum&1));
   sum >>= 1;
   set(613,(sum&1));
   sum >>= 1;
   set(614,(sum&1));
   sum >>= 1;
   set(615,(sum&1));
   sum >>= 1;
   set(616,(sum&1));
   sum >>= 1;
   set(617,(sum&1));
   sum >>= 1;
   set(618,(sum&1));
   sum >>= 1;
   set(619,(sum&1));
   sum >>= 1;
   set(620,(sum&1));
   sum >>= 1;
   set(621,(sum&1));
   sum >>= 1;
   set(622,(sum&1));
   sum >>= 1;
   set(623,(sum&1));
   sum >>= 1;
   set(624,(sum&1));
   sum >>= 1;
   set(625,(sum&1));
   sum >>= 1;
   set(626,(sum&1));
   sum >>= 1;
   set(627,(sum&1));
   sum >>= 1;
   sign = 1<<15;
   overflow = (((a&sign)==(b&sign)) && ( (a&sign)!=(sum&sign)));
   set(628, overflow);
   // mux (ADDROFF)
   uint32_t  inputs196[] = {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,67,68,69,70,70,70,70,70,70,70,70,70,70,70,70,70,448,449,450,451,452,453,454,455,455,455,455,455,455,455,455,455,448,449,450,451,452,453,454,455,436,437,438,439,440,441,442,443,388,389,390,391,392,393,394,395,376,377,378,379,380,381,382,383,412,413,414,415,416,417,418,419,400,401,402,403,404,405,406,407,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2};
   selector196 = 0;
   selector196 = (selector196 << 1) | get(43);
   selector196 = (selector196 << 1) | get(42);
   selector196 = (selector196 << 1) | get(41);
   set(629, get(inputs196[selector196 * 16 + 0]));
   set(630, get(inputs196[selector196 * 16 + 1]));
   set(631, get(inputs196[selector196 * 16 + 2]));
   set(632, get(inputs196[selector196 * 16 + 3]));
   set(633, get(inputs196[selector196 * 16 + 4]));
   set(634, get(inputs196[selector196 * 16 + 5]));
   set(635, get(inputs196[selector196 * 16 + 6]));
   set(636, get(inputs196[selector196 * 16 + 7]));
   set(637, get(inputs196[selector196 * 16 + 8]));
   set(638, get(inputs196[selector196 * 16 + 9]));
   set(639, get(inputs196[selector196 * 16 + 10]));
   set(640, get(inputs196[selector196 * 16 + 11]));
   set(641, get(inputs196[selector196 * 16 + 12]));
   set(642, get(inputs196[selector196 * 16 + 13]));
   set(643, get(inputs196[selector196 * 16 + 14]));
   set(644, get(inputs196[selector196 * 16 + 15]));
   // mux (BASEADDR)
   uint32_t  inputs197[] = {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,340,341,342,343,344,345,346,347,326,327,328,329,330,331,332,333,364,365,366,367,368,369,370,371,352,353,354,355,356,357,358,359,388,389,390,391,392,393,394,395,376,377,378,379,380,381,382,383,412,413,414,415,416,417,418,419,400,401,402,403,404,405,406,407,448,449,450,451,452,453,454,455,436,437,438,439,440,441,442,443,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2};
   selector197 = 0;
   selector197 = (selector197 << 1) | get(37);
   selector197 = (selector197 << 1) | get(36);
   selector197 = (selector197 << 1) | get(35);
   set(645, get(inputs197[selector197 * 16 + 0]));
   set(646, get(inputs197[selector197 * 16 + 1]));
   set(647, get(inputs197[selector197 * 16 + 2]));
   set(648, get(inputs197[selector197 * 16 + 3]));
   set(649, get(inputs197[selector197 * 16 + 4]));
   set(650, get(inputs197[selector197 * 16 + 5]));
   set(651, get(inputs197[selector197 * 16 + 6]));
   set(652, get(inputs197[selector197 * 16 + 7]));
   set(653, get(inputs197[selector197 * 16 + 8]));
   set(654, get(inputs197[selector197 * 16 + 9]));
   set(655, get(inputs197[selector197 * 16 + 10]));
   set(656, get(inputs197[selector197 * 16 + 11]));
   set(657, get(inputs197[selector197 * 16 + 12]));
   set(658, get(inputs197[selector197 * 16 + 13]));
   set(659, get(inputs197[selector197 * 16 + 14]));
   set(660, get(inputs197[selector197 * 16 + 15]));
   // adder (ADDADR)
   a = 0;
   b = 0;
   sum = 0;
   c = get(0);
   a = (a<<1)|get(660);
   a = (a<<1)|get(659);
   a = (a<<1)|get(658);
   a = (a<<1)|get(657);
   a = (a<<1)|get(656);
   a = (a<<1)|get(655);
   a = (a<<1)|get(654);
   a = (a<<1)|get(653);
   a = (a<<1)|get(652);
   a = (a<<1)|get(651);
   a = (a<<1)|get(650);
   a = (a<<1)|get(649);
   a = (a<<1)|get(648);
   a = (a<<1)|get(647);
   a = (a<<1)|get(646);
   a = (a<<1)|get(645);
   b = (b<<1)|get(644);
   b = (b<<1)|get(643);
   b = (b<<1)|get(642);
   b = (b<<1)|get(641);
   b = (b<<1)|get(640);
   b = (b<<1)|get(639);
   b = (b<<1)|get(638);
   b = (b<<1)|get(637);
   b = (b<<1)|get(636);
   b = (b<<1)|get(635);
   b = (b<<1)|get(634);
   b = (b<<1)|get(633);
   b = (b<<1)|get(632);
   b = (b<<1)|get(631);
   b = (b<<1)|get(630);
   b = (b<<1)|get(629);
   sum = a+b+c;
   set(661,(sum&1));
   sum >>= 1;
   set(662,(sum&1));
   sum >>= 1;
   set(663,(sum&1));
   sum >>= 1;
   set(664,(sum&1));
   sum >>= 1;
   set(665,(sum&1));
   sum >>= 1;
   set(666,(sum&1));
   sum >>= 1;
   set(667,(sum&1));
   sum >>= 1;
   set(668,(sum&1));
   sum >>= 1;
   set(669,(sum&1));
   sum >>= 1;
   set(670,(sum&1));
   sum >>= 1;
   set(671,(sum&1));
   sum >>= 1;
   set(672,(sum&1));
   sum >>= 1;
   set(673,(sum&1));
   sum >>= 1;
   set(674,(sum&1));
   sum >>= 1;
   set(675,(sum&1));
   sum >>= 1;
   set(676,(sum&1));
   sum >>= 1;
   set(677,(sum&1));
   sum >>= 1;
   sign = 1<<15;
   overflow = (((a&sign)==(b&sign)) && ( (a&sign)!=(sum&sign)));
   set(678, overflow);
   // driver (ADDR)
   if (get(695))
   {
      set(694,get(676));
      set(693,get(675));
      set(692,get(674));
      set(691,get(673));
      set(690,get(672));
      set(689,get(671));
      set(688,get(670));
      set(687,get(669));
      set(686,get(668));
      set(685,get(667));
      set(684,get(666));
      set(683,get(665));
      set(682,get(664));
      set(681,get(663));
      set(680,get(662));
      set(679,get(661));
   }
   else
   {
      set(694,0);
      set(693,0);
      set(692,0);
      set(691,0);
      set(690,0);
      set(689,0);
      set(688,0);
      set(687,0);
      set(686,0);
      set(685,0);
      set(684,0);
      set(683,0);
      set(682,0);
      set(681,0);
      set(680,0);
      set(679,0);
   }
   // or (unnamed0200)
   set(695,(get(33)|get(34)));
   // memory (RAM)
   static uint16_t mem201_out[] = {696,697,698,699,700,701,702,703};
   {
      uint32_t addr = 0;
      addr = (addr << 1) | get(694);
      addr = (addr << 1) | get(693);
      addr = (addr << 1) | get(692);
      addr = (addr << 1) | get(691);
      addr = (addr << 1) | get(690);
      addr = (addr << 1) | get(689);
      addr = (addr << 1) | get(688);
      addr = (addr << 1) | get(687);
      addr = (addr << 1) | get(686);
      addr = (addr << 1) | get(685);
      addr = (addr << 1) | get(684);
      addr = (addr << 1) | get(683);
      addr = (addr << 1) | get(682);
      addr = (addr << 1) | get(681);
      addr = (addr << 1) | get(680);
      addr = (addr << 1) | get(679);
      addr *= 1;
      if (!get(0) && !get(705) && get(704))
      {
         mem_output(mem_read(mem201, addr, 1), 8, mem201_out);
      }
      else if (!get(0) && !get(704))
      {
         uint64_t word = 0;
         word = (word << 1) | get(173);
         word = (word << 1) | get(172);
         word = (word << 1) | get(171);
         word = (word << 1) | get(170);
         word = (word << 1) | get(169);
         word = (word << 1) | get(168);
         word = (word << 1) | get(167);
         word = (word << 1) | get(166);
         mem_write(mem201, addr, word, 1);
      }
   }
   // not (unnamed0202)
   set(704,(1-get(34)));
   // not (unnamed0203)
   set(705,(1-get(33)));
   if (isrising(3))
   {
      // reset (RESET)
      static int countdown1 = 5;
      if (isrising(3))
      {
         if (countdown1 > 0)
            countdown1--;
         set(4, countdown1 == 0);
      }
   }
   if (isrising(120))
   {
      // clockedlatch (unnamed0015)
      set(102,get(132));
      set(101,get(131));
      set(100,get(130));
      set(99,get(129));
      set(98,get(128));
      set(97,get(127));
      set(96,get(126));
      set(95,get(125));
      set(94,get(124));
      set(93,get(123));
      // clockedlatch (CYCLES)
      set(205,get(239));
      set(204,get(238));
      set(203,get(237));
      set(202,get(236));
      set(201,get(235));
      set(200,get(234));
      set(199,get(233));
      set(198,get(232));
      set(197,get(231));
      set(196,get(230));
      set(195,get(229));
      set(194,get(228));
      set(193,get(227));
      set(192,get(226));
      set(191,get(225));
      set(190,get(224));
   }
   if (isrising(325))
   {
      // clockedlatch (PCH)
      set(333,get(247));
      set(332,get(246));
      set(331,get(245));
      set(330,get(244));
      set(329,get(243));
      set(328,get(242));
      set(327,get(241));
      set(326,get(240));
   }
   if (isrising(339))
   {
      // clockedlatch (PCL)
      set(347,get(255));
      set(346,get(254));
      set(345,get(253));
      set(344,get(252));
      set(343,get(251));
      set(342,get(250));
      set(341,get(249));
      set(340,get(248));
   }
   if (isrising(351))
   {
      // clockedlatch (SPH)
      set(359,get(263));
      set(358,get(262));
      set(357,get(261));
      set(356,get(260));
      set(355,get(259));
      set(354,get(258));
      set(353,get(257));
      set(352,get(256));
   }
   if (isrising(363))
   {
      // clockedlatch (SPL)
      set(371,get(271));
      set(370,get(270));
      set(369,get(269));
      set(368,get(268));
      set(367,get(267));
      set(366,get(266));
      set(365,get(265));
      set(364,get(264));
   }
   if (isrising(375))
   {
      // clockedlatch (XH)
      set(383,get(279));
      set(382,get(278));
      set(381,get(277));
      set(380,get(276));
      set(379,get(275));
      set(378,get(274));
      set(377,get(273));
      set(376,get(272));
   }
   if (isrising(387))
   {
      // clockedlatch (XL)
      set(395,get(287));
      set(394,get(286));
      set(393,get(285));
      set(392,get(284));
      set(391,get(283));
      set(390,get(282));
      set(389,get(281));
      set(388,get(280));
   }
   if (isrising(399))
   {
      // clockedlatch (YH)
      set(407,get(279));
      set(406,get(278));
      set(405,get(277));
      set(404,get(276));
      set(403,get(275));
      set(402,get(274));
      set(401,get(273));
      set(400,get(272));
   }
   if (isrising(411))
   {
      // clockedlatch (YL)
      set(419,get(287));
      set(418,get(286));
      set(417,get(285));
      set(416,get(284));
      set(415,get(283));
      set(414,get(282));
      set(413,get(281));
      set(412,get(280));
   }
   if (isrising(423))
   {
      // clockedlatch (A)
      set(431,get(303));
      set(430,get(302));
      set(429,get(301));
      set(428,get(300));
      set(427,get(299));
      set(426,get(298));
      set(425,get(297));
      set(424,get(296));
   }
   if (isrising(435))
   {
      // clockedlatch (TH)
      set(443,get(295));
      set(442,get(294));
      set(441,get(293));
      set(440,get(292));
      set(439,get(291));
      set(438,get(290));
      set(437,get(289));
      set(436,get(288));
   }
   if (isrising(447))
   {
      // clockedlatch (TL)
      set(455,get(303));
      set(454,get(302));
      set(453,get(301));
      set(452,get(300));
      set(451,get(299));
      set(450,get(298));
      set(449,get(297));
      set(448,get(296));
   }
   if (isrising(548))
   {
      // dff (E)
      set(549,get(544));
      set(550,(1-get(544)));
   }
   if (isrising(557))
   {
      // dff (N)
      set(558,get(551));
      set(559,(1-get(551)));
   }
   if (isrising(563))
   {
      // dff (C)
      set(564,get(552));
      set(565,(1-get(552)));
   }
   if (isrising(569))
   {
      // dff (V)
      set(570,get(553));
      set(571,(1-get(553)));
   }
   if (isrising(582))
   {
      // dff (Z)
      set(583,get(578));
      set(584,(1-get(578)));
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
   // input (unnamed0002) init
   set(wiresnow,5,1);
   // memory (UCODEADDRSTORE) init
   static const uint8_t delta13_1[] = {
      0x16,0x00,0x17,0x00,0x19,0x00,0x1C,0x00,0x1F,0x00,0x21,0x00,0x24,0x00,0x10,0x00,
      0x10,0x00,0x26,0x00,0x28,0x00,0x2A,0x00,0x33,0x00,0x35,0x00,0x37,0x00,0x10,0x00,
      0x40,0x00,0x44,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,
      0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,
      0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,
      0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,
      0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,
      0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,
      0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,
      0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,
      0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,
      0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,
      0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,
      0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,
      0x48,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,
      0x4C,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x50,0x00,
      0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,
      0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,
      0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,
      0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,
      0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,
      0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,
      0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,
      0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,
      0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,
      0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,
      0x54,0x00,0x10,0x00,0x55,0x00,0x10,0x00,0x56,0x00,0x10,0x00,0x58,0x00,0x59,0x00,
      0x57,0x00,0x5A,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x5B,0x00,0x5F,0x00,
      0x62,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x65,0x00,0x10,0x00,0x10,0x00,
      0x6A,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,
      0x6F,0x00,0x72,0x00,0x10,0x00,0x10,0x00,0x75,0x00,0x78,0x00,0x10,0x00,0x10,0x00,
      0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10
   };
   memcpy(mem13 + 1, delta13_1, 511);
   // memory (UCODESTORE) init
   static const uint8_t delta14_1[] = {
      0x07,0x80,0x00,0x16,0x00,0x40,0x00,0x07,0xCF,0x88,0x38,0x14,0x01,0x49,0x01,0x00,
      0x00,0x10,0x3C,0x00,0x00,0x09,0x01,0x00,0x00,0x1C
   };
   memcpy(mem14 + 1, delta14_1, 26);
   mem14[31] = 0x25;
   static const uint8_t delta14_64[] = {
      0x04,0x00,0x60,0x3C,0x13,0x00,0x01,0x6A,0x00,0x00,0x60,0x3C,0x01,0x00,0x01,0x6A,
      0x00,0x00,0x60,0x3C,0x03,0x00,0x01,0x6A,0x00,0x00,0x08,0x30,0x00,0x00,0x09,0x01,
      0x00,0x00,0x10,0x34,0x00,0x00,0x09,0x01,0x00,0x00,0x1C
   };
   memcpy(mem14 + 64, delta14_64, 43);
   mem14[111] = 0x25;
   static const uint8_t delta14_128[] = {
      0x04,0x00,0x60,0x3C,0x13,0x00,0x01,0x6A,0x00,0x00,0x60,0x3C,0x01,0x00,0x01,0x6A,
      0x00,0x00,0x60,0x3C,0x03,0x00,0x01,0x6A,0x00,0x00,0x08,0x28,0x00,0x00,0x09,0x01,
      0x00,0x00,0x10,0x2C,0x00,0x00,0x09,0x01,0x00,0x00,0x1C
   };
   memcpy(mem14 + 128, delta14_128, 43);
   static const uint8_t delta14_175[] = {
      0x25,0x00,0x00,0x1C
   };
   memcpy(mem14 + 175, delta14_175, 4);
   static const uint8_t delta14_183[] = {
      0x25,0x00,0xC8,0x18,0x00,0x00,0x10,0x80,0x25,0x00,0x00,0x1C
   };
   memcpy(mem14 + 183, delta14_183, 12);
   static const uint8_t delta14_199[] = {
      0x25,0x00,0x00,0x98,0x00,0x00,0x00,0x20,0x25,0x00,0x01,0x18,0x00,0x00,0x00,0x20,
      0x25,0x00,0x80,0x1C,0x02,0x00,0x00,0x00,0x25,0x00,0x02,0x18,0x00,0x00,0x00,0x20,
      0x25,0x00,0x04,0x18,0x00,0x00,0x00,0x20,0x25,0x00,0x80,0x1C,0x03,0x00,0x00,0x00,
      0x25,0x00,0x01,0x80
   };
   memcpy(mem14 + 199, delta14_199, 52);
   static const uint8_t delta14_255[] = {
      0x08,0x00,0x80,0x1C,0x02,0x00,0x00,0x00,0x25,0x00,0x00,0x38,0x00,0x00,0x00,0x10,
      0x25,0x00,0x00,0x58,0x00,0x00,0x00,0x10,0x25,0x00,0x00,0x1C
   };
   memcpy(mem14 + 255, delta14_255, 28);
   static const uint8_t delta14_287[] = {
      0x25,0x00,0x00,0x60
   };
   memcpy(mem14 + 287, delta14_287, 4);
   static const uint8_t delta14_295[] = {
      0x0C,0x00,0x00,0x1C
   };
   memcpy(mem14 + 295, delta14_295, 4);
   static const uint8_t delta14_303[] = {
      0x25,0x00,0x00,0x60,0x3C,0x11,0x00,0x01,0x6A,0x00,0x00,0x1C
   };
   memcpy(mem14 + 303, delta14_303, 12);
   static const uint8_t delta14_319[] = {
      0x25,0x00,0x00,0x60,0x3C,0x13,0x00,0x01,0x6A,0x00,0x00,0x1C
   };
   memcpy(mem14 + 319, delta14_319, 12);
   static const uint8_t delta14_335[] = {
      0x25,0x00,0x00,0x60,0x3C,0x11,0x00,0x01,0x6A,0x00,0x00,0x60,0x3C,0x09,0x00,0x01,
      0x6A,0x00,0x00,0x60,0x3C,0x0B,0x00,0x01,0x6A,0x00,0x00,0x60,0x3C,0x0D,0x00,0x01,
      0x6A,0x00,0x00,0x60,0x3C,0x0F,0x00,0x01,0x6A,0x00,0x00,0x60,0x3C,0x13,0x00,0x01,
      0x6A,0x00,0x00,0x60,0x3C,0x01,0x00,0x01,0x6A,0x00,0x00,0x60,0x3C,0x03,0x00,0x01,
      0x6A,0x00,0x00,0x1C
   };
   memcpy(mem14 + 335, delta14_335, 68);
   static const uint8_t delta14_407[] = {
      0x25,0x00,0xC8,0x60,0x00,0x00,0x10,0x80,0x29,0x00,0x00,0x1C
   };
   memcpy(mem14 + 407, delta14_407, 12);
   static const uint8_t delta14_423[] = {
      0x25,0x07,0xC0,0x60,0x01,0xA0,0x00,0x00,0x29,0x00,0x00,0x1C
   };
   memcpy(mem14 + 423, delta14_423, 12);
   static const uint8_t delta14_439[] = {
      0x25,0x00,0x00,0x70,0x00,0x00,0x00,0x08,0x29,0x00,0x00,0x68,0x00,0x00,0x00,0x08,
      0x29,0x07,0xC0,0x60,0x01,0xA0,0x00,0x00,0x29,0x00,0x04,0x60,0x00,0x00,0x00,0x20,
      0x29,0x00,0x02,0x60,0x00,0x00,0x00,0x20,0x29,0x00,0x01,0x60,0x00,0x00,0x00,0x20,
      0x29,0x00,0x00,0xE0,0x00,0x00,0x00,0x20,0x29,0x00,0x08,0x60,0x00,0x00,0x10,0x80,
      0x29,0x00,0x00,0x1C
   };
   memcpy(mem14 + 439, delta14_439, 68);
   static const uint8_t delta14_511[] = {
      0x25,0x00,0x10,0x18,0x00,0x00,0x00,0x80,0x25,0x00,0x20,0x18,0x00,0x00,0x00,0x80,
      0x25,0x00,0xC8,0x00,0x00,0x00,0x11,0x00,0x15,0x00,0x00,0x1C
   };
   memcpy(mem14 + 511, delta14_511, 28);
   static const uint8_t delta14_543[] = {
      0x25,0x00,0x10,0x00,0x00,0x14,0x01,0x00,0x00,0x00,0x20,0x18,0x00,0x00,0x00,0x80,
      0x25,0x00,0xC8,0x00,0x00,0x00,0x11,0x03,0x09,0x00,0x00,0x1C
   };
   memcpy(mem14 + 543, delta14_543, 28);
   static const uint8_t delta14_575[] = {
      0x25,0x00,0x10,0x18,0x00,0x00,0x00,0x80,0x25,0x00,0x20,0x18,0x00,0x00,0x00,0x80,
      0x25,0x00,0x01,0x80,0x00,0x00,0x02,0x03,0x0C,0x00,0x80,0x1C,0x02,0x00,0x00,0x00,
      0x25,0x00,0x10,0x18,0x00,0x00,0x00,0x80,0x25,0x00,0x20,0x18,0x00,0x00,0x00,0x80,
      0x25,0x00,0x06,0x00,0x00,0x00,0x02,0x03,0x10,0x00,0x80,0x1C,0x03,0x00,0x00,0x00,
      0x25,0x00,0x30
   };
   memcpy(mem14 + 575, delta14_575, 67);
   static const uint8_t delta14_647[] = {
      0x10,0x00,0x06
   };
   memcpy(mem14 + 647, delta14_647, 3);
   static const uint8_t delta14_655[] = {
      0x0C,0x00,0x01,0x80
   };
   memcpy(mem14 + 655, delta14_655, 4);
   static const uint8_t delta14_663[] = {
      0x14,0x00,0x00,0x1C
   };
   memcpy(mem14 + 663, delta14_663, 4);
   static const uint8_t delta14_671[] = {
      0x25,0x01,0xC8,0x1C,0x00,0x10,0x89,0x00,0x25,0x01,0xC8,0x1C,0x00,0x10,0x99,0x00,
      0x25,0x01,0xC8,0x1C,0x00,0x10,0x9D,0x00,0x25,0x04,0x00,0x1C,0x00,0x40,0x00,0x00,
      0x25,0x01,0x00,0x1C,0x00,0x16,0x80,0x00,0x25,0x01,0x00,0x1C,0x00,0x14,0x80,0x00,
      0x25,0x04,0x00,0x1C
   };
   memcpy(mem14 + 671, delta14_671, 52);
   static const uint8_t delta14_727[] = {
      0x25,0x00,0x00,0x68,0x00,0x00,0x00,0x08,0x29,0x00,0x00,0x70,0x00,0x00,0x00,0x08,
      0x29,0x07,0xC0,0x60,0x01,0xA0,0x00,0x00,0x29,0x00,0x00,0x1C
   };
   memcpy(mem14 + 727, delta14_727, 28);
   static const uint8_t delta14_759[] = {
      0x25,0x00,0x00,0x68,0x00,0x00,0x00,0x08,0x29,0x00,0x00,0x70,0x00,0x00,0x00,0x08,
      0x29,0x00,0x00,0x1C
   };
   memcpy(mem14 + 759, delta14_759, 20);
   static const uint8_t delta14_783[] = {
      0x25,0x00,0x30,0x08,0x00,0x00,0x00,0x08,0x25,0x00,0x30,0x10,0x00,0x00,0x00,0x08,
      0x35,0x00,0x00,0x1C
   };
   memcpy(mem14 + 783, delta14_783, 20);
   static const uint8_t delta14_807[] = {
      0x25,0x00,0x10,0x18,0x00,0x00,0x00,0x80,0x25,0x00,0x20,0x18,0x00,0x00,0x00,0x80,
      0x25,0x00,0x00,0x08,0x00,0x00,0x00,0x08,0x35,0x00,0x00,0x10,0x00,0x00,0x00,0x08,
      0x35,0x00,0x00,0x1C
   };
   memcpy(mem14 + 807, delta14_807, 36);
   static const uint8_t delta14_847[] = {
      0x25,0x00,0x10,0x18,0x00,0x00,0x00,0x80,0x25,0x00,0x20,0x18,0x00,0x00,0x00,0x80,
      0x25,0x00,0x00,0x60,0x3C,0x03,0x00,0x01,0x6A,0x00,0x00,0x60,0x3C,0x01,0x00,0x01,
      0x6A,0x00,0x00,0x1C
   };
   memcpy(mem14 + 847, delta14_847, 36);
   static const uint8_t delta14_887[] = {
      0x35,0x00,0x20,0x18,0x48,0x00,0x00,0x80,0x25,0x00,0x00,0x1C
   };
   memcpy(mem14 + 887, delta14_887, 12);
   static const uint8_t delta14_903[] = {
      0x25,0x00,0x00,0x1C,0x00,0x00,0x02,0x02,0x25,0x00,0x20,0x18,0x88,0x00,0x00,0x80,
      0x25,0x00,0x00,0x1C
   };
   memcpy(mem14 + 903, delta14_903, 20);
   static const uint8_t delta14_927[] = {
      0x25,0x00,0x00,0x1C,0x00,0x00,0x02,0x02,0x25,0x00,0x20,0x19,0x48,0x00,0x00,0x80,
      0x25,0x00,0x00,0x1C
   };
   memcpy(mem14 + 927, delta14_927, 20);
   static const uint8_t delta14_951[] = {
      0x25,0x00,0x00,0x1C,0x00,0x00,0x02,0x02,0x25,0x00,0x20,0x19,0x88,0x00,0x00,0x80,
      0x25,0x00,0x00,0x1C
   };
   memcpy(mem14 + 951, delta14_951, 20);
   static const uint8_t delta14_975[] = {
      0x25,0x00,0x00,0x1C,0x00,0x00,0x02,0x02,0x25
   };
   memcpy(mem14 + 975, delta14_975, 9);
   // memory (RAM) init
   static const uint8_t delta201_4096[] = {
      0x05,0x08,0x00,0x02,0x12,0x34,0x01,0xFF,0x09,0x0D,0x70,0x00,0x01
   };
   memcpy(mem201 + 4096, delta201_4096, 13);
   static const uint8_t delta201_4608[] = {
      0x01,0x55,0xDE
   };
   memcpy(mem201 + 4608, delta201_4608, 3);
   static const uint8_t delta201_65532[] = {
      0x12,0x00,0x10
   };
   memcpy(mem201 + 65532, delta201_65532, 3);
}

int ds_get_busrd()
{
   return get(33);
}

int ds_get_buswr()
{
   return get(34);
}

int ds_get_clk()
{
   return get(3);
}

int ds_get_irq()
{
   return get(121);
}

int ds_get_load()
{
   return get(75);
}

int ds_get_reset()
{
   return get(119);
}

uint32_t ds_get_A()
{
   uint32_t v = 0;
   v = (v << 1) | get(431);
   v = (v << 1) | get(430);
   v = (v << 1) | get(429);
   v = (v << 1) | get(428);
   v = (v << 1) | get(427);
   v = (v << 1) | get(426);
   v = (v << 1) | get(425);
   v = (v << 1) | get(424);
   return v;
}

uint32_t ds_get_PC()
{
   uint32_t v = 0;
   v = (v << 1) | get(333);
   v = (v << 1) | get(332);
   v = (v << 1) | get(331);
   v = (v << 1) | get(330);
   v = (v << 1) | get(329);
   v = (v << 1) | get(328);
   v = (v << 1) | get(327);
   v = (v << 1) | get(326);
   v = (v << 1) | get(347);
   v = (v << 1) | get(346);
   v = (v << 1) | get(345);
   v = (v << 1) | get(344);
   v = (v << 1) | get(343);
   v = (v << 1) | get(342);
   v = (v << 1) | get(341);
   v = (v << 1) | get(340);
   return v;
}

uint32_t ds_get_SP()
{
   uint32_t v = 0;
   v = (v << 1) | get(359);
   v = (v << 1) | get(358);
   v = (v << 1) | get(357);
   v = (v << 1) | get(356);
   v = (v << 1) | get(355);
   v = (v << 1) | get(354);
   v = (v << 1) | get(353);
   v = (v << 1) | get(352);
   v = (v << 1) | get(371);
   v = (v << 1) | get(370);
   v = (v << 1) | get(369);
   v = (v << 1) | get(368);
   v = (v << 1) | get(367);
   v = (v << 1) | get(366);
   v = (v << 1) | get(365);
   v = (v << 1) | get(364);
   return v;
}

uint32_t ds_get_T()
{
   uint32_t v = 0;
   v = (v << 1) | get(443);
   v = (v << 1) | get(442);
   v = (v << 1) | get(441);
   v = (v << 1) | get(440);
   v = (v << 1) | get(439);
   v = (v << 1) | get(438);
   v = (v << 1) | get(437);
   v = (v << 1) | get(436);
   v = (v << 1) | get(455);
   v = (v << 1) | get(454);
   v = (v << 1) | get(453);
   v = (v << 1) | get(452);
   v = (v << 1) | get(451);
   v = (v << 1) | get(450);
   v = (v << 1) | get(449);
   v = (v << 1) | get(448);
   return v;
}

uint32_t ds_get_X()
{
   uint32_t v = 0;
   v = (v << 1) | get(407);
   v = (v << 1) | get(406);
   v = (v << 1) | get(405);
   v = (v << 1) | get(404);
   v = (v << 1) | get(403);
   v = (v << 1) | get(402);
   v = (v << 1) | get(401);
   v = (v << 1) | get(400);
   v = (v << 1) | get(419);
   v = (v << 1) | get(418);
   v = (v << 1) | get(417);
   v = (v << 1) | get(416);
   v = (v << 1) | get(415);
   v = (v << 1) | get(414);
   v = (v << 1) | get(413);
   v = (v << 1) | get(412);
   return v;
}

uint32_t ds_get_Y()
{
   uint32_t v = 0;
   v = (v << 1) | get(383);
   v = (v << 1) | get(382);
   v = (v << 1) | get(381);
   v = (v << 1) | get(380);
   v = (v << 1) | get(379);
   v = (v << 1) | get(378);
   v = (v << 1) | get(377);
   v = (v << 1) | get(376);
   v = (v << 1) | get(395);
   v = (v << 1) | get(394);
   v = (v << 1) | get(393);
   v = (v << 1) | get(392);
   v = (v << 1) | get(391);
   v = (v << 1) | get(390);
   v = (v << 1) | get(389);
   v = (v << 1) | get(388);
   return v;
}

uint32_t ds_get_busaddr()
{
   uint32_t v = 0;
   v = (v << 1) | get(694);
   v = (v << 1) | get(693);
   v = (v << 1) | get(692);
   v = (v << 1) | get(691);
   v = (v << 1) | get(690);
   v = (v << 1) | get(689);
   v = (v << 1) | get(688);
   v = (v << 1) | get(687);
   v = (v << 1) | get(686);
   v = (v << 1) | get(685);
   v = (v << 1) | get(684);
   v = (v << 1) | get(683);
   v = (v << 1) | get(682);
   v = (v << 1) | get(681);
   v = (v << 1) | get(680);
   v = (v << 1) | get(679);
   return v;
}

uint32_t ds_get_busdata()
{
   uint32_t v = 0;
   v = (v << 1) | get(173);
   v = (v << 1) | get(172);
   v = (v << 1) | get(171);
   v = (v << 1) | get(170);
   v = (v << 1) | get(169);
   v = (v << 1) | get(168);
   v = (v << 1) | get(167);
   v = (v << 1) | get(166);
   return v;
}

uint32_t ds_get_cycles()
{
   uint32_t v = 0;
   v = (v << 1) | get(205);
   v = (v << 1) | get(204);
   v = (v << 1) | get(203);
   v = (v << 1) | get(202);
   v = (v << 1) | get(201);
   v = (v << 1) | get(200);
   v = (v << 1) | get(199);
   v = (v << 1) | get(198);
   v = (v << 1) | get(197);
   v = (v << 1) | get(196);
   v = (v << 1) | get(195);
   v = (v << 1) | get(194);
   v = (v << 1) | get(193);
   v = (v << 1) | get(192);
   v = (v << 1) | get(191);
   v = (v << 1) | get(190);
   return v;
}

uint32_t ds_get_flags()
{
   uint32_t v = 0;
   v = (v << 1) | get(0);
   v = (v << 1) | get(0);
   v = (v << 1) | get(549);
   v = (v << 1) | get(585);
   v = (v << 1) | get(570);
   v = (v << 1) | get(564);
   v = (v << 1) | get(558);
   v = (v << 1) | get(583);
   return v;
}

uint32_t ds_get_ucodeaddr()
{
   uint32_t v = 0;
   v = (v << 1) | get(102);
   v = (v << 1) | get(101);
   v = (v << 1) | get(100);
   v = (v << 1) | get(99);
   v = (v << 1) | get(98);
   v = (v << 1) | get(97);
   v = (v << 1) | get(96);
   v = (v << 1) | get(95);
   v = (v << 1) | get(94);
   v = (v << 1) | get(93);
   return v;
}

uint32_t ds_get_ucodenext()
{
   uint32_t v = 0;
   v = (v << 1) | get(132);
   v = (v << 1) | get(131);
   v = (v << 1) | get(130);
   v = (v << 1) | get(129);
   v = (v << 1) | get(128);
   v = (v << 1) | get(127);
   v = (v << 1) | get(126);
   v = (v << 1) | get(125);
   v = (v << 1) | get(124);
   v = (v << 1) | get(123);
   return v;
}

void ds_set_irq(int v)
{
   set(wiresnow, 5, v);
}

