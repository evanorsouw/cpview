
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

static uint8_t mem13[512];
static uint8_t mem14[8192];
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
   uint32_t selector8 = 0b0000;
   if (get(17)) selector8 |= 0b1000;
   if (get(16)) selector8 |= 0b0100;
   if (get(15)) selector8 |= 0b0010;
   if (get(14)) selector8 |= 0b0001;
   switch (selector8)
   {
   case 0:
      set(18,get(0));
      break;
   case 1:
      set(18,get(6));
      break;
   case 2:
      set(18,get(19));
      break;
   case 3:
      set(18,get(7));
      break;
   case 4:
      set(18,get(20));
      break;
   case 5:
      set(18,get(8));
      break;
   case 6:
      set(18,get(21));
      break;
   case 7:
      set(18,get(8));
      break;
   case 8:
      set(18,get(22));
      break;
   case 9:
      set(18,get(8));
      break;
   case 10:
      set(18,get(2));
      break;
   case 11:
      set(18,get(2));
      break;
   case 12:
      set(18,get(2));
      break;
   case 13:
      set(18,get(2));
      break;
   case 14:
      set(18,get(2));
      break;
   case 15:
      set(18,get(2));
      break;
   }
   // not (unnamed0009)
   set(19,(1-get(6)));
   // not (unnamed0010)
   set(20,(1-get(7)));
   // not (unnamed0011)
   set(21,(1-get(8)));
   // not (unnamed0012)
   set(22,(1-get(8)));
   // memory (UCODEADDRSTORE)
   uint32_t address13 = 0b00000000;
   if (get(110)) address13 |= 0b10000000;
   if (get(109)) address13 |= 0b01000000;
   if (get(108)) address13 |= 0b00100000;
   if (get(107)) address13 |= 0b00010000;
   if (get(106)) address13 |= 0b00001000;
   if (get(105)) address13 |= 0b00000100;
   if (get(104)) address13 |= 0b00000010;
   if (get(103)) address13 |= 0b00000001;
   address13 *= 2;
   uint64_t word13 = 0;
   if (((1-get(0))&(1-get(0))&get(1)))
   {
      set(32,mem13[address13]&0b00000010);
      set(31,mem13[address13++]&0b00000001);
      set(30,mem13[address13]&0b10000000);
      set(29,mem13[address13]&0b01000000);
      set(28,mem13[address13]&0b00100000);
      set(27,mem13[address13]&0b00010000);
      set(26,mem13[address13]&0b00001000);
      set(25,mem13[address13]&0b00000100);
      set(24,mem13[address13]&0b00000010);
      set(23,mem13[address13++]&0b00000001);
   }
   else
   {
      set(32,0);
      set(31,0);
      set(30,0);
      set(29,0);
      set(28,0);
      set(27,0);
      set(26,0);
      set(25,0);
      set(24,0);
      set(23,0);
   }
   if (((1-get(0))&(1-get(1))))
   {
      uint8_t word;
      word = 0;
      if (get(2)) word |= 0b00000010;
      if (get(2)) word |= 0b00000001;
      mem13[address13++] = word;
      word = 0;
      if (get(2)) word |= 0b10000000;
      if (get(2)) word |= 0b01000000;
      if (get(2)) word |= 0b00100000;
      if (get(2)) word |= 0b00010000;
      if (get(2)) word |= 0b00001000;
      if (get(2)) word |= 0b00000100;
      if (get(2)) word |= 0b00000010;
      if (get(2)) word |= 0b00000001;
      mem13[address13++] = word;
   }
   // memory (UCODESTORE)
   uint32_t address14 = 0b0000000000;
   if (get(102)) address14 |= 0b1000000000;
   if (get(101)) address14 |= 0b0100000000;
   if (get(100)) address14 |= 0b0010000000;
   if (get(99)) address14 |= 0b0001000000;
   if (get(98)) address14 |= 0b0000100000;
   if (get(97)) address14 |= 0b0000010000;
   if (get(96)) address14 |= 0b0000001000;
   if (get(95)) address14 |= 0b0000000100;
   if (get(94)) address14 |= 0b0000000010;
   if (get(93)) address14 |= 0b0000000001;
   address14 *= 8;
   uint64_t word14 = 0;
   if (((1-get(0))&(1-get(0))&get(1)))
   {
      set(92,mem14[address14]&0b00001000);
      set(91,mem14[address14]&0b00000100);
      set(90,mem14[address14]&0b00000010);
      set(89,mem14[address14++]&0b00000001);
      set(88,mem14[address14]&0b10000000);
      set(87,mem14[address14]&0b01000000);
      set(86,mem14[address14]&0b00100000);
      set(85,mem14[address14]&0b00010000);
      set(84,mem14[address14]&0b00001000);
      set(83,mem14[address14]&0b00000100);
      set(82,mem14[address14]&0b00000010);
      set(81,mem14[address14++]&0b00000001);
      set(80,mem14[address14]&0b10000000);
      set(79,mem14[address14]&0b01000000);
      set(78,mem14[address14]&0b00100000);
      set(77,mem14[address14]&0b00010000);
      set(76,mem14[address14]&0b00001000);
      set(75,mem14[address14]&0b00000100);
      set(74,mem14[address14]&0b00000010);
      set(73,mem14[address14++]&0b00000001);
      set(72,mem14[address14]&0b10000000);
      set(71,mem14[address14]&0b01000000);
      set(70,mem14[address14]&0b00100000);
      set(69,mem14[address14]&0b00010000);
      set(68,mem14[address14]&0b00001000);
      set(67,mem14[address14]&0b00000100);
      set(66,mem14[address14]&0b00000010);
      set(65,mem14[address14++]&0b00000001);
      set(64,mem14[address14]&0b10000000);
      set(63,mem14[address14]&0b01000000);
      set(62,mem14[address14]&0b00100000);
      set(61,mem14[address14]&0b00010000);
      set(60,mem14[address14]&0b00001000);
      set(59,mem14[address14]&0b00000100);
      set(58,mem14[address14]&0b00000010);
      set(57,mem14[address14++]&0b00000001);
      set(56,mem14[address14]&0b10000000);
      set(55,mem14[address14]&0b01000000);
      set(54,mem14[address14]&0b00100000);
      set(53,mem14[address14]&0b00010000);
      set(52,mem14[address14]&0b00001000);
      set(51,mem14[address14]&0b00000100);
      set(50,mem14[address14]&0b00000010);
      set(49,mem14[address14++]&0b00000001);
      set(48,mem14[address14]&0b10000000);
      set(47,mem14[address14]&0b01000000);
      set(46,mem14[address14]&0b00100000);
      set(45,mem14[address14]&0b00010000);
      set(44,mem14[address14]&0b00001000);
      set(43,mem14[address14]&0b00000100);
      set(42,mem14[address14]&0b00000010);
      set(41,mem14[address14++]&0b00000001);
      set(40,mem14[address14]&0b10000000);
      set(39,mem14[address14]&0b01000000);
      set(38,mem14[address14]&0b00100000);
      set(37,mem14[address14]&0b00010000);
      set(36,mem14[address14]&0b00001000);
      set(35,mem14[address14]&0b00000100);
      set(34,mem14[address14]&0b00000010);
      set(33,mem14[address14++]&0b00000001);
   }
   else
   {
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
      set(34,0);
      set(33,0);
   }
   if (((1-get(0))&(1-get(1))))
   {
      uint8_t word;
      word = 0;
      if (get(2)) word |= 0b00001000;
      if (get(2)) word |= 0b00000100;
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
   uint32_t selector22 = 0b00;
   if (get(141)) selector22 |= 0b10;
   if (get(143)) selector22 |= 0b01;
   switch (selector22)
   {
   case 0:
      set(123,get(154));
      set(124,get(155));
      set(125,get(156));
      set(126,get(157));
      set(127,get(158));
      set(128,get(159));
      set(129,get(160));
      set(130,get(161));
      set(131,get(162));
      set(132,get(163));
      break;
   case 1:
      set(123,get(23));
      set(124,get(24));
      set(125,get(25));
      set(126,get(26));
      set(127,get(27));
      set(128,get(28));
      set(129,get(29));
      set(130,get(30));
      set(131,get(31));
      set(132,get(32));
      break;
   case 2:
      set(123,get(144));
      set(124,get(145));
      set(125,get(146));
      set(126,get(147));
      set(127,get(148));
      set(128,get(149));
      set(129,get(150));
      set(130,get(151));
      set(131,get(152));
      set(132,get(153));
      break;
   case 3:
      set(123,get(2));
      set(124,get(2));
      set(125,get(2));
      set(126,get(2));
      set(127,get(2));
      set(128,get(2));
      set(129,get(2));
      set(130,get(2));
      set(131,get(2));
      set(132,get(2));
      break;
   }
   // mux (JMPMUX)
   uint32_t selector23 = get(18);
   switch (selector23)
   {
   case 0:
      set(133,get(1));
      set(134,get(0));
      set(135,get(0));
      set(136,get(0));
      break;
   case 1:
      set(133,get(67));
      set(134,get(68));
      set(135,get(69));
      set(136,get(70));
      break;
   }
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
   uint32_t selector31 = get(119);
   switch (selector31)
   {
   case 0:
      set(144,get(0));
      set(145,get(0));
      set(146,get(0));
      set(147,get(0));
      set(148,get(0));
      set(149,get(0));
      set(150,get(0));
      set(151,get(0));
      set(152,get(0));
      set(153,get(0));
      break;
   case 1:
      set(144,get(0));
      set(145,get(0));
      set(146,get(0));
      set(147,get(1));
      set(148,get(0));
      set(149,get(0));
      set(150,get(0));
      set(151,get(0));
      set(152,get(0));
      set(153,get(0));
      break;
   }
   // adder (UADDR)
   uint32_t a32 = 0b00000000000;
   if (get(102)) a32 |= 0b01000000000;
   if (get(101)) a32 |= 0b00100000000;
   if (get(100)) a32 |= 0b00010000000;
   if (get(99)) a32 |= 0b00001000000;
   if (get(98)) a32 |= 0b00000100000;
   if (get(97)) a32 |= 0b00000010000;
   if (get(96)) a32 |= 0b00000001000;
   if (get(95)) a32 |= 0b00000000100;
   if (get(94)) a32 |= 0b00000000010;
   if (get(93)) a32 |= 0b00000000001;
   uint32_t b32 = 0b00000000000;
   if (get(136)) b32 |= 0b01000000000;
   if (get(136)) b32 |= 0b00100000000;
   if (get(136)) b32 |= 0b00010000000;
   if (get(136)) b32 |= 0b00001000000;
   if (get(136)) b32 |= 0b00000100000;
   if (get(136)) b32 |= 0b00000010000;
   if (get(136)) b32 |= 0b00000001000;
   if (get(135)) b32 |= 0b00000000100;
   if (get(134)) b32 |= 0b00000000010;
   if (get(133)) b32 |= 0b00000000001;
   uint32_t c32 = get(0);
   auto sum32 = a32 + b32 + c32;
   set(164,(sum32 & 0b10000000000) ? 1 : 0); 
   set(163,(sum32 & 0b01000000000) ? 1 : 0); 
   set(162,(sum32 & 0b00100000000) ? 1 : 0); 
   set(161,(sum32 & 0b00010000000) ? 1 : 0); 
   set(160,(sum32 & 0b00001000000) ? 1 : 0); 
   set(159,(sum32 & 0b00000100000) ? 1 : 0); 
   set(158,(sum32 & 0b00000010000) ? 1 : 0); 
   set(157,(sum32 & 0b00000001000) ? 1 : 0); 
   set(156,(sum32 & 0b00000000100) ? 1 : 0); 
   set(155,(sum32 & 0b00000000010) ? 1 : 0); 
   set(154,(sum32 & 0b00000000001) ? 1 : 0); 
   auto sign32 = 0b1000000000;
   auto overflow32 = (((a32&sign32)==(b32&sign32)) && ((a32&sign32)!=(sum32&sign32)))?1:0;
   set(165,overflow32);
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
   uint32_t a36 = 0b00000000000000000;
   if (get(205)) a36 |= 0b01000000000000000;
   if (get(204)) a36 |= 0b00100000000000000;
   if (get(203)) a36 |= 0b00010000000000000;
   if (get(202)) a36 |= 0b00001000000000000;
   if (get(201)) a36 |= 0b00000100000000000;
   if (get(200)) a36 |= 0b00000010000000000;
   if (get(199)) a36 |= 0b00000001000000000;
   if (get(198)) a36 |= 0b00000000100000000;
   if (get(197)) a36 |= 0b00000000010000000;
   if (get(196)) a36 |= 0b00000000001000000;
   if (get(195)) a36 |= 0b00000000000100000;
   if (get(194)) a36 |= 0b00000000000010000;
   if (get(193)) a36 |= 0b00000000000001000;
   if (get(192)) a36 |= 0b00000000000000100;
   if (get(191)) a36 |= 0b00000000000000010;
   if (get(190)) a36 |= 0b00000000000000001;
   uint32_t b36 = 0b00000000000000001;
   uint32_t c36 = get(0);
   auto sum36 = a36 + b36 + c36;
   set(222,(sum36 & 0b10000000000000000) ? 1 : 0); 
   set(221,(sum36 & 0b01000000000000000) ? 1 : 0); 
   set(220,(sum36 & 0b00100000000000000) ? 1 : 0); 
   set(219,(sum36 & 0b00010000000000000) ? 1 : 0); 
   set(218,(sum36 & 0b00001000000000000) ? 1 : 0); 
   set(217,(sum36 & 0b00000100000000000) ? 1 : 0); 
   set(216,(sum36 & 0b00000010000000000) ? 1 : 0); 
   set(215,(sum36 & 0b00000001000000000) ? 1 : 0); 
   set(214,(sum36 & 0b00000000100000000) ? 1 : 0); 
   set(213,(sum36 & 0b00000000010000000) ? 1 : 0); 
   set(212,(sum36 & 0b00000000001000000) ? 1 : 0); 
   set(211,(sum36 & 0b00000000000100000) ? 1 : 0); 
   set(210,(sum36 & 0b00000000000010000) ? 1 : 0); 
   set(209,(sum36 & 0b00000000000001000) ? 1 : 0); 
   set(208,(sum36 & 0b00000000000000100) ? 1 : 0); 
   set(207,(sum36 & 0b00000000000000010) ? 1 : 0); 
   set(206,(sum36 & 0b00000000000000001) ? 1 : 0); 
   auto sign36 = 0b1000000000000000;
   auto overflow36 = (((a36&sign36)==(b36&sign36)) && ((a36&sign36)!=(sum36&sign36)))?1:0;
   set(223,overflow36);
   // mux (CYCLEMUX)
   uint32_t selector37 = get(119);
   switch (selector37)
   {
   case 0:
      set(224,get(0));
      set(225,get(0));
      set(226,get(0));
      set(227,get(0));
      set(228,get(0));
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
      break;
   case 1:
      set(224,get(206));
      set(225,get(207));
      set(226,get(208));
      set(227,get(209));
      set(228,get(210));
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
      break;
   }
   // mux (MUXSRCPCH)
   uint32_t selector38 = get(44);
   switch (selector38)
   {
   case 0:
      set(240,get(619));
      set(241,get(620));
      set(242,get(621));
      set(243,get(622));
      set(244,get(623));
      set(245,get(624));
      set(246,get(625));
      set(247,get(626));
      break;
   case 1:
      set(240,get(166));
      set(241,get(167));
      set(242,get(168));
      set(243,get(169));
      set(244,get(170));
      set(245,get(171));
      set(246,get(172));
      set(247,get(173));
      break;
   }
   // mux (MUXSRCPCL)
   uint32_t selector39 = get(44);
   switch (selector39)
   {
   case 0:
      set(248,get(611));
      set(249,get(612));
      set(250,get(613));
      set(251,get(614));
      set(252,get(615));
      set(253,get(616));
      set(254,get(617));
      set(255,get(618));
      break;
   case 1:
      set(248,get(166));
      set(249,get(167));
      set(250,get(168));
      set(251,get(169));
      set(252,get(170));
      set(253,get(171));
      set(254,get(172));
      set(255,get(173));
      break;
   }
   // mux (MUXSRCSPH)
   uint32_t selector40 = get(45);
   switch (selector40)
   {
   case 0:
      set(256,get(619));
      set(257,get(620));
      set(258,get(621));
      set(259,get(622));
      set(260,get(623));
      set(261,get(624));
      set(262,get(625));
      set(263,get(626));
      break;
   case 1:
      set(256,get(166));
      set(257,get(167));
      set(258,get(168));
      set(259,get(169));
      set(260,get(170));
      set(261,get(171));
      set(262,get(172));
      set(263,get(173));
      break;
   }
   // mux (MUXSRCSPL)
   uint32_t selector41 = get(45);
   switch (selector41)
   {
   case 0:
      set(264,get(611));
      set(265,get(612));
      set(266,get(613));
      set(267,get(614));
      set(268,get(615));
      set(269,get(616));
      set(270,get(617));
      set(271,get(618));
      break;
   case 1:
      set(264,get(166));
      set(265,get(167));
      set(266,get(168));
      set(267,get(169));
      set(268,get(170));
      set(269,get(171));
      set(270,get(172));
      set(271,get(173));
      break;
   }
   // mux (MUXSRCXH)
   uint32_t selector42 = 0b00;
   if (get(47)) selector42 |= 0b10;
   if (get(46)) selector42 |= 0b01;
   switch (selector42)
   {
   case 0:
      set(272,get(619));
      set(273,get(620));
      set(274,get(621));
      set(275,get(622));
      set(276,get(623));
      set(277,get(624));
      set(278,get(625));
      set(279,get(626));
      break;
   case 1:
      set(272,get(166));
      set(273,get(167));
      set(274,get(168));
      set(275,get(169));
      set(276,get(170));
      set(277,get(171));
      set(278,get(172));
      set(279,get(173));
      break;
   case 2:
      set(272,get(456));
      set(273,get(457));
      set(274,get(458));
      set(275,get(459));
      set(276,get(460));
      set(277,get(461));
      set(278,get(462));
      set(279,get(463));
      break;
   case 3:
      set(272,get(2));
      set(273,get(2));
      set(274,get(2));
      set(275,get(2));
      set(276,get(2));
      set(277,get(2));
      set(278,get(2));
      set(279,get(2));
      break;
   }
   // mux (MUXSRCXL)
   uint32_t selector43 = 0b00;
   if (get(47)) selector43 |= 0b10;
   if (get(46)) selector43 |= 0b01;
   switch (selector43)
   {
   case 0:
      set(280,get(611));
      set(281,get(612));
      set(282,get(613));
      set(283,get(614));
      set(284,get(615));
      set(285,get(616));
      set(286,get(617));
      set(287,get(618));
      break;
   case 1:
      set(280,get(166));
      set(281,get(167));
      set(282,get(168));
      set(283,get(169));
      set(284,get(170));
      set(285,get(171));
      set(286,get(172));
      set(287,get(173));
      break;
   case 2:
      set(280,get(456));
      set(281,get(457));
      set(282,get(458));
      set(283,get(459));
      set(284,get(460));
      set(285,get(461));
      set(286,get(462));
      set(287,get(463));
      break;
   case 3:
      set(280,get(2));
      set(281,get(2));
      set(282,get(2));
      set(283,get(2));
      set(284,get(2));
      set(285,get(2));
      set(286,get(2));
      set(287,get(2));
      break;
   }
   // mux (MUXSRCAH)
   uint32_t selector44 = 0b00;
   if (get(49)) selector44 |= 0b10;
   if (get(48)) selector44 |= 0b01;
   switch (selector44)
   {
   case 0:
      set(288,get(619));
      set(289,get(620));
      set(290,get(621));
      set(291,get(622));
      set(292,get(623));
      set(293,get(624));
      set(294,get(625));
      set(295,get(626));
      break;
   case 1:
      set(288,get(166));
      set(289,get(167));
      set(290,get(168));
      set(291,get(169));
      set(292,get(170));
      set(293,get(171));
      set(294,get(172));
      set(295,get(173));
      break;
   case 2:
      set(288,get(456));
      set(289,get(457));
      set(290,get(458));
      set(291,get(459));
      set(292,get(460));
      set(293,get(461));
      set(294,get(462));
      set(295,get(463));
      break;
   case 3:
      set(288,get(2));
      set(289,get(2));
      set(290,get(2));
      set(291,get(2));
      set(292,get(2));
      set(293,get(2));
      set(294,get(2));
      set(295,get(2));
      break;
   }
   // mux (MUXSRCAL)
   uint32_t selector45 = 0b00;
   if (get(49)) selector45 |= 0b10;
   if (get(48)) selector45 |= 0b01;
   switch (selector45)
   {
   case 0:
      set(296,get(611));
      set(297,get(612));
      set(298,get(613));
      set(299,get(614));
      set(300,get(615));
      set(301,get(616));
      set(302,get(617));
      set(303,get(618));
      break;
   case 1:
      set(296,get(166));
      set(297,get(167));
      set(298,get(168));
      set(299,get(169));
      set(300,get(170));
      set(301,get(171));
      set(302,get(172));
      set(303,get(173));
      break;
   case 2:
      set(296,get(456));
      set(297,get(457));
      set(298,get(458));
      set(299,get(459));
      set(300,get(460));
      set(301,get(461));
      set(302,get(462));
      set(303,get(463));
      break;
   case 3:
      set(296,get(2));
      set(297,get(2));
      set(298,get(2));
      set(299,get(2));
      set(300,get(2));
      set(301,get(2));
      set(302,get(2));
      set(303,get(2));
      break;
   }
   // mux (MUXADDR)
   uint32_t selector46 = get(50);
   switch (selector46)
   {
   case 0:
      set(304,get(645));
      set(305,get(646));
      set(306,get(647));
      set(307,get(648));
      set(308,get(649));
      set(309,get(650));
      set(310,get(651));
      set(311,get(652));
      set(312,get(653));
      set(313,get(654));
      set(314,get(655));
      set(315,get(656));
      set(316,get(657));
      set(317,get(658));
      set(318,get(659));
      set(319,get(660));
      break;
   case 1:
      set(304,get(661));
      set(305,get(662));
      set(306,get(663));
      set(307,get(664));
      set(308,get(665));
      set(309,get(666));
      set(310,get(667));
      set(311,get(668));
      set(312,get(669));
      set(313,get(670));
      set(314,get(671));
      set(315,get(672));
      set(316,get(673));
      set(317,get(674));
      set(318,get(675));
      set(319,get(676));
      break;
   }
   // not (unnamed0047)
   set(320,(1-get(122)));
   // and (unnamed0048)
   set(321,(get(76)&get(320)));
   // not (unnamed0050)
   set(323,(1-get(120)));
   // gatedlatch (unnamed0051)
   if (get(0)) set(324,0);
    else if (get(323)) set(324,get(321));
   // and (unnamed0052)
   set(325,(get(324)&get(120)));
   // not (unnamed0054)
   set(334,(1-get(122)));
   // and (unnamed0055)
   set(335,(get(77)&get(334)));
   // not (unnamed0057)
   set(337,(1-get(120)));
   // gatedlatch (unnamed0058)
   if (get(0)) set(338,0);
    else if (get(337)) set(338,get(335));
   // and (unnamed0059)
   set(339,(get(338)&get(120)));
   // not (unnamed0062)
   set(349,(1-get(120)));
   // gatedlatch (unnamed0063)
   if (get(0)) set(350,0);
    else if (get(349)) set(350,get(78));
   // and (unnamed0064)
   set(351,(get(350)&get(120)));
   // not (unnamed0067)
   set(361,(1-get(120)));
   // gatedlatch (unnamed0068)
   if (get(0)) set(362,0);
    else if (get(361)) set(362,get(79));
   // and (unnamed0069)
   set(363,(get(362)&get(120)));
   // not (unnamed0072)
   set(373,(1-get(120)));
   // gatedlatch (unnamed0073)
   if (get(0)) set(374,0);
    else if (get(373)) set(374,get(80));
   // and (unnamed0074)
   set(375,(get(374)&get(120)));
   // not (unnamed0077)
   set(385,(1-get(120)));
   // gatedlatch (unnamed0078)
   if (get(0)) set(386,0);
    else if (get(385)) set(386,get(81));
   // and (unnamed0079)
   set(387,(get(386)&get(120)));
   // not (unnamed0082)
   set(397,(1-get(120)));
   // gatedlatch (unnamed0083)
   if (get(0)) set(398,0);
    else if (get(397)) set(398,get(82));
   // and (unnamed0084)
   set(399,(get(398)&get(120)));
   // not (unnamed0087)
   set(409,(1-get(120)));
   // gatedlatch (unnamed0088)
   if (get(0)) set(410,0);
    else if (get(409)) set(410,get(83));
   // and (unnamed0089)
   set(411,(get(410)&get(120)));
   // not (unnamed0092)
   set(421,(1-get(120)));
   // gatedlatch (unnamed0093)
   if (get(0)) set(422,0);
    else if (get(421)) set(422,get(84));
   // and (unnamed0094)
   set(423,(get(422)&get(120)));
   // not (unnamed0097)
   set(433,(1-get(120)));
   // gatedlatch (unnamed0098)
   if (get(0)) set(434,0);
    else if (get(433)) set(434,get(85));
   // and (unnamed0099)
   set(435,(get(434)&get(120)));
   // not (unnamed0102)
   set(445,(1-get(120)));
   // gatedlatch (unnamed0103)
   if (get(0)) set(446,0);
    else if (get(445)) set(446,get(86));
   // and (unnamed0104)
   set(447,(get(446)&get(120)));
   // mux (alu)
   uint32_t selector107 = 0b0000;
   if (get(56)) selector107 |= 0b1000;
   if (get(55)) selector107 |= 0b0100;
   if (get(54)) selector107 |= 0b0010;
   if (get(53)) selector107 |= 0b0001;
   switch (selector107)
   {
   case 0:
      set(456,get(466));
      set(457,get(467));
      set(458,get(468));
      set(459,get(469));
      set(460,get(470));
      set(461,get(471));
      set(462,get(472));
      set(463,get(473));
      break;
   case 1:
      set(456,get(474));
      set(457,get(475));
      set(458,get(476));
      set(459,get(477));
      set(460,get(478));
      set(461,get(479));
      set(462,get(480));
      set(463,get(481));
      break;
   case 2:
      set(456,get(512));
      set(457,get(513));
      set(458,get(514));
      set(459,get(515));
      set(460,get(516));
      set(461,get(517));
      set(462,get(518));
      set(463,get(519));
      break;
   case 3:
      set(456,get(520));
      set(457,get(521));
      set(458,get(522));
      set(459,get(523));
      set(460,get(524));
      set(461,get(525));
      set(462,get(526));
      set(463,get(527));
      break;
   case 4:
      set(456,get(528));
      set(457,get(529));
      set(458,get(530));
      set(459,get(531));
      set(460,get(532));
      set(461,get(533));
      set(462,get(534));
      set(463,get(535));
      break;
   case 5:
      set(456,get(536));
      set(457,get(537));
      set(458,get(538));
      set(459,get(539));
      set(460,get(540));
      set(461,get(541));
      set(462,get(542));
      set(463,get(543));
      break;
   case 6:
      set(456,get(483));
      set(457,get(484));
      set(458,get(485));
      set(459,get(486));
      set(460,get(487));
      set(461,get(488));
      set(462,get(489));
      set(463,get(490));
      break;
   case 7:
      set(456,get(502));
      set(457,get(503));
      set(458,get(504));
      set(459,get(505));
      set(460,get(506));
      set(461,get(507));
      set(462,get(508));
      set(463,get(509));
      break;
   case 8:
      set(456,get(482));
      set(457,get(466));
      set(458,get(467));
      set(459,get(468));
      set(460,get(469));
      set(461,get(470));
      set(462,get(471));
      set(463,get(472));
      break;
   case 9:
      set(456,get(467));
      set(457,get(468));
      set(458,get(469));
      set(459,get(470));
      set(460,get(471));
      set(461,get(472));
      set(462,get(473));
      set(463,get(482));
      break;
   case 10:
      set(456,get(2));
      set(457,get(2));
      set(458,get(2));
      set(459,get(2));
      set(460,get(2));
      set(461,get(2));
      set(462,get(2));
      set(463,get(2));
      break;
   case 11:
      set(456,get(2));
      set(457,get(2));
      set(458,get(2));
      set(459,get(2));
      set(460,get(2));
      set(461,get(2));
      set(462,get(2));
      set(463,get(2));
      break;
   case 12:
      set(456,get(2));
      set(457,get(2));
      set(458,get(2));
      set(459,get(2));
      set(460,get(2));
      set(461,get(2));
      set(462,get(2));
      set(463,get(2));
      break;
   case 13:
      set(456,get(2));
      set(457,get(2));
      set(458,get(2));
      set(459,get(2));
      set(460,get(2));
      set(461,get(2));
      set(462,get(2));
      set(463,get(2));
      break;
   case 14:
      set(456,get(2));
      set(457,get(2));
      set(458,get(2));
      set(459,get(2));
      set(460,get(2));
      set(461,get(2));
      set(462,get(2));
      set(463,get(2));
      break;
   case 15:
      set(456,get(2));
      set(457,get(2));
      set(458,get(2));
      set(459,get(2));
      set(460,get(2));
      set(461,get(2));
      set(462,get(2));
      set(463,get(2));
      break;
   }
   // mux (aluc)
   uint32_t selector108 = 0b0000;
   if (get(56)) selector108 |= 0b1000;
   if (get(55)) selector108 |= 0b0100;
   if (get(54)) selector108 |= 0b0010;
   if (get(53)) selector108 |= 0b0001;
   switch (selector108)
   {
   case 0:
      set(464,get(0));
      break;
   case 1:
      set(464,get(0));
      break;
   case 2:
      set(464,get(0));
      break;
   case 3:
      set(464,get(0));
      break;
   case 4:
      set(464,get(0));
      break;
   case 5:
      set(464,get(0));
      break;
   case 6:
      set(464,get(491));
      break;
   case 7:
      set(464,get(510));
      break;
   case 8:
      set(464,get(473));
      break;
   case 9:
      set(464,get(466));
      break;
   case 10:
      set(464,get(2));
      break;
   case 11:
      set(464,get(2));
      break;
   case 12:
      set(464,get(2));
      break;
   case 13:
      set(464,get(2));
      break;
   case 14:
      set(464,get(2));
      break;
   case 15:
      set(464,get(2));
      break;
   }
   // mux (aluv)
   uint32_t selector109 = 0b0000;
   if (get(56)) selector109 |= 0b1000;
   if (get(55)) selector109 |= 0b0100;
   if (get(54)) selector109 |= 0b0010;
   if (get(53)) selector109 |= 0b0001;
   switch (selector109)
   {
   case 0:
      set(465,get(0));
      break;
   case 1:
      set(465,get(0));
      break;
   case 2:
      set(465,get(0));
      break;
   case 3:
      set(465,get(0));
      break;
   case 4:
      set(465,get(0));
      break;
   case 5:
      set(465,get(0));
      break;
   case 6:
      set(465,get(492));
      break;
   case 7:
      set(465,get(511));
      break;
   case 8:
      set(465,get(0));
      break;
   case 9:
      set(465,get(0));
      break;
   case 10:
      set(465,get(2));
      break;
   case 11:
      set(465,get(2));
      break;
   case 12:
      set(465,get(2));
      break;
   case 13:
      set(465,get(2));
      break;
   case 14:
      set(465,get(2));
      break;
   case 15:
      set(465,get(2));
      break;
   }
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
   uint32_t a113 = 0b000000000;
   if (get(473)) a113 |= 0b010000000;
   if (get(472)) a113 |= 0b001000000;
   if (get(471)) a113 |= 0b000100000;
   if (get(470)) a113 |= 0b000010000;
   if (get(469)) a113 |= 0b000001000;
   if (get(468)) a113 |= 0b000000100;
   if (get(467)) a113 |= 0b000000010;
   if (get(466)) a113 |= 0b000000001;
   uint32_t b113 = 0b000000000;
   if (get(481)) b113 |= 0b010000000;
   if (get(480)) b113 |= 0b001000000;
   if (get(479)) b113 |= 0b000100000;
   if (get(478)) b113 |= 0b000010000;
   if (get(477)) b113 |= 0b000001000;
   if (get(476)) b113 |= 0b000000100;
   if (get(475)) b113 |= 0b000000010;
   if (get(474)) b113 |= 0b000000001;
   uint32_t c113 = get(482);
   auto sum113 = a113 + b113 + c113;
   set(491,(sum113 & 0b100000000) ? 1 : 0); 
   set(490,(sum113 & 0b010000000) ? 1 : 0); 
   set(489,(sum113 & 0b001000000) ? 1 : 0); 
   set(488,(sum113 & 0b000100000) ? 1 : 0); 
   set(487,(sum113 & 0b000010000) ? 1 : 0); 
   set(486,(sum113 & 0b000001000) ? 1 : 0); 
   set(485,(sum113 & 0b000000100) ? 1 : 0); 
   set(484,(sum113 & 0b000000010) ? 1 : 0); 
   set(483,(sum113 & 0b000000001) ? 1 : 0); 
   auto sign113 = 0b10000000;
   auto overflow113 = (((a113&sign113)==(b113&sign113)) && ((a113&sign113)!=(sum113&sign113)))?1:0;
   set(492,overflow113);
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
   uint32_t a123 = 0b000000000;
   if (get(473)) a123 |= 0b010000000;
   if (get(472)) a123 |= 0b001000000;
   if (get(471)) a123 |= 0b000100000;
   if (get(470)) a123 |= 0b000010000;
   if (get(469)) a123 |= 0b000001000;
   if (get(468)) a123 |= 0b000000100;
   if (get(467)) a123 |= 0b000000010;
   if (get(466)) a123 |= 0b000000001;
   uint32_t b123 = 0b000000000;
   if (get(501)) b123 |= 0b010000000;
   if (get(500)) b123 |= 0b001000000;
   if (get(499)) b123 |= 0b000100000;
   if (get(498)) b123 |= 0b000010000;
   if (get(497)) b123 |= 0b000001000;
   if (get(496)) b123 |= 0b000000100;
   if (get(495)) b123 |= 0b000000010;
   if (get(494)) b123 |= 0b000000001;
   uint32_t c123 = get(493);
   auto sum123 = a123 + b123 + c123;
   set(510,(sum123 & 0b100000000) ? 1 : 0); 
   set(509,(sum123 & 0b010000000) ? 1 : 0); 
   set(508,(sum123 & 0b001000000) ? 1 : 0); 
   set(507,(sum123 & 0b000100000) ? 1 : 0); 
   set(506,(sum123 & 0b000010000) ? 1 : 0); 
   set(505,(sum123 & 0b000001000) ? 1 : 0); 
   set(504,(sum123 & 0b000000100) ? 1 : 0); 
   set(503,(sum123 & 0b000000010) ? 1 : 0); 
   set(502,(sum123 & 0b000000001) ? 1 : 0); 
   auto sign123 = 0b10000000;
   auto overflow123 = (((a123&sign123)==(b123&sign123)) && ((a123&sign123)!=(sum123&sign123)))?1:0;
   set(511,overflow123);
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
   uint32_t selector156 = get(62);
   switch (selector156)
   {
   case 0:
      set(544,get(63));
      break;
   case 1:
      set(544,get(171));
      break;
   }
   // not (unnamed0158)
   set(546,(1-get(120)));
   // gatedlatch (unnamed0159)
   if (get(0)) set(547,0);
    else if (get(546)) set(547,get(91));
   // and (unnamed0160)
   set(548,(get(547)&get(120)));
   // mux (FMUX)
   uint32_t selector162 = get(64);
   switch (selector162)
   {
   case 0:
      set(551,get(463));
      set(552,get(464));
      set(553,get(0));
      break;
   case 1:
      set(551,get(167));
      set(552,get(168));
      set(553,get(169));
      break;
   }
   // not (unnamed0164)
   set(555,(1-get(120)));
   // gatedlatch (unnamed0165)
   if (get(0)) set(556,0);
    else if (get(555)) set(556,get(87));
   // and (unnamed0166)
   set(557,(get(556)&get(120)));
   // not (unnamed0169)
   set(561,(1-get(120)));
   // gatedlatch (unnamed0170)
   if (get(0)) set(562,0);
    else if (get(561)) set(562,get(89));
   // and (unnamed0171)
   set(563,(get(562)&get(120)));
   // not (unnamed0174)
   set(567,(1-get(120)));
   // gatedlatch (unnamed0175)
   if (get(0)) set(568,0);
    else if (get(567)) set(568,get(90));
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
   uint32_t selector184 = 0b00;
   if (get(66)) selector184 |= 0b10;
   if (get(65)) selector184 |= 0b01;
   switch (selector184)
   {
   case 0:
      set(578,get(573));
      break;
   case 1:
      set(578,get(166));
      break;
   case 2:
      set(578,get(575));
      break;
   case 3:
      set(578,get(577));
      break;
   }
   // not (unnamed0186)
   set(580,(1-get(120)));
   // gatedlatch (unnamed0187)
   if (get(0)) set(581,0);
    else if (get(580)) set(581,get(88));
   // and (unnamed0188)
   set(582,(get(581)&get(120)));
   // not (unnamed0190)
   set(585,(1-get(121)));
   // mux (ALUMUXL)
   uint32_t selector191 = 0b0000;
   if (get(61)) selector191 |= 0b1000;
   if (get(60)) selector191 |= 0b0100;
   if (get(59)) selector191 |= 0b0010;
   if (get(58)) selector191 |= 0b0001;
   switch (selector191)
   {
   case 0:
      set(586,get(326));
      set(587,get(327));
      set(588,get(328));
      set(589,get(329));
      set(590,get(330));
      set(591,get(331));
      set(592,get(332));
      set(593,get(333));
      break;
   case 1:
      set(586,get(340));
      set(587,get(341));
      set(588,get(342));
      set(589,get(343));
      set(590,get(344));
      set(591,get(345));
      set(592,get(346));
      set(593,get(347));
      break;
   case 2:
      set(586,get(352));
      set(587,get(353));
      set(588,get(354));
      set(589,get(355));
      set(590,get(356));
      set(591,get(357));
      set(592,get(358));
      set(593,get(359));
      break;
   case 3:
      set(586,get(364));
      set(587,get(365));
      set(588,get(366));
      set(589,get(367));
      set(590,get(368));
      set(591,get(369));
      set(592,get(370));
      set(593,get(371));
      break;
   case 4:
      set(586,get(376));
      set(587,get(377));
      set(588,get(378));
      set(589,get(379));
      set(590,get(380));
      set(591,get(381));
      set(592,get(382));
      set(593,get(383));
      break;
   case 5:
      set(586,get(388));
      set(587,get(389));
      set(588,get(390));
      set(589,get(391));
      set(590,get(392));
      set(591,get(393));
      set(592,get(394));
      set(593,get(395));
      break;
   case 6:
      set(586,get(400));
      set(587,get(401));
      set(588,get(402));
      set(589,get(403));
      set(590,get(404));
      set(591,get(405));
      set(592,get(406));
      set(593,get(407));
      break;
   case 7:
      set(586,get(412));
      set(587,get(413));
      set(588,get(414));
      set(589,get(415));
      set(590,get(416));
      set(591,get(417));
      set(592,get(418));
      set(593,get(419));
      break;
   case 8:
      set(586,get(424));
      set(587,get(425));
      set(588,get(426));
      set(589,get(427));
      set(590,get(428));
      set(591,get(429));
      set(592,get(430));
      set(593,get(431));
      break;
   case 9:
      set(586,get(583));
      set(587,get(558));
      set(588,get(564));
      set(589,get(570));
      set(590,get(585));
      set(591,get(549));
      set(592,get(0));
      set(593,get(0));
      break;
   case 10:
      set(586,get(0));
      set(587,get(0));
      set(588,get(0));
      set(589,get(0));
      set(590,get(0));
      set(591,get(0));
      set(592,get(0));
      set(593,get(0));
      break;
   case 11:
      set(586,get(1));
      set(587,get(1));
      set(588,get(1));
      set(589,get(1));
      set(590,get(1));
      set(591,get(1));
      set(592,get(1));
      set(593,get(1));
      break;
   case 12:
      set(586,get(2));
      set(587,get(2));
      set(588,get(2));
      set(589,get(2));
      set(590,get(2));
      set(591,get(2));
      set(592,get(2));
      set(593,get(2));
      break;
   case 13:
      set(586,get(2));
      set(587,get(2));
      set(588,get(2));
      set(589,get(2));
      set(590,get(2));
      set(591,get(2));
      set(592,get(2));
      set(593,get(2));
      break;
   case 14:
      set(586,get(2));
      set(587,get(2));
      set(588,get(2));
      set(589,get(2));
      set(590,get(2));
      set(591,get(2));
      set(592,get(2));
      set(593,get(2));
      break;
   case 15:
      set(586,get(2));
      set(587,get(2));
      set(588,get(2));
      set(589,get(2));
      set(590,get(2));
      set(591,get(2));
      set(592,get(2));
      set(593,get(2));
      break;
   }
   // mux (ALUCIN)
   uint32_t selector192 = 0b00;
   if (get(52)) selector192 |= 0b10;
   if (get(51)) selector192 |= 0b01;
   switch (selector192)
   {
   case 0:
      set(594,get(0));
      break;
   case 1:
      set(594,get(1));
      break;
   case 2:
      set(594,get(564));
      break;
   case 3:
      set(594,get(558));
      break;
   }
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
   uint32_t selector194 = 0b000;
   if (get(40)) selector194 |= 0b100;
   if (get(39)) selector194 |= 0b010;
   if (get(38)) selector194 |= 0b001;
   switch (selector194)
   {
   case 0:
      set(603,get(0));
      set(604,get(0));
      set(605,get(0));
      set(606,get(0));
      set(607,get(0));
      set(608,get(0));
      set(609,get(0));
      set(610,get(0));
      break;
   case 1:
      set(603,get(1));
      set(604,get(0));
      set(605,get(0));
      set(606,get(0));
      set(607,get(0));
      set(608,get(0));
      set(609,get(0));
      set(610,get(0));
      break;
   case 2:
      set(603,get(0));
      set(604,get(1));
      set(605,get(0));
      set(606,get(0));
      set(607,get(0));
      set(608,get(0));
      set(609,get(0));
      set(610,get(0));
      break;
   case 3:
      set(603,get(1));
      set(604,get(1));
      set(605,get(1));
      set(606,get(1));
      set(607,get(1));
      set(608,get(1));
      set(609,get(1));
      set(610,get(1));
      break;
   case 4:
      set(603,get(0));
      set(604,get(1));
      set(605,get(1));
      set(606,get(1));
      set(607,get(1));
      set(608,get(1));
      set(609,get(1));
      set(610,get(1));
      break;
   case 5:
      set(603,get(166));
      set(604,get(167));
      set(605,get(168));
      set(606,get(169));
      set(607,get(170));
      set(608,get(171));
      set(609,get(172));
      set(610,get(173));
      break;
   case 6:
      set(603,get(2));
      set(604,get(2));
      set(605,get(2));
      set(606,get(2));
      set(607,get(2));
      set(608,get(2));
      set(609,get(2));
      set(610,get(2));
      break;
   case 7:
      set(603,get(2));
      set(604,get(2));
      set(605,get(2));
      set(606,get(2));
      set(607,get(2));
      set(608,get(2));
      set(609,get(2));
      set(610,get(2));
      break;
   }
   // adder (unnamed0195)
   uint32_t a195 = 0b00000000000000000;
   if (get(319)) a195 |= 0b01000000000000000;
   if (get(318)) a195 |= 0b00100000000000000;
   if (get(317)) a195 |= 0b00010000000000000;
   if (get(316)) a195 |= 0b00001000000000000;
   if (get(315)) a195 |= 0b00000100000000000;
   if (get(314)) a195 |= 0b00000010000000000;
   if (get(313)) a195 |= 0b00000001000000000;
   if (get(312)) a195 |= 0b00000000100000000;
   if (get(311)) a195 |= 0b00000000010000000;
   if (get(310)) a195 |= 0b00000000001000000;
   if (get(309)) a195 |= 0b00000000000100000;
   if (get(308)) a195 |= 0b00000000000010000;
   if (get(307)) a195 |= 0b00000000000001000;
   if (get(306)) a195 |= 0b00000000000000100;
   if (get(305)) a195 |= 0b00000000000000010;
   if (get(304)) a195 |= 0b00000000000000001;
   uint32_t b195 = 0b00000000000000000;
   if (get(610)) b195 |= 0b01000000000000000;
   if (get(610)) b195 |= 0b00100000000000000;
   if (get(610)) b195 |= 0b00010000000000000;
   if (get(610)) b195 |= 0b00001000000000000;
   if (get(610)) b195 |= 0b00000100000000000;
   if (get(610)) b195 |= 0b00000010000000000;
   if (get(610)) b195 |= 0b00000001000000000;
   if (get(610)) b195 |= 0b00000000100000000;
   if (get(610)) b195 |= 0b00000000010000000;
   if (get(609)) b195 |= 0b00000000001000000;
   if (get(608)) b195 |= 0b00000000000100000;
   if (get(607)) b195 |= 0b00000000000010000;
   if (get(606)) b195 |= 0b00000000000001000;
   if (get(605)) b195 |= 0b00000000000000100;
   if (get(604)) b195 |= 0b00000000000000010;
   if (get(603)) b195 |= 0b00000000000000001;
   uint32_t c195 = get(0);
   auto sum195 = a195 + b195 + c195;
   set(627,(sum195 & 0b10000000000000000) ? 1 : 0); 
   set(626,(sum195 & 0b01000000000000000) ? 1 : 0); 
   set(625,(sum195 & 0b00100000000000000) ? 1 : 0); 
   set(624,(sum195 & 0b00010000000000000) ? 1 : 0); 
   set(623,(sum195 & 0b00001000000000000) ? 1 : 0); 
   set(622,(sum195 & 0b00000100000000000) ? 1 : 0); 
   set(621,(sum195 & 0b00000010000000000) ? 1 : 0); 
   set(620,(sum195 & 0b00000001000000000) ? 1 : 0); 
   set(619,(sum195 & 0b00000000100000000) ? 1 : 0); 
   set(618,(sum195 & 0b00000000010000000) ? 1 : 0); 
   set(617,(sum195 & 0b00000000001000000) ? 1 : 0); 
   set(616,(sum195 & 0b00000000000100000) ? 1 : 0); 
   set(615,(sum195 & 0b00000000000010000) ? 1 : 0); 
   set(614,(sum195 & 0b00000000000001000) ? 1 : 0); 
   set(613,(sum195 & 0b00000000000000100) ? 1 : 0); 
   set(612,(sum195 & 0b00000000000000010) ? 1 : 0); 
   set(611,(sum195 & 0b00000000000000001) ? 1 : 0); 
   auto sign195 = 0b1000000000000000;
   auto overflow195 = (((a195&sign195)==(b195&sign195)) && ((a195&sign195)!=(sum195&sign195)))?1:0;
   set(628,overflow195);
   // mux (ADDROFF)
   uint32_t selector196 = 0b000;
   if (get(43)) selector196 |= 0b100;
   if (get(42)) selector196 |= 0b010;
   if (get(41)) selector196 |= 0b001;
   switch (selector196)
   {
   case 0:
      set(629,get(0));
      set(630,get(0));
      set(631,get(0));
      set(632,get(0));
      set(633,get(0));
      set(634,get(0));
      set(635,get(0));
      set(636,get(0));
      set(637,get(0));
      set(638,get(0));
      set(639,get(0));
      set(640,get(0));
      set(641,get(0));
      set(642,get(0));
      set(643,get(0));
      set(644,get(0));
      break;
   case 1:
      set(629,get(67));
      set(630,get(68));
      set(631,get(69));
      set(632,get(70));
      set(633,get(70));
      set(634,get(70));
      set(635,get(70));
      set(636,get(70));
      set(637,get(70));
      set(638,get(70));
      set(639,get(70));
      set(640,get(70));
      set(641,get(70));
      set(642,get(70));
      set(643,get(70));
      set(644,get(70));
      break;
   case 2:
      set(629,get(448));
      set(630,get(449));
      set(631,get(450));
      set(632,get(451));
      set(633,get(452));
      set(634,get(453));
      set(635,get(454));
      set(636,get(455));
      set(637,get(455));
      set(638,get(455));
      set(639,get(455));
      set(640,get(455));
      set(641,get(455));
      set(642,get(455));
      set(643,get(455));
      set(644,get(455));
      break;
   case 3:
      set(629,get(448));
      set(630,get(449));
      set(631,get(450));
      set(632,get(451));
      set(633,get(452));
      set(634,get(453));
      set(635,get(454));
      set(636,get(455));
      set(637,get(436));
      set(638,get(437));
      set(639,get(438));
      set(640,get(439));
      set(641,get(440));
      set(642,get(441));
      set(643,get(442));
      set(644,get(443));
      break;
   case 4:
      set(629,get(388));
      set(630,get(389));
      set(631,get(390));
      set(632,get(391));
      set(633,get(392));
      set(634,get(393));
      set(635,get(394));
      set(636,get(395));
      set(637,get(376));
      set(638,get(377));
      set(639,get(378));
      set(640,get(379));
      set(641,get(380));
      set(642,get(381));
      set(643,get(382));
      set(644,get(383));
      break;
   case 5:
      set(629,get(412));
      set(630,get(413));
      set(631,get(414));
      set(632,get(415));
      set(633,get(416));
      set(634,get(417));
      set(635,get(418));
      set(636,get(419));
      set(637,get(400));
      set(638,get(401));
      set(639,get(402));
      set(640,get(403));
      set(641,get(404));
      set(642,get(405));
      set(643,get(406));
      set(644,get(407));
      break;
   case 6:
      set(629,get(2));
      set(630,get(2));
      set(631,get(2));
      set(632,get(2));
      set(633,get(2));
      set(634,get(2));
      set(635,get(2));
      set(636,get(2));
      set(637,get(2));
      set(638,get(2));
      set(639,get(2));
      set(640,get(2));
      set(641,get(2));
      set(642,get(2));
      set(643,get(2));
      set(644,get(2));
      break;
   case 7:
      set(629,get(2));
      set(630,get(2));
      set(631,get(2));
      set(632,get(2));
      set(633,get(2));
      set(634,get(2));
      set(635,get(2));
      set(636,get(2));
      set(637,get(2));
      set(638,get(2));
      set(639,get(2));
      set(640,get(2));
      set(641,get(2));
      set(642,get(2));
      set(643,get(2));
      set(644,get(2));
      break;
   }
   // mux (BASEADDR)
   uint32_t selector197 = 0b000;
   if (get(37)) selector197 |= 0b100;
   if (get(36)) selector197 |= 0b010;
   if (get(35)) selector197 |= 0b001;
   switch (selector197)
   {
   case 0:
      set(645,get(0));
      set(646,get(0));
      set(647,get(0));
      set(648,get(0));
      set(649,get(0));
      set(650,get(0));
      set(651,get(0));
      set(652,get(0));
      set(653,get(0));
      set(654,get(0));
      set(655,get(0));
      set(656,get(0));
      set(657,get(0));
      set(658,get(0));
      set(659,get(0));
      set(660,get(0));
      break;
   case 1:
      set(645,get(340));
      set(646,get(341));
      set(647,get(342));
      set(648,get(343));
      set(649,get(344));
      set(650,get(345));
      set(651,get(346));
      set(652,get(347));
      set(653,get(326));
      set(654,get(327));
      set(655,get(328));
      set(656,get(329));
      set(657,get(330));
      set(658,get(331));
      set(659,get(332));
      set(660,get(333));
      break;
   case 2:
      set(645,get(364));
      set(646,get(365));
      set(647,get(366));
      set(648,get(367));
      set(649,get(368));
      set(650,get(369));
      set(651,get(370));
      set(652,get(371));
      set(653,get(352));
      set(654,get(353));
      set(655,get(354));
      set(656,get(355));
      set(657,get(356));
      set(658,get(357));
      set(659,get(358));
      set(660,get(359));
      break;
   case 3:
      set(645,get(388));
      set(646,get(389));
      set(647,get(390));
      set(648,get(391));
      set(649,get(392));
      set(650,get(393));
      set(651,get(394));
      set(652,get(395));
      set(653,get(376));
      set(654,get(377));
      set(655,get(378));
      set(656,get(379));
      set(657,get(380));
      set(658,get(381));
      set(659,get(382));
      set(660,get(383));
      break;
   case 4:
      set(645,get(412));
      set(646,get(413));
      set(647,get(414));
      set(648,get(415));
      set(649,get(416));
      set(650,get(417));
      set(651,get(418));
      set(652,get(419));
      set(653,get(400));
      set(654,get(401));
      set(655,get(402));
      set(656,get(403));
      set(657,get(404));
      set(658,get(405));
      set(659,get(406));
      set(660,get(407));
      break;
   case 5:
      set(645,get(448));
      set(646,get(449));
      set(647,get(450));
      set(648,get(451));
      set(649,get(452));
      set(650,get(453));
      set(651,get(454));
      set(652,get(455));
      set(653,get(436));
      set(654,get(437));
      set(655,get(438));
      set(656,get(439));
      set(657,get(440));
      set(658,get(441));
      set(659,get(442));
      set(660,get(443));
      break;
   case 6:
      set(645,get(2));
      set(646,get(2));
      set(647,get(2));
      set(648,get(2));
      set(649,get(2));
      set(650,get(2));
      set(651,get(2));
      set(652,get(2));
      set(653,get(2));
      set(654,get(2));
      set(655,get(2));
      set(656,get(2));
      set(657,get(2));
      set(658,get(2));
      set(659,get(2));
      set(660,get(2));
      break;
   case 7:
      set(645,get(2));
      set(646,get(2));
      set(647,get(2));
      set(648,get(2));
      set(649,get(2));
      set(650,get(2));
      set(651,get(2));
      set(652,get(2));
      set(653,get(2));
      set(654,get(2));
      set(655,get(2));
      set(656,get(2));
      set(657,get(2));
      set(658,get(2));
      set(659,get(2));
      set(660,get(2));
      break;
   }
   // adder (ADDADR)
   uint32_t a198 = 0b00000000000000000;
   if (get(660)) a198 |= 0b01000000000000000;
   if (get(659)) a198 |= 0b00100000000000000;
   if (get(658)) a198 |= 0b00010000000000000;
   if (get(657)) a198 |= 0b00001000000000000;
   if (get(656)) a198 |= 0b00000100000000000;
   if (get(655)) a198 |= 0b00000010000000000;
   if (get(654)) a198 |= 0b00000001000000000;
   if (get(653)) a198 |= 0b00000000100000000;
   if (get(652)) a198 |= 0b00000000010000000;
   if (get(651)) a198 |= 0b00000000001000000;
   if (get(650)) a198 |= 0b00000000000100000;
   if (get(649)) a198 |= 0b00000000000010000;
   if (get(648)) a198 |= 0b00000000000001000;
   if (get(647)) a198 |= 0b00000000000000100;
   if (get(646)) a198 |= 0b00000000000000010;
   if (get(645)) a198 |= 0b00000000000000001;
   uint32_t b198 = 0b00000000000000000;
   if (get(644)) b198 |= 0b01000000000000000;
   if (get(643)) b198 |= 0b00100000000000000;
   if (get(642)) b198 |= 0b00010000000000000;
   if (get(641)) b198 |= 0b00001000000000000;
   if (get(640)) b198 |= 0b00000100000000000;
   if (get(639)) b198 |= 0b00000010000000000;
   if (get(638)) b198 |= 0b00000001000000000;
   if (get(637)) b198 |= 0b00000000100000000;
   if (get(636)) b198 |= 0b00000000010000000;
   if (get(635)) b198 |= 0b00000000001000000;
   if (get(634)) b198 |= 0b00000000000100000;
   if (get(633)) b198 |= 0b00000000000010000;
   if (get(632)) b198 |= 0b00000000000001000;
   if (get(631)) b198 |= 0b00000000000000100;
   if (get(630)) b198 |= 0b00000000000000010;
   if (get(629)) b198 |= 0b00000000000000001;
   uint32_t c198 = get(0);
   auto sum198 = a198 + b198 + c198;
   set(677,(sum198 & 0b10000000000000000) ? 1 : 0); 
   set(676,(sum198 & 0b01000000000000000) ? 1 : 0); 
   set(675,(sum198 & 0b00100000000000000) ? 1 : 0); 
   set(674,(sum198 & 0b00010000000000000) ? 1 : 0); 
   set(673,(sum198 & 0b00001000000000000) ? 1 : 0); 
   set(672,(sum198 & 0b00000100000000000) ? 1 : 0); 
   set(671,(sum198 & 0b00000010000000000) ? 1 : 0); 
   set(670,(sum198 & 0b00000001000000000) ? 1 : 0); 
   set(669,(sum198 & 0b00000000100000000) ? 1 : 0); 
   set(668,(sum198 & 0b00000000010000000) ? 1 : 0); 
   set(667,(sum198 & 0b00000000001000000) ? 1 : 0); 
   set(666,(sum198 & 0b00000000000100000) ? 1 : 0); 
   set(665,(sum198 & 0b00000000000010000) ? 1 : 0); 
   set(664,(sum198 & 0b00000000000001000) ? 1 : 0); 
   set(663,(sum198 & 0b00000000000000100) ? 1 : 0); 
   set(662,(sum198 & 0b00000000000000010) ? 1 : 0); 
   set(661,(sum198 & 0b00000000000000001) ? 1 : 0); 
   auto sign198 = 0b1000000000000000;
   auto overflow198 = (((a198&sign198)==(b198&sign198)) && ((a198&sign198)!=(sum198&sign198)))?1:0;
   set(678,overflow198);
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
   uint32_t address201 = 0b0000000000000000;
   if (get(694)) address201 |= 0b1000000000000000;
   if (get(693)) address201 |= 0b0100000000000000;
   if (get(692)) address201 |= 0b0010000000000000;
   if (get(691)) address201 |= 0b0001000000000000;
   if (get(690)) address201 |= 0b0000100000000000;
   if (get(689)) address201 |= 0b0000010000000000;
   if (get(688)) address201 |= 0b0000001000000000;
   if (get(687)) address201 |= 0b0000000100000000;
   if (get(686)) address201 |= 0b0000000010000000;
   if (get(685)) address201 |= 0b0000000001000000;
   if (get(684)) address201 |= 0b0000000000100000;
   if (get(683)) address201 |= 0b0000000000010000;
   if (get(682)) address201 |= 0b0000000000001000;
   if (get(681)) address201 |= 0b0000000000000100;
   if (get(680)) address201 |= 0b0000000000000010;
   if (get(679)) address201 |= 0b0000000000000001;
   address201 *= 1;
   uint64_t word201 = 0;
   if (((1-get(0))&(1-get(705))&get(704)))
   {
      set(703,mem201[address201]&0b10000000);
      set(702,mem201[address201]&0b01000000);
      set(701,mem201[address201]&0b00100000);
      set(700,mem201[address201]&0b00010000);
      set(699,mem201[address201]&0b00001000);
      set(698,mem201[address201]&0b00000100);
      set(697,mem201[address201]&0b00000010);
      set(696,mem201[address201++]&0b00000001);
   }
   else
   {
      set(703,0);
      set(702,0);
      set(701,0);
      set(700,0);
      set(699,0);
      set(698,0);
      set(697,0);
      set(696,0);
   }
   if (((1-get(0))&(1-get(704))))
   {
      uint8_t word;
      word = 0;
      if (get(173)) word |= 0b10000000;
      if (get(172)) word |= 0b01000000;
      if (get(171)) word |= 0b00100000;
      if (get(170)) word |= 0b00010000;
      if (get(169)) word |= 0b00001000;
      if (get(168)) word |= 0b00000100;
      if (get(167)) word |= 0b00000010;
      if (get(166)) word |= 0b00000001;
      mem201[address201++] = word;
   }
   // not (unnamed0202)
   set(704,(1-get(34)));
   // not (unnamed0203)
   set(705,(1-get(33)));
   if (isrising(3))
   {
      // reset (RESET)
      static int countdown1 = 5;if (countdown1 > 0)
         countdown1--;
      set(4, countdown1 == 0);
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
      0x04,0x00,0x60,0x3C,0x13,0x00,0x01,0x6A,0x00,0x00,0x60,0x3C,0x03,0x00,0x01,0x6A,
      0x00,0x00,0x60,0x3C,0x01,0x00,0x01,0x6A,0x00,0x00,0x08,0x30,0x00,0x00,0x09,0x01,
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
      0x05,0x08,0x00,0x02,0x12,0x34,0x01,0x20,0x09,0x0D,0x70,0x00,0x01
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
   uint32_t v = 0b00000000;
   if (get(431)) v |= 0b10000000;
   if (get(430)) v |= 0b01000000;
   if (get(429)) v |= 0b00100000;
   if (get(428)) v |= 0b00010000;
   if (get(427)) v |= 0b00001000;
   if (get(426)) v |= 0b00000100;
   if (get(425)) v |= 0b00000010;
   if (get(424)) v |= 0b00000001;
   return v;
}

uint32_t ds_get_PC()
{
   uint32_t v = 0b0000000000000000;
   if (get(333)) v |= 0b1000000000000000;
   if (get(332)) v |= 0b0100000000000000;
   if (get(331)) v |= 0b0010000000000000;
   if (get(330)) v |= 0b0001000000000000;
   if (get(329)) v |= 0b0000100000000000;
   if (get(328)) v |= 0b0000010000000000;
   if (get(327)) v |= 0b0000001000000000;
   if (get(326)) v |= 0b0000000100000000;
   if (get(347)) v |= 0b0000000010000000;
   if (get(346)) v |= 0b0000000001000000;
   if (get(345)) v |= 0b0000000000100000;
   if (get(344)) v |= 0b0000000000010000;
   if (get(343)) v |= 0b0000000000001000;
   if (get(342)) v |= 0b0000000000000100;
   if (get(341)) v |= 0b0000000000000010;
   if (get(340)) v |= 0b0000000000000001;
   return v;
}

uint32_t ds_get_SP()
{
   uint32_t v = 0b0000000000000000;
   if (get(359)) v |= 0b1000000000000000;
   if (get(358)) v |= 0b0100000000000000;
   if (get(357)) v |= 0b0010000000000000;
   if (get(356)) v |= 0b0001000000000000;
   if (get(355)) v |= 0b0000100000000000;
   if (get(354)) v |= 0b0000010000000000;
   if (get(353)) v |= 0b0000001000000000;
   if (get(352)) v |= 0b0000000100000000;
   if (get(371)) v |= 0b0000000010000000;
   if (get(370)) v |= 0b0000000001000000;
   if (get(369)) v |= 0b0000000000100000;
   if (get(368)) v |= 0b0000000000010000;
   if (get(367)) v |= 0b0000000000001000;
   if (get(366)) v |= 0b0000000000000100;
   if (get(365)) v |= 0b0000000000000010;
   if (get(364)) v |= 0b0000000000000001;
   return v;
}

uint32_t ds_get_T()
{
   uint32_t v = 0b0000000000000000;
   if (get(443)) v |= 0b1000000000000000;
   if (get(442)) v |= 0b0100000000000000;
   if (get(441)) v |= 0b0010000000000000;
   if (get(440)) v |= 0b0001000000000000;
   if (get(439)) v |= 0b0000100000000000;
   if (get(438)) v |= 0b0000010000000000;
   if (get(437)) v |= 0b0000001000000000;
   if (get(436)) v |= 0b0000000100000000;
   if (get(455)) v |= 0b0000000010000000;
   if (get(454)) v |= 0b0000000001000000;
   if (get(453)) v |= 0b0000000000100000;
   if (get(452)) v |= 0b0000000000010000;
   if (get(451)) v |= 0b0000000000001000;
   if (get(450)) v |= 0b0000000000000100;
   if (get(449)) v |= 0b0000000000000010;
   if (get(448)) v |= 0b0000000000000001;
   return v;
}

uint32_t ds_get_X()
{
   uint32_t v = 0b0000000000000000;
   if (get(407)) v |= 0b1000000000000000;
   if (get(406)) v |= 0b0100000000000000;
   if (get(405)) v |= 0b0010000000000000;
   if (get(404)) v |= 0b0001000000000000;
   if (get(403)) v |= 0b0000100000000000;
   if (get(402)) v |= 0b0000010000000000;
   if (get(401)) v |= 0b0000001000000000;
   if (get(400)) v |= 0b0000000100000000;
   if (get(419)) v |= 0b0000000010000000;
   if (get(418)) v |= 0b0000000001000000;
   if (get(417)) v |= 0b0000000000100000;
   if (get(416)) v |= 0b0000000000010000;
   if (get(415)) v |= 0b0000000000001000;
   if (get(414)) v |= 0b0000000000000100;
   if (get(413)) v |= 0b0000000000000010;
   if (get(412)) v |= 0b0000000000000001;
   return v;
}

uint32_t ds_get_Y()
{
   uint32_t v = 0b0000000000000000;
   if (get(383)) v |= 0b1000000000000000;
   if (get(382)) v |= 0b0100000000000000;
   if (get(381)) v |= 0b0010000000000000;
   if (get(380)) v |= 0b0001000000000000;
   if (get(379)) v |= 0b0000100000000000;
   if (get(378)) v |= 0b0000010000000000;
   if (get(377)) v |= 0b0000001000000000;
   if (get(376)) v |= 0b0000000100000000;
   if (get(395)) v |= 0b0000000010000000;
   if (get(394)) v |= 0b0000000001000000;
   if (get(393)) v |= 0b0000000000100000;
   if (get(392)) v |= 0b0000000000010000;
   if (get(391)) v |= 0b0000000000001000;
   if (get(390)) v |= 0b0000000000000100;
   if (get(389)) v |= 0b0000000000000010;
   if (get(388)) v |= 0b0000000000000001;
   return v;
}

uint32_t ds_get_busaddr()
{
   uint32_t v = 0b0000000000000000;
   if (get(694)) v |= 0b1000000000000000;
   if (get(693)) v |= 0b0100000000000000;
   if (get(692)) v |= 0b0010000000000000;
   if (get(691)) v |= 0b0001000000000000;
   if (get(690)) v |= 0b0000100000000000;
   if (get(689)) v |= 0b0000010000000000;
   if (get(688)) v |= 0b0000001000000000;
   if (get(687)) v |= 0b0000000100000000;
   if (get(686)) v |= 0b0000000010000000;
   if (get(685)) v |= 0b0000000001000000;
   if (get(684)) v |= 0b0000000000100000;
   if (get(683)) v |= 0b0000000000010000;
   if (get(682)) v |= 0b0000000000001000;
   if (get(681)) v |= 0b0000000000000100;
   if (get(680)) v |= 0b0000000000000010;
   if (get(679)) v |= 0b0000000000000001;
   return v;
}

uint32_t ds_get_busdata()
{
   uint32_t v = 0b00000000;
   if (get(173)) v |= 0b10000000;
   if (get(172)) v |= 0b01000000;
   if (get(171)) v |= 0b00100000;
   if (get(170)) v |= 0b00010000;
   if (get(169)) v |= 0b00001000;
   if (get(168)) v |= 0b00000100;
   if (get(167)) v |= 0b00000010;
   if (get(166)) v |= 0b00000001;
   return v;
}

uint32_t ds_get_cycles()
{
   uint32_t v = 0b0000000000000000;
   if (get(205)) v |= 0b1000000000000000;
   if (get(204)) v |= 0b0100000000000000;
   if (get(203)) v |= 0b0010000000000000;
   if (get(202)) v |= 0b0001000000000000;
   if (get(201)) v |= 0b0000100000000000;
   if (get(200)) v |= 0b0000010000000000;
   if (get(199)) v |= 0b0000001000000000;
   if (get(198)) v |= 0b0000000100000000;
   if (get(197)) v |= 0b0000000010000000;
   if (get(196)) v |= 0b0000000001000000;
   if (get(195)) v |= 0b0000000000100000;
   if (get(194)) v |= 0b0000000000010000;
   if (get(193)) v |= 0b0000000000001000;
   if (get(192)) v |= 0b0000000000000100;
   if (get(191)) v |= 0b0000000000000010;
   if (get(190)) v |= 0b0000000000000001;
   return v;
}

uint32_t ds_get_flags()
{
   uint32_t v = 0b00000000;
   if (get(549)) v |= 0b00100000;
   if (get(585)) v |= 0b00010000;
   if (get(570)) v |= 0b00001000;
   if (get(564)) v |= 0b00000100;
   if (get(558)) v |= 0b00000010;
   if (get(583)) v |= 0b00000001;
   return v;
}

uint64_t ds_get_ucode()
{
   uint64_t v = 0b000000000000000000000000000000000000000000000000000000000000;
   if (get(92)) v |= 0b100000000000000000000000000000000000000000000000000000000000;
   if (get(91)) v |= 0b010000000000000000000000000000000000000000000000000000000000;
   if (get(90)) v |= 0b001000000000000000000000000000000000000000000000000000000000;
   if (get(89)) v |= 0b000100000000000000000000000000000000000000000000000000000000;
   if (get(88)) v |= 0b000010000000000000000000000000000000000000000000000000000000;
   if (get(87)) v |= 0b000001000000000000000000000000000000000000000000000000000000;
   if (get(86)) v |= 0b000000100000000000000000000000000000000000000000000000000000;
   if (get(85)) v |= 0b000000010000000000000000000000000000000000000000000000000000;
   if (get(84)) v |= 0b000000001000000000000000000000000000000000000000000000000000;
   if (get(83)) v |= 0b000000000100000000000000000000000000000000000000000000000000;
   if (get(82)) v |= 0b000000000010000000000000000000000000000000000000000000000000;
   if (get(81)) v |= 0b000000000001000000000000000000000000000000000000000000000000;
   if (get(80)) v |= 0b000000000000100000000000000000000000000000000000000000000000;
   if (get(79)) v |= 0b000000000000010000000000000000000000000000000000000000000000;
   if (get(78)) v |= 0b000000000000001000000000000000000000000000000000000000000000;
   if (get(77)) v |= 0b000000000000000100000000000000000000000000000000000000000000;
   if (get(76)) v |= 0b000000000000000010000000000000000000000000000000000000000000;
   if (get(75)) v |= 0b000000000000000001000000000000000000000000000000000000000000;
   if (get(74)) v |= 0b000000000000000000100000000000000000000000000000000000000000;
   if (get(73)) v |= 0b000000000000000000010000000000000000000000000000000000000000;
   if (get(72)) v |= 0b000000000000000000001000000000000000000000000000000000000000;
   if (get(71)) v |= 0b000000000000000000000100000000000000000000000000000000000000;
   if (get(70)) v |= 0b000000000000000000000010000000000000000000000000000000000000;
   if (get(69)) v |= 0b000000000000000000000001000000000000000000000000000000000000;
   if (get(68)) v |= 0b000000000000000000000000100000000000000000000000000000000000;
   if (get(67)) v |= 0b000000000000000000000000010000000000000000000000000000000000;
   if (get(66)) v |= 0b000000000000000000000000001000000000000000000000000000000000;
   if (get(65)) v |= 0b000000000000000000000000000100000000000000000000000000000000;
   if (get(64)) v |= 0b000000000000000000000000000010000000000000000000000000000000;
   if (get(63)) v |= 0b000000000000000000000000000001000000000000000000000000000000;
   if (get(62)) v |= 0b000000000000000000000000000000100000000000000000000000000000;
   if (get(61)) v |= 0b000000000000000000000000000000010000000000000000000000000000;
   if (get(60)) v |= 0b000000000000000000000000000000001000000000000000000000000000;
   if (get(59)) v |= 0b000000000000000000000000000000000100000000000000000000000000;
   if (get(58)) v |= 0b000000000000000000000000000000000010000000000000000000000000;
   if (get(57)) v |= 0b000000000000000000000000000000000001000000000000000000000000;
   if (get(56)) v |= 0b000000000000000000000000000000000000100000000000000000000000;
   if (get(55)) v |= 0b000000000000000000000000000000000000010000000000000000000000;
   if (get(54)) v |= 0b000000000000000000000000000000000000001000000000000000000000;
   if (get(53)) v |= 0b000000000000000000000000000000000000000100000000000000000000;
   if (get(52)) v |= 0b000000000000000000000000000000000000000010000000000000000000;
   if (get(51)) v |= 0b000000000000000000000000000000000000000001000000000000000000;
   if (get(50)) v |= 0b000000000000000000000000000000000000000000100000000000000000;
   if (get(49)) v |= 0b000000000000000000000000000000000000000000010000000000000000;
   if (get(48)) v |= 0b000000000000000000000000000000000000000000001000000000000000;
   if (get(47)) v |= 0b000000000000000000000000000000000000000000000100000000000000;
   if (get(46)) v |= 0b000000000000000000000000000000000000000000000010000000000000;
   if (get(45)) v |= 0b000000000000000000000000000000000000000000000001000000000000;
   if (get(44)) v |= 0b000000000000000000000000000000000000000000000000100000000000;
   if (get(43)) v |= 0b000000000000000000000000000000000000000000000000010000000000;
   if (get(42)) v |= 0b000000000000000000000000000000000000000000000000001000000000;
   if (get(41)) v |= 0b000000000000000000000000000000000000000000000000000100000000;
   if (get(40)) v |= 0b000000000000000000000000000000000000000000000000000010000000;
   if (get(39)) v |= 0b000000000000000000000000000000000000000000000000000001000000;
   if (get(38)) v |= 0b000000000000000000000000000000000000000000000000000000100000;
   if (get(37)) v |= 0b000000000000000000000000000000000000000000000000000000010000;
   if (get(36)) v |= 0b000000000000000000000000000000000000000000000000000000001000;
   if (get(35)) v |= 0b000000000000000000000000000000000000000000000000000000000100;
   if (get(34)) v |= 0b000000000000000000000000000000000000000000000000000000000010;
   if (get(33)) v |= 0b000000000000000000000000000000000000000000000000000000000001;
   return v;
}

uint32_t ds_get_ucodeaddr()
{
   uint32_t v = 0b0000000000;
   if (get(102)) v |= 0b1000000000;
   if (get(101)) v |= 0b0100000000;
   if (get(100)) v |= 0b0010000000;
   if (get(99)) v |= 0b0001000000;
   if (get(98)) v |= 0b0000100000;
   if (get(97)) v |= 0b0000010000;
   if (get(96)) v |= 0b0000001000;
   if (get(95)) v |= 0b0000000100;
   if (get(94)) v |= 0b0000000010;
   if (get(93)) v |= 0b0000000001;
   return v;
}

uint32_t ds_get_ucodenext()
{
   uint32_t v = 0b0000000000;
   if (get(132)) v |= 0b1000000000;
   if (get(131)) v |= 0b0100000000;
   if (get(130)) v |= 0b0010000000;
   if (get(129)) v |= 0b0001000000;
   if (get(128)) v |= 0b0000100000;
   if (get(127)) v |= 0b0000010000;
   if (get(126)) v |= 0b0000001000;
   if (get(125)) v |= 0b0000000100;
   if (get(124)) v |= 0b0000000010;
   if (get(123)) v |= 0b0000000001;
   return v;
}

void ds_set_irq(int v)
{
   set(wiresnow, 5, v);
}

