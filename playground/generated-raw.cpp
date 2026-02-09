
#include <cstdint>
#include <string>

uint8_t wires1[367];
uint8_t wires2[367];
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

static uint8_t mem14[512];
static uint8_t mem15[8192];
static uint8_t mem211[65536];

static void ds_step()
{
   // vectorconnector (unnamed0006)
   set(7,get(116));
   set(8,get(117));
   set(9,get(118));
   set(10,get(119));
   set(11,get(120));
   set(12,get(121));
   set(13,get(122));
   set(14,get(123));
   // vectorconnector (unnamed0007)
   set(15,get(75));
   set(16,get(76));
   set(17,get(77));
   set(18,get(78));
   // mux (unnamed0008)
   uint32_t selector8 = 0b0000;
   if (get(18)) selector8 |= 0b1000;
   if (get(17)) selector8 |= 0b0100;
   if (get(16)) selector8 |= 0b0010;
   if (get(15)) selector8 |= 0b0001;
   switch (selector8)
   {
   case 0:
      set(19,get(0));
      break;
   case 1:
      set(19,get(7));
      break;
   case 2:
      set(19,get(20));
      break;
   case 3:
      set(19,get(8));
      break;
   case 4:
      set(19,get(21));
      break;
   case 5:
      set(19,get(9));
      break;
   case 6:
      set(19,get(22));
      break;
   case 7:
      set(19,get(10));
      break;
   case 8:
      set(19,get(23));
      break;
   case 9:
      set(19,get(11));
      break;
   case 10:
      set(19,get(24));
      break;
   case 11:
   case 12:
   case 13:
   case 14:
   case 15:
      set(19,get(2));
      break;
   }
   // not (unnamed0009)
   set(20,(1-get(7)));
   // not (unnamed0010)
   set(21,(1-get(8)));
   // not (unnamed0011)
   set(22,(1-get(9)));
   // not (unnamed0012)
   set(23,(1-get(10)));
   // not (unnamed0013)
   set(24,(1-get(11)));
   // memory (UCODEADDRSTORE)
   uint32_t address14 = 0b00000000;
   if (get(115)) address14 |= 0b10000000;
   if (get(114)) address14 |= 0b01000000;
   if (get(113)) address14 |= 0b00100000;
   if (get(112)) address14 |= 0b00010000;
   if (get(111)) address14 |= 0b00001000;
   if (get(110)) address14 |= 0b00000100;
   if (get(109)) address14 |= 0b00000010;
   if (get(108)) address14 |= 0b00000001;
   address14 *= 2;
   uint64_t word14 = 0;
   if (((1-get(0))&(1-get(0))&get(1)))
   {
      set(34,mem14[address14] & 0b00000010);
      set(33,mem14[address14++] & 0b00000001);
      set(32,mem14[address14] & 0b10000000);
      set(31,mem14[address14] & 0b01000000);
      set(30,mem14[address14] & 0b00100000);
      set(29,mem14[address14] & 0b00010000);
      set(28,mem14[address14] & 0b00001000);
      set(27,mem14[address14] & 0b00000100);
      set(26,mem14[address14] & 0b00000010);
      set(25,mem14[address14++] & 0b00000001);
   }
   else
   {
      set(34,0);
      set(33,0);
      set(32,0);
      set(31,0);
      set(30,0);
      set(29,0);
      set(28,0);
      set(27,0);
      set(26,0);
      set(25,0);
   }
   if (((1-get(0))&(1-get(1))))
   {
      uint8_t word;
      word = 0;
      if (get(2)) word |= 0b00000010;
      if (get(2)) word |= 0b00000001;
      mem14[address14++] = word;
      word = 0;
      if (get(2)) word |= 0b10000000;
      if (get(2)) word |= 0b01000000;
      if (get(2)) word |= 0b00100000;
      if (get(2)) word |= 0b00010000;
      if (get(2)) word |= 0b00001000;
      if (get(2)) word |= 0b00000100;
      if (get(2)) word |= 0b00000010;
      if (get(2)) word |= 0b00000001;
      mem14[address14++] = word;
   }
   // memory (UCODESTORE)
   uint32_t address15 = 0b0000000000;
   if (get(107)) address15 |= 0b1000000000;
   if (get(106)) address15 |= 0b0100000000;
   if (get(105)) address15 |= 0b0010000000;
   if (get(104)) address15 |= 0b0001000000;
   if (get(103)) address15 |= 0b0000100000;
   if (get(102)) address15 |= 0b0000010000;
   if (get(101)) address15 |= 0b0000001000;
   if (get(100)) address15 |= 0b0000000100;
   if (get(99)) address15 |= 0b0000000010;
   if (get(98)) address15 |= 0b0000000001;
   address15 *= 8;
   uint64_t word15 = 0;
   if (((1-get(0))&(1-get(0))&get(1)))
   {
      set(97,mem15[address15] & 0b01000000);
      set(96,mem15[address15] & 0b00100000);
      set(95,mem15[address15] & 0b00010000);
      set(94,mem15[address15] & 0b00001000);
      set(93,mem15[address15] & 0b00000100);
      set(92,mem15[address15] & 0b00000010);
      set(91,mem15[address15++] & 0b00000001);
      set(90,mem15[address15] & 0b10000000);
      set(89,mem15[address15] & 0b01000000);
      set(88,mem15[address15] & 0b00100000);
      set(87,mem15[address15] & 0b00010000);
      set(86,mem15[address15] & 0b00001000);
      set(85,mem15[address15] & 0b00000100);
      set(84,mem15[address15] & 0b00000010);
      set(83,mem15[address15++] & 0b00000001);
      set(82,mem15[address15] & 0b10000000);
      set(81,mem15[address15] & 0b01000000);
      set(80,mem15[address15] & 0b00100000);
      set(79,mem15[address15] & 0b00010000);
      set(78,mem15[address15] & 0b00001000);
      set(77,mem15[address15] & 0b00000100);
      set(76,mem15[address15] & 0b00000010);
      set(75,mem15[address15++] & 0b00000001);
      set(74,mem15[address15] & 0b10000000);
      set(73,mem15[address15] & 0b01000000);
      set(72,mem15[address15] & 0b00100000);
      set(71,mem15[address15] & 0b00010000);
      set(70,mem15[address15] & 0b00001000);
      set(69,mem15[address15] & 0b00000100);
      set(68,mem15[address15] & 0b00000010);
      set(67,mem15[address15++] & 0b00000001);
      set(66,mem15[address15] & 0b10000000);
      set(65,mem15[address15] & 0b01000000);
      set(64,mem15[address15] & 0b00100000);
      set(63,mem15[address15] & 0b00010000);
      set(62,mem15[address15] & 0b00001000);
      set(61,mem15[address15] & 0b00000100);
      set(60,mem15[address15] & 0b00000010);
      set(59,mem15[address15++] & 0b00000001);
      set(58,mem15[address15] & 0b10000000);
      set(57,mem15[address15] & 0b01000000);
      set(56,mem15[address15] & 0b00100000);
      set(55,mem15[address15] & 0b00010000);
      set(54,mem15[address15] & 0b00001000);
      set(53,mem15[address15] & 0b00000100);
      set(52,mem15[address15] & 0b00000010);
      set(51,mem15[address15++] & 0b00000001);
      set(50,mem15[address15] & 0b10000000);
      set(49,mem15[address15] & 0b01000000);
      set(48,mem15[address15] & 0b00100000);
      set(47,mem15[address15] & 0b00010000);
      set(46,mem15[address15] & 0b00001000);
      set(45,mem15[address15] & 0b00000100);
      set(44,mem15[address15] & 0b00000010);
      set(43,mem15[address15++] & 0b00000001);
      set(42,mem15[address15] & 0b10000000);
      set(41,mem15[address15] & 0b01000000);
      set(40,mem15[address15] & 0b00100000);
      set(39,mem15[address15] & 0b00010000);
      set(38,mem15[address15] & 0b00001000);
      set(37,mem15[address15] & 0b00000100);
      set(36,mem15[address15] & 0b00000010);
      set(35,mem15[address15++] & 0b00000001);
   }
   else
   {
      set(97,0);
      set(96,0);
      set(95,0);
      set(94,0);
      set(93,0);
      set(92,0);
      set(91,0);
      set(90,0);
      set(89,0);
      set(88,0);
      set(87,0);
      set(86,0);
      set(85,0);
      set(84,0);
      set(83,0);
      set(82,0);
      set(81,0);
      set(80,0);
      set(79,0);
      set(78,0);
      set(77,0);
      set(76,0);
      set(75,0);
      set(74,0);
      set(73,0);
      set(72,0);
      set(71,0);
      set(70,0);
      set(69,0);
      set(68,0);
      set(67,0);
      set(66,0);
      set(65,0);
      set(64,0);
      set(63,0);
      set(62,0);
      set(61,0);
      set(60,0);
      set(59,0);
      set(58,0);
      set(57,0);
      set(56,0);
      set(55,0);
      set(54,0);
      set(53,0);
      set(52,0);
      set(51,0);
      set(50,0);
      set(49,0);
      set(48,0);
      set(47,0);
      set(46,0);
      set(45,0);
      set(44,0);
      set(43,0);
      set(42,0);
      set(41,0);
      set(40,0);
      set(39,0);
      set(38,0);
      set(37,0);
      set(36,0);
      set(35,0);
   }
   if (((1-get(0))&(1-get(1))))
   {
      uint8_t word;
      word = 0;
      if (get(2)) word |= 0b01000000;
      if (get(2)) word |= 0b00100000;
      if (get(2)) word |= 0b00010000;
      if (get(2)) word |= 0b00001000;
      if (get(2)) word |= 0b00000100;
      if (get(2)) word |= 0b00000010;
      if (get(2)) word |= 0b00000001;
      mem15[address15++] = word;
      word = 0;
      if (get(2)) word |= 0b10000000;
      if (get(2)) word |= 0b01000000;
      if (get(2)) word |= 0b00100000;
      if (get(2)) word |= 0b00010000;
      if (get(2)) word |= 0b00001000;
      if (get(2)) word |= 0b00000100;
      if (get(2)) word |= 0b00000010;
      if (get(2)) word |= 0b00000001;
      mem15[address15++] = word;
      word = 0;
      if (get(2)) word |= 0b10000000;
      if (get(2)) word |= 0b01000000;
      if (get(2)) word |= 0b00100000;
      if (get(2)) word |= 0b00010000;
      if (get(2)) word |= 0b00001000;
      if (get(2)) word |= 0b00000100;
      if (get(2)) word |= 0b00000010;
      if (get(2)) word |= 0b00000001;
      mem15[address15++] = word;
      word = 0;
      if (get(2)) word |= 0b10000000;
      if (get(2)) word |= 0b01000000;
      if (get(2)) word |= 0b00100000;
      if (get(2)) word |= 0b00010000;
      if (get(2)) word |= 0b00001000;
      if (get(2)) word |= 0b00000100;
      if (get(2)) word |= 0b00000010;
      if (get(2)) word |= 0b00000001;
      mem15[address15++] = word;
      word = 0;
      if (get(2)) word |= 0b10000000;
      if (get(2)) word |= 0b01000000;
      if (get(2)) word |= 0b00100000;
      if (get(2)) word |= 0b00010000;
      if (get(2)) word |= 0b00001000;
      if (get(2)) word |= 0b00000100;
      if (get(2)) word |= 0b00000010;
      if (get(2)) word |= 0b00000001;
      mem15[address15++] = word;
      word = 0;
      if (get(2)) word |= 0b10000000;
      if (get(2)) word |= 0b01000000;
      if (get(2)) word |= 0b00100000;
      if (get(2)) word |= 0b00010000;
      if (get(2)) word |= 0b00001000;
      if (get(2)) word |= 0b00000100;
      if (get(2)) word |= 0b00000010;
      if (get(2)) word |= 0b00000001;
      mem15[address15++] = word;
      word = 0;
      if (get(2)) word |= 0b10000000;
      if (get(2)) word |= 0b01000000;
      if (get(2)) word |= 0b00100000;
      if (get(2)) word |= 0b00010000;
      if (get(2)) word |= 0b00001000;
      if (get(2)) word |= 0b00000100;
      if (get(2)) word |= 0b00000010;
      if (get(2)) word |= 0b00000001;
      mem15[address15++] = word;
      word = 0;
      if (get(2)) word |= 0b10000000;
      if (get(2)) word |= 0b01000000;
      if (get(2)) word |= 0b00100000;
      if (get(2)) word |= 0b00010000;
      if (get(2)) word |= 0b00001000;
      if (get(2)) word |= 0b00000100;
      if (get(2)) word |= 0b00000010;
      if (get(2)) word |= 0b00000001;
      mem15[address15++] = word;
   }
   // vectorconnector (unnamed0017)
   set(108,get(171));
   set(109,get(172));
   set(110,get(173));
   set(111,get(174));
   set(112,get(175));
   set(113,get(176));
   set(114,get(177));
   set(115,get(178));
   // vectorconnector (unnamed0018)
   set(116,get(611));
   set(117,get(582));
   set(118,get(588));
   set(119,get(594));
   set(120,get(613));
   set(121,get(573));
   set(122,get(0));
   set(123,get(0));
   // wireconnector (unnamed0019)
   set(124,get(4));
   // wireconnector (unnamed0020)
   set(125,get(3));
   // wireconnector (unnamed0021)
   set(126,get(5));
   // wireconnector (unnamed0022)
   set(127,get(146));
   // mux (ADDRMUX)
   uint32_t selector23 = 0b00;
   if (get(146)) selector23 |= 0b10;
   if (get(148)) selector23 |= 0b01;
   switch (selector23)
   {
   case 0:
      set(128,get(159));
      set(129,get(160));
      set(130,get(161));
      set(131,get(162));
      set(132,get(163));
      set(133,get(164));
      set(134,get(165));
      set(135,get(166));
      set(136,get(167));
      set(137,get(168));
      break;
   case 1:
      set(128,get(25));
      set(129,get(26));
      set(130,get(27));
      set(131,get(28));
      set(132,get(29));
      set(133,get(30));
      set(134,get(31));
      set(135,get(32));
      set(136,get(33));
      set(137,get(34));
      break;
   case 2:
      set(128,get(149));
      set(129,get(150));
      set(130,get(151));
      set(131,get(152));
      set(132,get(153));
      set(133,get(154));
      set(134,get(155));
      set(135,get(156));
      set(136,get(157));
      set(137,get(158));
      break;
   case 3:
      set(128,get(2));
      set(129,get(2));
      set(130,get(2));
      set(131,get(2));
      set(132,get(2));
      set(133,get(2));
      set(134,get(2));
      set(135,get(2));
      set(136,get(2));
      set(137,get(2));
      break;
   }
   // mux (JMPMUX)
   uint32_t selector24 = 0b0;
   if (get(19)) selector24 |= 0b1;
   switch (selector24)
   {
   case 0:
      set(138,get(1));
      set(139,get(0));
      set(140,get(0));
      set(141,get(0));
      break;
   case 1:
      set(138,get(71));
      set(139,get(72));
      set(140,get(73));
      set(141,get(74));
      break;
   }
   // not (unnamed0025)
   set(142,(1-get(126)));
   // and (unnamed0026)
   set(143,(get(121)&get(142)));
   // and (unnamed0027)
   set(144,(get(143)&get(79)));
   // not (unnamed0028)
   set(145,(1-get(124)));
   // or (unnamed0029)
   set(146,(get(145)|get(144)));
   // not (unnamed0030)
   set(147,(1-get(146)));
   // and (unnamed0031)
   set(148,(get(79)&get(147)));
   // mux (HWVECTORMUX)
   uint32_t selector32 = 0b0;
   if (get(124)) selector32 |= 0b1;
   switch (selector32)
   {
   case 0:
      set(149,get(0));
      set(150,get(0));
      set(151,get(0));
      set(152,get(0));
      set(153,get(0));
      set(154,get(0));
      set(155,get(0));
      set(156,get(0));
      set(157,get(0));
      set(158,get(0));
      break;
   case 1:
      set(149,get(0));
      set(150,get(0));
      set(151,get(0));
      set(152,get(1));
      set(153,get(0));
      set(154,get(0));
      set(155,get(0));
      set(156,get(0));
      set(157,get(0));
      set(158,get(0));
      break;
   }
   // adder (UADDR)
   uint32_t a33 = 0b00000000000;
   if (get(107)) a33 |= 0b01000000000;
   if (get(106)) a33 |= 0b00100000000;
   if (get(105)) a33 |= 0b00010000000;
   if (get(104)) a33 |= 0b00001000000;
   if (get(103)) a33 |= 0b00000100000;
   if (get(102)) a33 |= 0b00000010000;
   if (get(101)) a33 |= 0b00000001000;
   if (get(100)) a33 |= 0b00000000100;
   if (get(99)) a33 |= 0b00000000010;
   if (get(98)) a33 |= 0b00000000001;
   uint32_t b33 = 0b00000000000;
   if (get(141)) b33 |= 0b01000000000;
   if (get(141)) b33 |= 0b00100000000;
   if (get(141)) b33 |= 0b00010000000;
   if (get(141)) b33 |= 0b00001000000;
   if (get(141)) b33 |= 0b00000100000;
   if (get(141)) b33 |= 0b00000010000;
   if (get(141)) b33 |= 0b00000001000;
   if (get(140)) b33 |= 0b00000000100;
   if (get(139)) b33 |= 0b00000000010;
   if (get(138)) b33 |= 0b00000000001;
   uint32_t c33 = 0b0;
   auto sum33 = a33 + b33 + c33;
   set(169,(sum33 & 0b10000000000)?1:0);
   set(168,(sum33 & 0b01000000000)?1:0);
   set(167,(sum33 & 0b00100000000)?1:0);
   set(166,(sum33 & 0b00010000000)?1:0);
   set(165,(sum33 & 0b00001000000)?1:0);
   set(164,(sum33 & 0b00000100000)?1:0);
   set(163,(sum33 & 0b00000010000)?1:0);
   set(162,(sum33 & 0b00000001000)?1:0);
   set(161,(sum33 & 0b00000000100)?1:0);
   set(160,(sum33 & 0b00000000010)?1:0);
   set(159,(sum33 & 0b00000000001)?1:0);
   auto sign33 = 0b1000000000;
   auto overflow33 = (((a33&sign33)==(b33&sign33)) && ((a33&sign33)!=(sum33&sign33)))?1:0;
   set(170,overflow33);
   // bus (databus)
   set(171,(get(724)|get(623)));
   set(172,(get(725)|get(624)));
   set(173,(get(726)|get(625)));
   set(174,(get(727)|get(626)));
   set(175,(get(728)|get(627)));
   set(176,(get(729)|get(628)));
   set(177,(get(730)|get(629)));
   set(178,(get(731)|get(630)));
   // driver (unnamed0035)
   if (get(2))
   {
      set(194,get(2));
      set(193,get(2));
      set(192,get(2));
      set(191,get(2));
      set(190,get(2));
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
   }
   else
   {
      set(194,0);
      set(193,0);
      set(192,0);
      set(191,0);
      set(190,0);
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
   }
   // adder (CYCLEADD)
   uint32_t a37 = 0b00000000000000000;
   if (get(210)) a37 |= 0b01000000000000000;
   if (get(209)) a37 |= 0b00100000000000000;
   if (get(208)) a37 |= 0b00010000000000000;
   if (get(207)) a37 |= 0b00001000000000000;
   if (get(206)) a37 |= 0b00000100000000000;
   if (get(205)) a37 |= 0b00000010000000000;
   if (get(204)) a37 |= 0b00000001000000000;
   if (get(203)) a37 |= 0b00000000100000000;
   if (get(202)) a37 |= 0b00000000010000000;
   if (get(201)) a37 |= 0b00000000001000000;
   if (get(200)) a37 |= 0b00000000000100000;
   if (get(199)) a37 |= 0b00000000000010000;
   if (get(198)) a37 |= 0b00000000000001000;
   if (get(197)) a37 |= 0b00000000000000100;
   if (get(196)) a37 |= 0b00000000000000010;
   if (get(195)) a37 |= 0b00000000000000001;
   uint32_t b37 = 0b00000000000000001;
   uint32_t c37 = 0b0;
   auto sum37 = a37 + b37 + c37;
   set(227,(sum37 & 0b10000000000000000)?1:0);
   set(226,(sum37 & 0b01000000000000000)?1:0);
   set(225,(sum37 & 0b00100000000000000)?1:0);
   set(224,(sum37 & 0b00010000000000000)?1:0);
   set(223,(sum37 & 0b00001000000000000)?1:0);
   set(222,(sum37 & 0b00000100000000000)?1:0);
   set(221,(sum37 & 0b00000010000000000)?1:0);
   set(220,(sum37 & 0b00000001000000000)?1:0);
   set(219,(sum37 & 0b00000000100000000)?1:0);
   set(218,(sum37 & 0b00000000010000000)?1:0);
   set(217,(sum37 & 0b00000000001000000)?1:0);
   set(216,(sum37 & 0b00000000000100000)?1:0);
   set(215,(sum37 & 0b00000000000010000)?1:0);
   set(214,(sum37 & 0b00000000000001000)?1:0);
   set(213,(sum37 & 0b00000000000000100)?1:0);
   set(212,(sum37 & 0b00000000000000010)?1:0);
   set(211,(sum37 & 0b00000000000000001)?1:0);
   auto sign37 = 0b1000000000000000;
   auto overflow37 = (((a37&sign37)==(b37&sign37)) && ((a37&sign37)!=(sum37&sign37)))?1:0;
   set(228,overflow37);
   // mux (CYCLEMUX)
   uint32_t selector38 = 0b0;
   if (get(124)) selector38 |= 0b1;
   switch (selector38)
   {
   case 0:
      set(229,get(0));
      set(230,get(0));
      set(231,get(0));
      set(232,get(0));
      set(233,get(0));
      set(234,get(0));
      set(235,get(0));
      set(236,get(0));
      set(237,get(0));
      set(238,get(0));
      set(239,get(0));
      set(240,get(0));
      set(241,get(0));
      set(242,get(0));
      set(243,get(0));
      set(244,get(0));
      break;
   case 1:
      set(229,get(211));
      set(230,get(212));
      set(231,get(213));
      set(232,get(214));
      set(233,get(215));
      set(234,get(216));
      set(235,get(217));
      set(236,get(218));
      set(237,get(219));
      set(238,get(220));
      set(239,get(221));
      set(240,get(222));
      set(241,get(223));
      set(242,get(224));
      set(243,get(225));
      set(244,get(226));
      break;
   }
   // mux (MUXSRCPCH)
   uint32_t selector39 = 0b0;
   if (get(46)) selector39 |= 0b1;
   switch (selector39)
   {
   case 0:
      set(245,get(647));
      set(246,get(648));
      set(247,get(649));
      set(248,get(650));
      set(249,get(651));
      set(250,get(652));
      set(251,get(653));
      set(252,get(654));
      break;
   case 1:
      set(245,get(171));
      set(246,get(172));
      set(247,get(173));
      set(248,get(174));
      set(249,get(175));
      set(250,get(176));
      set(251,get(177));
      set(252,get(178));
      break;
   }
   // mux (MUXSRCPCL)
   uint32_t selector40 = 0b0;
   if (get(46)) selector40 |= 0b1;
   switch (selector40)
   {
   case 0:
      set(253,get(639));
      set(254,get(640));
      set(255,get(641));
      set(256,get(642));
      set(257,get(643));
      set(258,get(644));
      set(259,get(645));
      set(260,get(646));
      break;
   case 1:
      set(253,get(171));
      set(254,get(172));
      set(255,get(173));
      set(256,get(174));
      set(257,get(175));
      set(258,get(176));
      set(259,get(177));
      set(260,get(178));
      break;
   }
   // mux (MUXSRCSPH)
   uint32_t selector41 = 0b0;
   if (get(47)) selector41 |= 0b1;
   switch (selector41)
   {
   case 0:
      set(261,get(647));
      set(262,get(648));
      set(263,get(649));
      set(264,get(650));
      set(265,get(651));
      set(266,get(652));
      set(267,get(653));
      set(268,get(654));
      break;
   case 1:
      set(261,get(171));
      set(262,get(172));
      set(263,get(173));
      set(264,get(174));
      set(265,get(175));
      set(266,get(176));
      set(267,get(177));
      set(268,get(178));
      break;
   }
   // mux (MUXSRCSPL)
   uint32_t selector42 = 0b0;
   if (get(47)) selector42 |= 0b1;
   switch (selector42)
   {
   case 0:
      set(269,get(639));
      set(270,get(640));
      set(271,get(641));
      set(272,get(642));
      set(273,get(643));
      set(274,get(644));
      set(275,get(645));
      set(276,get(646));
      break;
   case 1:
      set(269,get(171));
      set(270,get(172));
      set(271,get(173));
      set(272,get(174));
      set(273,get(175));
      set(274,get(176));
      set(275,get(177));
      set(276,get(178));
      break;
   }
   // mux (MUXSRCXH)
   uint32_t selector43 = 0b00;
   if (get(49)) selector43 |= 0b10;
   if (get(48)) selector43 |= 0b01;
   switch (selector43)
   {
   case 0:
      set(277,get(647));
      set(278,get(648));
      set(279,get(649));
      set(280,get(650));
      set(281,get(651));
      set(282,get(652));
      set(283,get(653));
      set(284,get(654));
      break;
   case 1:
      set(277,get(171));
      set(278,get(172));
      set(279,get(173));
      set(280,get(174));
      set(281,get(175));
      set(282,get(176));
      set(283,get(177));
      set(284,get(178));
      break;
   case 2:
      set(277,get(481));
      set(278,get(482));
      set(279,get(483));
      set(280,get(484));
      set(281,get(485));
      set(282,get(486));
      set(283,get(487));
      set(284,get(488));
      break;
   case 3:
      set(277,get(2));
      set(278,get(2));
      set(279,get(2));
      set(280,get(2));
      set(281,get(2));
      set(282,get(2));
      set(283,get(2));
      set(284,get(2));
      break;
   }
   // mux (MUXSRCXL)
   uint32_t selector44 = 0b00;
   if (get(49)) selector44 |= 0b10;
   if (get(48)) selector44 |= 0b01;
   switch (selector44)
   {
   case 0:
      set(285,get(639));
      set(286,get(640));
      set(287,get(641));
      set(288,get(642));
      set(289,get(643));
      set(290,get(644));
      set(291,get(645));
      set(292,get(646));
      break;
   case 1:
      set(285,get(171));
      set(286,get(172));
      set(287,get(173));
      set(288,get(174));
      set(289,get(175));
      set(290,get(176));
      set(291,get(177));
      set(292,get(178));
      break;
   case 2:
      set(285,get(481));
      set(286,get(482));
      set(287,get(483));
      set(288,get(484));
      set(289,get(485));
      set(290,get(486));
      set(291,get(487));
      set(292,get(488));
      break;
   case 3:
      set(285,get(2));
      set(286,get(2));
      set(287,get(2));
      set(288,get(2));
      set(289,get(2));
      set(290,get(2));
      set(291,get(2));
      set(292,get(2));
      break;
   }
   // mux (MUXSRCT2)
   uint32_t selector45 = 0b0;
   if (get(50)) selector45 |= 0b1;
   switch (selector45)
   {
   case 0:
      set(293,get(171));
      set(294,get(172));
      set(295,get(173));
      set(296,get(174));
      set(297,get(175));
      set(298,get(176));
      set(299,get(177));
      set(300,get(178));
      break;
   case 1:
      set(293,get(481));
      set(294,get(482));
      set(295,get(483));
      set(296,get(484));
      set(297,get(485));
      set(298,get(486));
      set(299,get(487));
      set(300,get(488));
      break;
   }
   // mux (MUXSRCAH)
   uint32_t selector46 = 0b00;
   if (get(52)) selector46 |= 0b10;
   if (get(51)) selector46 |= 0b01;
   switch (selector46)
   {
   case 0:
      set(301,get(647));
      set(302,get(648));
      set(303,get(649));
      set(304,get(650));
      set(305,get(651));
      set(306,get(652));
      set(307,get(653));
      set(308,get(654));
      break;
   case 1:
      set(301,get(171));
      set(302,get(172));
      set(303,get(173));
      set(304,get(174));
      set(305,get(175));
      set(306,get(176));
      set(307,get(177));
      set(308,get(178));
      break;
   case 2:
      set(301,get(481));
      set(302,get(482));
      set(303,get(483));
      set(304,get(484));
      set(305,get(485));
      set(306,get(486));
      set(307,get(487));
      set(308,get(488));
      break;
   case 3:
      set(301,get(2));
      set(302,get(2));
      set(303,get(2));
      set(304,get(2));
      set(305,get(2));
      set(306,get(2));
      set(307,get(2));
      set(308,get(2));
      break;
   }
   // mux (MUXSRCAL)
   uint32_t selector47 = 0b00;
   if (get(52)) selector47 |= 0b10;
   if (get(51)) selector47 |= 0b01;
   switch (selector47)
   {
   case 0:
      set(309,get(639));
      set(310,get(640));
      set(311,get(641));
      set(312,get(642));
      set(313,get(643));
      set(314,get(644));
      set(315,get(645));
      set(316,get(646));
      break;
   case 1:
      set(309,get(171));
      set(310,get(172));
      set(311,get(173));
      set(312,get(174));
      set(313,get(175));
      set(314,get(176));
      set(315,get(177));
      set(316,get(178));
      break;
   case 2:
      set(309,get(481));
      set(310,get(482));
      set(311,get(483));
      set(312,get(484));
      set(313,get(485));
      set(314,get(486));
      set(315,get(487));
      set(316,get(488));
      break;
   case 3:
      set(309,get(2));
      set(310,get(2));
      set(311,get(2));
      set(312,get(2));
      set(313,get(2));
      set(314,get(2));
      set(315,get(2));
      set(316,get(2));
      break;
   }
   // mux (MUXADDR)
   uint32_t selector48 = 0b0;
   if (get(53)) selector48 |= 0b1;
   switch (selector48)
   {
   case 0:
      set(317,get(673));
      set(318,get(674));
      set(319,get(675));
      set(320,get(676));
      set(321,get(677));
      set(322,get(678));
      set(323,get(679));
      set(324,get(680));
      set(325,get(681));
      set(326,get(682));
      set(327,get(683));
      set(328,get(684));
      set(329,get(685));
      set(330,get(686));
      set(331,get(687));
      set(332,get(688));
      break;
   case 1:
      set(317,get(689));
      set(318,get(690));
      set(319,get(691));
      set(320,get(692));
      set(321,get(693));
      set(322,get(694));
      set(323,get(695));
      set(324,get(696));
      set(325,get(697));
      set(326,get(698));
      set(327,get(699));
      set(328,get(700));
      set(329,get(701));
      set(330,get(702));
      set(331,get(703));
      set(332,get(704));
      break;
   }
   // not (unnamed0049)
   set(333,(1-get(127)));
   // and (unnamed0050)
   set(334,(get(80)&get(333)));
   // not (unnamed0052)
   set(336,(1-get(125)));
   // gatedlatch (unnamed0053)
   if (get(0)) set(337,0); else if (get(336)) set(337,get(334));
   // and (unnamed0054)
   set(338,(get(337)&get(125)));
   // not (unnamed0056)
   set(347,(1-get(127)));
   // and (unnamed0057)
   set(348,(get(81)&get(347)));
   // not (unnamed0059)
   set(350,(1-get(125)));
   // gatedlatch (unnamed0060)
   if (get(0)) set(351,0); else if (get(350)) set(351,get(348));
   // and (unnamed0061)
   set(352,(get(351)&get(125)));
   // not (unnamed0064)
   set(362,(1-get(125)));
   // gatedlatch (unnamed0065)
   if (get(0)) set(363,0); else if (get(362)) set(363,get(82));
   // and (unnamed0066)
   set(364,(get(363)&get(125)));
   // not (unnamed0069)
   set(374,(1-get(125)));
   // gatedlatch (unnamed0070)
   if (get(0)) set(375,0); else if (get(374)) set(375,get(83));
   // and (unnamed0071)
   set(376,(get(375)&get(125)));
   // not (unnamed0074)
   set(386,(1-get(125)));
   // gatedlatch (unnamed0075)
   if (get(0)) set(387,0); else if (get(386)) set(387,get(84));
   // and (unnamed0076)
   set(388,(get(387)&get(125)));
   // not (unnamed0079)
   set(398,(1-get(125)));
   // gatedlatch (unnamed0080)
   if (get(0)) set(399,0); else if (get(398)) set(399,get(85));
   // and (unnamed0081)
   set(400,(get(399)&get(125)));
   // not (unnamed0084)
   set(410,(1-get(125)));
   // gatedlatch (unnamed0085)
   if (get(0)) set(411,0); else if (get(410)) set(411,get(86));
   // and (unnamed0086)
   set(412,(get(411)&get(125)));
   // not (unnamed0089)
   set(422,(1-get(125)));
   // gatedlatch (unnamed0090)
   if (get(0)) set(423,0); else if (get(422)) set(423,get(87));
   // and (unnamed0091)
   set(424,(get(423)&get(125)));
   // not (unnamed0094)
   set(434,(1-get(125)));
   // gatedlatch (unnamed0095)
   if (get(0)) set(435,0); else if (get(434)) set(435,get(88));
   // and (unnamed0096)
   set(436,(get(435)&get(125)));
   // not (unnamed0099)
   set(446,(1-get(125)));
   // gatedlatch (unnamed0100)
   if (get(0)) set(447,0); else if (get(446)) set(447,get(89));
   // and (unnamed0101)
   set(448,(get(447)&get(125)));
   // not (unnamed0104)
   set(458,(1-get(125)));
   // gatedlatch (unnamed0105)
   if (get(0)) set(459,0); else if (get(458)) set(459,get(90));
   // and (unnamed0106)
   set(460,(get(459)&get(125)));
   // not (unnamed0109)
   set(470,(1-get(125)));
   // gatedlatch (unnamed0110)
   if (get(0)) set(471,0); else if (get(470)) set(471,get(91));
   // and (unnamed0111)
   set(472,(get(471)&get(125)));
   // mux (alu)
   uint32_t selector114 = 0b0000;
   if (get(59)) selector114 |= 0b1000;
   if (get(58)) selector114 |= 0b0100;
   if (get(57)) selector114 |= 0b0010;
   if (get(56)) selector114 |= 0b0001;
   switch (selector114)
   {
   case 0:
      set(481,get(491));
      set(482,get(492));
      set(483,get(493));
      set(484,get(494));
      set(485,get(495));
      set(486,get(496));
      set(487,get(497));
      set(488,get(498));
      break;
   case 1:
      set(481,get(499));
      set(482,get(500));
      set(483,get(501));
      set(484,get(502));
      set(485,get(503));
      set(486,get(504));
      set(487,get(505));
      set(488,get(506));
      break;
   case 2:
      set(481,get(536));
      set(482,get(537));
      set(483,get(538));
      set(484,get(539));
      set(485,get(540));
      set(486,get(541));
      set(487,get(542));
      set(488,get(543));
      break;
   case 3:
      set(481,get(544));
      set(482,get(545));
      set(483,get(546));
      set(484,get(547));
      set(485,get(548));
      set(486,get(549));
      set(487,get(550));
      set(488,get(551));
      break;
   case 4:
      set(481,get(552));
      set(482,get(553));
      set(483,get(554));
      set(484,get(555));
      set(485,get(556));
      set(486,get(557));
      set(487,get(558));
      set(488,get(559));
      break;
   case 5:
      set(481,get(560));
      set(482,get(561));
      set(483,get(562));
      set(484,get(563));
      set(485,get(564));
      set(486,get(565));
      set(487,get(566));
      set(488,get(567));
      break;
   case 6:
      set(481,get(508));
      set(482,get(509));
      set(483,get(510));
      set(484,get(511));
      set(485,get(512));
      set(486,get(513));
      set(487,get(514));
      set(488,get(515));
      break;
   case 7:
      set(481,get(526));
      set(482,get(527));
      set(483,get(528));
      set(484,get(529));
      set(485,get(530));
      set(486,get(531));
      set(487,get(532));
      set(488,get(533));
      break;
   case 8:
      set(481,get(507));
      set(482,get(491));
      set(483,get(492));
      set(484,get(493));
      set(485,get(494));
      set(486,get(495));
      set(487,get(496));
      set(488,get(497));
      break;
   case 9:
      set(481,get(492));
      set(482,get(493));
      set(483,get(494));
      set(484,get(495));
      set(485,get(496));
      set(486,get(497));
      set(487,get(498));
      set(488,get(507));
      break;
   case 10:
   case 11:
   case 12:
   case 13:
   case 14:
   case 15:
      set(481,get(2));
      set(482,get(2));
      set(483,get(2));
      set(484,get(2));
      set(485,get(2));
      set(486,get(2));
      set(487,get(2));
      set(488,get(2));
      break;
   }
   // mux (aluc)
   uint32_t selector115 = 0b0000;
   if (get(59)) selector115 |= 0b1000;
   if (get(58)) selector115 |= 0b0100;
   if (get(57)) selector115 |= 0b0010;
   if (get(56)) selector115 |= 0b0001;
   switch (selector115)
   {
   case 0:
   case 1:
   case 2:
   case 3:
   case 4:
   case 5:
      set(489,get(0));
      break;
   case 6:
      set(489,get(516));
      break;
   case 7:
      set(489,get(534));
      break;
   case 8:
      set(489,get(498));
      break;
   case 9:
      set(489,get(491));
      break;
   case 10:
   case 11:
   case 12:
   case 13:
   case 14:
   case 15:
      set(489,get(2));
      break;
   }
   // mux (aluv)
   uint32_t selector116 = 0b0000;
   if (get(59)) selector116 |= 0b1000;
   if (get(58)) selector116 |= 0b0100;
   if (get(57)) selector116 |= 0b0010;
   if (get(56)) selector116 |= 0b0001;
   switch (selector116)
   {
   case 0:
   case 1:
   case 2:
   case 3:
   case 4:
   case 5:
   case 8:
   case 9:
      set(490,get(0));
      break;
   case 6:
      set(490,get(517));
      break;
   case 7:
      set(490,get(535));
      break;
   case 10:
   case 11:
   case 12:
   case 13:
   case 14:
   case 15:
      set(490,get(2));
      break;
   }
   // vectorconnector (unnamed0117)
   set(491,get(614));
   set(492,get(615));
   set(493,get(616));
   set(494,get(617));
   set(495,get(618));
   set(496,get(619));
   set(497,get(620));
   set(498,get(621));
   // vectorconnector (unnamed0118)
   set(499,get(171));
   set(500,get(172));
   set(501,get(173));
   set(502,get(174));
   set(503,get(175));
   set(504,get(176));
   set(505,get(177));
   set(506,get(178));
   // wireconnector (unnamed0119)
   set(507,get(622));
   // adder (ALUADC)
   uint32_t a120 = 0b000000000;
   if (get(498)) a120 |= 0b010000000;
   if (get(497)) a120 |= 0b001000000;
   if (get(496)) a120 |= 0b000100000;
   if (get(495)) a120 |= 0b000010000;
   if (get(494)) a120 |= 0b000001000;
   if (get(493)) a120 |= 0b000000100;
   if (get(492)) a120 |= 0b000000010;
   if (get(491)) a120 |= 0b000000001;
   uint32_t b120 = 0b000000000;
   if (get(506)) b120 |= 0b010000000;
   if (get(505)) b120 |= 0b001000000;
   if (get(504)) b120 |= 0b000100000;
   if (get(503)) b120 |= 0b000010000;
   if (get(502)) b120 |= 0b000001000;
   if (get(501)) b120 |= 0b000000100;
   if (get(500)) b120 |= 0b000000010;
   if (get(499)) b120 |= 0b000000001;
   uint32_t c120 = 0b0;
   if (get(507)) c120 |= 0b1;
   auto sum120 = a120 + b120 + c120;
   set(516,(sum120 & 0b100000000)?1:0);
   set(515,(sum120 & 0b010000000)?1:0);
   set(514,(sum120 & 0b001000000)?1:0);
   set(513,(sum120 & 0b000100000)?1:0);
   set(512,(sum120 & 0b000010000)?1:0);
   set(511,(sum120 & 0b000001000)?1:0);
   set(510,(sum120 & 0b000000100)?1:0);
   set(509,(sum120 & 0b000000010)?1:0);
   set(508,(sum120 & 0b000000001)?1:0);
   auto sign120 = 0b10000000;
   auto overflow120 = (((a120&sign120)==(b120&sign120)) && ((a120&sign120)!=(sum120&sign120)))?1:0;
   set(517,overflow120);
   // not (unnamed0121)
   set(518,(1-get(499)));
   // not (unnamed0122)
   set(519,(1-get(500)));
   // not (unnamed0123)
   set(520,(1-get(501)));
   // not (unnamed0124)
   set(521,(1-get(502)));
   // not (unnamed0125)
   set(522,(1-get(503)));
   // not (unnamed0126)
   set(523,(1-get(504)));
   // not (unnamed0127)
   set(524,(1-get(505)));
   // not (unnamed0128)
   set(525,(1-get(506)));
   // adder (ALUSBC)
   uint32_t a129 = 0b000000000;
   if (get(498)) a129 |= 0b010000000;
   if (get(497)) a129 |= 0b001000000;
   if (get(496)) a129 |= 0b000100000;
   if (get(495)) a129 |= 0b000010000;
   if (get(494)) a129 |= 0b000001000;
   if (get(493)) a129 |= 0b000000100;
   if (get(492)) a129 |= 0b000000010;
   if (get(491)) a129 |= 0b000000001;
   uint32_t b129 = 0b000000000;
   if (get(525)) b129 |= 0b010000000;
   if (get(524)) b129 |= 0b001000000;
   if (get(523)) b129 |= 0b000100000;
   if (get(522)) b129 |= 0b000010000;
   if (get(521)) b129 |= 0b000001000;
   if (get(520)) b129 |= 0b000000100;
   if (get(519)) b129 |= 0b000000010;
   if (get(518)) b129 |= 0b000000001;
   uint32_t c129 = 0b0;
   if (get(507)) c129 |= 0b1;
   auto sum129 = a129 + b129 + c129;
   set(534,(sum129 & 0b100000000)?1:0);
   set(533,(sum129 & 0b010000000)?1:0);
   set(532,(sum129 & 0b001000000)?1:0);
   set(531,(sum129 & 0b000100000)?1:0);
   set(530,(sum129 & 0b000010000)?1:0);
   set(529,(sum129 & 0b000001000)?1:0);
   set(528,(sum129 & 0b000000100)?1:0);
   set(527,(sum129 & 0b000000010)?1:0);
   set(526,(sum129 & 0b000000001)?1:0);
   auto sign129 = 0b10000000;
   auto overflow129 = (((a129&sign129)==(b129&sign129)) && ((a129&sign129)!=(sum129&sign129)))?1:0;
   set(535,overflow129);
   // and (unnamed0130)
   set(536,(get(491)&get(499)));
   // and (unnamed0131)
   set(537,(get(492)&get(500)));
   // and (unnamed0132)
   set(538,(get(493)&get(501)));
   // and (unnamed0133)
   set(539,(get(494)&get(502)));
   // and (unnamed0134)
   set(540,(get(495)&get(503)));
   // and (unnamed0135)
   set(541,(get(496)&get(504)));
   // and (unnamed0136)
   set(542,(get(497)&get(505)));
   // and (unnamed0137)
   set(543,(get(498)&get(506)));
   // or (unnamed0138)
   set(544,(get(491)|get(499)));
   // or (unnamed0139)
   set(545,(get(492)|get(500)));
   // or (unnamed0140)
   set(546,(get(493)|get(501)));
   // or (unnamed0141)
   set(547,(get(494)|get(502)));
   // or (unnamed0142)
   set(548,(get(495)|get(503)));
   // or (unnamed0143)
   set(549,(get(496)|get(504)));
   // or (unnamed0144)
   set(550,(get(497)|get(505)));
   // or (unnamed0145)
   set(551,(get(498)|get(506)));
   // xor (unnamed0146)
   set(552,(get(491)^get(499)));
   // xor (unnamed0147)
   set(553,(get(492)^get(500)));
   // xor (unnamed0148)
   set(554,(get(493)^get(501)));
   // xor (unnamed0149)
   set(555,(get(494)^get(502)));
   // xor (unnamed0150)
   set(556,(get(495)^get(503)));
   // xor (unnamed0151)
   set(557,(get(496)^get(504)));
   // xor (unnamed0152)
   set(558,(get(497)^get(505)));
   // xor (unnamed0153)
   set(559,(get(498)^get(506)));
   // not (unnamed0154)
   set(560,(1-get(491)));
   // not (unnamed0155)
   set(561,(1-get(492)));
   // not (unnamed0156)
   set(562,(1-get(493)));
   // not (unnamed0157)
   set(563,(1-get(494)));
   // not (unnamed0158)
   set(564,(1-get(495)));
   // not (unnamed0159)
   set(565,(1-get(496)));
   // not (unnamed0160)
   set(566,(1-get(497)));
   // not (unnamed0161)
   set(567,(1-get(498)));
   // mux (EMUX)
   uint32_t selector162 = 0b0;
   if (get(65)) selector162 |= 0b1;
   switch (selector162)
   {
   case 0:
      set(568,get(66));
      break;
   case 1:
      set(568,get(176));
      break;
   }
   // not (unnamed0164)
   set(570,(1-get(125)));
   // gatedlatch (unnamed0165)
   if (get(0)) set(571,0); else if (get(570)) set(571,get(96));
   // and (unnamed0166)
   set(572,(get(571)&get(125)));
   // mux (FMUX)
   uint32_t selector168 = 0b0;
   if (get(67)) selector168 |= 0b1;
   switch (selector168)
   {
   case 0:
      set(575,get(488));
      set(576,get(489));
      set(577,get(490));
      break;
   case 1:
      set(575,get(172));
      set(576,get(173));
      set(577,get(174));
      break;
   }
   // not (unnamed0170)
   set(579,(1-get(125)));
   // gatedlatch (unnamed0171)
   if (get(0)) set(580,0); else if (get(579)) set(580,get(92));
   // and (unnamed0172)
   set(581,(get(580)&get(125)));
   // not (unnamed0175)
   set(585,(1-get(125)));
   // gatedlatch (unnamed0176)
   if (get(0)) set(586,0); else if (get(585)) set(586,get(94));
   // and (unnamed0177)
   set(587,(get(586)&get(125)));
   // not (unnamed0180)
   set(591,(1-get(125)));
   // gatedlatch (unnamed0181)
   if (get(0)) set(592,0); else if (get(591)) set(592,get(95));
   // and (unnamed0182)
   set(593,(get(592)&get(125)));
   // or (unnamed0184)
   set(596,(get(481)|get(482)|get(483)|get(484)|get(485)|get(486)|get(487)|get(488)));
   // not (unnamed0185)
   set(597,(1-get(596)));
   // or (unnamed0186)
   set(598,(get(401)|get(402)|get(403)|get(404)|get(405)|get(406)|get(407)|get(408)|get(389)|get(390)|get(391)|get(392)|get(393)|get(394)|get(395)|get(396)));
   // not (unnamed0187)
   set(599,(1-get(598)));
   // or (unnamed0188)
   set(600,(get(425)|get(426)|get(427)|get(428)|get(429)|get(430)|get(431)|get(432)|get(413)|get(414)|get(415)|get(416)|get(417)|get(418)|get(419)|get(420)));
   // not (unnamed0189)
   set(601,(1-get(600)));
   // or (unnamed0190)
   set(602,(get(285)|get(286)|get(287)|get(288)|get(289)|get(290)|get(291)|get(292)));
   // or (unnamed0191)
   set(603,(get(277)|get(278)|get(279)|get(280)|get(281)|get(282)|get(283)|get(284)));
   // or (unnamed0192)
   set(604,(get(603)|get(602)));
   // not (unnamed0193)
   set(605,(1-get(604)));
   // mux (ZMUX)
   uint32_t selector194 = 0b000;
   if (get(70)) selector194 |= 0b100;
   if (get(69)) selector194 |= 0b010;
   if (get(68)) selector194 |= 0b001;
   switch (selector194)
   {
   case 0:
      set(606,get(597));
      break;
   case 1:
      set(606,get(171));
      break;
   case 2:
      set(606,get(599));
      break;
   case 3:
      set(606,get(601));
      break;
   case 4:
      set(606,get(605));
      break;
   case 5:
   case 6:
   case 7:
      set(606,get(2));
      break;
   }
   // not (unnamed0196)
   set(608,(1-get(125)));
   // gatedlatch (unnamed0197)
   if (get(0)) set(609,0); else if (get(608)) set(609,get(93));
   // and (unnamed0198)
   set(610,(get(609)&get(125)));
   // not (unnamed0200)
   set(613,(1-get(126)));
   // mux (ALUMUXL)
   uint32_t selector201 = 0b0000;
   if (get(64)) selector201 |= 0b1000;
   if (get(63)) selector201 |= 0b0100;
   if (get(62)) selector201 |= 0b0010;
   if (get(61)) selector201 |= 0b0001;
   switch (selector201)
   {
   case 0:
      set(614,get(339));
      set(615,get(340));
      set(616,get(341));
      set(617,get(342));
      set(618,get(343));
      set(619,get(344));
      set(620,get(345));
      set(621,get(346));
      break;
   case 1:
      set(614,get(353));
      set(615,get(354));
      set(616,get(355));
      set(617,get(356));
      set(618,get(357));
      set(619,get(358));
      set(620,get(359));
      set(621,get(360));
      break;
   case 2:
      set(614,get(365));
      set(615,get(366));
      set(616,get(367));
      set(617,get(368));
      set(618,get(369));
      set(619,get(370));
      set(620,get(371));
      set(621,get(372));
      break;
   case 3:
      set(614,get(377));
      set(615,get(378));
      set(616,get(379));
      set(617,get(380));
      set(618,get(381));
      set(619,get(382));
      set(620,get(383));
      set(621,get(384));
      break;
   case 4:
      set(614,get(389));
      set(615,get(390));
      set(616,get(391));
      set(617,get(392));
      set(618,get(393));
      set(619,get(394));
      set(620,get(395));
      set(621,get(396));
      break;
   case 5:
      set(614,get(401));
      set(615,get(402));
      set(616,get(403));
      set(617,get(404));
      set(618,get(405));
      set(619,get(406));
      set(620,get(407));
      set(621,get(408));
      break;
   case 6:
      set(614,get(413));
      set(615,get(414));
      set(616,get(415));
      set(617,get(416));
      set(618,get(417));
      set(619,get(418));
      set(620,get(419));
      set(621,get(420));
      break;
   case 7:
      set(614,get(425));
      set(615,get(426));
      set(616,get(427));
      set(617,get(428));
      set(618,get(429));
      set(619,get(430));
      set(620,get(431));
      set(621,get(432));
      break;
   case 8:
      set(614,get(437));
      set(615,get(438));
      set(616,get(439));
      set(617,get(440));
      set(618,get(441));
      set(619,get(442));
      set(620,get(443));
      set(621,get(444));
      break;
   case 9:
      set(614,get(611));
      set(615,get(582));
      set(616,get(588));
      set(617,get(594));
      set(618,get(613));
      set(619,get(573));
      set(620,get(0));
      set(621,get(0));
      break;
   case 10:
      set(614,get(461));
      set(615,get(462));
      set(616,get(463));
      set(617,get(464));
      set(618,get(465));
      set(619,get(466));
      set(620,get(467));
      set(621,get(468));
      break;
   case 11:
      set(614,get(1));
      set(615,get(1));
      set(616,get(1));
      set(617,get(1));
      set(618,get(1));
      set(619,get(1));
      set(620,get(1));
      set(621,get(1));
      break;
   case 12:
      set(614,get(0));
      set(615,get(0));
      set(616,get(0));
      set(617,get(0));
      set(618,get(0));
      set(619,get(0));
      set(620,get(0));
      set(621,get(0));
      break;
   case 13:
      set(614,get(1));
      set(615,get(0));
      set(616,get(0));
      set(617,get(0));
      set(618,get(0));
      set(619,get(0));
      set(620,get(0));
      set(621,get(0));
      break;
   case 14:
   case 15:
      set(614,get(2));
      set(615,get(2));
      set(616,get(2));
      set(617,get(2));
      set(618,get(2));
      set(619,get(2));
      set(620,get(2));
      set(621,get(2));
      break;
   }
   // mux (ALUCIN)
   uint32_t selector202 = 0b00;
   if (get(55)) selector202 |= 0b10;
   if (get(54)) selector202 |= 0b01;
   switch (selector202)
   {
   case 0:
      set(622,get(0));
      break;
   case 1:
      set(622,get(1));
      break;
   case 2:
      set(622,get(588));
      break;
   case 3:
      set(622,get(582));
      break;
   }
   // driver (ALUDRV)
   if (get(60))
   {
      set(630,get(488));
      set(629,get(487));
      set(628,get(486));
      set(627,get(485));
      set(626,get(484));
      set(625,get(483));
      set(624,get(482));
      set(623,get(481));
   }
   else
   {
      set(630,0);
      set(629,0);
      set(628,0);
      set(627,0);
      set(626,0);
      set(625,0);
      set(624,0);
      set(623,0);
   }
   // mux (NEXTADD)
   uint32_t selector204 = 0b000;
   if (get(42)) selector204 |= 0b100;
   if (get(41)) selector204 |= 0b010;
   if (get(40)) selector204 |= 0b001;
   switch (selector204)
   {
   case 0:
      set(631,get(0));
      set(632,get(0));
      set(633,get(0));
      set(634,get(0));
      set(635,get(0));
      set(636,get(0));
      set(637,get(0));
      set(638,get(0));
      break;
   case 1:
      set(631,get(1));
      set(632,get(0));
      set(633,get(0));
      set(634,get(0));
      set(635,get(0));
      set(636,get(0));
      set(637,get(0));
      set(638,get(0));
      break;
   case 2:
      set(631,get(0));
      set(632,get(1));
      set(633,get(0));
      set(634,get(0));
      set(635,get(0));
      set(636,get(0));
      set(637,get(0));
      set(638,get(0));
      break;
   case 3:
      set(631,get(1));
      set(632,get(1));
      set(633,get(1));
      set(634,get(1));
      set(635,get(1));
      set(636,get(1));
      set(637,get(1));
      set(638,get(1));
      break;
   case 4:
      set(631,get(0));
      set(632,get(1));
      set(633,get(1));
      set(634,get(1));
      set(635,get(1));
      set(636,get(1));
      set(637,get(1));
      set(638,get(1));
      break;
   case 5:
      set(631,get(171));
      set(632,get(172));
      set(633,get(173));
      set(634,get(174));
      set(635,get(175));
      set(636,get(176));
      set(637,get(177));
      set(638,get(178));
      break;
   case 6:
   case 7:
      set(631,get(2));
      set(632,get(2));
      set(633,get(2));
      set(634,get(2));
      set(635,get(2));
      set(636,get(2));
      set(637,get(2));
      set(638,get(2));
      break;
   }
   // adder (unnamed0205)
   uint32_t a205 = 0b00000000000000000;
   if (get(332)) a205 |= 0b01000000000000000;
   if (get(331)) a205 |= 0b00100000000000000;
   if (get(330)) a205 |= 0b00010000000000000;
   if (get(329)) a205 |= 0b00001000000000000;
   if (get(328)) a205 |= 0b00000100000000000;
   if (get(327)) a205 |= 0b00000010000000000;
   if (get(326)) a205 |= 0b00000001000000000;
   if (get(325)) a205 |= 0b00000000100000000;
   if (get(324)) a205 |= 0b00000000010000000;
   if (get(323)) a205 |= 0b00000000001000000;
   if (get(322)) a205 |= 0b00000000000100000;
   if (get(321)) a205 |= 0b00000000000010000;
   if (get(320)) a205 |= 0b00000000000001000;
   if (get(319)) a205 |= 0b00000000000000100;
   if (get(318)) a205 |= 0b00000000000000010;
   if (get(317)) a205 |= 0b00000000000000001;
   uint32_t b205 = 0b00000000000000000;
   if (get(638)) b205 |= 0b01000000000000000;
   if (get(638)) b205 |= 0b00100000000000000;
   if (get(638)) b205 |= 0b00010000000000000;
   if (get(638)) b205 |= 0b00001000000000000;
   if (get(638)) b205 |= 0b00000100000000000;
   if (get(638)) b205 |= 0b00000010000000000;
   if (get(638)) b205 |= 0b00000001000000000;
   if (get(638)) b205 |= 0b00000000100000000;
   if (get(638)) b205 |= 0b00000000010000000;
   if (get(637)) b205 |= 0b00000000001000000;
   if (get(636)) b205 |= 0b00000000000100000;
   if (get(635)) b205 |= 0b00000000000010000;
   if (get(634)) b205 |= 0b00000000000001000;
   if (get(633)) b205 |= 0b00000000000000100;
   if (get(632)) b205 |= 0b00000000000000010;
   if (get(631)) b205 |= 0b00000000000000001;
   uint32_t c205 = 0b0;
   auto sum205 = a205 + b205 + c205;
   set(655,(sum205 & 0b10000000000000000)?1:0);
   set(654,(sum205 & 0b01000000000000000)?1:0);
   set(653,(sum205 & 0b00100000000000000)?1:0);
   set(652,(sum205 & 0b00010000000000000)?1:0);
   set(651,(sum205 & 0b00001000000000000)?1:0);
   set(650,(sum205 & 0b00000100000000000)?1:0);
   set(649,(sum205 & 0b00000010000000000)?1:0);
   set(648,(sum205 & 0b00000001000000000)?1:0);
   set(647,(sum205 & 0b00000000100000000)?1:0);
   set(646,(sum205 & 0b00000000010000000)?1:0);
   set(645,(sum205 & 0b00000000001000000)?1:0);
   set(644,(sum205 & 0b00000000000100000)?1:0);
   set(643,(sum205 & 0b00000000000010000)?1:0);
   set(642,(sum205 & 0b00000000000001000)?1:0);
   set(641,(sum205 & 0b00000000000000100)?1:0);
   set(640,(sum205 & 0b00000000000000010)?1:0);
   set(639,(sum205 & 0b00000000000000001)?1:0);
   auto sign205 = 0b1000000000000000;
   auto overflow205 = (((a205&sign205)==(b205&sign205)) && ((a205&sign205)!=(sum205&sign205)))?1:0;
   set(656,overflow205);
   // mux (ADDROFF)
   uint32_t selector206 = 0b000;
   if (get(45)) selector206 |= 0b100;
   if (get(44)) selector206 |= 0b010;
   if (get(43)) selector206 |= 0b001;
   switch (selector206)
   {
   case 0:
      set(657,get(0));
      set(658,get(0));
      set(659,get(0));
      set(660,get(0));
      set(661,get(0));
      set(662,get(0));
      set(663,get(0));
      set(664,get(0));
      set(665,get(0));
      set(666,get(0));
      set(667,get(0));
      set(668,get(0));
      set(669,get(0));
      set(670,get(0));
      set(671,get(0));
      set(672,get(0));
      break;
   case 1:
      set(657,get(71));
      set(658,get(72));
      set(659,get(73));
      set(660,get(74));
      set(661,get(74));
      set(662,get(74));
      set(663,get(74));
      set(664,get(74));
      set(665,get(74));
      set(666,get(74));
      set(667,get(74));
      set(668,get(74));
      set(669,get(74));
      set(670,get(74));
      set(671,get(74));
      set(672,get(74));
      break;
   case 2:
      set(657,get(473));
      set(658,get(474));
      set(659,get(475));
      set(660,get(476));
      set(661,get(477));
      set(662,get(478));
      set(663,get(479));
      set(664,get(480));
      set(665,get(480));
      set(666,get(480));
      set(667,get(480));
      set(668,get(480));
      set(669,get(480));
      set(670,get(480));
      set(671,get(480));
      set(672,get(480));
      break;
   case 3:
      set(657,get(473));
      set(658,get(474));
      set(659,get(475));
      set(660,get(476));
      set(661,get(477));
      set(662,get(478));
      set(663,get(479));
      set(664,get(480));
      set(665,get(0));
      set(666,get(0));
      set(667,get(0));
      set(668,get(0));
      set(669,get(0));
      set(670,get(0));
      set(671,get(0));
      set(672,get(0));
      break;
   case 4:
      set(657,get(473));
      set(658,get(474));
      set(659,get(475));
      set(660,get(476));
      set(661,get(477));
      set(662,get(478));
      set(663,get(479));
      set(664,get(480));
      set(665,get(449));
      set(666,get(450));
      set(667,get(451));
      set(668,get(452));
      set(669,get(453));
      set(670,get(454));
      set(671,get(455));
      set(672,get(456));
      break;
   case 5:
      set(657,get(473));
      set(658,get(474));
      set(659,get(475));
      set(660,get(476));
      set(661,get(477));
      set(662,get(478));
      set(663,get(479));
      set(664,get(480));
      set(665,get(461));
      set(666,get(462));
      set(667,get(463));
      set(668,get(464));
      set(669,get(465));
      set(670,get(466));
      set(671,get(467));
      set(672,get(468));
      break;
   case 6:
      set(657,get(401));
      set(658,get(402));
      set(659,get(403));
      set(660,get(404));
      set(661,get(405));
      set(662,get(406));
      set(663,get(407));
      set(664,get(408));
      set(665,get(389));
      set(666,get(390));
      set(667,get(391));
      set(668,get(392));
      set(669,get(393));
      set(670,get(394));
      set(671,get(395));
      set(672,get(396));
      break;
   case 7:
      set(657,get(425));
      set(658,get(426));
      set(659,get(427));
      set(660,get(428));
      set(661,get(429));
      set(662,get(430));
      set(663,get(431));
      set(664,get(432));
      set(665,get(413));
      set(666,get(414));
      set(667,get(415));
      set(668,get(416));
      set(669,get(417));
      set(670,get(418));
      set(671,get(419));
      set(672,get(420));
      break;
   }
   // mux (BASEADDR)
   uint32_t selector207 = 0b000;
   if (get(39)) selector207 |= 0b100;
   if (get(38)) selector207 |= 0b010;
   if (get(37)) selector207 |= 0b001;
   switch (selector207)
   {
   case 0:
      set(673,get(353));
      set(674,get(354));
      set(675,get(355));
      set(676,get(356));
      set(677,get(357));
      set(678,get(358));
      set(679,get(359));
      set(680,get(360));
      set(681,get(339));
      set(682,get(340));
      set(683,get(341));
      set(684,get(342));
      set(685,get(343));
      set(686,get(344));
      set(687,get(345));
      set(688,get(346));
      break;
   case 1:
      set(673,get(377));
      set(674,get(378));
      set(675,get(379));
      set(676,get(380));
      set(677,get(381));
      set(678,get(382));
      set(679,get(383));
      set(680,get(384));
      set(681,get(365));
      set(682,get(366));
      set(683,get(367));
      set(684,get(368));
      set(685,get(369));
      set(686,get(370));
      set(687,get(371));
      set(688,get(372));
      break;
   case 2:
      set(673,get(401));
      set(674,get(402));
      set(675,get(403));
      set(676,get(404));
      set(677,get(405));
      set(678,get(406));
      set(679,get(407));
      set(680,get(408));
      set(681,get(389));
      set(682,get(390));
      set(683,get(391));
      set(684,get(392));
      set(685,get(393));
      set(686,get(394));
      set(687,get(395));
      set(688,get(396));
      break;
   case 3:
      set(673,get(425));
      set(674,get(426));
      set(675,get(427));
      set(676,get(428));
      set(677,get(429));
      set(678,get(430));
      set(679,get(431));
      set(680,get(432));
      set(681,get(413));
      set(682,get(414));
      set(683,get(415));
      set(684,get(416));
      set(685,get(417));
      set(686,get(418));
      set(687,get(419));
      set(688,get(420));
      break;
   case 4:
      set(673,get(473));
      set(674,get(474));
      set(675,get(475));
      set(676,get(476));
      set(677,get(477));
      set(678,get(478));
      set(679,get(479));
      set(680,get(480));
      set(681,get(449));
      set(682,get(450));
      set(683,get(451));
      set(684,get(452));
      set(685,get(453));
      set(686,get(454));
      set(687,get(455));
      set(688,get(456));
      break;
   case 5:
      set(673,get(473));
      set(674,get(474));
      set(675,get(475));
      set(676,get(476));
      set(677,get(477));
      set(678,get(478));
      set(679,get(479));
      set(680,get(480));
      set(681,get(461));
      set(682,get(462));
      set(683,get(463));
      set(684,get(464));
      set(685,get(465));
      set(686,get(466));
      set(687,get(467));
      set(688,get(468));
      break;
   case 6:
      set(673,get(0));
      set(674,get(0));
      set(675,get(0));
      set(676,get(0));
      set(677,get(0));
      set(678,get(0));
      set(679,get(0));
      set(680,get(0));
      set(681,get(0));
      set(682,get(0));
      set(683,get(0));
      set(684,get(0));
      set(685,get(0));
      set(686,get(0));
      set(687,get(0));
      set(688,get(0));
      break;
   case 7:
      set(673,get(2));
      set(674,get(2));
      set(675,get(2));
      set(676,get(2));
      set(677,get(2));
      set(678,get(2));
      set(679,get(2));
      set(680,get(2));
      set(681,get(2));
      set(682,get(2));
      set(683,get(2));
      set(684,get(2));
      set(685,get(2));
      set(686,get(2));
      set(687,get(2));
      set(688,get(2));
      break;
   }
   // adder (ADDADR)
   uint32_t a208 = 0b00000000000000000;
   if (get(688)) a208 |= 0b01000000000000000;
   if (get(687)) a208 |= 0b00100000000000000;
   if (get(686)) a208 |= 0b00010000000000000;
   if (get(685)) a208 |= 0b00001000000000000;
   if (get(684)) a208 |= 0b00000100000000000;
   if (get(683)) a208 |= 0b00000010000000000;
   if (get(682)) a208 |= 0b00000001000000000;
   if (get(681)) a208 |= 0b00000000100000000;
   if (get(680)) a208 |= 0b00000000010000000;
   if (get(679)) a208 |= 0b00000000001000000;
   if (get(678)) a208 |= 0b00000000000100000;
   if (get(677)) a208 |= 0b00000000000010000;
   if (get(676)) a208 |= 0b00000000000001000;
   if (get(675)) a208 |= 0b00000000000000100;
   if (get(674)) a208 |= 0b00000000000000010;
   if (get(673)) a208 |= 0b00000000000000001;
   uint32_t b208 = 0b00000000000000000;
   if (get(672)) b208 |= 0b01000000000000000;
   if (get(671)) b208 |= 0b00100000000000000;
   if (get(670)) b208 |= 0b00010000000000000;
   if (get(669)) b208 |= 0b00001000000000000;
   if (get(668)) b208 |= 0b00000100000000000;
   if (get(667)) b208 |= 0b00000010000000000;
   if (get(666)) b208 |= 0b00000001000000000;
   if (get(665)) b208 |= 0b00000000100000000;
   if (get(664)) b208 |= 0b00000000010000000;
   if (get(663)) b208 |= 0b00000000001000000;
   if (get(662)) b208 |= 0b00000000000100000;
   if (get(661)) b208 |= 0b00000000000010000;
   if (get(660)) b208 |= 0b00000000000001000;
   if (get(659)) b208 |= 0b00000000000000100;
   if (get(658)) b208 |= 0b00000000000000010;
   if (get(657)) b208 |= 0b00000000000000001;
   uint32_t c208 = 0b0;
   auto sum208 = a208 + b208 + c208;
   set(705,(sum208 & 0b10000000000000000)?1:0);
   set(704,(sum208 & 0b01000000000000000)?1:0);
   set(703,(sum208 & 0b00100000000000000)?1:0);
   set(702,(sum208 & 0b00010000000000000)?1:0);
   set(701,(sum208 & 0b00001000000000000)?1:0);
   set(700,(sum208 & 0b00000100000000000)?1:0);
   set(699,(sum208 & 0b00000010000000000)?1:0);
   set(698,(sum208 & 0b00000001000000000)?1:0);
   set(697,(sum208 & 0b00000000100000000)?1:0);
   set(696,(sum208 & 0b00000000010000000)?1:0);
   set(695,(sum208 & 0b00000000001000000)?1:0);
   set(694,(sum208 & 0b00000000000100000)?1:0);
   set(693,(sum208 & 0b00000000000010000)?1:0);
   set(692,(sum208 & 0b00000000000001000)?1:0);
   set(691,(sum208 & 0b00000000000000100)?1:0);
   set(690,(sum208 & 0b00000000000000010)?1:0);
   set(689,(sum208 & 0b00000000000000001)?1:0);
   auto sign208 = 0b1000000000000000;
   auto overflow208 = (((a208&sign208)==(b208&sign208)) && ((a208&sign208)!=(sum208&sign208)))?1:0;
   set(706,overflow208);
   // driver (ADDR)
   if (get(723))
   {
      set(722,get(704));
      set(721,get(703));
      set(720,get(702));
      set(719,get(701));
      set(718,get(700));
      set(717,get(699));
      set(716,get(698));
      set(715,get(697));
      set(714,get(696));
      set(713,get(695));
      set(712,get(694));
      set(711,get(693));
      set(710,get(692));
      set(709,get(691));
      set(708,get(690));
      set(707,get(689));
   }
   else
   {
      set(722,0);
      set(721,0);
      set(720,0);
      set(719,0);
      set(718,0);
      set(717,0);
      set(716,0);
      set(715,0);
      set(714,0);
      set(713,0);
      set(712,0);
      set(711,0);
      set(710,0);
      set(709,0);
      set(708,0);
      set(707,0);
   }
   // or (unnamed0210)
   set(723,(get(35)|get(36)));
   // memory (RAM)
   uint32_t address211 = 0b0000000000000000;
   if (get(722)) address211 |= 0b1000000000000000;
   if (get(721)) address211 |= 0b0100000000000000;
   if (get(720)) address211 |= 0b0010000000000000;
   if (get(719)) address211 |= 0b0001000000000000;
   if (get(718)) address211 |= 0b0000100000000000;
   if (get(717)) address211 |= 0b0000010000000000;
   if (get(716)) address211 |= 0b0000001000000000;
   if (get(715)) address211 |= 0b0000000100000000;
   if (get(714)) address211 |= 0b0000000010000000;
   if (get(713)) address211 |= 0b0000000001000000;
   if (get(712)) address211 |= 0b0000000000100000;
   if (get(711)) address211 |= 0b0000000000010000;
   if (get(710)) address211 |= 0b0000000000001000;
   if (get(709)) address211 |= 0b0000000000000100;
   if (get(708)) address211 |= 0b0000000000000010;
   if (get(707)) address211 |= 0b0000000000000001;
   address211 *= 1;
   uint64_t word211 = 0;
   if (((1-get(0))&(1-get(733))&get(732)))
   {
      set(731,mem211[address211] & 0b10000000);
      set(730,mem211[address211] & 0b01000000);
      set(729,mem211[address211] & 0b00100000);
      set(728,mem211[address211] & 0b00010000);
      set(727,mem211[address211] & 0b00001000);
      set(726,mem211[address211] & 0b00000100);
      set(725,mem211[address211] & 0b00000010);
      set(724,mem211[address211++] & 0b00000001);
   }
   else
   {
      set(731,0);
      set(730,0);
      set(729,0);
      set(728,0);
      set(727,0);
      set(726,0);
      set(725,0);
      set(724,0);
   }
   if (((1-get(0))&(1-get(732))))
   {
      uint8_t word;
      word = 0;
      if (get(178)) word |= 0b10000000;
      if (get(177)) word |= 0b01000000;
      if (get(176)) word |= 0b00100000;
      if (get(175)) word |= 0b00010000;
      if (get(174)) word |= 0b00001000;
      if (get(173)) word |= 0b00000100;
      if (get(172)) word |= 0b00000010;
      if (get(171)) word |= 0b00000001;
      mem211[address211++] = word;
   }
   // not (unnamed0212)
   set(732,(1-get(36)));
   // not (unnamed0213)
   set(733,(1-get(35)));
   if (isrising(3))
   {
      // reset (RESET)
      static int countdown1 = 5;
      if (countdown1 > 0)
         countdown1--;
      set(4, countdown1 == 0);
   }
   if (isrising(125))
   {
      // clockedlatch (unnamed0016)
      set(107,get(137));
      set(106,get(136));
      set(105,get(135));
      set(104,get(134));
      set(103,get(133));
      set(102,get(132));
      set(101,get(131));
      set(100,get(130));
      set(99,get(129));
      set(98,get(128));
      // clockedlatch (CYCLES)
      set(210,get(244));
      set(209,get(243));
      set(208,get(242));
      set(207,get(241));
      set(206,get(240));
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
   }
   if (isrising(338))
   {
      // clockedlatch (PCH)
      set(346,get(252));
      set(345,get(251));
      set(344,get(250));
      set(343,get(249));
      set(342,get(248));
      set(341,get(247));
      set(340,get(246));
      set(339,get(245));
   }
   if (isrising(352))
   {
      // clockedlatch (PCL)
      set(360,get(260));
      set(359,get(259));
      set(358,get(258));
      set(357,get(257));
      set(356,get(256));
      set(355,get(255));
      set(354,get(254));
      set(353,get(253));
   }
   if (isrising(364))
   {
      // clockedlatch (SPH)
      set(372,get(268));
      set(371,get(267));
      set(370,get(266));
      set(369,get(265));
      set(368,get(264));
      set(367,get(263));
      set(366,get(262));
      set(365,get(261));
   }
   if (isrising(376))
   {
      // clockedlatch (SPL)
      set(384,get(276));
      set(383,get(275));
      set(382,get(274));
      set(381,get(273));
      set(380,get(272));
      set(379,get(271));
      set(378,get(270));
      set(377,get(269));
   }
   if (isrising(388))
   {
      // clockedlatch (XH)
      set(396,get(284));
      set(395,get(283));
      set(394,get(282));
      set(393,get(281));
      set(392,get(280));
      set(391,get(279));
      set(390,get(278));
      set(389,get(277));
   }
   if (isrising(400))
   {
      // clockedlatch (XL)
      set(408,get(292));
      set(407,get(291));
      set(406,get(290));
      set(405,get(289));
      set(404,get(288));
      set(403,get(287));
      set(402,get(286));
      set(401,get(285));
   }
   if (isrising(412))
   {
      // clockedlatch (YH)
      set(420,get(284));
      set(419,get(283));
      set(418,get(282));
      set(417,get(281));
      set(416,get(280));
      set(415,get(279));
      set(414,get(278));
      set(413,get(277));
   }
   if (isrising(424))
   {
      // clockedlatch (YL)
      set(432,get(292));
      set(431,get(291));
      set(430,get(290));
      set(429,get(289));
      set(428,get(288));
      set(427,get(287));
      set(426,get(286));
      set(425,get(285));
   }
   if (isrising(436))
   {
      // clockedlatch (A)
      set(444,get(316));
      set(443,get(315));
      set(442,get(314));
      set(441,get(313));
      set(440,get(312));
      set(439,get(311));
      set(438,get(310));
      set(437,get(309));
   }
   if (isrising(448))
   {
      // clockedlatch (TH1)
      set(456,get(308));
      set(455,get(307));
      set(454,get(306));
      set(453,get(305));
      set(452,get(304));
      set(451,get(303));
      set(450,get(302));
      set(449,get(301));
   }
   if (isrising(460))
   {
      // clockedlatch (TH2)
      set(468,get(300));
      set(467,get(299));
      set(466,get(298));
      set(465,get(297));
      set(464,get(296));
      set(463,get(295));
      set(462,get(294));
      set(461,get(293));
   }
   if (isrising(472))
   {
      // clockedlatch (TL)
      set(480,get(316));
      set(479,get(315));
      set(478,get(314));
      set(477,get(313));
      set(476,get(312));
      set(475,get(311));
      set(474,get(310));
      set(473,get(309));
   }
   if (isrising(572))
   {
      // dff (E)
      set(573,get(568));
      set(574,(1-get(568)));
   }
   if (isrising(581))
   {
      // dff (N)
      set(582,get(575));
      set(583,(1-get(575)));
   }
   if (isrising(587))
   {
      // dff (C)
      set(588,get(576));
      set(589,(1-get(576)));
   }
   if (isrising(593))
   {
      // dff (V)
      set(594,get(577));
      set(595,(1-get(577)));
   }
   if (isrising(610))
   {
      // dff (Z)
      set(611,get(606));
      set(612,(1-get(606)));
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
   static const uint8_t delta14_1[] = {
      0x16,0x00,0x17,0x00,0x19,0x00,0x1C,0x00,0x1F,0x00,0x21,0x00,0x24,0x00,0x10,0x00,
      0x10,0x00,0x26,0x00,0x28,0x00,0x2A,0x00,0x33,0x00,0x35,0x00,0x37,0x00,0x10,0x00,
      0x40,0x00,0x44,0x00,0x47,0x00,0x4B,0x00,0x4F,0x00,0x52,0x00,0x58,0x00,0x5E,0x00,
      0x64,0x00,0x66,0x00,0x68,0x00,0x6A,0x00,0x6C,0x00,0x6E,0x00,0x70,0x00,0x75,0x00,
      0x7A,0x00,0x7E,0x00,0x81,0x00,0x85,0x00,0x89,0x00,0x8C,0x00,0x92,0x00,0x98,0x00,
      0x9E,0x00,0xA0,0x00,0xA2,0x00,0xA4,0x00,0xA6,0x00,0xA8,0x00,0xAA,0x00,0xAF,0x00,
      0xB4,0x00,0xB9,0x00,0x10,0x00,0xBD,0x00,0xC2,0x00,0xC6,0x00,0x10,0x00,0x10,0x00,
      0xCD,0x00,0xD0,0x00,0xD3,0x00,0x10,0x00,0xD7,0x00,0x10,0x00,0xDB,0x00,0xE0,0x00,
      0xE5,0x00,0xEA,0x00,0x10,0x00,0xEE,0x00,0xF3,0x00,0xF7,0x00,0x10,0x00,0x10,0x00,
      0x10,0x00,0xFE,0x01,0x01,0x00,0x10,0x01,0x05,0x01,0x08,0x01,0x0B,0x01,0x0E,0x01,
      0x11,0x01,0x16,0x01,0x1A,0x00,0x10,0x01,0x1F,0x01,0x23,0x00,0x10,0x00,0x10,0x01,
      0x2A,0x01,0x2D,0x00,0x10,0x00,0x10,0x01,0x30,0x01,0x33,0x01,0x36,0x01,0x39,0x01,
      0x3C,0x01,0x41,0x01,0x45,0x00,0x10,0x01,0x4A,0x01,0x4E,0x00,0x10,0x00,0x10,0x01,
      0x55,0x00,0x10,0x00,0x10,0x00,0x10,0x01,0x58,0x01,0x5B,0x00,0x10,0x00,0x10,0x01,
      0x5E,0x01,0x62,0x01,0x66,0x01,0x69,0x01,0x6C,0x01,0x6F,0x01,0x75,0x00,0x10,0x01,
      0x7B,0x01,0x7F,0x01,0x83,0x01,0x86,0x01,0x89,0x01,0x8E,0x00,0x10,0x01,0x91,0x01,
      0x95,0x01,0x99,0x01,0x9C,0x01,0xA0,0x01,0xA4,0x01,0xA7,0x01,0xAD,0x01,0xB3,0x01,
      0xB9,0x01,0xBB,0x01,0xBD,0x01,0xBF,0x01,0xC1,0x01,0xC3,0x01,0xC5,0x00,0x10,0x01,
      0xC7,0x01,0xCB,0x01,0xCE,0x01,0xD2,0x01,0xD6,0x01,0xD9,0x01,0xDF,0x01,0xE5,0x01,
      0xEB,0x01,0xED,0x01,0xEF,0x01,0xF1,0x01,0xF3,0x01,0xF5,0x01,0xF7,0x00,0x10,0x01,
      0xF9,0x01,0xFD,0x02,0x00,0x02,0x04,0x02,0x08,0x02,0x0B,0x02,0x11,0x02,0x17,0x02,
      0x1D,0x02,0x1F,0x02,0x21,0x02,0x23,0x02,0x25,0x02,0x27,0x02,0x29,0x00,0x10,0x02,
      0x2B,0x02,0x2F,0x02,0x32,0x02,0x36,0x02,0x3A,0x02,0x3D,0x02,0x43,0x02,0x49,0x02,
      0x4F,0x02,0x51,0x02,0x53,0x02,0x55,0x02,0x57,0x02,0x59,0x02,0x5B,0x00,0x10,0x02,
      0x5D,0x02,0x61,0x02,0x64,0x02,0x68,0x02,0x6C,0x02,0x6F,0x02,0x75,0x02,0x7B,0x02,
      0x81,0x02,0x83,0x02,0x85,0x02,0x87,0x02,0x89,0x02,0x8B,0x02,0x8D,0x00,0x10,0x02,
      0x97,0x02,0x98,0x02,0x99,0x02,0x9A,0x02,0x9B,0x00,0x10,0x02,0x9D,0x02,0x9E,0x02,
      0x9C,0x02,0x9F,0x00,0x10,0x00,0x10,0x02,0x8F,0x02,0x94,0x02,0xA0,0x02,0xA4,0x02,
      0xA7,0x00,0x10,0x02,0xAA,0x02,0xAD,0x00,0x10,0x02,0xB0,0x02,0xB5,0x02,0xBA,0x02,
      0xBF,0x00,0x10,0x02,0xC4,0x02,0xC9,0x00,0x10,0x02,0xCE,0x02,0xD5,0x02,0xDC,0x02,
      0xE3,0x02,0xE7,0x02,0xEA,0x02,0xEE,0x02,0xF2,0x02,0xF5,0x02,0xFB,0x03,0x01,0x03,
      0x07,0x03,0x09,0x03,0x0B,0x03,0x0D,0x03,0x0F,0x03,0x11,0x03,0x13,0x00,0x10
   };
   memcpy(mem14 + 1, delta14_1, 511);
   // memory (UCODESTORE) init
   static const uint8_t delta15_1[] = {
      0x1E,0x00,0x00,0x2C,0x00,0x40,0x00,0x3E,0x3E,0x20,0xE0,0x30,0x02,0x49,0x19,0x00,
      0x00,0x40,0xF0,0x00,0x00,0x09,0x19,0x00,0x00,0x70
   };
   memcpy(mem15 + 1, delta15_1, 26);
   mem15[31] = 0x21;
   static const uint8_t delta15_64[] = {
      0x20,0x01,0x80,0xF0,0x26,0x00,0x01,0x66,0x00,0x01,0x80,0xF0,0x06,0x00,0x01,0x66,
      0x00,0x01,0x80,0xF0,0x02,0x00,0x01,0x66,0x00,0x00,0x20,0xC0,0x00,0x00,0x09,0x19,
      0x00,0x00,0x40,0xD0,0x00,0x00,0x09,0x19,0x00,0x00,0x70
   };
   memcpy(mem15 + 64, delta15_64, 43);
   mem15[111] = 0x21;
   static const uint8_t delta15_128[] = {
      0x20,0x01,0x80,0xF0,0x26,0x00,0x01,0x66,0x00,0x01,0x80,0xF0,0x06,0x00,0x01,0x66,
      0x00,0x01,0x80,0xF0,0x02,0x00,0x01,0x66,0x00,0x00,0x20,0xA0,0x00,0x00,0x09,0x19,
      0x00,0x00,0x40,0xB0,0x00,0x00,0x09,0x19,0x00,0x00,0x70
   };
   memcpy(mem15 + 128, delta15_128, 43);
   static const uint8_t delta15_175[] = {
      0x21,0x00,0x00,0x70
   };
   memcpy(mem15 + 175, delta15_175, 4);
   static const uint8_t delta15_183[] = {
      0x21,0x06,0x20,0x60,0x00,0x00,0x21,0x00,0x21,0x00,0x00,0x70
   };
   memcpy(mem15 + 183, delta15_183, 12);
   static const uint8_t delta15_199[] = {
      0x21,0x00,0x02,0x60,0x00,0x00,0x00,0x20,0x21,0x00,0x04,0x60,0x00,0x00,0x00,0x20,
      0x21,0x04,0x00,0x70,0x04,0x00,0x00,0x00,0x21,0x00,0x08,0x60,0x00,0x00,0x00,0x20,
      0x21,0x00,0x10,0x60,0x00,0x00,0x00,0x20,0x21,0x04,0x00,0x70,0x06,0x00,0x00,0x00,
      0x21,0x04,0x06,0x00,0x08,0x00,0x00,0x00,0x04,0x00,0x00,0x70
   };
   memcpy(mem15 + 199, delta15_199, 60);
   static const uint8_t delta15_263[] = {
      0x21,0x00,0x00,0xE0,0x00,0x00,0x00,0x10,0x21,0x00,0x01,0x60,0x00,0x00,0x00,0x10,
      0x21,0x00,0x00,0x70
   };
   memcpy(mem15 + 263, delta15_263, 20);
   static const uint8_t delta15_287[] = {
      0x21,0x00,0x01,0x80
   };
   memcpy(mem15 + 287, delta15_287, 4);
   static const uint8_t delta15_295[] = {
      0x08,0x00,0x00,0x70
   };
   memcpy(mem15 + 295, delta15_295, 4);
   static const uint8_t delta15_303[] = {
      0x21,0x00,0x01,0x80,0xF0,0x22,0x00,0x01,0x66,0x00,0x00,0x70
   };
   memcpy(mem15 + 303, delta15_303, 12);
   static const uint8_t delta15_319[] = {
      0x21,0x00,0x01,0x80,0xF0,0x26,0x00,0x01,0x66,0x00,0x00,0x70
   };
   memcpy(mem15 + 319, delta15_319, 12);
   static const uint8_t delta15_335[] = {
      0x21,0x00,0x01,0x80,0xF0,0x22,0x00,0x01,0x66,0x00,0x01,0x80,0xF0,0x12,0x00,0x01,
      0x66,0x00,0x01,0x80,0xF0,0x16,0x00,0x01,0x66,0x00,0x01,0x80,0xF0,0x1A,0x00,0x01,
      0x66,0x00,0x01,0x80,0xF0,0x1E,0x00,0x01,0x66,0x00,0x01,0x80,0xF0,0x26,0x00,0x01,
      0x66,0x00,0x01,0x80,0xF0,0x02,0x00,0x01,0x66,0x00,0x01,0x80,0xF0,0x06,0x00,0x01,
      0x66,0x00,0x00,0x70
   };
   memcpy(mem15 + 335, delta15_335, 68);
   static const uint8_t delta15_407[] = {
      0x21,0x06,0x21,0x80,0x00,0x00,0x21,0x00,0x25,0x00,0x00,0x70
   };
   memcpy(mem15 + 407, delta15_407, 12);
   static const uint8_t delta15_423[] = {
      0x21,0x3E,0x01,0x80,0x03,0x40,0x00,0x00,0x25,0x00,0x00,0x70
   };
   memcpy(mem15 + 423, delta15_423, 12);
   static const uint8_t delta15_439[] = {
      0x21,0x00,0x01,0xC0,0x00,0x00,0x00,0x08,0x25,0x00,0x01,0xA0,0x00,0x00,0x00,0x08,
      0x25,0x3E,0x01,0x80,0x03,0x40,0x00,0x00,0x25,0x00,0x11,0x80,0x00,0x00,0x00,0x20,
      0x25,0x00,0x09,0x80,0x00,0x00,0x00,0x20,0x25,0x00,0x05,0x80,0x00,0x00,0x00,0x20,
      0x25,0x00,0x03,0x80,0x00,0x00,0x00,0x20,0x25,0x00,0x21,0x80,0x00,0x00,0x21,0x00,
      0x25,0x00,0x00,0x70
   };
   memcpy(mem15 + 439, delta15_439, 68);
   static const uint8_t delta15_511[] = {
      0x21,0x00,0x40,0x60,0x00,0x00,0x01,0x00,0x21,0x01,0x00,0x60,0x00,0x00,0x01,0x00,
      0x21,0x06,0x20,0x00,0x00,0x00,0x22,0x00,0x11,0x00,0x00,0x70
   };
   memcpy(mem15 + 511, delta15_511, 28);
   static const uint8_t delta15_543[] = {
      0x21,0x01,0x00,0x60,0x00,0x00,0x01,0x00,0x21,0x06,0x20,0x00,0x00,0x00,0x22,0x03,
      0x05,0x00,0x00,0x70
   };
   memcpy(mem15 + 543, delta15_543, 20);
   static const uint8_t delta15_567[] = {
      0x21,0x00,0x40,0x60,0x00,0x00,0x01,0x00,0x21,0x01,0x00,0x60,0x00,0x00,0x01,0x00,
      0x21,0x06,0x20,0x00,0x00,0x00,0x22,0x06,0x11,0x00,0x00,0x70
   };
   memcpy(mem15 + 567, delta15_567, 28);
   static const uint8_t delta15_599[] = {
      0x21,0x00,0x40,0x60,0x00,0x00,0x01,0x00,0x21,0x01,0x00,0x60,0x00,0x00,0x01,0x00,
      0x21,0x06,0x20,0x00,0x00,0x00,0x22,0x07,0x11,0x00,0x00,0x70
   };
   memcpy(mem15 + 599, delta15_599, 28);
   static const uint8_t delta15_631[] = {
      0x21,0x01,0x00,0x60,0x00,0x00,0x01,0x00,0x21,0x06,0x20,0x00,0x00,0x00,0x22,0x02,
      0x01,0x00,0x00,0x70
   };
   memcpy(mem15 + 631, delta15_631, 20);
   static const uint8_t delta15_655[] = {
      0x21,0x00,0x40,0x60,0x00,0x00,0x01,0x00,0x21,0x01,0x00,0x60,0x00,0x00,0x01,0x00,
      0x21,0x01,0xC0
   };
   memcpy(mem15 + 655, delta15_655, 19);
   static const uint8_t delta15_679[] = {
      0x31,0x01
   };
   memcpy(mem15 + 679, delta15_679, 2);
   static const uint8_t delta15_685[] = {
      0x01,0x00,0x11,0x06,0x20,0x00,0x00,0x00,0x22,0x00,0x15,0x00,0x00,0x70
   };
   memcpy(mem15 + 685, delta15_685, 14);
   static const uint8_t delta15_703[] = {
      0x21,0x00,0x40,0x60,0x00,0x00,0x01,0x00,0x21,0x01,0x00,0x60,0x00,0x00,0x01,0x00,
      0x21,0x01,0xC0
   };
   memcpy(mem15 + 703, delta15_703, 19);
   static const uint8_t delta15_726[] = {
      0x06,0x31,0x01
   };
   memcpy(mem15 + 726, delta15_726, 3);
   static const uint8_t delta15_733[] = {
      0x01,0x06,0x11,0x06,0x20,0x00,0x00,0x00,0x22,0x00,0x15,0x00,0x00,0x70
   };
   memcpy(mem15 + 733, delta15_733, 14);
   static const uint8_t delta15_751[] = {
      0x21,0x00,0x40,0x60,0x00,0x00,0x01,0x00,0x21,0x01,0x00,0x60,0x00,0x00,0x01,0x00,
      0x21,0x01,0xC0
   };
   memcpy(mem15 + 751, delta15_751, 19);
   static const uint8_t delta15_774[] = {
      0x07,0x31,0x01
   };
   memcpy(mem15 + 774, delta15_774, 3);
   static const uint8_t delta15_781[] = {
      0x01,0x07,0x11,0x06,0x20,0x00,0x00,0x00,0x22,0x00,0x15,0x00,0x00,0x70
   };
   memcpy(mem15 + 781, delta15_781, 14);
   static const uint8_t delta15_799[] = {
      0x21,0x06,0x20,0x00,0x00,0x00,0x22,0x00,0x09,0x00,0x00,0x70
   };
   memcpy(mem15 + 799, delta15_799, 12);
   static const uint8_t delta15_815[] = {
      0x21,0x06,0x20,0x00,0x00,0x00,0x22,0x00,0x0D,0x00,0x00,0x70
   };
   memcpy(mem15 + 815, delta15_815, 12);
   static const uint8_t delta15_831[] = {
      0x21,0x06,0x26,0x00,0x00,0x00,0x22,0x00,0x29,0x00,0x00,0x70
   };
   memcpy(mem15 + 831, delta15_831, 12);
   static const uint8_t delta15_847[] = {
      0x21,0x06,0x38,0x00,0x00,0x00,0x22,0x00,0x2D,0x00,0x00,0x70
   };
   memcpy(mem15 + 847, delta15_847, 12);
   static const uint8_t delta15_863[] = {
      0x21,0x06,0x26,0x00,0xF0,0x00,0x22,0x01,0x69,0x00,0x00,0x70
   };
   memcpy(mem15 + 863, delta15_863, 12);
   static const uint8_t delta15_879[] = {
      0x21,0x06,0x38,0x00,0xF0,0x00,0x22,0x01,0x6D,0x00,0x00,0x70
   };
   memcpy(mem15 + 879, delta15_879, 12);
   static const uint8_t delta15_895[] = {
      0x21,0x00,0x40,0x60,0x00,0x00,0x01,0x00,0x21,0x01,0x00,0x60,0x00,0x00,0x01,0x00,
      0x21,0x06,0x80,0x00,0x00,0x34,0xC0,0x80,0x11
   };
   memcpy(mem15 + 895, delta15_895, 25);
   static const uint8_t delta15_924[] = {
      0x2A,0x00,0x00,0x12,0x00,0x00,0x70
   };
   memcpy(mem15 + 924, delta15_924, 7);
   static const uint8_t delta15_935[] = {
      0x21,0x00,0x40,0x60,0x00,0x00,0x01,0x00,0x21,0x01,0x00,0x60,0x00,0x00,0x01,0x00,
      0x21,0x06,0x80,0x00,0x00,0x2C,0xC0,0x80,0x11
   };
   memcpy(mem15 + 935, delta15_935, 25);
   static const uint8_t delta15_964[] = {
      0x2A,0x00,0x00,0x12,0x00,0x00,0x70
   };
   memcpy(mem15 + 964, delta15_964, 7);
   static const uint8_t delta15_975[] = {
      0x21,0x00,0x40,0x60,0x00,0x00,0x01,0x00,0x21,0x01,0x00,0x60,0x00,0x00,0x01,0x00,
      0x21
   };
   memcpy(mem15 + 975, delta15_975, 17);
   static const uint8_t delta15_996[] = {
      0x22,0x00,0x00,0x12,0x00,0x00,0x70
   };
   memcpy(mem15 + 996, delta15_996, 7);
   static const uint8_t delta15_1007[] = {
      0x21,0x01,0x00,0x60,0x00,0x00,0x01,0x00,0x21
   };
   memcpy(mem15 + 1007, delta15_1007, 9);
   static const uint8_t delta15_1020[] = {
      0x22,0x00,0x03,0x06,0x00,0x00,0x70
   };
   memcpy(mem15 + 1020, delta15_1020, 7);
   static const uint8_t delta15_1031[] = {
      0x21,0x00,0x40,0x60,0x00,0x00,0x01,0x00,0x21,0x01,0x00,0x60,0x00,0x00,0x01,0x00,
      0x21
   };
   memcpy(mem15 + 1031, delta15_1031, 17);
   static const uint8_t delta15_1052[] = {
      0x22,0x00,0x06,0x12,0x00,0x00,0x70
   };
   memcpy(mem15 + 1052, delta15_1052, 7);
   static const uint8_t delta15_1063[] = {
      0x21,0x00,0x40,0x60,0x00,0x00,0x01,0x00,0x21,0x01,0x00,0x60,0x00,0x00,0x01,0x00,
      0x21
   };
   memcpy(mem15 + 1063, delta15_1063, 17);
   static const uint8_t delta15_1084[] = {
      0x22,0x00,0x07,0x12,0x00,0x00,0x70
   };
   memcpy(mem15 + 1084, delta15_1084, 7);
   static const uint8_t delta15_1095[] = {
      0x21,0x01,0x00,0x60,0x00,0x00,0x01,0x00,0x21
   };
   memcpy(mem15 + 1095, delta15_1095, 9);
   static const uint8_t delta15_1108[] = {
      0x22,0x00,0x02,0x02,0x00,0x00,0x70
   };
   memcpy(mem15 + 1108, delta15_1108, 7);
   static const uint8_t delta15_1119[] = {
      0x21,0x00,0x40,0x60,0x00,0x00,0x01,0x00,0x21,0x01,0x00,0x60,0x00,0x00,0x01,0x00,
      0x21,0x01,0xC0
   };
   memcpy(mem15 + 1119, delta15_1119, 19);
   static const uint8_t delta15_1143[] = {
      0x31,0x01
   };
   memcpy(mem15 + 1143, delta15_1143, 2);
   static const uint8_t delta15_1149[] = {
      0x01,0x00,0x11
   };
   memcpy(mem15 + 1149, delta15_1149, 3);
   static const uint8_t delta15_1156[] = {
      0x22,0x00,0x00,0x16,0x00,0x00,0x70
   };
   memcpy(mem15 + 1156, delta15_1156, 7);
   static const uint8_t delta15_1167[] = {
      0x21,0x00,0x40,0x60,0x00,0x00,0x01,0x00,0x21,0x01,0x00,0x60,0x00,0x00,0x01,0x00,
      0x21,0x01,0xC0
   };
   memcpy(mem15 + 1167, delta15_1167, 19);
   static const uint8_t delta15_1190[] = {
      0x06,0x31,0x01
   };
   memcpy(mem15 + 1190, delta15_1190, 3);
   static const uint8_t delta15_1197[] = {
      0x01,0x06,0x11
   };
   memcpy(mem15 + 1197, delta15_1197, 3);
   static const uint8_t delta15_1204[] = {
      0x22,0x00,0x00,0x16,0x00,0x00,0x70
   };
   memcpy(mem15 + 1204, delta15_1204, 7);
   static const uint8_t delta15_1215[] = {
      0x21,0x00,0x40,0x60,0x00,0x00,0x01,0x00,0x21,0x01,0x00,0x60,0x00,0x00,0x01,0x00,
      0x21,0x01,0xC0
   };
   memcpy(mem15 + 1215, delta15_1215, 19);
   static const uint8_t delta15_1238[] = {
      0x07,0x31,0x01
   };
   memcpy(mem15 + 1238, delta15_1238, 3);
   static const uint8_t delta15_1245[] = {
      0x01,0x07,0x11
   };
   memcpy(mem15 + 1245, delta15_1245, 3);
   static const uint8_t delta15_1252[] = {
      0x22,0x00,0x00,0x16,0x00,0x00,0x70
   };
   memcpy(mem15 + 1252, delta15_1252, 7);
   mem15[1263] = 0x21;
   static const uint8_t delta15_1268[] = {
      0x22,0x00,0x00,0x0A,0x00,0x00,0x70
   };
   memcpy(mem15 + 1268, delta15_1268, 7);
   mem15[1279] = 0x21;
   static const uint8_t delta15_1284[] = {
      0x22,0x00,0x00,0x0E,0x00,0x00,0x70
   };
   memcpy(mem15 + 1284, delta15_1284, 7);
   static const uint8_t delta15_1295[] = {
      0x21,0x00,0x06,0x00,0x00,0x22,0x00,0x00,0x2A,0x00,0x00,0x70
   };
   memcpy(mem15 + 1295, delta15_1295, 12);
   static const uint8_t delta15_1311[] = {
      0x21,0x00,0x18,0x00,0x00,0x22,0x00,0x00,0x2E,0x00,0x00,0x70
   };
   memcpy(mem15 + 1311, delta15_1311, 12);
   static const uint8_t delta15_1327[] = {
      0x21,0x00,0x06,0x00,0xF0,0x22,0x00,0x01,0x6A,0x00,0x00,0x70
   };
   memcpy(mem15 + 1327, delta15_1327, 12);
   static const uint8_t delta15_1343[] = {
      0x21,0x00,0x18,0x00,0xF0,0x22,0x00,0x01,0x6E,0x00,0x00,0x70
   };
   memcpy(mem15 + 1343, delta15_1343, 12);
   static const uint8_t delta15_1359[] = {
      0x21,0x00,0x40,0x60,0x00,0x00,0x01,0x00,0x21,0x01,0x00,0x60,0x00,0x00,0x01,0x00,
      0x21,0x06,0x80,0x00,0x00,0x34,0xC0,0x86,0x11
   };
   memcpy(mem15 + 1359, delta15_1359, 25);
   static const uint8_t delta15_1388[] = {
      0x2A,0x00,0x06,0x12,0x00,0x00,0x70
   };
   memcpy(mem15 + 1388, delta15_1388, 7);
   static const uint8_t delta15_1399[] = {
      0x21,0x00,0x40,0x60,0x00,0x00,0x01,0x00,0x21,0x01,0x00,0x60,0x00,0x00,0x01,0x00,
      0x21,0x06,0x80,0x00,0x00,0x34,0xC0,0x87,0x11
   };
   memcpy(mem15 + 1399, delta15_1399, 25);
   static const uint8_t delta15_1428[] = {
      0x2A,0x00,0x07,0x12,0x00,0x00,0x70
   };
   memcpy(mem15 + 1428, delta15_1428, 7);
   static const uint8_t delta15_1439[] = {
      0x21,0x00,0x40,0x60,0x00,0x00,0x01,0x00,0x21,0x01,0x00,0x60,0x00,0x00,0x01,0x00,
      0x21,0x01,0x42
   };
   memcpy(mem15 + 1439, delta15_1439, 19);
   static const uint8_t delta15_1462[] = {
      0x20,0x31,0x00,0x04
   };
   memcpy(mem15 + 1462, delta15_1462, 4);
   static const uint8_t delta15_1470[] = {
      0x20,0x11,0x04,0x00,0x70,0x04,0x00,0x00,0x00,0x21,0x01,0x00,0x60,0x00,0x00,0x01,
      0x00,0x21,0x01,0x42,0x00,0x00,0x00,0x04,0x23,0x25,0x00,0x04
   };
   memcpy(mem15 + 1470, delta15_1470, 28);
   static const uint8_t delta15_1502[] = {
      0x20,0x11,0x04,0x00,0x70,0x04,0x00,0x00,0x00,0x21,0x00,0x40,0x60,0x00,0x00,0x01,
      0x00,0x21,0x01,0x00,0x60,0x00,0x00,0x01,0x00,0x21,0x01,0x42
   };
   memcpy(mem15 + 1502, delta15_1502, 28);
   static const uint8_t delta15_1534[] = {
      0x27,0x31,0x00,0x04
   };
   memcpy(mem15 + 1534, delta15_1534, 4);
   static const uint8_t delta15_1542[] = {
      0x27,0x11,0x04,0x00,0x70,0x04,0x00,0x00,0x00,0x21,0x01,0x00,0x60,0x00,0x00,0x01,
      0x00,0x21,0x01,0x42,0x00,0x00,0x00,0x04,0x22,0x21,0x00,0x04
   };
   memcpy(mem15 + 1542, delta15_1542, 28);
   static const uint8_t delta15_1574[] = {
      0x20,0x11,0x04,0x00,0x70,0x04,0x00,0x00,0x00,0x21,0x00,0x40,0x60,0x00,0x00,0x01,
      0x00,0x21,0x01,0x00,0x60,0x00,0x00,0x01,0x00,0x21,0x01,0xC0
   };
   memcpy(mem15 + 1574, delta15_1574, 28);
   static const uint8_t delta15_1607[] = {
      0x31,0x01
   };
   memcpy(mem15 + 1607, delta15_1607, 2);
   static const uint8_t delta15_1613[] = {
      0x01,0x00,0x11,0x01,0x42
   };
   memcpy(mem15 + 1613, delta15_1613, 5);
   static const uint8_t delta15_1622[] = {
      0x20,0x35,0x00,0x04
   };
   memcpy(mem15 + 1622, delta15_1622, 4);
   static const uint8_t delta15_1630[] = {
      0x20,0x11,0x04,0x00,0x70,0x04,0x00,0x00,0x00,0x21,0x01,0x42
   };
   memcpy(mem15 + 1630, delta15_1630, 12);
   static const uint8_t delta15_1646[] = {
      0x20,0x29,0x00,0x04
   };
   memcpy(mem15 + 1646, delta15_1646, 4);
   static const uint8_t delta15_1654[] = {
      0x20,0x11,0x04,0x00,0x70,0x04,0x00,0x00,0x00,0x21,0x01,0x42
   };
   memcpy(mem15 + 1654, delta15_1654, 12);
   static const uint8_t delta15_1670[] = {
      0x20,0x2D,0x00,0x04
   };
   memcpy(mem15 + 1670, delta15_1670, 4);
   static const uint8_t delta15_1678[] = {
      0x20,0x11,0x04,0x00,0x70,0x04,0x00,0x00,0x00,0x21,0x00,0x40,0x60,0x00,0x00,0x01,
      0x00,0x21,0x01,0x00,0x60,0x00,0x00,0x01,0x00,0x21
   };
   memcpy(mem15 + 1678, delta15_1678, 26);
   static const uint8_t delta15_1708[] = {
      0x32,0x00,0x06,0x12,0x00,0x00,0x70
   };
   memcpy(mem15 + 1708, delta15_1708, 7);
   static const uint8_t delta15_1719[] = {
      0x21,0x00,0x40,0x60,0x00,0x00,0x01,0x00,0x21,0x01,0x00,0x60,0x00,0x00,0x01,0x00,
      0x21
   };
   memcpy(mem15 + 1719, delta15_1719, 17);
   static const uint8_t delta15_1740[] = {
      0x32,0x00,0x07,0x12,0x00,0x00,0x70
   };
   memcpy(mem15 + 1740, delta15_1740, 7);
   static const uint8_t delta15_1751[] = {
      0x21,0x00,0x40,0x60,0x00,0x00,0x01,0x00,0x21,0x01,0x00,0x60,0x00,0x00,0x01,0x00,
      0x21,0x06,0x80,0x00,0x00,0x2C,0xC0,0x86,0x11
   };
   memcpy(mem15 + 1751, delta15_1751, 25);
   static const uint8_t delta15_1780[] = {
      0x2A,0x00,0x06,0x12,0x00,0x00,0x70
   };
   memcpy(mem15 + 1780, delta15_1780, 7);
   static const uint8_t delta15_1791[] = {
      0x21,0x00,0x40,0x60,0x00,0x00,0x01,0x00,0x21,0x01,0x00,0x60,0x00,0x00,0x01,0x00,
      0x21,0x06,0x80,0x00,0x00,0x2C,0xC0,0x87,0x11
   };
   memcpy(mem15 + 1791, delta15_1791, 25);
   static const uint8_t delta15_1820[] = {
      0x2A,0x00,0x07,0x12,0x00,0x00,0x70
   };
   memcpy(mem15 + 1820, delta15_1820, 7);
   static const uint8_t delta15_1831[] = {
      0x21,0x00,0x40,0x60,0x00,0x00,0x01,0x00,0x21,0x01,0x00,0x60,0x00,0x00,0x01,0x00,
      0x21
   };
   memcpy(mem15 + 1831, delta15_1831, 17);
   static const uint8_t delta15_1852[] = {
      0x12,0x00,0x00,0x12,0x00,0x00,0x00,0x10,0x16,0x00,0x01,0x12,0x00,0x00,0x70
   };
   memcpy(mem15 + 1852, delta15_1852, 15);
   static const uint8_t delta15_1871[] = {
      0x21,0x01,0x00,0x60,0x00,0x00,0x01,0x00,0x21,0x01,0x40,0x00,0x00,0x12,0x04,0x03,
      0x26
   };
   memcpy(mem15 + 1871, delta15_1871, 17);
   static const uint8_t delta15_1892[] = {
      0x16,0x00,0x00,0x12,0x00,0x00,0x70
   };
   memcpy(mem15 + 1892, delta15_1892, 7);
   static const uint8_t delta15_1903[] = {
      0x21,0x00,0x40,0x60,0x00,0x00,0x01,0x00,0x21,0x01,0x00,0x60,0x00,0x00,0x01,0x00,
      0x21,0x01,0x40,0x00,0x00,0x12,0x04,0x07,0x32
   };
   memcpy(mem15 + 1903, delta15_1903, 25);
   static const uint8_t delta15_1932[] = {
      0x16,0x00,0x00,0x12,0x00,0x00,0x70
   };
   memcpy(mem15 + 1932, delta15_1932, 7);
   static const uint8_t delta15_1943[] = {
      0x21,0x01,0x00,0x60,0x00,0x00,0x01,0x00,0x21,0x01,0x40,0x00,0x00,0x12,0x04,0x02,
      0x22
   };
   memcpy(mem15 + 1943, delta15_1943, 17);
   static const uint8_t delta15_1964[] = {
      0x16,0x00,0x00,0x12,0x00,0x00,0x70
   };
   memcpy(mem15 + 1964, delta15_1964, 7);
   static const uint8_t delta15_1975[] = {
      0x21,0x00,0x40,0x60,0x00,0x00,0x01,0x00,0x21,0x01,0x00,0x60,0x00,0x00,0x01,0x00,
      0x21,0x01,0xC0
   };
   memcpy(mem15 + 1975, delta15_1975, 19);
   static const uint8_t delta15_1999[] = {
      0x31,0x01
   };
   memcpy(mem15 + 1999, delta15_1999, 2);
   static const uint8_t delta15_2005[] = {
      0x01,0x00,0x11
   };
   memcpy(mem15 + 2005, delta15_2005, 3);
   static const uint8_t delta15_2012[] = {
      0x12,0x00,0x00,0x16,0x00,0x00,0x00,0x10,0x16,0x00,0x01,0x16,0x00,0x00,0x70
   };
   memcpy(mem15 + 2012, delta15_2012, 15);
   mem15[2031] = 0x21;
   static const uint8_t delta15_2036[] = {
      0x12,0x00,0x00,0x0E,0x00,0x00,0x00,0x10,0x16,0x00,0x01,0x0E,0x00,0x00,0x70
   };
   memcpy(mem15 + 2036, delta15_2036, 15);
   static const uint8_t delta15_2055[] = {
      0x21,0x00,0x40,0x60,0x00,0x00,0x01,0x00,0x21,0x01,0x00,0x60,0x00,0x00,0x01,0x00,
      0x21
   };
   memcpy(mem15 + 2055, delta15_2055, 17);
   static const uint8_t delta15_2076[] = {
      0x32,0x00,0x00,0x12,0x00,0x00,0x70
   };
   memcpy(mem15 + 2076, delta15_2076, 7);
   static const uint8_t delta15_2087[] = {
      0x21,0x01,0x00,0x61,0x20,0x00,0x01,0x00,0x21,0x00,0x00,0x70
   };
   memcpy(mem15 + 2087, delta15_2087, 12);
   static const uint8_t delta15_2103[] = {
      0x21,0x00,0x00,0x70,0x00,0x00,0x04,0x02,0x21,0x01,0x00,0x62,0x20,0x00,0x01,0x00,
      0x21,0x00,0x00,0x70
   };
   memcpy(mem15 + 2103, delta15_2103, 20);
   static const uint8_t delta15_2127[] = {
      0x21,0x00,0x00,0x70,0x00,0x00,0x04,0x02,0x21,0x01,0x00,0x63,0x20,0x00,0x01,0x00,
      0x21,0x00,0x00,0x70
   };
   memcpy(mem15 + 2127, delta15_2127, 20);
   static const uint8_t delta15_2151[] = {
      0x21,0x00,0x00,0x70,0x00,0x00,0x04,0x02,0x21,0x01,0x00,0x64,0x20,0x00,0x01,0x00,
      0x21,0x00,0x00,0x70
   };
   memcpy(mem15 + 2151, delta15_2151, 20);
   static const uint8_t delta15_2175[] = {
      0x21,0x00,0x00,0x70,0x00,0x00,0x04,0x02,0x21,0x00,0x40,0x60,0x00,0x00,0x01,0x00,
      0x21,0x01,0x00,0x60,0x00,0x00,0x01,0x00,0x21,0x00,0x08
   };
   memcpy(mem15 + 2175, delta15_2175, 27);
   static const uint8_t delta15_2206[] = {
      0x20,0x11,0x00,0x10,0x00,0x10,0x00,0x00,0x21,0x11,0x04,0x00,0x70,0x06,0x00,0x00,
      0x00,0x21,0x01,0x00,0x60,0x00,0x00,0x01,0x00,0x21,0x01,0x48,0x00,0x00,0x00,0x04,
      0x23,0x25,0x00,0x10
   };
   memcpy(mem15 + 2206, delta15_2206, 36);
   static const uint8_t delta15_2246[] = {
      0x20,0x11,0x04,0x00,0x70,0x06,0x00,0x00,0x00,0x21,0x00,0x40,0x60,0x00,0x00,0x01,
      0x00,0x21,0x01,0x00,0x60,0x00,0x00,0x01,0x00,0x21,0x01,0x48
   };
   memcpy(mem15 + 2246, delta15_2246, 28);
   static const uint8_t delta15_2278[] = {
      0x26,0x31,0x00,0x10
   };
   memcpy(mem15 + 2278, delta15_2278, 4);
   static const uint8_t delta15_2286[] = {
      0x26,0x11,0x04,0x00,0x70,0x06,0x00,0x00,0x00,0x21,0x01,0x00,0x60,0x00,0x00,0x01,
      0x00,0x21,0x01,0x48,0x00,0x00,0x00,0x04,0x22,0x21,0x00,0x10
   };
   memcpy(mem15 + 2286, delta15_2286, 28);
   static const uint8_t delta15_2318[] = {
      0x20,0x11,0x04,0x00,0x70,0x06,0x00,0x00,0x00,0x21,0x00,0x40,0x60,0x00,0x00,0x01,
      0x00,0x21,0x01,0x00,0x60,0x00,0x00,0x01,0x00,0x21,0x01,0xC0
   };
   memcpy(mem15 + 2318, delta15_2318, 28);
   static const uint8_t delta15_2351[] = {
      0x31,0x01
   };
   memcpy(mem15 + 2351, delta15_2351, 2);
   static const uint8_t delta15_2357[] = {
      0x01,0x00,0x11,0x01,0x48
   };
   memcpy(mem15 + 2357, delta15_2357, 5);
   static const uint8_t delta15_2366[] = {
      0x20,0x35,0x00,0x10
   };
   memcpy(mem15 + 2366, delta15_2366, 4);
   static const uint8_t delta15_2374[] = {
      0x20,0x11,0x04,0x00,0x70,0x06,0x00,0x00,0x00,0x21,0x01,0x48
   };
   memcpy(mem15 + 2374, delta15_2374, 12);
   static const uint8_t delta15_2390[] = {
      0x20,0x29,0x00,0x10
   };
   memcpy(mem15 + 2390, delta15_2390, 4);
   static const uint8_t delta15_2398[] = {
      0x20,0x11,0x04,0x00,0x70,0x06,0x00,0x00,0x00,0x21,0x01,0x48
   };
   memcpy(mem15 + 2398, delta15_2398, 12);
   static const uint8_t delta15_2414[] = {
      0x20,0x2D,0x00,0x10
   };
   memcpy(mem15 + 2414, delta15_2414, 4);
   static const uint8_t delta15_2422[] = {
      0x20,0x11,0x04,0x00,0x70,0x06,0x00,0x00,0x00,0x21,0x01,0x00,0x65,0x20,0x00,0x01,
      0x00,0x21,0x00,0x00,0x70
   };
   memcpy(mem15 + 2422, delta15_2422, 21);
   static const uint8_t delta15_2447[] = {
      0x21,0x00,0x00,0x70,0x00,0x00,0x04,0x02,0x21,0x01,0x00,0x66,0x20,0x00,0x01,0x00,
      0x21,0x00,0x00,0x70
   };
   memcpy(mem15 + 2447, delta15_2447, 20);
   static const uint8_t delta15_2471[] = {
      0x21,0x00,0x00,0x70,0x00,0x00,0x04,0x02,0x21,0x01,0x00,0x67,0x20,0x00,0x01,0x00,
      0x21,0x00,0x00,0x70
   };
   memcpy(mem15 + 2471, delta15_2471, 20);
   static const uint8_t delta15_2495[] = {
      0x21,0x00,0x00,0x70,0x00,0x00,0x04,0x02,0x21,0x01,0x00,0x68,0x20,0x00,0x01,0x00,
      0x21,0x00,0x00,0x70
   };
   memcpy(mem15 + 2495, delta15_2495, 20);
   static const uint8_t delta15_2519[] = {
      0x21,0x00,0x00,0x70,0x00,0x00,0x04,0x02,0x21,0x00,0x40,0x60,0x00,0x00,0x01,0x00,
      0x21,0x01,0x00,0x60,0x00,0x00,0x01,0x00,0x21
   };
   memcpy(mem15 + 2519, delta15_2519, 25);
   static const uint8_t delta15_2548[] = {
      0x1A,0x00,0x00,0x12,0x00,0x00,0x00,0x10,0x1E,0x00,0x01,0x12,0x00,0x00,0x70
   };
   memcpy(mem15 + 2548, delta15_2548, 15);
   static const uint8_t delta15_2567[] = {
      0x21,0x01,0x00,0x60,0x00,0x00,0x01,0x00,0x21,0x01,0x40,0x00,0x00,0x1A,0x04,0x03,
      0x26
   };
   memcpy(mem15 + 2567, delta15_2567, 17);
   static const uint8_t delta15_2588[] = {
      0x1E,0x00,0x00,0x12,0x00,0x00,0x70
   };
   memcpy(mem15 + 2588, delta15_2588, 7);
   static const uint8_t delta15_2599[] = {
      0x21,0x00,0x40,0x60,0x00,0x00,0x01,0x00,0x21,0x01,0x00,0x60,0x00,0x00,0x01,0x00,
      0x21,0x01,0x40,0x00,0x00,0x1A,0x04,0x06,0x32
   };
   memcpy(mem15 + 2599, delta15_2599, 25);
   static const uint8_t delta15_2628[] = {
      0x1E,0x00,0x00,0x12,0x00,0x00,0x70
   };
   memcpy(mem15 + 2628, delta15_2628, 7);
   static const uint8_t delta15_2639[] = {
      0x21,0x01,0x00,0x60,0x00,0x00,0x01,0x00,0x21,0x01,0x40,0x00,0x00,0x1A,0x04,0x02,
      0x22
   };
   memcpy(mem15 + 2639, delta15_2639, 17);
   static const uint8_t delta15_2660[] = {
      0x1E,0x00,0x00,0x12,0x00,0x00,0x70
   };
   memcpy(mem15 + 2660, delta15_2660, 7);
   static const uint8_t delta15_2671[] = {
      0x21,0x00,0x40,0x60,0x00,0x00,0x01,0x00,0x21,0x01,0x00,0x60,0x00,0x00,0x01,0x00,
      0x21,0x01,0xC0
   };
   memcpy(mem15 + 2671, delta15_2671, 19);
   static const uint8_t delta15_2695[] = {
      0x31,0x01
   };
   memcpy(mem15 + 2695, delta15_2695, 2);
   static const uint8_t delta15_2701[] = {
      0x01,0x00,0x11
   };
   memcpy(mem15 + 2701, delta15_2701, 3);
   static const uint8_t delta15_2708[] = {
      0x1A,0x00,0x00,0x16,0x00,0x00,0x00,0x10,0x1E,0x00,0x01,0x16,0x00,0x00,0x70
   };
   memcpy(mem15 + 2708, delta15_2708, 15);
   mem15[2727] = 0x21;
   static const uint8_t delta15_2732[] = {
      0x1A,0x00,0x00,0x0A,0x00,0x00,0x00,0x10,0x1E,0x00,0x01,0x0A,0x00,0x00,0x70
   };
   memcpy(mem15 + 2732, delta15_2732, 15);
   static const uint8_t delta15_2751[] = {
      0x21,0x01,0x00,0x69,0x20,0x00,0x01,0x00,0x21,0x00,0x00,0x70
   };
   memcpy(mem15 + 2751, delta15_2751, 12);
   static const uint8_t delta15_2767[] = {
      0x21,0x00,0x00,0x70,0x00,0x00,0x04,0x02,0x21,0x01,0x00,0x6A,0x20,0x00,0x01,0x00,
      0x21,0x00,0x00,0x70
   };
   memcpy(mem15 + 2767, delta15_2767, 20);
   static const uint8_t delta15_2791[] = {
      0x21,0x00,0x00,0x70,0x00,0x00,0x04,0x02,0x21,0x00,0x40,0x60,0x00,0x00,0x01,0x00,
      0x21,0x01,0x00,0x60,0x00,0x00,0x01,0x00,0x21,0x04,0x06,0x00,0x08,0x00,0x04,0x04,
      0x08,0x00,0x00,0x70
   };
   memcpy(mem15 + 2791, delta15_2791, 36);
   static const uint8_t delta15_2831[] = {
      0x21,0x00,0x40,0x60,0x00,0x00,0x01,0x00,0x21,0x01,0x00,0x60,0x00,0x00,0x01,0x00,
      0x21,0x04,0x06,0x00,0x08,0x00,0x04,0x04,0x0C,0x00,0x00,0x70
   };
   memcpy(mem15 + 2831, delta15_2831, 28);
   static const uint8_t delta15_2863[] = {
      0x21,0x01,0x00,0x60,0x00,0x00,0x01,0x00,0x21,0x04,0x06,0x00,0x08,0x00,0x04,0x03,
      0x04,0x00,0x00,0x70
   };
   memcpy(mem15 + 2863, delta15_2863, 20);
   static const uint8_t delta15_2887[] = {
      0x21,0x01,0x00,0x60,0x00,0x00,0x01,0x00,0x21,0x04,0x06,0x00,0x08,0x00,0x04,0x03,
      0x00,0x00,0x00,0x70
   };
   memcpy(mem15 + 2887, delta15_2887, 20);
   static const uint8_t delta15_2911[] = {
      0x21,0x01,0x00,0x60,0x00,0x00,0x01,0x00,0x21,0x00,0x01,0x80,0x00,0x00,0x04,0x03,
      0x04,0x00,0x00,0x70
   };
   memcpy(mem15 + 2911, delta15_2911, 20);
   static const uint8_t delta15_2935[] = {
      0x21,0x00,0x40,0x60,0x00,0x00,0x01,0x00,0x21,0x01,0x00,0x60,0x00,0x00,0x01,0x00,
      0x21,0x04,0x18,0x00,0x08,0x00,0x00,0x00,0x6C,0x00,0x86
   };
   memcpy(mem15 + 2935, delta15_2935, 27);
   static const uint8_t delta15_2967[] = {
      0x29,0x01,0x40,0x02,0xE0,0x2A,0x00,0x00,0x32,0x00,0x00,0x70
   };
   memcpy(mem15 + 2967, delta15_2967, 12);
   static const uint8_t delta15_2983[] = {
      0x21,0x00,0x40,0x60,0x00,0x00,0x01,0x00,0x21,0x01,0x00,0x60,0x00,0x00,0x01,0x00,
      0x21,0x04,0x18,0x00,0x08,0x00,0x00,0x00,0x6C,0x01,0xC0
   };
   memcpy(mem15 + 2983, delta15_2983, 27);
   static const uint8_t delta15_3015[] = {
      0x31,0x00,0x06,0x02,0xE0,0x2A,0x00,0x00,0x2A,0x00,0x00,0x70
   };
   memcpy(mem15 + 3015, delta15_3015, 12);
   static const uint8_t delta15_3031[] = {
      0x21,0x00,0x40,0x60,0x00,0x00,0x01,0x00,0x21,0x01,0x00,0x60,0x00,0x00,0x01,0x00,
      0x21,0x04,0x18,0x00,0x08,0x00,0x04,0x04,0x08,0x00,0x00,0x70
   };
   memcpy(mem15 + 3031, delta15_3031, 28);
   static const uint8_t delta15_3063[] = {
      0x21,0x00,0x40,0x60,0x00,0x00,0x01,0x00,0x21,0x01,0x00,0x60,0x00,0x00,0x01,0x00,
      0x21,0x04,0x18,0x00,0x08,0x00,0x04,0x04,0x0C,0x00,0x00,0x70
   };
   memcpy(mem15 + 3063, delta15_3063, 28);
   static const uint8_t delta15_3095[] = {
      0x21,0x01,0x00,0x60,0x00,0x00,0x01,0x00,0x21,0x04,0x18,0x00,0x08,0x00,0x04,0x03,
      0x04,0x00,0x00,0x70
   };
   memcpy(mem15 + 3095, delta15_3095, 20);
   static const uint8_t delta15_3119[] = {
      0x21,0x01,0x00,0x60,0x00,0x00,0x01,0x00,0x21,0x04,0x18,0x00,0x08,0x00,0x04,0x03,
      0x00,0x00,0x00,0x70
   };
   memcpy(mem15 + 3119, delta15_3119, 20);
   static const uint8_t delta15_3143[] = {
      0x21,0x00,0x40,0x60,0x00,0x00,0x01,0x00,0x21,0x01,0x00,0x60,0x00,0x00,0x01,0x00,
      0x21,0x04,0x18,0x00,0x08,0x00,0x00,0x00,0x6C,0x01,0xC0,0x02,0xF0,0x22,0x00,0x00,
      0x32,0x00,0x00,0x70
   };
   memcpy(mem15 + 3143, delta15_3143, 36);
   static const uint8_t delta15_3183[] = {
      0x21,0x04,0x18,0x00,0x08,0x00,0x00,0x00,0x6C,0x00,0x86,0x02,0xF0,0x22,0x00,0x00,
      0x2A,0x00,0x00,0x70
   };
   memcpy(mem15 + 3183, delta15_3183, 20);
   static const uint8_t delta15_3207[] = {
      0x21,0x01,0x40
   };
   memcpy(mem15 + 3207, delta15_3207, 3);
   static const uint8_t delta15_3215[] = {
      0x0C,0x00,0x18
   };
   memcpy(mem15 + 3215, delta15_3215, 3);
   static const uint8_t delta15_3223[] = {
      0x08,0x00,0x06
   };
   memcpy(mem15 + 3223, delta15_3223, 3);
   static const uint8_t delta15_3231[] = {
      0x10,0x00,0x00,0x70
   };
   memcpy(mem15 + 3231, delta15_3231, 4);
   static const uint8_t delta15_3239[] = {
      0x21,0x00,0x40,0x60,0x00,0x00,0x01,0x00,0x21,0x01,0x00,0x60,0x00,0x00,0x01,0x00,
      0x21,0x1E,0x20,0x00,0x00,0x20,0xD2,0x00,0x11,0x00,0x00,0x70
   };
   memcpy(mem15 + 3239, delta15_3239, 28);
   static const uint8_t delta15_3271[] = {
      0x21,0x01,0x00,0x60,0x00,0x00,0x01,0x00,0x21,0x1E,0x20,0x00,0x00,0x20,0xD2,0x03,
      0x05,0x00,0x00,0x70
   };
   memcpy(mem15 + 3271, delta15_3271, 20);
   static const uint8_t delta15_3295[] = {
      0x21,0x00,0x40,0x60,0x00,0x00,0x01,0x00,0x21,0x01,0x00,0x60,0x00,0x00,0x01,0x00,
      0x21,0x1E,0x20,0x00,0x00,0x20,0xD2,0x06,0x11,0x00,0x00,0x70
   };
   memcpy(mem15 + 3295, delta15_3295, 28);
   static const uint8_t delta15_3327[] = {
      0x21,0x00,0x40,0x60,0x00,0x00,0x01,0x00,0x21,0x01,0x00,0x60,0x00,0x00,0x01,0x00,
      0x21,0x1E,0x20,0x00,0x00,0x20,0xD2,0x07,0x11,0x00,0x00,0x70
   };
   memcpy(mem15 + 3327, delta15_3327, 28);
   static const uint8_t delta15_3359[] = {
      0x21,0x01,0x00,0x60,0x00,0x00,0x01,0x00,0x21,0x1E,0x20,0x00,0x00,0x20,0xD2,0x02,
      0x01,0x00,0x00,0x70
   };
   memcpy(mem15 + 3359, delta15_3359, 20);
   static const uint8_t delta15_3383[] = {
      0x21,0x00,0x40,0x60,0x00,0x00,0x01,0x00,0x21,0x01,0x00,0x60,0x00,0x00,0x01,0x00,
      0x21,0x01,0xC0
   };
   memcpy(mem15 + 3383, delta15_3383, 19);
   static const uint8_t delta15_3407[] = {
      0x31,0x01
   };
   memcpy(mem15 + 3407, delta15_3407, 2);
   static const uint8_t delta15_3413[] = {
      0x01,0x00,0x11,0x1E,0x20,0x00,0x00,0x20,0xD2,0x00,0x15,0x00,0x00,0x70
   };
   memcpy(mem15 + 3413, delta15_3413, 14);
   static const uint8_t delta15_3431[] = {
      0x21,0x00,0x40,0x60,0x00,0x00,0x01,0x00,0x21,0x01,0x00,0x60,0x00,0x00,0x01,0x00,
      0x21,0x01,0xC0
   };
   memcpy(mem15 + 3431, delta15_3431, 19);
   static const uint8_t delta15_3454[] = {
      0x06,0x31,0x01
   };
   memcpy(mem15 + 3454, delta15_3454, 3);
   static const uint8_t delta15_3461[] = {
      0x01,0x06,0x11,0x1E,0x20,0x00,0x00,0x20,0xD2,0x00,0x15,0x00,0x00,0x70
   };
   memcpy(mem15 + 3461, delta15_3461, 14);
   static const uint8_t delta15_3479[] = {
      0x21,0x00,0x40,0x60,0x00,0x00,0x01,0x00,0x21,0x01,0x00,0x60,0x00,0x00,0x01,0x00,
      0x21,0x01,0xC0
   };
   memcpy(mem15 + 3479, delta15_3479, 19);
   static const uint8_t delta15_3502[] = {
      0x07,0x31,0x01
   };
   memcpy(mem15 + 3502, delta15_3502, 3);
   static const uint8_t delta15_3509[] = {
      0x01,0x07,0x11,0x1E,0x20,0x00,0x00,0x20,0xD2,0x00,0x15,0x00,0x00,0x70
   };
   memcpy(mem15 + 3509, delta15_3509, 14);
   static const uint8_t delta15_3527[] = {
      0x21,0x1E,0x20,0x00,0x00,0x20,0xD2,0x00,0x09,0x00,0x00,0x70
   };
   memcpy(mem15 + 3527, delta15_3527, 12);
   static const uint8_t delta15_3543[] = {
      0x21,0x1E,0x20,0x00,0x00,0x20,0xD2,0x00,0x0D,0x00,0x00,0x70
   };
   memcpy(mem15 + 3543, delta15_3543, 12);
   static const uint8_t delta15_3559[] = {
      0x21,0x1E,0x26,0x00,0x00,0x20,0xD2,0x00,0x29,0x00,0x00,0x70
   };
   memcpy(mem15 + 3559, delta15_3559, 12);
   static const uint8_t delta15_3575[] = {
      0x21,0x1E,0x38,0x00,0x00,0x20,0xD2,0x00,0x2D,0x00,0x00,0x70
   };
   memcpy(mem15 + 3575, delta15_3575, 12);
   static const uint8_t delta15_3591[] = {
      0x21,0x1E,0x26,0x00,0xF0,0x20,0xD2,0x01,0x69,0x00,0x00,0x70
   };
   memcpy(mem15 + 3591, delta15_3591, 12);
   static const uint8_t delta15_3607[] = {
      0x21,0x1E,0x38,0x00,0xF0,0x20,0xD2,0x01,0x6D,0x00,0x00,0x70
   };
   memcpy(mem15 + 3607, delta15_3607, 12);
   static const uint8_t delta15_3623[] = {
      0x21,0x1E,0x20,0x60,0x00,0x20,0xD2,0x00,0x21,0x00,0x00,0x70
   };
   memcpy(mem15 + 3623, delta15_3623, 12);
   static const uint8_t delta15_3639[] = {
      0x21,0x00,0x40,0x60,0x00,0x00,0x01,0x00,0x21,0x01,0x00,0x60,0x00,0x00,0x01,0x00,
      0x21,0x06,0x20,0x00,0x00,0x20,0x42,0x00,0x11,0x00,0x00,0x70
   };
   memcpy(mem15 + 3639, delta15_3639, 28);
   static const uint8_t delta15_3671[] = {
      0x21,0x01,0x00,0x60,0x00,0x00,0x01,0x00,0x21,0x06,0x20,0x00,0x00,0x20,0x42,0x03,
      0x05,0x00,0x00,0x70
   };
   memcpy(mem15 + 3671, delta15_3671, 20);
   static const uint8_t delta15_3695[] = {
      0x21,0x00,0x40,0x60,0x00,0x00,0x01,0x00,0x21,0x01,0x00,0x60,0x00,0x00,0x01,0x00,
      0x21,0x06,0x20,0x00,0x00,0x20,0x42,0x06,0x11,0x00,0x00,0x70
   };
   memcpy(mem15 + 3695, delta15_3695, 28);
   static const uint8_t delta15_3727[] = {
      0x21,0x00,0x40,0x60,0x00,0x00,0x01,0x00,0x21,0x01,0x00,0x60,0x00,0x00,0x01,0x00,
      0x21,0x06,0x20,0x00,0x00,0x20,0x42,0x07,0x11,0x00,0x00,0x70
   };
   memcpy(mem15 + 3727, delta15_3727, 28);
   static const uint8_t delta15_3759[] = {
      0x21,0x01,0x00,0x60,0x00,0x00,0x01,0x00,0x21,0x06,0x20,0x00,0x00,0x20,0x42,0x02,
      0x01,0x00,0x00,0x70
   };
   memcpy(mem15 + 3759, delta15_3759, 20);
   static const uint8_t delta15_3783[] = {
      0x21,0x00,0x40,0x60,0x00,0x00,0x01,0x00,0x21,0x01,0x00,0x60,0x00,0x00,0x01,0x00,
      0x21,0x01,0xC0
   };
   memcpy(mem15 + 3783, delta15_3783, 19);
   static const uint8_t delta15_3807[] = {
      0x31,0x01
   };
   memcpy(mem15 + 3807, delta15_3807, 2);
   static const uint8_t delta15_3813[] = {
      0x01,0x00,0x11,0x06,0x20,0x00,0x00,0x20,0x42,0x00,0x15,0x00,0x00,0x70
   };
   memcpy(mem15 + 3813, delta15_3813, 14);
   static const uint8_t delta15_3831[] = {
      0x21,0x00,0x40,0x60,0x00,0x00,0x01,0x00,0x21,0x01,0x00,0x60,0x00,0x00,0x01,0x00,
      0x21,0x01,0xC0
   };
   memcpy(mem15 + 3831, delta15_3831, 19);
   static const uint8_t delta15_3854[] = {
      0x06,0x31,0x01
   };
   memcpy(mem15 + 3854, delta15_3854, 3);
   static const uint8_t delta15_3861[] = {
      0x01,0x06,0x11,0x06,0x20,0x00,0x00,0x20,0x42,0x00,0x15,0x00,0x00,0x70
   };
   memcpy(mem15 + 3861, delta15_3861, 14);
   static const uint8_t delta15_3879[] = {
      0x21,0x00,0x40,0x60,0x00,0x00,0x01,0x00,0x21,0x01,0x00,0x60,0x00,0x00,0x01,0x00,
      0x21,0x01,0xC0
   };
   memcpy(mem15 + 3879, delta15_3879, 19);
   static const uint8_t delta15_3902[] = {
      0x07,0x31,0x01
   };
   memcpy(mem15 + 3902, delta15_3902, 3);
   static const uint8_t delta15_3909[] = {
      0x01,0x07,0x11,0x06,0x20,0x00,0x00,0x20,0x42,0x00,0x15,0x00,0x00,0x70
   };
   memcpy(mem15 + 3909, delta15_3909, 14);
   static const uint8_t delta15_3927[] = {
      0x21,0x06,0x20,0x00,0x00,0x20,0x42,0x00,0x09,0x00,0x00,0x70
   };
   memcpy(mem15 + 3927, delta15_3927, 12);
   static const uint8_t delta15_3943[] = {
      0x21,0x06,0x20,0x00,0x00,0x20,0x42,0x00,0x0D,0x00,0x00,0x70
   };
   memcpy(mem15 + 3943, delta15_3943, 12);
   static const uint8_t delta15_3959[] = {
      0x21,0x06,0x26,0x00,0x00,0x20,0x42,0x00,0x29,0x00,0x00,0x70
   };
   memcpy(mem15 + 3959, delta15_3959, 12);
   static const uint8_t delta15_3975[] = {
      0x21,0x06,0x38,0x00,0x00,0x20,0x42,0x00,0x2D,0x00,0x00,0x70
   };
   memcpy(mem15 + 3975, delta15_3975, 12);
   static const uint8_t delta15_3991[] = {
      0x21,0x06,0x26,0x00,0xF0,0x20,0x42,0x01,0x69,0x00,0x00,0x70
   };
   memcpy(mem15 + 3991, delta15_3991, 12);
   static const uint8_t delta15_4007[] = {
      0x21,0x06,0x38,0x00,0xF0,0x20,0x42,0x01,0x6D,0x00,0x00,0x70
   };
   memcpy(mem15 + 4007, delta15_4007, 12);
   static const uint8_t delta15_4023[] = {
      0x21,0x06,0x20,0x60,0x00,0x20,0x42,0x00,0x21,0x00,0x00,0x70
   };
   memcpy(mem15 + 4023, delta15_4023, 12);
   static const uint8_t delta15_4039[] = {
      0x21,0x00,0x40,0x60,0x00,0x00,0x01,0x00,0x21,0x01,0x00,0x60,0x00,0x00,0x01,0x00,
      0x21,0x06,0x20,0x00,0x00,0x20,0x62,0x00,0x11,0x00,0x00,0x70
   };
   memcpy(mem15 + 4039, delta15_4039, 28);
   static const uint8_t delta15_4071[] = {
      0x21,0x01,0x00,0x60,0x00,0x00,0x01,0x00,0x21,0x06,0x20,0x00,0x00,0x20,0x62,0x03,
      0x05,0x00,0x00,0x70
   };
   memcpy(mem15 + 4071, delta15_4071, 20);
   static const uint8_t delta15_4095[] = {
      0x21,0x00,0x40,0x60,0x00,0x00,0x01,0x00,0x21,0x01,0x00,0x60,0x00,0x00,0x01,0x00,
      0x21,0x06,0x20,0x00,0x00,0x20,0x62,0x06,0x11,0x00,0x00,0x70
   };
   memcpy(mem15 + 4095, delta15_4095, 28);
   static const uint8_t delta15_4127[] = {
      0x21,0x00,0x40,0x60,0x00,0x00,0x01,0x00,0x21,0x01,0x00,0x60,0x00,0x00,0x01,0x00,
      0x21,0x06,0x20,0x00,0x00,0x20,0x62,0x07,0x11,0x00,0x00,0x70
   };
   memcpy(mem15 + 4127, delta15_4127, 28);
   static const uint8_t delta15_4159[] = {
      0x21,0x01,0x00,0x60,0x00,0x00,0x01,0x00,0x21,0x06,0x20,0x00,0x00,0x20,0x62,0x02,
      0x01,0x00,0x00,0x70
   };
   memcpy(mem15 + 4159, delta15_4159, 20);
   static const uint8_t delta15_4183[] = {
      0x21,0x00,0x40,0x60,0x00,0x00,0x01,0x00,0x21,0x01,0x00,0x60,0x00,0x00,0x01,0x00,
      0x21,0x01,0xC0
   };
   memcpy(mem15 + 4183, delta15_4183, 19);
   static const uint8_t delta15_4207[] = {
      0x31,0x01
   };
   memcpy(mem15 + 4207, delta15_4207, 2);
   static const uint8_t delta15_4213[] = {
      0x01,0x00,0x11,0x06,0x20,0x00,0x00,0x20,0x62,0x00,0x15,0x00,0x00,0x70
   };
   memcpy(mem15 + 4213, delta15_4213, 14);
   static const uint8_t delta15_4231[] = {
      0x21,0x00,0x40,0x60,0x00,0x00,0x01,0x00,0x21,0x01,0x00,0x60,0x00,0x00,0x01,0x00,
      0x21,0x01,0xC0
   };
   memcpy(mem15 + 4231, delta15_4231, 19);
   static const uint8_t delta15_4254[] = {
      0x06,0x31,0x01
   };
   memcpy(mem15 + 4254, delta15_4254, 3);
   static const uint8_t delta15_4261[] = {
      0x01,0x06,0x11,0x06,0x20,0x00,0x00,0x20,0x62,0x00,0x15,0x00,0x00,0x70
   };
   memcpy(mem15 + 4261, delta15_4261, 14);
   static const uint8_t delta15_4279[] = {
      0x21,0x00,0x40,0x60,0x00,0x00,0x01,0x00,0x21,0x01,0x00,0x60,0x00,0x00,0x01,0x00,
      0x21,0x01,0xC0
   };
   memcpy(mem15 + 4279, delta15_4279, 19);
   static const uint8_t delta15_4302[] = {
      0x07,0x31,0x01
   };
   memcpy(mem15 + 4302, delta15_4302, 3);
   static const uint8_t delta15_4309[] = {
      0x01,0x07,0x11,0x06,0x20,0x00,0x00,0x20,0x62,0x00,0x15,0x00,0x00,0x70
   };
   memcpy(mem15 + 4309, delta15_4309, 14);
   static const uint8_t delta15_4327[] = {
      0x21,0x06,0x20,0x00,0x00,0x20,0x62,0x00,0x09,0x00,0x00,0x70
   };
   memcpy(mem15 + 4327, delta15_4327, 12);
   static const uint8_t delta15_4343[] = {
      0x21,0x06,0x20,0x00,0x00,0x20,0x62,0x00,0x0D,0x00,0x00,0x70
   };
   memcpy(mem15 + 4343, delta15_4343, 12);
   static const uint8_t delta15_4359[] = {
      0x21,0x06,0x26,0x00,0x00,0x20,0x62,0x00,0x29,0x00,0x00,0x70
   };
   memcpy(mem15 + 4359, delta15_4359, 12);
   static const uint8_t delta15_4375[] = {
      0x21,0x06,0x38,0x00,0x00,0x20,0x62,0x00,0x2D,0x00,0x00,0x70
   };
   memcpy(mem15 + 4375, delta15_4375, 12);
   static const uint8_t delta15_4391[] = {
      0x21,0x06,0x26,0x00,0xF0,0x20,0x62,0x01,0x69,0x00,0x00,0x70
   };
   memcpy(mem15 + 4391, delta15_4391, 12);
   static const uint8_t delta15_4407[] = {
      0x21,0x06,0x38,0x00,0xF0,0x20,0x62,0x01,0x6D,0x00,0x00,0x70
   };
   memcpy(mem15 + 4407, delta15_4407, 12);
   static const uint8_t delta15_4423[] = {
      0x21,0x06,0x20,0x60,0x00,0x20,0x62,0x00,0x21,0x00,0x00,0x70
   };
   memcpy(mem15 + 4423, delta15_4423, 12);
   static const uint8_t delta15_4439[] = {
      0x21,0x00,0x40,0x60,0x00,0x00,0x01,0x00,0x21,0x01,0x00,0x60,0x00,0x00,0x01,0x00,
      0x21,0x06,0x20,0x00,0x00,0x20,0x82,0x00,0x11,0x00,0x00,0x70
   };
   memcpy(mem15 + 4439, delta15_4439, 28);
   static const uint8_t delta15_4471[] = {
      0x21,0x01,0x00,0x60,0x00,0x00,0x01,0x00,0x21,0x06,0x20,0x00,0x00,0x20,0x82,0x03,
      0x05,0x00,0x00,0x70
   };
   memcpy(mem15 + 4471, delta15_4471, 20);
   static const uint8_t delta15_4495[] = {
      0x21,0x00,0x40,0x60,0x00,0x00,0x01,0x00,0x21,0x01,0x00,0x60,0x00,0x00,0x01,0x00,
      0x21,0x06,0x20,0x00,0x00,0x20,0x82,0x06,0x11,0x00,0x00,0x70
   };
   memcpy(mem15 + 4495, delta15_4495, 28);
   static const uint8_t delta15_4527[] = {
      0x21,0x00,0x40,0x60,0x00,0x00,0x01,0x00,0x21,0x01,0x00,0x60,0x00,0x00,0x01,0x00,
      0x21,0x06,0x20,0x00,0x00,0x20,0x82,0x07,0x11,0x00,0x00,0x70
   };
   memcpy(mem15 + 4527, delta15_4527, 28);
   static const uint8_t delta15_4559[] = {
      0x21,0x01,0x00,0x60,0x00,0x00,0x01,0x00,0x21,0x06,0x20,0x00,0x00,0x20,0x82,0x02,
      0x01,0x00,0x00,0x70
   };
   memcpy(mem15 + 4559, delta15_4559, 20);
   static const uint8_t delta15_4583[] = {
      0x21,0x00,0x40,0x60,0x00,0x00,0x01,0x00,0x21,0x01,0x00,0x60,0x00,0x00,0x01,0x00,
      0x21,0x01,0xC0
   };
   memcpy(mem15 + 4583, delta15_4583, 19);
   static const uint8_t delta15_4607[] = {
      0x31,0x01
   };
   memcpy(mem15 + 4607, delta15_4607, 2);
   static const uint8_t delta15_4613[] = {
      0x01,0x00,0x11,0x06,0x20,0x00,0x00,0x20,0x82,0x00,0x15,0x00,0x00,0x70
   };
   memcpy(mem15 + 4613, delta15_4613, 14);
   static const uint8_t delta15_4631[] = {
      0x21,0x00,0x40,0x60,0x00,0x00,0x01,0x00,0x21,0x01,0x00,0x60,0x00,0x00,0x01,0x00,
      0x21,0x01,0xC0
   };
   memcpy(mem15 + 4631, delta15_4631, 19);
   static const uint8_t delta15_4654[] = {
      0x06,0x31,0x01
   };
   memcpy(mem15 + 4654, delta15_4654, 3);
   static const uint8_t delta15_4661[] = {
      0x01,0x06,0x11,0x06,0x20,0x00,0x00,0x20,0x82,0x00,0x15,0x00,0x00,0x70
   };
   memcpy(mem15 + 4661, delta15_4661, 14);
   static const uint8_t delta15_4679[] = {
      0x21,0x00,0x40,0x60,0x00,0x00,0x01,0x00,0x21,0x01,0x00,0x60,0x00,0x00,0x01,0x00,
      0x21,0x01,0xC0
   };
   memcpy(mem15 + 4679, delta15_4679, 19);
   static const uint8_t delta15_4702[] = {
      0x07,0x31,0x01
   };
   memcpy(mem15 + 4702, delta15_4702, 3);
   static const uint8_t delta15_4709[] = {
      0x01,0x07,0x11,0x06,0x20,0x00,0x00,0x20,0x82,0x00,0x15,0x00,0x00,0x70
   };
   memcpy(mem15 + 4709, delta15_4709, 14);
   static const uint8_t delta15_4727[] = {
      0x21,0x06,0x20,0x00,0x00,0x20,0x82,0x00,0x09,0x00,0x00,0x70
   };
   memcpy(mem15 + 4727, delta15_4727, 12);
   static const uint8_t delta15_4743[] = {
      0x21,0x06,0x20,0x00,0x00,0x20,0x82,0x00,0x0D,0x00,0x00,0x70
   };
   memcpy(mem15 + 4743, delta15_4743, 12);
   static const uint8_t delta15_4759[] = {
      0x21,0x06,0x26,0x00,0x00,0x20,0x82,0x00,0x29,0x00,0x00,0x70
   };
   memcpy(mem15 + 4759, delta15_4759, 12);
   static const uint8_t delta15_4775[] = {
      0x21,0x06,0x38,0x00,0x00,0x20,0x82,0x00,0x2D,0x00,0x00,0x70
   };
   memcpy(mem15 + 4775, delta15_4775, 12);
   static const uint8_t delta15_4791[] = {
      0x21,0x06,0x26,0x00,0xF0,0x20,0x82,0x01,0x69,0x00,0x00,0x70
   };
   memcpy(mem15 + 4791, delta15_4791, 12);
   static const uint8_t delta15_4807[] = {
      0x21,0x06,0x38,0x00,0xF0,0x20,0x82,0x01,0x6D,0x00,0x00,0x70
   };
   memcpy(mem15 + 4807, delta15_4807, 12);
   static const uint8_t delta15_4823[] = {
      0x21,0x06,0x20,0x60,0x00,0x20,0x82,0x00,0x21,0x00,0x00,0x70
   };
   memcpy(mem15 + 4823, delta15_4823, 12);
   static const uint8_t delta15_4839[] = {
      0x21,0x00,0x40,0x60,0x00,0x00,0x01,0x00,0x21,0x01,0x00,0x60,0x00,0x00,0x01,0x00,
      0x21,0x1E,0x20,0x00,0x00,0x20,0xF2,0x00,0x11,0x00,0x00,0x70
   };
   memcpy(mem15 + 4839, delta15_4839, 28);
   static const uint8_t delta15_4871[] = {
      0x21,0x01,0x00,0x60,0x00,0x00,0x01,0x00,0x21,0x1E,0x20,0x00,0x00,0x20,0xF2,0x03,
      0x05,0x00,0x00,0x70
   };
   memcpy(mem15 + 4871, delta15_4871, 20);
   static const uint8_t delta15_4895[] = {
      0x21,0x00,0x40,0x60,0x00,0x00,0x01,0x00,0x21,0x01,0x00,0x60,0x00,0x00,0x01,0x00,
      0x21,0x1E,0x20,0x00,0x00,0x20,0xF2,0x06,0x11,0x00,0x00,0x70
   };
   memcpy(mem15 + 4895, delta15_4895, 28);
   static const uint8_t delta15_4927[] = {
      0x21,0x00,0x40,0x60,0x00,0x00,0x01,0x00,0x21,0x01,0x00,0x60,0x00,0x00,0x01,0x00,
      0x21,0x1E,0x20,0x00,0x00,0x20,0xF2,0x07,0x11,0x00,0x00,0x70
   };
   memcpy(mem15 + 4927, delta15_4927, 28);
   static const uint8_t delta15_4959[] = {
      0x21,0x01,0x00,0x60,0x00,0x00,0x01,0x00,0x21,0x1E,0x20,0x00,0x00,0x20,0xF2,0x02,
      0x01,0x00,0x00,0x70
   };
   memcpy(mem15 + 4959, delta15_4959, 20);
   static const uint8_t delta15_4983[] = {
      0x21,0x00,0x40,0x60,0x00,0x00,0x01,0x00,0x21,0x01,0x00,0x60,0x00,0x00,0x01,0x00,
      0x21,0x01,0xC0
   };
   memcpy(mem15 + 4983, delta15_4983, 19);
   static const uint8_t delta15_5007[] = {
      0x31,0x01
   };
   memcpy(mem15 + 5007, delta15_5007, 2);
   static const uint8_t delta15_5013[] = {
      0x01,0x00,0x11,0x1E,0x20,0x00,0x00,0x20,0xF2,0x00,0x15,0x00,0x00,0x70
   };
   memcpy(mem15 + 5013, delta15_5013, 14);
   static const uint8_t delta15_5031[] = {
      0x21,0x00,0x40,0x60,0x00,0x00,0x01,0x00,0x21,0x01,0x00,0x60,0x00,0x00,0x01,0x00,
      0x21,0x01,0xC0
   };
   memcpy(mem15 + 5031, delta15_5031, 19);
   static const uint8_t delta15_5054[] = {
      0x06,0x31,0x01
   };
   memcpy(mem15 + 5054, delta15_5054, 3);
   static const uint8_t delta15_5061[] = {
      0x01,0x06,0x11,0x1E,0x20,0x00,0x00,0x20,0xF2,0x00,0x15,0x00,0x00,0x70
   };
   memcpy(mem15 + 5061, delta15_5061, 14);
   static const uint8_t delta15_5079[] = {
      0x21,0x00,0x40,0x60,0x00,0x00,0x01,0x00,0x21,0x01,0x00,0x60,0x00,0x00,0x01,0x00,
      0x21,0x01,0xC0
   };
   memcpy(mem15 + 5079, delta15_5079, 19);
   static const uint8_t delta15_5102[] = {
      0x07,0x31,0x01
   };
   memcpy(mem15 + 5102, delta15_5102, 3);
   static const uint8_t delta15_5109[] = {
      0x01,0x07,0x11,0x1E,0x20,0x00,0x00,0x20,0xF2,0x00,0x15,0x00,0x00,0x70
   };
   memcpy(mem15 + 5109, delta15_5109, 14);
   static const uint8_t delta15_5127[] = {
      0x21,0x1E,0x20,0x00,0x00,0x20,0xF2,0x00,0x09,0x00,0x00,0x70
   };
   memcpy(mem15 + 5127, delta15_5127, 12);
   static const uint8_t delta15_5143[] = {
      0x21,0x1E,0x20,0x00,0x00,0x20,0xF2,0x00,0x0D,0x00,0x00,0x70
   };
   memcpy(mem15 + 5143, delta15_5143, 12);
   static const uint8_t delta15_5159[] = {
      0x21,0x1E,0x26,0x00,0x00,0x20,0xF2,0x00,0x29,0x00,0x00,0x70
   };
   memcpy(mem15 + 5159, delta15_5159, 12);
   static const uint8_t delta15_5175[] = {
      0x21,0x1E,0x38,0x00,0x00,0x20,0xF2,0x00,0x2D,0x00,0x00,0x70
   };
   memcpy(mem15 + 5175, delta15_5175, 12);
   static const uint8_t delta15_5191[] = {
      0x21,0x1E,0x26,0x00,0xF0,0x20,0xF2,0x01,0x69,0x00,0x00,0x70
   };
   memcpy(mem15 + 5191, delta15_5191, 12);
   static const uint8_t delta15_5207[] = {
      0x21,0x1E,0x38,0x00,0xF0,0x20,0xF2,0x01,0x6D,0x00,0x00,0x70
   };
   memcpy(mem15 + 5207, delta15_5207, 12);
   static const uint8_t delta15_5223[] = {
      0x21,0x1E,0x20,0x60,0x00,0x20,0xF2,0x00,0x21,0x00,0x00,0x70
   };
   memcpy(mem15 + 5223, delta15_5223, 12);
   static const uint8_t delta15_5239[] = {
      0x21,0x00,0x40,0x60,0x00,0x00,0x01,0x00,0x21,0x01,0x00,0x60,0x00,0x00,0x01,0x00,
      0x21,0x04,0x00,0x00,0x00,0x20,0x40,0x00,0x11
   };
   memcpy(mem15 + 5239, delta15_5239, 25);
   static const uint8_t delta15_5268[] = {
      0x22,0x62,0x00,0x12,0x00,0x00,0x70
   };
   memcpy(mem15 + 5268, delta15_5268, 7);
   static const uint8_t delta15_5279[] = {
      0x21,0x04,0x00,0x00,0x00,0x20,0x40,0x00,0x09
   };
   memcpy(mem15 + 5279, delta15_5279, 9);
   static const uint8_t delta15_5292[] = {
      0x22,0x62,0x00,0x0A,0x00,0x00,0x70
   };
   memcpy(mem15 + 5292, delta15_5292, 7);
   static const uint8_t delta15_5303[] = {
      0x21,0x0E,0x20,0x70,0x00,0x21,0x02,0x00,0x21,0x0E,0x20,0x70,0x00,0x21,0x12,0x00,
      0x21,0x0E,0x20,0x70,0x00,0x21,0x32,0x00,0x21,0x0E,0x20,0x70,0x00,0x21,0x32,0x00,
      0x21,0x0E,0x20,0x70,0x00,0x21,0x3A,0x00,0x21,0x20,0x00,0x70,0x00,0x80,0x00,0x00,
      0x21,0x08,0x00,0x70,0x00,0x2D,0x00,0x00,0x21,0x08,0x00,0x70,0x00,0x31,0x00,0x00,
      0x21,0x20,0x00,0x70
   };
   memcpy(mem15 + 5303, delta15_5303, 68);
   static const uint8_t delta15_5375[] = {
      0x21,0x00,0x01,0xA0,0x00,0x00,0x00,0x08,0x25,0x00,0x01,0xC0,0x00,0x00,0x00,0x08,
      0x25,0x3E,0x01,0x80,0x03,0x40,0x00,0x00,0x25,0x00,0x00,0x70
   };
   memcpy(mem15 + 5375, delta15_5375, 28);
   static const uint8_t delta15_5407[] = {
      0x21,0x00,0x01,0xA0,0x00,0x00,0x00,0x08,0x25,0x00,0x01,0xC0,0x00,0x00,0x00,0x08,
      0x25,0x00,0x00,0x70
   };
   memcpy(mem15 + 5407, delta15_5407, 20);
   static const uint8_t delta15_5431[] = {
      0x21,0x01,0x40,0x20,0x00,0x00,0x00,0x08,0x21,0x01,0x40,0x40,0x00,0x00,0x00,0x08,
      0x31,0x00,0x00,0x70
   };
   memcpy(mem15 + 5431, delta15_5431, 20);
   static const uint8_t delta15_5455[] = {
      0x21,0x01,0x40,0x20,0x00,0x00,0x00,0x08,0x21,0x01,0x40,0x40,0x00,0x00,0x00,0x08,
      0x11,0x00,0x00,0x70,0x00,0x00,0x04,0x06,0x21,0x01,0x40,0x20,0x00,0x00,0x00,0x08,
      0x21,0x01,0x40,0x40,0x00,0x00,0x00,0x08,0x11,0x00,0x00,0x70,0x00,0x00,0x04,0x07,
      0x21,0x00,0x40,0x60,0x00,0x00,0x01,0x00,0x21,0x01,0x00,0x60,0x00,0x00,0x01,0x00,
      0x01,0x01,0x40,0x20,0x00,0x00,0x00,0x08,0x31,0x01,0x40,0x40,0x00,0x00,0x00,0x08,
      0x11,0x00,0x00,0x70
   };
   memcpy(mem15 + 5455, delta15_5455, 84);
   static const uint8_t delta15_5543[] = {
      0x21,0x00,0x40,0x60,0x00,0x00,0x01,0x00,0x21,0x01,0x00,0x60,0x00,0x00,0x01,0x00,
      0x01,0x01,0x40,0x20,0x00,0x00,0x00,0x0E,0x31,0x01,0x40,0x40,0x00,0x00,0x00,0x0E,
      0x11,0x00,0x00,0x70
   };
   memcpy(mem15 + 5543, delta15_5543, 36);
   static const uint8_t delta15_5583[] = {
      0x21,0x00,0x40,0x60,0x00,0x00,0x01,0x00,0x21,0x01,0x00,0x60,0x00,0x00,0x01,0x00,
      0x01,0x01,0x40,0x20,0x00,0x00,0x00,0x0F,0x31,0x01,0x40,0x40,0x00,0x00,0x00,0x0F,
      0x11,0x00,0x00,0x70
   };
   memcpy(mem15 + 5583, delta15_5583, 36);
   static const uint8_t delta15_5623[] = {
      0x21,0x00,0x40,0x60,0x00,0x00,0x01,0x00,0x21,0x01,0x00,0x60,0x00,0x00,0x01,0x00,
      0x21,0x00,0x01,0x80,0xF0,0x06,0x00,0x01,0x66,0x00,0x01,0x80,0xF0,0x02,0x00,0x01,
      0x66,0x00,0x00,0x70
   };
   memcpy(mem15 + 5623, delta15_5623, 36);
   static const uint8_t delta15_5663[] = {
      0x31,0x00,0x40,0x60,0x00,0x00,0x01,0x00,0x21,0x01,0x00,0x60,0x00,0x00,0x01,0x00,
      0x21,0x00,0x01,0x80,0xF0,0x06,0x00,0x01,0x66,0x00,0x01,0x80,0xF0,0x02,0x00,0x01,
      0x66,0x00,0x00,0x70,0x00,0x00,0x04,0x06,0x31,0x00,0x40,0x60,0x00,0x00,0x01,0x00,
      0x21,0x01,0x00,0x60,0x00,0x00,0x01,0x00,0x21,0x00,0x01,0x80,0xF0,0x06,0x00,0x01,
      0x66,0x00,0x01,0x80,0xF0,0x02,0x00,0x01,0x66,0x00,0x00,0x70,0x00,0x00,0x04,0x07,
      0x31,0x00,0x40,0x60,0x00,0x00,0x01,0x00,0x21,0x01,0x00,0x60,0x00,0x00,0x01,0x00,
      0x21,0x00,0x01,0x80,0xF0,0x06,0x00,0x01,0x66,0x00,0x01,0x80,0xF0,0x02,0x00,0x01,
      0x66,0x01,0x40,0x20,0x00,0x00,0x00,0x08,0x31,0x01,0x40,0x40,0x00,0x00,0x00,0x08,
      0x11,0x00,0x00,0x70
   };
   memcpy(mem15 + 5663, delta15_5663, 132);
   static const uint8_t delta15_5799[] = {
      0x21,0x00,0x40,0x60,0x00,0x00,0x01,0x00,0x21,0x01,0x00,0x60,0x00,0x00,0x01,0x00,
      0x21,0x00,0x01,0x80,0xF0,0x06,0x00,0x01,0x66,0x00,0x01,0x80,0xF0,0x02,0x00,0x01,
      0x66,0x01,0x40,0x20,0x00,0x00,0x00,0x0E,0x31,0x01,0x40,0x40,0x00,0x00,0x00,0x0E,
      0x11,0x00,0x00,0x70
   };
   memcpy(mem15 + 5799, delta15_5799, 52);
   static const uint8_t delta15_5855[] = {
      0x21,0x00,0x40,0x60,0x00,0x00,0x01,0x00,0x21,0x01,0x00,0x60,0x00,0x00,0x01,0x00,
      0x21,0x00,0x01,0x80,0xF0,0x06,0x00,0x01,0x66,0x00,0x01,0x80,0xF0,0x02,0x00,0x01,
      0x66,0x01,0x40,0x20,0x00,0x00,0x00,0x0F,0x31,0x01,0x40,0x40,0x00,0x00,0x00,0x0F,
      0x11,0x00,0x00,0x70
   };
   memcpy(mem15 + 5855, delta15_5855, 52);
   static const uint8_t delta15_5911[] = {
      0x21,0x00,0x40,0x60,0x00,0x00,0x01,0x00,0x21,0x01,0x00,0x60,0x00,0x00,0x01,0x00,
      0x21,0x1E,0x00,0x00,0x00,0x20,0xE8,0x00,0x11,0x00,0x00,0x70
   };
   memcpy(mem15 + 5911, delta15_5911, 28);
   static const uint8_t delta15_5943[] = {
      0x21,0x01,0x00,0x60,0x00,0x00,0x01,0x00,0x21,0x1E,0x00,0x00,0x00,0x20,0xE8,0x03,
      0x05,0x00,0x00,0x70
   };
   memcpy(mem15 + 5943, delta15_5943, 20);
   static const uint8_t delta15_5967[] = {
      0x21,0x00,0x40,0x60,0x00,0x00,0x01,0x00,0x21,0x01,0x00,0x60,0x00,0x00,0x01,0x00,
      0x21,0x1E,0x00,0x00,0x00,0x20,0xE8,0x06,0x11,0x00,0x00,0x70
   };
   memcpy(mem15 + 5967, delta15_5967, 28);
   static const uint8_t delta15_5999[] = {
      0x21,0x00,0x40,0x60,0x00,0x00,0x01,0x00,0x21,0x01,0x00,0x60,0x00,0x00,0x01,0x00,
      0x21,0x1E,0x00,0x00,0x00,0x20,0xE8,0x07,0x11,0x00,0x00,0x70
   };
   memcpy(mem15 + 5999, delta15_5999, 28);
   static const uint8_t delta15_6031[] = {
      0x21,0x01,0x00,0x60,0x00,0x00,0x01,0x00,0x21,0x1E,0x00,0x00,0x00,0x20,0xE8,0x02,
      0x01,0x00,0x00,0x70
   };
   memcpy(mem15 + 6031, delta15_6031, 20);
   static const uint8_t delta15_6055[] = {
      0x21,0x00,0x40,0x60,0x00,0x00,0x01,0x00,0x21,0x01,0x00,0x60,0x00,0x00,0x01,0x00,
      0x21,0x01,0xC0
   };
   memcpy(mem15 + 6055, delta15_6055, 19);
   static const uint8_t delta15_6079[] = {
      0x31,0x01
   };
   memcpy(mem15 + 6079, delta15_6079, 2);
   static const uint8_t delta15_6085[] = {
      0x01,0x00,0x11,0x1E,0x00,0x00,0x00,0x20,0xE8,0x00,0x15,0x00,0x00,0x70
   };
   memcpy(mem15 + 6085, delta15_6085, 14);
   static const uint8_t delta15_6103[] = {
      0x21,0x00,0x40,0x60,0x00,0x00,0x01,0x00,0x21,0x01,0x00,0x60,0x00,0x00,0x01,0x00,
      0x21,0x01,0xC0
   };
   memcpy(mem15 + 6103, delta15_6103, 19);
   static const uint8_t delta15_6126[] = {
      0x06,0x31,0x01
   };
   memcpy(mem15 + 6126, delta15_6126, 3);
   static const uint8_t delta15_6133[] = {
      0x01,0x06,0x11,0x1E,0x00,0x00,0x00,0x20,0xE8,0x00,0x15,0x00,0x00,0x70
   };
   memcpy(mem15 + 6133, delta15_6133, 14);
   static const uint8_t delta15_6151[] = {
      0x21,0x00,0x40,0x60,0x00,0x00,0x01,0x00,0x21,0x01,0x00,0x60,0x00,0x00,0x01,0x00,
      0x21,0x01,0xC0
   };
   memcpy(mem15 + 6151, delta15_6151, 19);
   static const uint8_t delta15_6174[] = {
      0x07,0x31,0x01
   };
   memcpy(mem15 + 6174, delta15_6174, 3);
   static const uint8_t delta15_6181[] = {
      0x01,0x07,0x11,0x1E,0x00,0x00,0x00,0x20,0xE8,0x00,0x15,0x00,0x00,0x70
   };
   memcpy(mem15 + 6181, delta15_6181, 14);
   static const uint8_t delta15_6199[] = {
      0x21,0x1E,0x00,0x00,0x00,0x20,0xE8,0x00,0x09,0x00,0x00,0x70
   };
   memcpy(mem15 + 6199, delta15_6199, 12);
   static const uint8_t delta15_6215[] = {
      0x21,0x1E,0x00,0x00,0x00,0x20,0xE8,0x00,0x0D,0x00,0x00,0x70
   };
   memcpy(mem15 + 6215, delta15_6215, 12);
   static const uint8_t delta15_6231[] = {
      0x21,0x1E,0x06,0x00,0x00,0x20,0xE8,0x00,0x29,0x00,0x00,0x70
   };
   memcpy(mem15 + 6231, delta15_6231, 12);
   static const uint8_t delta15_6247[] = {
      0x21,0x1E,0x18,0x00,0x00,0x20,0xE8,0x00,0x2D,0x00,0x00,0x70
   };
   memcpy(mem15 + 6247, delta15_6247, 12);
   static const uint8_t delta15_6263[] = {
      0x21,0x1E,0x06,0x00,0xF0,0x20,0xE8,0x01,0x69,0x00,0x00,0x70
   };
   memcpy(mem15 + 6263, delta15_6263, 12);
   static const uint8_t delta15_6279[] = {
      0x21,0x1E,0x18,0x00,0xF0,0x20,0xE8,0x01,0x6D,0x00,0x00,0x70
   };
   memcpy(mem15 + 6279, delta15_6279, 12);
   static const uint8_t delta15_6295[] = {
      0x21,0x1E,0x00,0x60,0x00,0x20,0xE8,0x00,0x21,0x00,0x00,0x70
   };
   memcpy(mem15 + 6295, delta15_6295, 12);
   mem15[6311] = 0x21;
   // memory (RAM) init
   static const uint8_t delta211_4096[] = {
      0x03,0x00,0x0A,0x01,0x01,0x02,0x10,0x20,0x7D
   };
   memcpy(mem211 + 4096, delta211_4096, 9);
   mem211[65534] = 0x10;
}

int ds_get_busrd()
{
   return get(35);
}

int ds_get_buswr()
{
   return get(36);
}

int ds_get_clk()
{
   return get(3);
}

int ds_get_irq()
{
   return get(126);
}

int ds_get_load()
{
   return get(79);
}

int ds_get_reset()
{
   return get(124);
}

uint32_t ds_get_A()
{
   uint32_t v = 0b00000000;
   if (get(444)) v |= 0b10000000;
   if (get(443)) v |= 0b01000000;
   if (get(442)) v |= 0b00100000;
   if (get(441)) v |= 0b00010000;
   if (get(440)) v |= 0b00001000;
   if (get(439)) v |= 0b00000100;
   if (get(438)) v |= 0b00000010;
   if (get(437)) v |= 0b00000001;
   return v;
}

uint32_t ds_get_PC()
{
   uint32_t v = 0b0000000000000000;
   if (get(346)) v |= 0b1000000000000000;
   if (get(345)) v |= 0b0100000000000000;
   if (get(344)) v |= 0b0010000000000000;
   if (get(343)) v |= 0b0001000000000000;
   if (get(342)) v |= 0b0000100000000000;
   if (get(341)) v |= 0b0000010000000000;
   if (get(340)) v |= 0b0000001000000000;
   if (get(339)) v |= 0b0000000100000000;
   if (get(360)) v |= 0b0000000010000000;
   if (get(359)) v |= 0b0000000001000000;
   if (get(358)) v |= 0b0000000000100000;
   if (get(357)) v |= 0b0000000000010000;
   if (get(356)) v |= 0b0000000000001000;
   if (get(355)) v |= 0b0000000000000100;
   if (get(354)) v |= 0b0000000000000010;
   if (get(353)) v |= 0b0000000000000001;
   return v;
}

uint32_t ds_get_SP()
{
   uint32_t v = 0b0000000000000000;
   if (get(372)) v |= 0b1000000000000000;
   if (get(371)) v |= 0b0100000000000000;
   if (get(370)) v |= 0b0010000000000000;
   if (get(369)) v |= 0b0001000000000000;
   if (get(368)) v |= 0b0000100000000000;
   if (get(367)) v |= 0b0000010000000000;
   if (get(366)) v |= 0b0000001000000000;
   if (get(365)) v |= 0b0000000100000000;
   if (get(384)) v |= 0b0000000010000000;
   if (get(383)) v |= 0b0000000001000000;
   if (get(382)) v |= 0b0000000000100000;
   if (get(381)) v |= 0b0000000000010000;
   if (get(380)) v |= 0b0000000000001000;
   if (get(379)) v |= 0b0000000000000100;
   if (get(378)) v |= 0b0000000000000010;
   if (get(377)) v |= 0b0000000000000001;
   return v;
}

uint32_t ds_get_T1()
{
   uint32_t v = 0b0000000000000000;
   if (get(456)) v |= 0b1000000000000000;
   if (get(455)) v |= 0b0100000000000000;
   if (get(454)) v |= 0b0010000000000000;
   if (get(453)) v |= 0b0001000000000000;
   if (get(452)) v |= 0b0000100000000000;
   if (get(451)) v |= 0b0000010000000000;
   if (get(450)) v |= 0b0000001000000000;
   if (get(449)) v |= 0b0000000100000000;
   if (get(480)) v |= 0b0000000010000000;
   if (get(479)) v |= 0b0000000001000000;
   if (get(478)) v |= 0b0000000000100000;
   if (get(477)) v |= 0b0000000000010000;
   if (get(476)) v |= 0b0000000000001000;
   if (get(475)) v |= 0b0000000000000100;
   if (get(474)) v |= 0b0000000000000010;
   if (get(473)) v |= 0b0000000000000001;
   return v;
}

uint32_t ds_get_T2()
{
   uint32_t v = 0b0000000000000000;
   if (get(468)) v |= 0b1000000000000000;
   if (get(467)) v |= 0b0100000000000000;
   if (get(466)) v |= 0b0010000000000000;
   if (get(465)) v |= 0b0001000000000000;
   if (get(464)) v |= 0b0000100000000000;
   if (get(463)) v |= 0b0000010000000000;
   if (get(462)) v |= 0b0000001000000000;
   if (get(461)) v |= 0b0000000100000000;
   if (get(480)) v |= 0b0000000010000000;
   if (get(479)) v |= 0b0000000001000000;
   if (get(478)) v |= 0b0000000000100000;
   if (get(477)) v |= 0b0000000000010000;
   if (get(476)) v |= 0b0000000000001000;
   if (get(475)) v |= 0b0000000000000100;
   if (get(474)) v |= 0b0000000000000010;
   if (get(473)) v |= 0b0000000000000001;
   return v;
}

uint32_t ds_get_X()
{
   uint32_t v = 0b0000000000000000;
   if (get(420)) v |= 0b1000000000000000;
   if (get(419)) v |= 0b0100000000000000;
   if (get(418)) v |= 0b0010000000000000;
   if (get(417)) v |= 0b0001000000000000;
   if (get(416)) v |= 0b0000100000000000;
   if (get(415)) v |= 0b0000010000000000;
   if (get(414)) v |= 0b0000001000000000;
   if (get(413)) v |= 0b0000000100000000;
   if (get(432)) v |= 0b0000000010000000;
   if (get(431)) v |= 0b0000000001000000;
   if (get(430)) v |= 0b0000000000100000;
   if (get(429)) v |= 0b0000000000010000;
   if (get(428)) v |= 0b0000000000001000;
   if (get(427)) v |= 0b0000000000000100;
   if (get(426)) v |= 0b0000000000000010;
   if (get(425)) v |= 0b0000000000000001;
   return v;
}

uint32_t ds_get_Y()
{
   uint32_t v = 0b0000000000000000;
   if (get(396)) v |= 0b1000000000000000;
   if (get(395)) v |= 0b0100000000000000;
   if (get(394)) v |= 0b0010000000000000;
   if (get(393)) v |= 0b0001000000000000;
   if (get(392)) v |= 0b0000100000000000;
   if (get(391)) v |= 0b0000010000000000;
   if (get(390)) v |= 0b0000001000000000;
   if (get(389)) v |= 0b0000000100000000;
   if (get(408)) v |= 0b0000000010000000;
   if (get(407)) v |= 0b0000000001000000;
   if (get(406)) v |= 0b0000000000100000;
   if (get(405)) v |= 0b0000000000010000;
   if (get(404)) v |= 0b0000000000001000;
   if (get(403)) v |= 0b0000000000000100;
   if (get(402)) v |= 0b0000000000000010;
   if (get(401)) v |= 0b0000000000000001;
   return v;
}

uint32_t ds_get_busaddr()
{
   uint32_t v = 0b0000000000000000;
   if (get(722)) v |= 0b1000000000000000;
   if (get(721)) v |= 0b0100000000000000;
   if (get(720)) v |= 0b0010000000000000;
   if (get(719)) v |= 0b0001000000000000;
   if (get(718)) v |= 0b0000100000000000;
   if (get(717)) v |= 0b0000010000000000;
   if (get(716)) v |= 0b0000001000000000;
   if (get(715)) v |= 0b0000000100000000;
   if (get(714)) v |= 0b0000000010000000;
   if (get(713)) v |= 0b0000000001000000;
   if (get(712)) v |= 0b0000000000100000;
   if (get(711)) v |= 0b0000000000010000;
   if (get(710)) v |= 0b0000000000001000;
   if (get(709)) v |= 0b0000000000000100;
   if (get(708)) v |= 0b0000000000000010;
   if (get(707)) v |= 0b0000000000000001;
   return v;
}

uint32_t ds_get_busdata()
{
   uint32_t v = 0b00000000;
   if (get(178)) v |= 0b10000000;
   if (get(177)) v |= 0b01000000;
   if (get(176)) v |= 0b00100000;
   if (get(175)) v |= 0b00010000;
   if (get(174)) v |= 0b00001000;
   if (get(173)) v |= 0b00000100;
   if (get(172)) v |= 0b00000010;
   if (get(171)) v |= 0b00000001;
   return v;
}

uint32_t ds_get_cycles()
{
   uint32_t v = 0b0000000000000000;
   if (get(210)) v |= 0b1000000000000000;
   if (get(209)) v |= 0b0100000000000000;
   if (get(208)) v |= 0b0010000000000000;
   if (get(207)) v |= 0b0001000000000000;
   if (get(206)) v |= 0b0000100000000000;
   if (get(205)) v |= 0b0000010000000000;
   if (get(204)) v |= 0b0000001000000000;
   if (get(203)) v |= 0b0000000100000000;
   if (get(202)) v |= 0b0000000010000000;
   if (get(201)) v |= 0b0000000001000000;
   if (get(200)) v |= 0b0000000000100000;
   if (get(199)) v |= 0b0000000000010000;
   if (get(198)) v |= 0b0000000000001000;
   if (get(197)) v |= 0b0000000000000100;
   if (get(196)) v |= 0b0000000000000010;
   if (get(195)) v |= 0b0000000000000001;
   return v;
}

uint32_t ds_get_flags()
{
   uint32_t v = 0b00000000;
   if (get(573)) v |= 0b00100000;
   if (get(613)) v |= 0b00010000;
   if (get(594)) v |= 0b00001000;
   if (get(588)) v |= 0b00000100;
   if (get(582)) v |= 0b00000010;
   if (get(611)) v |= 0b00000001;
   return v;
}

uint64_t ds_get_ucode()
{
   uint64_t v = 0b000000000000000000000000000000000000000000000000000000000000000;
   if (get(97)) v |= 0b100000000000000000000000000000000000000000000000000000000000000;
   if (get(96)) v |= 0b010000000000000000000000000000000000000000000000000000000000000;
   if (get(95)) v |= 0b001000000000000000000000000000000000000000000000000000000000000;
   if (get(94)) v |= 0b000100000000000000000000000000000000000000000000000000000000000;
   if (get(93)) v |= 0b000010000000000000000000000000000000000000000000000000000000000;
   if (get(92)) v |= 0b000001000000000000000000000000000000000000000000000000000000000;
   if (get(91)) v |= 0b000000100000000000000000000000000000000000000000000000000000000;
   if (get(90)) v |= 0b000000010000000000000000000000000000000000000000000000000000000;
   if (get(89)) v |= 0b000000001000000000000000000000000000000000000000000000000000000;
   if (get(88)) v |= 0b000000000100000000000000000000000000000000000000000000000000000;
   if (get(87)) v |= 0b000000000010000000000000000000000000000000000000000000000000000;
   if (get(86)) v |= 0b000000000001000000000000000000000000000000000000000000000000000;
   if (get(85)) v |= 0b000000000000100000000000000000000000000000000000000000000000000;
   if (get(84)) v |= 0b000000000000010000000000000000000000000000000000000000000000000;
   if (get(83)) v |= 0b000000000000001000000000000000000000000000000000000000000000000;
   if (get(82)) v |= 0b000000000000000100000000000000000000000000000000000000000000000;
   if (get(81)) v |= 0b000000000000000010000000000000000000000000000000000000000000000;
   if (get(80)) v |= 0b000000000000000001000000000000000000000000000000000000000000000;
   if (get(79)) v |= 0b000000000000000000100000000000000000000000000000000000000000000;
   if (get(78)) v |= 0b000000000000000000010000000000000000000000000000000000000000000;
   if (get(77)) v |= 0b000000000000000000001000000000000000000000000000000000000000000;
   if (get(76)) v |= 0b000000000000000000000100000000000000000000000000000000000000000;
   if (get(75)) v |= 0b000000000000000000000010000000000000000000000000000000000000000;
   if (get(74)) v |= 0b000000000000000000000001000000000000000000000000000000000000000;
   if (get(73)) v |= 0b000000000000000000000000100000000000000000000000000000000000000;
   if (get(72)) v |= 0b000000000000000000000000010000000000000000000000000000000000000;
   if (get(71)) v |= 0b000000000000000000000000001000000000000000000000000000000000000;
   if (get(70)) v |= 0b000000000000000000000000000100000000000000000000000000000000000;
   if (get(69)) v |= 0b000000000000000000000000000010000000000000000000000000000000000;
   if (get(68)) v |= 0b000000000000000000000000000001000000000000000000000000000000000;
   if (get(67)) v |= 0b000000000000000000000000000000100000000000000000000000000000000;
   if (get(66)) v |= 0b000000000000000000000000000000010000000000000000000000000000000;
   if (get(65)) v |= 0b000000000000000000000000000000001000000000000000000000000000000;
   if (get(64)) v |= 0b000000000000000000000000000000000100000000000000000000000000000;
   if (get(63)) v |= 0b000000000000000000000000000000000010000000000000000000000000000;
   if (get(62)) v |= 0b000000000000000000000000000000000001000000000000000000000000000;
   if (get(61)) v |= 0b000000000000000000000000000000000000100000000000000000000000000;
   if (get(60)) v |= 0b000000000000000000000000000000000000010000000000000000000000000;
   if (get(59)) v |= 0b000000000000000000000000000000000000001000000000000000000000000;
   if (get(58)) v |= 0b000000000000000000000000000000000000000100000000000000000000000;
   if (get(57)) v |= 0b000000000000000000000000000000000000000010000000000000000000000;
   if (get(56)) v |= 0b000000000000000000000000000000000000000001000000000000000000000;
   if (get(55)) v |= 0b000000000000000000000000000000000000000000100000000000000000000;
   if (get(54)) v |= 0b000000000000000000000000000000000000000000010000000000000000000;
   if (get(53)) v |= 0b000000000000000000000000000000000000000000001000000000000000000;
   if (get(52)) v |= 0b000000000000000000000000000000000000000000000100000000000000000;
   if (get(51)) v |= 0b000000000000000000000000000000000000000000000010000000000000000;
   if (get(50)) v |= 0b000000000000000000000000000000000000000000000001000000000000000;
   if (get(49)) v |= 0b000000000000000000000000000000000000000000000000100000000000000;
   if (get(48)) v |= 0b000000000000000000000000000000000000000000000000010000000000000;
   if (get(47)) v |= 0b000000000000000000000000000000000000000000000000001000000000000;
   if (get(46)) v |= 0b000000000000000000000000000000000000000000000000000100000000000;
   if (get(45)) v |= 0b000000000000000000000000000000000000000000000000000010000000000;
   if (get(44)) v |= 0b000000000000000000000000000000000000000000000000000001000000000;
   if (get(43)) v |= 0b000000000000000000000000000000000000000000000000000000100000000;
   if (get(42)) v |= 0b000000000000000000000000000000000000000000000000000000010000000;
   if (get(41)) v |= 0b000000000000000000000000000000000000000000000000000000001000000;
   if (get(40)) v |= 0b000000000000000000000000000000000000000000000000000000000100000;
   if (get(39)) v |= 0b000000000000000000000000000000000000000000000000000000000010000;
   if (get(38)) v |= 0b000000000000000000000000000000000000000000000000000000000001000;
   if (get(37)) v |= 0b000000000000000000000000000000000000000000000000000000000000100;
   if (get(36)) v |= 0b000000000000000000000000000000000000000000000000000000000000010;
   if (get(35)) v |= 0b000000000000000000000000000000000000000000000000000000000000001;
   return v;
}

uint32_t ds_get_ucodeaddr()
{
   uint32_t v = 0b0000000000;
   if (get(107)) v |= 0b1000000000;
   if (get(106)) v |= 0b0100000000;
   if (get(105)) v |= 0b0010000000;
   if (get(104)) v |= 0b0001000000;
   if (get(103)) v |= 0b0000100000;
   if (get(102)) v |= 0b0000010000;
   if (get(101)) v |= 0b0000001000;
   if (get(100)) v |= 0b0000000100;
   if (get(99)) v |= 0b0000000010;
   if (get(98)) v |= 0b0000000001;
   return v;
}

uint32_t ds_get_ucodenext()
{
   uint32_t v = 0b0000000000;
   if (get(137)) v |= 0b1000000000;
   if (get(136)) v |= 0b0100000000;
   if (get(135)) v |= 0b0010000000;
   if (get(134)) v |= 0b0001000000;
   if (get(133)) v |= 0b0000100000;
   if (get(132)) v |= 0b0000010000;
   if (get(131)) v |= 0b0000001000;
   if (get(130)) v |= 0b0000000100;
   if (get(129)) v |= 0b0000000010;
   if (get(128)) v |= 0b0000000001;
   return v;
}

void ds_set_irq(int v)
{
   set(wiresnow, 5, v);
}

