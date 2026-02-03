
#include <cstdint>
#include <string>

uint8_t wires1[360];
uint8_t wires2[360];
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
static uint8_t mem206[65536];

static void ds_step()
{
   // mux (unnamed0008)
   uint32_t selector8 = 0b0000;
   if (get(75)) selector8 |= 0b1000;
   if (get(74)) selector8 |= 0b0100;
   if (get(73)) selector8 |= 0b0010;
   if (get(72)) selector8 |= 0b0001;
   switch (selector8)
   {
   case 0:
   case 10:
   case 11:
   case 12:
   case 13:
   case 14:
   case 15:
      set(19,0);
      break;
   case 1:
      set(19,get(597));
      break;
   case 2:
      set(19,get(20));
      break;
   case 3:
      set(19,get(572));
      break;
   case 4:
      set(19,get(21));
      break;
   case 5:
   case 7:
   case 9:
      set(19,get(578));
      break;
   case 6:
      set(19,get(22));
      break;
   case 8:
      set(19,get(23));
      break;
   }
   // not (unnamed0009)
   set(20,(1-get(597)));
   // not (unnamed0010)
   set(21,(1-get(572)));
   // not (unnamed0011)
   set(22,(1-get(578)));
   // not (unnamed0012)
   set(23,(1-get(578)));
   // memory (UCODEADDRSTORE)
   uint32_t address13 = 0b00000000;
   if (get(175)) address13 |= 0b10000000;
   if (get(174)) address13 |= 0b01000000;
   if (get(173)) address13 |= 0b00100000;
   if (get(172)) address13 |= 0b00010000;
   if (get(171)) address13 |= 0b00001000;
   if (get(170)) address13 |= 0b00000100;
   if (get(169)) address13 |= 0b00000010;
   if (get(168)) address13 |= 0b00000001;
   address13 *= 2;
   uint64_t word13 = 0;
   set(33,mem13[address13] & 0b00000010);
   set(32,mem13[address13++] & 0b00000001);
   set(31,mem13[address13] & 0b10000000);
   set(30,mem13[address13] & 0b01000000);
   set(29,mem13[address13] & 0b00100000);
   set(28,mem13[address13] & 0b00010000);
   set(27,mem13[address13] & 0b00001000);
   set(26,mem13[address13] & 0b00000100);
   set(25,mem13[address13] & 0b00000010);
   set(24,mem13[address13++] & 0b00000001);
   // memory (UCODESTORE)
   uint32_t address14 = 0b0000000000;
   if (get(104)) address14 |= 0b1000000000;
   if (get(103)) address14 |= 0b0100000000;
   if (get(102)) address14 |= 0b0010000000;
   if (get(101)) address14 |= 0b0001000000;
   if (get(100)) address14 |= 0b0000100000;
   if (get(99)) address14 |= 0b0000010000;
   if (get(98)) address14 |= 0b0000001000;
   if (get(97)) address14 |= 0b0000000100;
   if (get(96)) address14 |= 0b0000000010;
   if (get(95)) address14 |= 0b0000000001;
   address14 *= 8;
   uint64_t word14 = 0;
   set(94,mem14[address14] & 0b00010000);
   set(93,mem14[address14] & 0b00001000);
   set(92,mem14[address14] & 0b00000100);
   set(91,mem14[address14] & 0b00000010);
   set(90,mem14[address14++] & 0b00000001);
   set(89,mem14[address14] & 0b10000000);
   set(88,mem14[address14] & 0b01000000);
   set(87,mem14[address14] & 0b00100000);
   set(86,mem14[address14] & 0b00010000);
   set(85,mem14[address14] & 0b00001000);
   set(84,mem14[address14] & 0b00000100);
   set(83,mem14[address14] & 0b00000010);
   set(82,mem14[address14++] & 0b00000001);
   set(81,mem14[address14] & 0b10000000);
   set(80,mem14[address14] & 0b01000000);
   set(79,mem14[address14] & 0b00100000);
   set(78,mem14[address14] & 0b00010000);
   set(77,mem14[address14] & 0b00001000);
   set(76,mem14[address14] & 0b00000100);
   set(75,mem14[address14] & 0b00000010);
   set(74,mem14[address14++] & 0b00000001);
   set(73,mem14[address14] & 0b10000000);
   set(72,mem14[address14] & 0b01000000);
   set(71,mem14[address14] & 0b00100000);
   set(70,mem14[address14] & 0b00010000);
   set(69,mem14[address14] & 0b00001000);
   set(68,mem14[address14] & 0b00000100);
   set(67,mem14[address14] & 0b00000010);
   set(66,mem14[address14++] & 0b00000001);
   set(65,mem14[address14] & 0b10000000);
   set(64,mem14[address14] & 0b01000000);
   set(63,mem14[address14] & 0b00100000);
   set(62,mem14[address14] & 0b00010000);
   set(61,mem14[address14] & 0b00001000);
   set(60,mem14[address14] & 0b00000100);
   set(59,mem14[address14] & 0b00000010);
   set(58,mem14[address14++] & 0b00000001);
   set(57,mem14[address14] & 0b10000000);
   set(56,mem14[address14] & 0b01000000);
   set(55,mem14[address14] & 0b00100000);
   set(54,mem14[address14] & 0b00010000);
   set(53,mem14[address14] & 0b00001000);
   set(52,mem14[address14] & 0b00000100);
   set(51,mem14[address14] & 0b00000010);
   set(50,mem14[address14++] & 0b00000001);
   set(49,mem14[address14] & 0b10000000);
   set(48,mem14[address14] & 0b01000000);
   set(47,mem14[address14] & 0b00100000);
   set(46,mem14[address14] & 0b00010000);
   set(45,mem14[address14] & 0b00001000);
   set(44,mem14[address14] & 0b00000100);
   set(43,mem14[address14] & 0b00000010);
   set(42,mem14[address14++] & 0b00000001);
   set(41,mem14[address14] & 0b10000000);
   set(40,mem14[address14] & 0b01000000);
   set(39,mem14[address14] & 0b00100000);
   set(38,mem14[address14] & 0b00010000);
   set(37,mem14[address14] & 0b00001000);
   set(36,mem14[address14] & 0b00000100);
   set(35,mem14[address14] & 0b00000010);
   set(34,mem14[address14++] & 0b00000001);
   // mux (ADDRMUX)
   uint32_t selector22 = 0b00;
   if (get(143)) selector22 |= 0b10;
   if (get(145)) selector22 |= 0b01;
   switch (selector22)
   {
   case 0:
      set(125,get(156));
      set(126,get(157));
      set(127,get(158));
      set(128,get(159));
      set(129,get(160));
      set(130,get(161));
      set(131,get(162));
      set(132,get(163));
      set(133,get(164));
      set(134,get(165));
      break;
   case 1:
      set(125,get(24));
      set(126,get(25));
      set(127,get(26));
      set(128,get(27));
      set(129,get(28));
      set(130,get(29));
      set(131,get(30));
      set(132,get(31));
      set(133,get(32));
      set(134,get(33));
      break;
   case 2:
      set(125,get(146));
      set(126,get(147));
      set(127,get(148));
      set(128,get(149));
      set(129,get(150));
      set(130,get(151));
      set(131,get(152));
      set(132,get(153));
      set(133,get(154));
      set(134,get(155));
      break;
   case 3:
      set(125,0);
      set(126,0);
      set(127,0);
      set(128,0);
      set(129,0);
      set(130,0);
      set(131,0);
      set(132,0);
      set(133,0);
      set(134,0);
      break;
   }
   // mux (JMPMUX)
   uint32_t selector23 = 0b0;
   if (get(19)) selector23 |= 0b1;
   switch (selector23)
   {
   case 0:
      set(135,1);
      set(136,0);
      set(137,0);
      set(138,0);
      break;
   case 1:
      set(135,get(68));
      set(136,get(69));
      set(137,get(70));
      set(138,get(71));
      break;
   }
   // not (unnamed0024)
   set(139,(1-get(5)));
   // and (unnamed0025)
   set(140,(get(118)&get(139)));
   // and (unnamed0026)
   set(141,(get(140)&get(76)));
   // not (unnamed0027)
   set(142,(1-get(4)));
   // or (unnamed0028)
   set(143,(get(142)|get(141)));
   // not (unnamed0029)
   set(144,(1-get(143)));
   // and (unnamed0030)
   set(145,(get(76)&get(144)));
   // mux (HWVECTORMUX)
   uint32_t selector31 = 0b0;
   if (get(4)) selector31 |= 0b1;
   switch (selector31)
   {
   case 0:
      set(146,0);
      set(147,0);
      set(148,0);
      set(149,0);
      set(150,0);
      set(151,0);
      set(152,0);
      set(153,0);
      set(154,0);
      set(155,0);
      break;
   case 1:
      set(146,0);
      set(147,0);
      set(148,0);
      set(149,1);
      set(150,0);
      set(151,0);
      set(152,0);
      set(153,0);
      set(154,0);
      set(155,0);
      break;
   }
   // adder (UADDR)
   uint32_t a32 = 0b00000000000;
   if (get(104)) a32 |= 0b01000000000;
   if (get(103)) a32 |= 0b00100000000;
   if (get(102)) a32 |= 0b00010000000;
   if (get(101)) a32 |= 0b00001000000;
   if (get(100)) a32 |= 0b00000100000;
   if (get(99)) a32 |= 0b00000010000;
   if (get(98)) a32 |= 0b00000001000;
   if (get(97)) a32 |= 0b00000000100;
   if (get(96)) a32 |= 0b00000000010;
   if (get(95)) a32 |= 0b00000000001;
   uint32_t b32 = 0b00000000000;
   if (get(138)) b32 |= 0b01000000000;
   if (get(138)) b32 |= 0b00100000000;
   if (get(138)) b32 |= 0b00010000000;
   if (get(138)) b32 |= 0b00001000000;
   if (get(138)) b32 |= 0b00000100000;
   if (get(138)) b32 |= 0b00000010000;
   if (get(138)) b32 |= 0b00000001000;
   if (get(137)) b32 |= 0b00000000100;
   if (get(136)) b32 |= 0b00000000010;
   if (get(135)) b32 |= 0b00000000001;
   uint32_t c32 = 0b0;
   auto sum32 = a32 + b32 + c32;
   set(166,(sum32 & 0b10000000000)?1:0);
   set(165,(sum32 & 0b01000000000)?1:0);
   set(164,(sum32 & 0b00100000000)?1:0);
   set(163,(sum32 & 0b00010000000)?1:0);
   set(162,(sum32 & 0b00001000000)?1:0);
   set(161,(sum32 & 0b00000100000)?1:0);
   set(160,(sum32 & 0b00000010000)?1:0);
   set(159,(sum32 & 0b00000001000)?1:0);
   set(158,(sum32 & 0b00000000100)?1:0);
   set(157,(sum32 & 0b00000000010)?1:0);
   set(156,(sum32 & 0b00000000001)?1:0);
   auto sign32 = 0b1000000000;
   auto overflow32 = (((a32&sign32)==(b32&sign32)) && ((a32&sign32)!=(sum32&sign32)))?1:0;
   set(167,overflow32);
   // bus (databus)
   set(168,(get(710)|get(609)));
   set(169,(get(711)|get(610)));
   set(170,(get(712)|get(611)));
   set(171,(get(713)|get(612)));
   set(172,(get(714)|get(613)));
   set(173,(get(715)|get(614)));
   set(174,(get(716)|get(615)));
   set(175,(get(717)|get(616)));
   // adder (CYCLEADD)
   uint32_t a36 = 0b00000000000000000;
   if (get(207)) a36 |= 0b01000000000000000;
   if (get(206)) a36 |= 0b00100000000000000;
   if (get(205)) a36 |= 0b00010000000000000;
   if (get(204)) a36 |= 0b00001000000000000;
   if (get(203)) a36 |= 0b00000100000000000;
   if (get(202)) a36 |= 0b00000010000000000;
   if (get(201)) a36 |= 0b00000001000000000;
   if (get(200)) a36 |= 0b00000000100000000;
   if (get(199)) a36 |= 0b00000000010000000;
   if (get(198)) a36 |= 0b00000000001000000;
   if (get(197)) a36 |= 0b00000000000100000;
   if (get(196)) a36 |= 0b00000000000010000;
   if (get(195)) a36 |= 0b00000000000001000;
   if (get(194)) a36 |= 0b00000000000000100;
   if (get(193)) a36 |= 0b00000000000000010;
   if (get(192)) a36 |= 0b00000000000000001;
   uint32_t b36 = 0b00000000000000001;
   uint32_t c36 = 0b0;
   auto sum36 = a36 + b36 + c36;
   set(224,(sum36 & 0b10000000000000000)?1:0);
   set(223,(sum36 & 0b01000000000000000)?1:0);
   set(222,(sum36 & 0b00100000000000000)?1:0);
   set(221,(sum36 & 0b00010000000000000)?1:0);
   set(220,(sum36 & 0b00001000000000000)?1:0);
   set(219,(sum36 & 0b00000100000000000)?1:0);
   set(218,(sum36 & 0b00000010000000000)?1:0);
   set(217,(sum36 & 0b00000001000000000)?1:0);
   set(216,(sum36 & 0b00000000100000000)?1:0);
   set(215,(sum36 & 0b00000000010000000)?1:0);
   set(214,(sum36 & 0b00000000001000000)?1:0);
   set(213,(sum36 & 0b00000000000100000)?1:0);
   set(212,(sum36 & 0b00000000000010000)?1:0);
   set(211,(sum36 & 0b00000000000001000)?1:0);
   set(210,(sum36 & 0b00000000000000100)?1:0);
   set(209,(sum36 & 0b00000000000000010)?1:0);
   set(208,(sum36 & 0b00000000000000001)?1:0);
   auto sign36 = 0b1000000000000000;
   auto overflow36 = (((a36&sign36)==(b36&sign36)) && ((a36&sign36)!=(sum36&sign36)))?1:0;
   set(225,overflow36);
   // mux (CYCLEMUX)
   uint32_t selector37 = 0b0;
   if (get(4)) selector37 |= 0b1;
   switch (selector37)
   {
   case 0:
      set(226,0);
      set(227,0);
      set(228,0);
      set(229,0);
      set(230,0);
      set(231,0);
      set(232,0);
      set(233,0);
      set(234,0);
      set(235,0);
      set(236,0);
      set(237,0);
      set(238,0);
      set(239,0);
      set(240,0);
      set(241,0);
      break;
   case 1:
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
      set(240,get(222));
      set(241,get(223));
      break;
   }
   // mux (MUXSRCPCH)
   uint32_t selector38 = 0b0;
   if (get(45)) selector38 |= 0b1;
   switch (selector38)
   {
   case 0:
      set(242,get(633));
      set(243,get(634));
      set(244,get(635));
      set(245,get(636));
      set(246,get(637));
      set(247,get(638));
      set(248,get(639));
      set(249,get(640));
      break;
   case 1:
      set(242,get(168));
      set(243,get(169));
      set(244,get(170));
      set(245,get(171));
      set(246,get(172));
      set(247,get(173));
      set(248,get(174));
      set(249,get(175));
      break;
   }
   // mux (MUXSRCPCL)
   uint32_t selector39 = 0b0;
   if (get(45)) selector39 |= 0b1;
   switch (selector39)
   {
   case 0:
      set(250,get(625));
      set(251,get(626));
      set(252,get(627));
      set(253,get(628));
      set(254,get(629));
      set(255,get(630));
      set(256,get(631));
      set(257,get(632));
      break;
   case 1:
      set(250,get(168));
      set(251,get(169));
      set(252,get(170));
      set(253,get(171));
      set(254,get(172));
      set(255,get(173));
      set(256,get(174));
      set(257,get(175));
      break;
   }
   // mux (MUXSRCSPH)
   uint32_t selector40 = 0b0;
   if (get(46)) selector40 |= 0b1;
   switch (selector40)
   {
   case 0:
      set(258,get(633));
      set(259,get(634));
      set(260,get(635));
      set(261,get(636));
      set(262,get(637));
      set(263,get(638));
      set(264,get(639));
      set(265,get(640));
      break;
   case 1:
      set(258,get(168));
      set(259,get(169));
      set(260,get(170));
      set(261,get(171));
      set(262,get(172));
      set(263,get(173));
      set(264,get(174));
      set(265,get(175));
      break;
   }
   // mux (MUXSRCSPL)
   uint32_t selector41 = 0b0;
   if (get(46)) selector41 |= 0b1;
   switch (selector41)
   {
   case 0:
      set(266,get(625));
      set(267,get(626));
      set(268,get(627));
      set(269,get(628));
      set(270,get(629));
      set(271,get(630));
      set(272,get(631));
      set(273,get(632));
      break;
   case 1:
      set(266,get(168));
      set(267,get(169));
      set(268,get(170));
      set(269,get(171));
      set(270,get(172));
      set(271,get(173));
      set(272,get(174));
      set(273,get(175));
      break;
   }
   // mux (MUXSRCXH)
   uint32_t selector42 = 0b00;
   if (get(48)) selector42 |= 0b10;
   if (get(47)) selector42 |= 0b01;
   switch (selector42)
   {
   case 0:
      set(274,get(633));
      set(275,get(634));
      set(276,get(635));
      set(277,get(636));
      set(278,get(637));
      set(279,get(638));
      set(280,get(639));
      set(281,get(640));
      break;
   case 1:
      set(274,get(168));
      set(275,get(169));
      set(276,get(170));
      set(277,get(171));
      set(278,get(172));
      set(279,get(173));
      set(280,get(174));
      set(281,get(175));
      break;
   case 2:
      set(274,get(470));
      set(275,get(471));
      set(276,get(472));
      set(277,get(473));
      set(278,get(474));
      set(279,get(475));
      set(280,get(476));
      set(281,get(477));
      break;
   case 3:
      set(274,0);
      set(275,0);
      set(276,0);
      set(277,0);
      set(278,0);
      set(279,0);
      set(280,0);
      set(281,0);
      break;
   }
   // mux (MUXSRCXL)
   uint32_t selector43 = 0b00;
   if (get(48)) selector43 |= 0b10;
   if (get(47)) selector43 |= 0b01;
   switch (selector43)
   {
   case 0:
      set(282,get(625));
      set(283,get(626));
      set(284,get(627));
      set(285,get(628));
      set(286,get(629));
      set(287,get(630));
      set(288,get(631));
      set(289,get(632));
      break;
   case 1:
      set(282,get(168));
      set(283,get(169));
      set(284,get(170));
      set(285,get(171));
      set(286,get(172));
      set(287,get(173));
      set(288,get(174));
      set(289,get(175));
      break;
   case 2:
      set(282,get(470));
      set(283,get(471));
      set(284,get(472));
      set(285,get(473));
      set(286,get(474));
      set(287,get(475));
      set(288,get(476));
      set(289,get(477));
      break;
   case 3:
      set(282,0);
      set(283,0);
      set(284,0);
      set(285,0);
      set(286,0);
      set(287,0);
      set(288,0);
      set(289,0);
      break;
   }
   // mux (MUXSRCAH)
   uint32_t selector44 = 0b00;
   if (get(50)) selector44 |= 0b10;
   if (get(49)) selector44 |= 0b01;
   switch (selector44)
   {
   case 0:
      set(290,get(633));
      set(291,get(634));
      set(292,get(635));
      set(293,get(636));
      set(294,get(637));
      set(295,get(638));
      set(296,get(639));
      set(297,get(640));
      break;
   case 1:
      set(290,get(168));
      set(291,get(169));
      set(292,get(170));
      set(293,get(171));
      set(294,get(172));
      set(295,get(173));
      set(296,get(174));
      set(297,get(175));
      break;
   case 2:
      set(290,get(470));
      set(291,get(471));
      set(292,get(472));
      set(293,get(473));
      set(294,get(474));
      set(295,get(475));
      set(296,get(476));
      set(297,get(477));
      break;
   case 3:
      set(290,0);
      set(291,0);
      set(292,0);
      set(293,0);
      set(294,0);
      set(295,0);
      set(296,0);
      set(297,0);
      break;
   }
   // mux (MUXSRCAL)
   uint32_t selector45 = 0b00;
   if (get(50)) selector45 |= 0b10;
   if (get(49)) selector45 |= 0b01;
   switch (selector45)
   {
   case 0:
      set(298,get(625));
      set(299,get(626));
      set(300,get(627));
      set(301,get(628));
      set(302,get(629));
      set(303,get(630));
      set(304,get(631));
      set(305,get(632));
      break;
   case 1:
      set(298,get(168));
      set(299,get(169));
      set(300,get(170));
      set(301,get(171));
      set(302,get(172));
      set(303,get(173));
      set(304,get(174));
      set(305,get(175));
      break;
   case 2:
      set(298,get(470));
      set(299,get(471));
      set(300,get(472));
      set(301,get(473));
      set(302,get(474));
      set(303,get(475));
      set(304,get(476));
      set(305,get(477));
      break;
   case 3:
      set(298,0);
      set(299,0);
      set(300,0);
      set(301,0);
      set(302,0);
      set(303,0);
      set(304,0);
      set(305,0);
      break;
   }
   // mux (MUXADDR)
   uint32_t selector46 = 0b0;
   if (get(51)) selector46 |= 0b1;
   switch (selector46)
   {
   case 0:
      set(306,get(659));
      set(307,get(660));
      set(308,get(661));
      set(309,get(662));
      set(310,get(663));
      set(311,get(664));
      set(312,get(665));
      set(313,get(666));
      set(314,get(667));
      set(315,get(668));
      set(316,get(669));
      set(317,get(670));
      set(318,get(671));
      set(319,get(672));
      set(320,get(673));
      set(321,get(674));
      break;
   case 1:
      set(306,get(675));
      set(307,get(676));
      set(308,get(677));
      set(309,get(678));
      set(310,get(679));
      set(311,get(680));
      set(312,get(681));
      set(313,get(682));
      set(314,get(683));
      set(315,get(684));
      set(316,get(685));
      set(317,get(686));
      set(318,get(687));
      set(319,get(688));
      set(320,get(689));
      set(321,get(690));
      break;
   }
   // not (unnamed0047)
   set(322,(1-get(143)));
   // and (unnamed0048)
   set(323,(get(77)&get(322)));
   // not (unnamed0050)
   set(325,(1-get(3)));
   // gatedlatch (unnamed0051)
   if (get(325)) set(326,get(323));
   // and (unnamed0052)
   set(327,(get(326)&get(122)));
   // not (unnamed0054)
   set(336,(1-get(143)));
   // and (unnamed0055)
   set(337,(get(78)&get(336)));
   // not (unnamed0057)
   set(339,(1-get(3)));
   // gatedlatch (unnamed0058)
   if (get(339)) set(340,get(337));
   // and (unnamed0059)
   set(341,(get(340)&get(122)));
   // not (unnamed0062)
   set(351,(1-get(3)));
   // gatedlatch (unnamed0063)
   if (get(351)) set(352,get(79));
   // and (unnamed0064)
   set(353,(get(352)&get(122)));
   // not (unnamed0067)
   set(363,(1-get(3)));
   // gatedlatch (unnamed0068)
   if (get(363)) set(364,get(80));
   // and (unnamed0069)
   set(365,(get(364)&get(122)));
   // not (unnamed0072)
   set(375,(1-get(3)));
   // gatedlatch (unnamed0073)
   if (get(375)) set(376,get(81));
   // and (unnamed0074)
   set(377,(get(376)&get(122)));
   // not (unnamed0077)
   set(387,(1-get(3)));
   // gatedlatch (unnamed0078)
   if (get(387)) set(388,get(82));
   // and (unnamed0079)
   set(389,(get(388)&get(122)));
   // not (unnamed0082)
   set(399,(1-get(3)));
   // gatedlatch (unnamed0083)
   if (get(399)) set(400,get(83));
   // and (unnamed0084)
   set(401,(get(400)&get(122)));
   // not (unnamed0087)
   set(411,(1-get(3)));
   // gatedlatch (unnamed0088)
   if (get(411)) set(412,get(84));
   // and (unnamed0089)
   set(413,(get(412)&get(122)));
   // not (unnamed0092)
   set(423,(1-get(3)));
   // gatedlatch (unnamed0093)
   if (get(423)) set(424,get(85));
   // and (unnamed0094)
   set(425,(get(424)&get(122)));
   // not (unnamed0097)
   set(435,(1-get(3)));
   // gatedlatch (unnamed0098)
   if (get(435)) set(436,get(86));
   // and (unnamed0099)
   set(437,(get(436)&get(122)));
   // not (unnamed0102)
   set(447,(1-get(3)));
   // gatedlatch (unnamed0103)
   if (get(447)) set(448,get(87));
   // and (unnamed0104)
   set(449,(get(448)&get(122)));
   // not (unnamed0107)
   set(459,(1-get(3)));
   // gatedlatch (unnamed0108)
   if (get(459)) set(460,get(88));
   // and (unnamed0109)
   set(461,(get(460)&get(122)));
   // mux (alu)
   uint32_t selector112 = 0b0000;
   if (get(57)) selector112 |= 0b1000;
   if (get(56)) selector112 |= 0b0100;
   if (get(55)) selector112 |= 0b0010;
   if (get(54)) selector112 |= 0b0001;
   switch (selector112)
   {
   case 0:
      set(470,get(600));
      set(471,get(601));
      set(472,get(602));
      set(473,get(603));
      set(474,get(604));
      set(475,get(605));
      set(476,get(606));
      set(477,get(607));
      break;
   case 1:
      set(470,get(168));
      set(471,get(169));
      set(472,get(170));
      set(473,get(171));
      set(474,get(172));
      set(475,get(173));
      set(476,get(174));
      set(477,get(175));
      break;
   case 2:
      set(470,get(526));
      set(471,get(527));
      set(472,get(528));
      set(473,get(529));
      set(474,get(530));
      set(475,get(531));
      set(476,get(532));
      set(477,get(533));
      break;
   case 3:
      set(470,get(534));
      set(471,get(535));
      set(472,get(536));
      set(473,get(537));
      set(474,get(538));
      set(475,get(539));
      set(476,get(540));
      set(477,get(541));
      break;
   case 4:
      set(470,get(542));
      set(471,get(543));
      set(472,get(544));
      set(473,get(545));
      set(474,get(546));
      set(475,get(547));
      set(476,get(548));
      set(477,get(549));
      break;
   case 5:
      set(470,get(550));
      set(471,get(551));
      set(472,get(552));
      set(473,get(553));
      set(474,get(554));
      set(475,get(555));
      set(476,get(556));
      set(477,get(557));
      break;
   case 6:
      set(470,get(497));
      set(471,get(498));
      set(472,get(499));
      set(473,get(500));
      set(474,get(501));
      set(475,get(502));
      set(476,get(503));
      set(477,get(504));
      break;
   case 7:
      set(470,get(516));
      set(471,get(517));
      set(472,get(518));
      set(473,get(519));
      set(474,get(520));
      set(475,get(521));
      set(476,get(522));
      set(477,get(523));
      break;
   case 8:
      set(470,get(608));
      set(471,get(600));
      set(472,get(601));
      set(473,get(602));
      set(474,get(603));
      set(475,get(604));
      set(476,get(605));
      set(477,get(606));
      break;
   case 9:
      set(470,get(601));
      set(471,get(602));
      set(472,get(603));
      set(473,get(604));
      set(474,get(605));
      set(475,get(606));
      set(476,get(607));
      set(477,get(608));
      break;
   case 10:
   case 11:
   case 12:
   case 13:
   case 14:
   case 15:
      set(470,0);
      set(471,0);
      set(472,0);
      set(473,0);
      set(474,0);
      set(475,0);
      set(476,0);
      set(477,0);
      break;
   }
   // mux (aluc)
   uint32_t selector113 = 0b0000;
   if (get(57)) selector113 |= 0b1000;
   if (get(56)) selector113 |= 0b0100;
   if (get(55)) selector113 |= 0b0010;
   if (get(54)) selector113 |= 0b0001;
   switch (selector113)
   {
   case 0:
   case 1:
   case 2:
   case 3:
   case 4:
   case 5:
   case 10:
   case 11:
   case 12:
   case 13:
   case 14:
   case 15:
      set(478,0);
      break;
   case 6:
      set(478,get(505));
      break;
   case 7:
      set(478,get(524));
      break;
   case 8:
      set(478,get(607));
      break;
   case 9:
      set(478,get(600));
      break;
   }
   // mux (aluv)
   uint32_t selector114 = 0b0000;
   if (get(57)) selector114 |= 0b1000;
   if (get(56)) selector114 |= 0b0100;
   if (get(55)) selector114 |= 0b0010;
   if (get(54)) selector114 |= 0b0001;
   switch (selector114)
   {
   case 0:
   case 1:
   case 2:
   case 3:
   case 4:
   case 5:
   case 8:
   case 9:
   case 10:
   case 11:
   case 12:
   case 13:
   case 14:
   case 15:
      set(479,0);
      break;
   case 6:
      set(479,get(506));
      break;
   case 7:
      set(479,get(525));
      break;
   }
   // adder (ALUADC)
   uint32_t a118 = 0b000000000;
   if (get(607)) a118 |= 0b010000000;
   if (get(606)) a118 |= 0b001000000;
   if (get(605)) a118 |= 0b000100000;
   if (get(604)) a118 |= 0b000010000;
   if (get(603)) a118 |= 0b000001000;
   if (get(602)) a118 |= 0b000000100;
   if (get(601)) a118 |= 0b000000010;
   if (get(600)) a118 |= 0b000000001;
   uint32_t b118 = 0b000000000;
   if (get(175)) b118 |= 0b010000000;
   if (get(174)) b118 |= 0b001000000;
   if (get(173)) b118 |= 0b000100000;
   if (get(172)) b118 |= 0b000010000;
   if (get(171)) b118 |= 0b000001000;
   if (get(170)) b118 |= 0b000000100;
   if (get(169)) b118 |= 0b000000010;
   if (get(168)) b118 |= 0b000000001;
   uint32_t c118 = 0b0;
   if (get(608)) c118 |= 0b1;
   auto sum118 = a118 + b118 + c118;
   set(505,(sum118 & 0b100000000)?1:0);
   set(504,(sum118 & 0b010000000)?1:0);
   set(503,(sum118 & 0b001000000)?1:0);
   set(502,(sum118 & 0b000100000)?1:0);
   set(501,(sum118 & 0b000010000)?1:0);
   set(500,(sum118 & 0b000001000)?1:0);
   set(499,(sum118 & 0b000000100)?1:0);
   set(498,(sum118 & 0b000000010)?1:0);
   set(497,(sum118 & 0b000000001)?1:0);
   auto sign118 = 0b10000000;
   auto overflow118 = (((a118&sign118)==(b118&sign118)) && ((a118&sign118)!=(sum118&sign118)))?1:0;
   set(506,overflow118);
   // not (unnamed0119)
   set(507,(1-get(608)));
   // not (unnamed0120)
   set(508,(1-get(168)));
   // not (unnamed0121)
   set(509,(1-get(169)));
   // not (unnamed0122)
   set(510,(1-get(170)));
   // not (unnamed0123)
   set(511,(1-get(171)));
   // not (unnamed0124)
   set(512,(1-get(172)));
   // not (unnamed0125)
   set(513,(1-get(173)));
   // not (unnamed0126)
   set(514,(1-get(174)));
   // not (unnamed0127)
   set(515,(1-get(175)));
   // adder (ALUSBC)
   uint32_t a128 = 0b000000000;
   if (get(607)) a128 |= 0b010000000;
   if (get(606)) a128 |= 0b001000000;
   if (get(605)) a128 |= 0b000100000;
   if (get(604)) a128 |= 0b000010000;
   if (get(603)) a128 |= 0b000001000;
   if (get(602)) a128 |= 0b000000100;
   if (get(601)) a128 |= 0b000000010;
   if (get(600)) a128 |= 0b000000001;
   uint32_t b128 = 0b000000000;
   if (get(515)) b128 |= 0b010000000;
   if (get(514)) b128 |= 0b001000000;
   if (get(513)) b128 |= 0b000100000;
   if (get(512)) b128 |= 0b000010000;
   if (get(511)) b128 |= 0b000001000;
   if (get(510)) b128 |= 0b000000100;
   if (get(509)) b128 |= 0b000000010;
   if (get(508)) b128 |= 0b000000001;
   uint32_t c128 = 0b0;
   if (get(507)) c128 |= 0b1;
   auto sum128 = a128 + b128 + c128;
   set(524,(sum128 & 0b100000000)?1:0);
   set(523,(sum128 & 0b010000000)?1:0);
   set(522,(sum128 & 0b001000000)?1:0);
   set(521,(sum128 & 0b000100000)?1:0);
   set(520,(sum128 & 0b000010000)?1:0);
   set(519,(sum128 & 0b000001000)?1:0);
   set(518,(sum128 & 0b000000100)?1:0);
   set(517,(sum128 & 0b000000010)?1:0);
   set(516,(sum128 & 0b000000001)?1:0);
   auto sign128 = 0b10000000;
   auto overflow128 = (((a128&sign128)==(b128&sign128)) && ((a128&sign128)!=(sum128&sign128)))?1:0;
   set(525,overflow128);
   // and (unnamed0129)
   set(526,(get(480)&get(488)));
   // and (unnamed0130)
   set(527,(get(481)&get(489)));
   // and (unnamed0131)
   set(528,(get(482)&get(490)));
   // and (unnamed0132)
   set(529,(get(483)&get(491)));
   // and (unnamed0133)
   set(530,(get(484)&get(492)));
   // and (unnamed0134)
   set(531,(get(485)&get(493)));
   // and (unnamed0135)
   set(532,(get(486)&get(494)));
   // and (unnamed0136)
   set(533,(get(487)&get(495)));
   // or (unnamed0137)
   set(534,(get(480)|get(488)));
   // or (unnamed0138)
   set(535,(get(481)|get(489)));
   // or (unnamed0139)
   set(536,(get(482)|get(490)));
   // or (unnamed0140)
   set(537,(get(483)|get(491)));
   // or (unnamed0141)
   set(538,(get(484)|get(492)));
   // or (unnamed0142)
   set(539,(get(485)|get(493)));
   // or (unnamed0143)
   set(540,(get(486)|get(494)));
   // or (unnamed0144)
   set(541,(get(487)|get(495)));
   // xor (unnamed0145)
   set(542,(get(480)^get(488)));
   // xor (unnamed0146)
   set(543,(get(481)^get(489)));
   // xor (unnamed0147)
   set(544,(get(482)^get(490)));
   // xor (unnamed0148)
   set(545,(get(483)^get(491)));
   // xor (unnamed0149)
   set(546,(get(484)^get(492)));
   // xor (unnamed0150)
   set(547,(get(485)^get(493)));
   // xor (unnamed0151)
   set(548,(get(486)^get(494)));
   // xor (unnamed0152)
   set(549,(get(487)^get(495)));
   // not (unnamed0153)
   set(550,(1-get(600)));
   // not (unnamed0154)
   set(551,(1-get(601)));
   // not (unnamed0155)
   set(552,(1-get(602)));
   // not (unnamed0156)
   set(553,(1-get(603)));
   // not (unnamed0157)
   set(554,(1-get(604)));
   // not (unnamed0158)
   set(555,(1-get(605)));
   // not (unnamed0159)
   set(556,(1-get(606)));
   // not (unnamed0160)
   set(557,(1-get(607)));
   // mux (EMUX)
   uint32_t selector161 = 0b0;
   if (get(63)) selector161 |= 0b1;
   switch (selector161)
   {
   case 0:
      set(558,get(64));
      break;
   case 1:
      set(558,get(173));
      break;
   }
   // not (unnamed0163)
   set(560,(1-get(3)));
   // gatedlatch (unnamed0164)
   if (get(560)) set(561,get(93));
   // and (unnamed0165)
   set(562,(get(561)&get(122)));
   // mux (FMUX)
   uint32_t selector167 = 0b0;
   if (get(65)) selector167 |= 0b1;
   switch (selector167)
   {
   case 0:
      set(565,get(477));
      set(566,get(478));
      set(567,0);
      break;
   case 1:
      set(565,get(169));
      set(566,get(170));
      set(567,get(171));
      break;
   }
   // not (unnamed0169)
   set(569,(1-get(3)));
   // gatedlatch (unnamed0170)
   if (get(569)) set(570,get(89));
   // and (unnamed0171)
   set(571,(get(570)&get(122)));
   // not (unnamed0174)
   set(575,(1-get(3)));
   // gatedlatch (unnamed0175)
   if (get(575)) set(576,get(91));
   // and (unnamed0176)
   set(577,(get(576)&get(122)));
   // not (unnamed0179)
   set(581,(1-get(3)));
   // gatedlatch (unnamed0180)
   if (get(581)) set(582,get(92));
   // and (unnamed0181)
   set(583,(get(582)&get(122)));
   // or (unnamed0183)
   set(586,(get(470)|get(471)|get(472)|get(473)|get(474)|get(475)|get(476)|get(477)));
   // not (unnamed0184)
   set(587,(1-get(586)));
   // or (unnamed0185)
   set(588,(get(390)|get(391)|get(392)|get(393)|get(394)|get(395)|get(396)|get(397)|get(378)|get(379)|get(380)|get(381)|get(382)|get(383)|get(384)|get(385)));
   // not (unnamed0186)
   set(589,(1-get(588)));
   // or (unnamed0187)
   set(590,(get(414)|get(415)|get(416)|get(417)|get(418)|get(419)|get(420)|get(421)|get(402)|get(403)|get(404)|get(405)|get(406)|get(407)|get(408)|get(409)));
   // not (unnamed0188)
   set(591,(1-get(590)));
   // mux (ZMUX)
   uint32_t selector189 = 0b00;
   if (get(67)) selector189 |= 0b10;
   if (get(66)) selector189 |= 0b01;
   switch (selector189)
   {
   case 0:
      set(592,get(587));
      break;
   case 1:
      set(592,get(168));
      break;
   case 2:
      set(592,get(589));
      break;
   case 3:
      set(592,get(591));
      break;
   }
   // not (unnamed0191)
   set(594,(1-get(3)));
   // gatedlatch (unnamed0192)
   if (get(594)) set(595,get(90));
   // and (unnamed0193)
   set(596,(get(595)&get(122)));
   // not (unnamed0195)
   set(599,(1-get(5)));
   // mux (ALUMUXL)
   uint32_t selector196 = 0b0000;
   if (get(62)) selector196 |= 0b1000;
   if (get(61)) selector196 |= 0b0100;
   if (get(60)) selector196 |= 0b0010;
   if (get(59)) selector196 |= 0b0001;
   switch (selector196)
   {
   case 0:
      set(600,get(328));
      set(601,get(329));
      set(602,get(330));
      set(603,get(331));
      set(604,get(332));
      set(605,get(333));
      set(606,get(334));
      set(607,get(335));
      break;
   case 1:
      set(600,get(342));
      set(601,get(343));
      set(602,get(344));
      set(603,get(345));
      set(604,get(346));
      set(605,get(347));
      set(606,get(348));
      set(607,get(349));
      break;
   case 2:
      set(600,get(354));
      set(601,get(355));
      set(602,get(356));
      set(603,get(357));
      set(604,get(358));
      set(605,get(359));
      set(606,get(360));
      set(607,get(361));
      break;
   case 3:
      set(600,get(366));
      set(601,get(367));
      set(602,get(368));
      set(603,get(369));
      set(604,get(370));
      set(605,get(371));
      set(606,get(372));
      set(607,get(373));
      break;
   case 4:
      set(600,get(378));
      set(601,get(379));
      set(602,get(380));
      set(603,get(381));
      set(604,get(382));
      set(605,get(383));
      set(606,get(384));
      set(607,get(385));
      break;
   case 5:
      set(600,get(390));
      set(601,get(391));
      set(602,get(392));
      set(603,get(393));
      set(604,get(394));
      set(605,get(395));
      set(606,get(396));
      set(607,get(397));
      break;
   case 6:
      set(600,get(402));
      set(601,get(403));
      set(602,get(404));
      set(603,get(405));
      set(604,get(406));
      set(605,get(407));
      set(606,get(408));
      set(607,get(409));
      break;
   case 7:
      set(600,get(414));
      set(601,get(415));
      set(602,get(416));
      set(603,get(417));
      set(604,get(418));
      set(605,get(419));
      set(606,get(420));
      set(607,get(421));
      break;
   case 8:
      set(600,get(426));
      set(601,get(427));
      set(602,get(428));
      set(603,get(429));
      set(604,get(430));
      set(605,get(431));
      set(606,get(432));
      set(607,get(433));
      break;
   case 9:
      set(600,get(597));
      set(601,get(572));
      set(602,get(578));
      set(603,get(584));
      set(604,get(599));
      set(605,get(563));
      set(606,0);
      set(607,0);
      break;
   case 10:
   case 12:
   case 13:
   case 14:
   case 15:
      set(600,0);
      set(601,0);
      set(602,0);
      set(603,0);
      set(604,0);
      set(605,0);
      set(606,0);
      set(607,0);
      break;
   case 11:
      set(600,1);
      set(601,1);
      set(602,1);
      set(603,1);
      set(604,1);
      set(605,1);
      set(606,1);
      set(607,1);
      break;
   }
   // mux (ALUCIN)
   uint32_t selector197 = 0b00;
   if (get(53)) selector197 |= 0b10;
   if (get(52)) selector197 |= 0b01;
   switch (selector197)
   {
   case 0:
      set(608,0);
      break;
   case 1:
      set(608,1);
      break;
   case 2:
      set(608,get(578));
      break;
   case 3:
      set(608,get(572));
      break;
   }
   // driver (ALUDRV)
   if (get(58))
   {
      set(616,get(477));
      set(615,get(476));
      set(614,get(475));
      set(613,get(474));
      set(612,get(473));
      set(611,get(472));
      set(610,get(471));
      set(609,get(470));
   }
   else
   {
      set(616,0);
      set(615,0);
      set(614,0);
      set(613,0);
      set(612,0);
      set(611,0);
      set(610,0);
      set(609,0);
   }
   // mux (NEXTADD)
   uint32_t selector199 = 0b000;
   if (get(41)) selector199 |= 0b100;
   if (get(40)) selector199 |= 0b010;
   if (get(39)) selector199 |= 0b001;
   switch (selector199)
   {
   case 0:
   case 6:
   case 7:
      set(617,0);
      set(618,0);
      set(619,0);
      set(620,0);
      set(621,0);
      set(622,0);
      set(623,0);
      set(624,0);
      break;
   case 1:
      set(617,1);
      set(618,0);
      set(619,0);
      set(620,0);
      set(621,0);
      set(622,0);
      set(623,0);
      set(624,0);
      break;
   case 2:
      set(617,0);
      set(618,1);
      set(619,0);
      set(620,0);
      set(621,0);
      set(622,0);
      set(623,0);
      set(624,0);
      break;
   case 3:
      set(617,1);
      set(618,1);
      set(619,1);
      set(620,1);
      set(621,1);
      set(622,1);
      set(623,1);
      set(624,1);
      break;
   case 4:
      set(617,0);
      set(618,1);
      set(619,1);
      set(620,1);
      set(621,1);
      set(622,1);
      set(623,1);
      set(624,1);
      break;
   case 5:
      set(617,get(168));
      set(618,get(169));
      set(619,get(170));
      set(620,get(171));
      set(621,get(172));
      set(622,get(173));
      set(623,get(174));
      set(624,get(175));
      break;
   }
   // adder (unnamed0200)
   uint32_t a200 = 0b00000000000000000;
   if (get(321)) a200 |= 0b01000000000000000;
   if (get(320)) a200 |= 0b00100000000000000;
   if (get(319)) a200 |= 0b00010000000000000;
   if (get(318)) a200 |= 0b00001000000000000;
   if (get(317)) a200 |= 0b00000100000000000;
   if (get(316)) a200 |= 0b00000010000000000;
   if (get(315)) a200 |= 0b00000001000000000;
   if (get(314)) a200 |= 0b00000000100000000;
   if (get(313)) a200 |= 0b00000000010000000;
   if (get(312)) a200 |= 0b00000000001000000;
   if (get(311)) a200 |= 0b00000000000100000;
   if (get(310)) a200 |= 0b00000000000010000;
   if (get(309)) a200 |= 0b00000000000001000;
   if (get(308)) a200 |= 0b00000000000000100;
   if (get(307)) a200 |= 0b00000000000000010;
   if (get(306)) a200 |= 0b00000000000000001;
   uint32_t b200 = 0b00000000000000000;
   if (get(624)) b200 |= 0b01000000000000000;
   if (get(624)) b200 |= 0b00100000000000000;
   if (get(624)) b200 |= 0b00010000000000000;
   if (get(624)) b200 |= 0b00001000000000000;
   if (get(624)) b200 |= 0b00000100000000000;
   if (get(624)) b200 |= 0b00000010000000000;
   if (get(624)) b200 |= 0b00000001000000000;
   if (get(624)) b200 |= 0b00000000100000000;
   if (get(624)) b200 |= 0b00000000010000000;
   if (get(623)) b200 |= 0b00000000001000000;
   if (get(622)) b200 |= 0b00000000000100000;
   if (get(621)) b200 |= 0b00000000000010000;
   if (get(620)) b200 |= 0b00000000000001000;
   if (get(619)) b200 |= 0b00000000000000100;
   if (get(618)) b200 |= 0b00000000000000010;
   if (get(617)) b200 |= 0b00000000000000001;
   uint32_t c200 = 0b0;
   auto sum200 = a200 + b200 + c200;
   set(641,(sum200 & 0b10000000000000000)?1:0);
   set(640,(sum200 & 0b01000000000000000)?1:0);
   set(639,(sum200 & 0b00100000000000000)?1:0);
   set(638,(sum200 & 0b00010000000000000)?1:0);
   set(637,(sum200 & 0b00001000000000000)?1:0);
   set(636,(sum200 & 0b00000100000000000)?1:0);
   set(635,(sum200 & 0b00000010000000000)?1:0);
   set(634,(sum200 & 0b00000001000000000)?1:0);
   set(633,(sum200 & 0b00000000100000000)?1:0);
   set(632,(sum200 & 0b00000000010000000)?1:0);
   set(631,(sum200 & 0b00000000001000000)?1:0);
   set(630,(sum200 & 0b00000000000100000)?1:0);
   set(629,(sum200 & 0b00000000000010000)?1:0);
   set(628,(sum200 & 0b00000000000001000)?1:0);
   set(627,(sum200 & 0b00000000000000100)?1:0);
   set(626,(sum200 & 0b00000000000000010)?1:0);
   set(625,(sum200 & 0b00000000000000001)?1:0);
   auto sign200 = 0b1000000000000000;
   auto overflow200 = (((a200&sign200)==(b200&sign200)) && ((a200&sign200)!=(sum200&sign200)))?1:0;
   set(642,overflow200);
   // mux (ADDROFF)
   uint32_t selector201 = 0b000;
   if (get(44)) selector201 |= 0b100;
   if (get(43)) selector201 |= 0b010;
   if (get(42)) selector201 |= 0b001;
   switch (selector201)
   {
   case 0:
   case 7:
      set(643,0);
      set(644,0);
      set(645,0);
      set(646,0);
      set(647,0);
      set(648,0);
      set(649,0);
      set(650,0);
      set(651,0);
      set(652,0);
      set(653,0);
      set(654,0);
      set(655,0);
      set(656,0);
      set(657,0);
      set(658,0);
      break;
   case 1:
      set(643,get(68));
      set(644,get(69));
      set(645,get(70));
      set(646,get(71));
      set(647,get(71));
      set(648,get(71));
      set(649,get(71));
      set(650,get(71));
      set(651,get(71));
      set(652,get(71));
      set(653,get(71));
      set(654,get(71));
      set(655,get(71));
      set(656,get(71));
      set(657,get(71));
      set(658,get(71));
      break;
   case 2:
      set(643,get(462));
      set(644,get(463));
      set(645,get(464));
      set(646,get(465));
      set(647,get(466));
      set(648,get(467));
      set(649,get(468));
      set(650,get(469));
      set(651,get(469));
      set(652,get(469));
      set(653,get(469));
      set(654,get(469));
      set(655,get(469));
      set(656,get(469));
      set(657,get(469));
      set(658,get(469));
      break;
   case 3:
      set(643,get(462));
      set(644,get(463));
      set(645,get(464));
      set(646,get(465));
      set(647,get(466));
      set(648,get(467));
      set(649,get(468));
      set(650,get(469));
      set(651,get(438));
      set(652,get(439));
      set(653,get(440));
      set(654,get(441));
      set(655,get(442));
      set(656,get(443));
      set(657,get(444));
      set(658,get(445));
      break;
   case 4:
      set(643,get(462));
      set(644,get(463));
      set(645,get(464));
      set(646,get(465));
      set(647,get(466));
      set(648,get(467));
      set(649,get(468));
      set(650,get(469));
      set(651,get(450));
      set(652,get(451));
      set(653,get(452));
      set(654,get(453));
      set(655,get(454));
      set(656,get(455));
      set(657,get(456));
      set(658,get(457));
      break;
   case 5:
      set(643,get(390));
      set(644,get(391));
      set(645,get(392));
      set(646,get(393));
      set(647,get(394));
      set(648,get(395));
      set(649,get(396));
      set(650,get(397));
      set(651,get(378));
      set(652,get(379));
      set(653,get(380));
      set(654,get(381));
      set(655,get(382));
      set(656,get(383));
      set(657,get(384));
      set(658,get(385));
      break;
   case 6:
      set(643,get(414));
      set(644,get(415));
      set(645,get(416));
      set(646,get(417));
      set(647,get(418));
      set(648,get(419));
      set(649,get(420));
      set(650,get(421));
      set(651,get(402));
      set(652,get(403));
      set(653,get(404));
      set(654,get(405));
      set(655,get(406));
      set(656,get(407));
      set(657,get(408));
      set(658,get(409));
      break;
   }
   // mux (BASEADDR)
   uint32_t selector202 = 0b000;
   if (get(38)) selector202 |= 0b100;
   if (get(37)) selector202 |= 0b010;
   if (get(36)) selector202 |= 0b001;
   switch (selector202)
   {
   case 0:
      set(659,get(342));
      set(660,get(343));
      set(661,get(344));
      set(662,get(345));
      set(663,get(346));
      set(664,get(347));
      set(665,get(348));
      set(666,get(349));
      set(667,get(328));
      set(668,get(329));
      set(669,get(330));
      set(670,get(331));
      set(671,get(332));
      set(672,get(333));
      set(673,get(334));
      set(674,get(335));
      break;
   case 1:
      set(659,get(366));
      set(660,get(367));
      set(661,get(368));
      set(662,get(369));
      set(663,get(370));
      set(664,get(371));
      set(665,get(372));
      set(666,get(373));
      set(667,get(354));
      set(668,get(355));
      set(669,get(356));
      set(670,get(357));
      set(671,get(358));
      set(672,get(359));
      set(673,get(360));
      set(674,get(361));
      break;
   case 2:
      set(659,get(390));
      set(660,get(391));
      set(661,get(392));
      set(662,get(393));
      set(663,get(394));
      set(664,get(395));
      set(665,get(396));
      set(666,get(397));
      set(667,get(378));
      set(668,get(379));
      set(669,get(380));
      set(670,get(381));
      set(671,get(382));
      set(672,get(383));
      set(673,get(384));
      set(674,get(385));
      break;
   case 3:
      set(659,get(414));
      set(660,get(415));
      set(661,get(416));
      set(662,get(417));
      set(663,get(418));
      set(664,get(419));
      set(665,get(420));
      set(666,get(421));
      set(667,get(402));
      set(668,get(403));
      set(669,get(404));
      set(670,get(405));
      set(671,get(406));
      set(672,get(407));
      set(673,get(408));
      set(674,get(409));
      break;
   case 4:
      set(659,get(462));
      set(660,get(463));
      set(661,get(464));
      set(662,get(465));
      set(663,get(466));
      set(664,get(467));
      set(665,get(468));
      set(666,get(469));
      set(667,get(438));
      set(668,get(439));
      set(669,get(440));
      set(670,get(441));
      set(671,get(442));
      set(672,get(443));
      set(673,get(444));
      set(674,get(445));
      break;
   case 5:
      set(659,get(462));
      set(660,get(463));
      set(661,get(464));
      set(662,get(465));
      set(663,get(466));
      set(664,get(467));
      set(665,get(468));
      set(666,get(469));
      set(667,get(450));
      set(668,get(451));
      set(669,get(452));
      set(670,get(453));
      set(671,get(454));
      set(672,get(455));
      set(673,get(456));
      set(674,get(457));
      break;
   case 6:
   case 7:
      set(659,0);
      set(660,0);
      set(661,0);
      set(662,0);
      set(663,0);
      set(664,0);
      set(665,0);
      set(666,0);
      set(667,0);
      set(668,0);
      set(669,0);
      set(670,0);
      set(671,0);
      set(672,0);
      set(673,0);
      set(674,0);
      break;
   }
   // adder (ADDADR)
   uint32_t a203 = 0b00000000000000000;
   if (get(674)) a203 |= 0b01000000000000000;
   if (get(673)) a203 |= 0b00100000000000000;
   if (get(672)) a203 |= 0b00010000000000000;
   if (get(671)) a203 |= 0b00001000000000000;
   if (get(670)) a203 |= 0b00000100000000000;
   if (get(669)) a203 |= 0b00000010000000000;
   if (get(668)) a203 |= 0b00000001000000000;
   if (get(667)) a203 |= 0b00000000100000000;
   if (get(666)) a203 |= 0b00000000010000000;
   if (get(665)) a203 |= 0b00000000001000000;
   if (get(664)) a203 |= 0b00000000000100000;
   if (get(663)) a203 |= 0b00000000000010000;
   if (get(662)) a203 |= 0b00000000000001000;
   if (get(661)) a203 |= 0b00000000000000100;
   if (get(660)) a203 |= 0b00000000000000010;
   if (get(659)) a203 |= 0b00000000000000001;
   uint32_t b203 = 0b00000000000000000;
   if (get(658)) b203 |= 0b01000000000000000;
   if (get(657)) b203 |= 0b00100000000000000;
   if (get(656)) b203 |= 0b00010000000000000;
   if (get(655)) b203 |= 0b00001000000000000;
   if (get(654)) b203 |= 0b00000100000000000;
   if (get(653)) b203 |= 0b00000010000000000;
   if (get(652)) b203 |= 0b00000001000000000;
   if (get(651)) b203 |= 0b00000000100000000;
   if (get(650)) b203 |= 0b00000000010000000;
   if (get(649)) b203 |= 0b00000000001000000;
   if (get(648)) b203 |= 0b00000000000100000;
   if (get(647)) b203 |= 0b00000000000010000;
   if (get(646)) b203 |= 0b00000000000001000;
   if (get(645)) b203 |= 0b00000000000000100;
   if (get(644)) b203 |= 0b00000000000000010;
   if (get(643)) b203 |= 0b00000000000000001;
   uint32_t c203 = 0b0;
   auto sum203 = a203 + b203 + c203;
   set(691,(sum203 & 0b10000000000000000)?1:0);
   set(690,(sum203 & 0b01000000000000000)?1:0);
   set(689,(sum203 & 0b00100000000000000)?1:0);
   set(688,(sum203 & 0b00010000000000000)?1:0);
   set(687,(sum203 & 0b00001000000000000)?1:0);
   set(686,(sum203 & 0b00000100000000000)?1:0);
   set(685,(sum203 & 0b00000010000000000)?1:0);
   set(684,(sum203 & 0b00000001000000000)?1:0);
   set(683,(sum203 & 0b00000000100000000)?1:0);
   set(682,(sum203 & 0b00000000010000000)?1:0);
   set(681,(sum203 & 0b00000000001000000)?1:0);
   set(680,(sum203 & 0b00000000000100000)?1:0);
   set(679,(sum203 & 0b00000000000010000)?1:0);
   set(678,(sum203 & 0b00000000000001000)?1:0);
   set(677,(sum203 & 0b00000000000000100)?1:0);
   set(676,(sum203 & 0b00000000000000010)?1:0);
   set(675,(sum203 & 0b00000000000000001)?1:0);
   auto sign203 = 0b1000000000000000;
   auto overflow203 = (((a203&sign203)==(b203&sign203)) && ((a203&sign203)!=(sum203&sign203)))?1:0;
   set(692,overflow203);
   // driver (ADDR)
   if (get(709))
   {
      set(708,get(690));
      set(707,get(689));
      set(706,get(688));
      set(705,get(687));
      set(704,get(686));
      set(703,get(685));
      set(702,get(684));
      set(701,get(683));
      set(700,get(682));
      set(699,get(681));
      set(698,get(680));
      set(697,get(679));
      set(696,get(678));
      set(695,get(677));
      set(694,get(676));
      set(693,get(675));
   }
   else
   {
      set(708,0);
      set(707,0);
      set(706,0);
      set(705,0);
      set(704,0);
      set(703,0);
      set(702,0);
      set(701,0);
      set(700,0);
      set(699,0);
      set(698,0);
      set(697,0);
      set(696,0);
      set(695,0);
      set(694,0);
      set(693,0);
   }
   // or (unnamed0205)
   set(709,(get(34)|get(35)));
   // memory (RAM)
   uint32_t address206 = 0b0000000000000000;
   if (get(708)) address206 |= 0b1000000000000000;
   if (get(707)) address206 |= 0b0100000000000000;
   if (get(706)) address206 |= 0b0010000000000000;
   if (get(705)) address206 |= 0b0001000000000000;
   if (get(704)) address206 |= 0b0000100000000000;
   if (get(703)) address206 |= 0b0000010000000000;
   if (get(702)) address206 |= 0b0000001000000000;
   if (get(701)) address206 |= 0b0000000100000000;
   if (get(700)) address206 |= 0b0000000010000000;
   if (get(699)) address206 |= 0b0000000001000000;
   if (get(698)) address206 |= 0b0000000000100000;
   if (get(697)) address206 |= 0b0000000000010000;
   if (get(696)) address206 |= 0b0000000000001000;
   if (get(695)) address206 |= 0b0000000000000100;
   if (get(694)) address206 |= 0b0000000000000010;
   if (get(693)) address206 |= 0b0000000000000001;
   address206 *= 1;
   uint64_t word206 = 0;
   if (((1-get(719))&get(718)))
   {
      set(717,mem206[address206] & 0b10000000);
      set(716,mem206[address206] & 0b01000000);
      set(715,mem206[address206] & 0b00100000);
      set(714,mem206[address206] & 0b00010000);
      set(713,mem206[address206] & 0b00001000);
      set(712,mem206[address206] & 0b00000100);
      set(711,mem206[address206] & 0b00000010);
      set(710,mem206[address206++] & 0b00000001);
   }
   else
   {
      set(717,0);
      set(716,0);
      set(715,0);
      set(714,0);
      set(713,0);
      set(712,0);
      set(711,0);
      set(710,0);
   }
   if ((1-get(718)))
   {
      uint8_t word;
      word = 0;
      if (get(175)) word |= 0b10000000;
      if (get(174)) word |= 0b01000000;
      if (get(173)) word |= 0b00100000;
      if (get(172)) word |= 0b00010000;
      if (get(171)) word |= 0b00001000;
      if (get(170)) word |= 0b00000100;
      if (get(169)) word |= 0b00000010;
      if (get(168)) word |= 0b00000001;
      mem206[address206++] = word;
   }
   // not (unnamed0207)
   set(718,(1-get(35)));
   // not (unnamed0208)
   set(719,(1-get(34)));
   if (isrising(3))
   {
      // reset (RESET)
      static int countdown1 = 5;
      if (countdown1 > 0)
         countdown1--;
      set(4, countdown1 == 0);
   }
   if (isrising(122))
   {
      // clockedlatch (unnamed0015)
      set(104,get(134));
      set(103,get(133));
      set(102,get(132));
      set(101,get(131));
      set(100,get(130));
      set(99,get(129));
      set(98,get(128));
      set(97,get(127));
      set(96,get(126));
      set(95,get(125));
      // clockedlatch (CYCLES)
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
      set(194,get(228));
      set(193,get(227));
      set(192,get(226));
   }
   if (isrising(327))
   {
      // clockedlatch (PCH)
      set(335,get(249));
      set(334,get(248));
      set(333,get(247));
      set(332,get(246));
      set(331,get(245));
      set(330,get(244));
      set(329,get(243));
      set(328,get(242));
   }
   if (isrising(341))
   {
      // clockedlatch (PCL)
      set(349,get(257));
      set(348,get(256));
      set(347,get(255));
      set(346,get(254));
      set(345,get(253));
      set(344,get(252));
      set(343,get(251));
      set(342,get(250));
   }
   if (isrising(353))
   {
      // clockedlatch (SPH)
      set(361,get(265));
      set(360,get(264));
      set(359,get(263));
      set(358,get(262));
      set(357,get(261));
      set(356,get(260));
      set(355,get(259));
      set(354,get(258));
   }
   if (isrising(365))
   {
      // clockedlatch (SPL)
      set(373,get(273));
      set(372,get(272));
      set(371,get(271));
      set(370,get(270));
      set(369,get(269));
      set(368,get(268));
      set(367,get(267));
      set(366,get(266));
   }
   if (isrising(377))
   {
      // clockedlatch (XH)
      set(385,get(281));
      set(384,get(280));
      set(383,get(279));
      set(382,get(278));
      set(381,get(277));
      set(380,get(276));
      set(379,get(275));
      set(378,get(274));
   }
   if (isrising(389))
   {
      // clockedlatch (XL)
      set(397,get(289));
      set(396,get(288));
      set(395,get(287));
      set(394,get(286));
      set(393,get(285));
      set(392,get(284));
      set(391,get(283));
      set(390,get(282));
   }
   if (isrising(401))
   {
      // clockedlatch (YH)
      set(409,get(281));
      set(408,get(280));
      set(407,get(279));
      set(406,get(278));
      set(405,get(277));
      set(404,get(276));
      set(403,get(275));
      set(402,get(274));
   }
   if (isrising(413))
   {
      // clockedlatch (YL)
      set(421,get(289));
      set(420,get(288));
      set(419,get(287));
      set(418,get(286));
      set(417,get(285));
      set(416,get(284));
      set(415,get(283));
      set(414,get(282));
   }
   if (isrising(425))
   {
      // clockedlatch (A)
      set(433,get(305));
      set(432,get(304));
      set(431,get(303));
      set(430,get(302));
      set(429,get(301));
      set(428,get(300));
      set(427,get(299));
      set(426,get(298));
   }
   if (isrising(437))
   {
      // clockedlatch (TH1)
      set(445,get(297));
      set(444,get(296));
      set(443,get(295));
      set(442,get(294));
      set(441,get(293));
      set(440,get(292));
      set(439,get(291));
      set(438,get(290));
   }
   if (isrising(449))
   {
      // clockedlatch (TH2)
      set(457,get(249));
      set(456,get(248));
      set(455,get(247));
      set(454,get(246));
      set(453,get(245));
      set(452,get(244));
      set(451,get(243));
      set(450,get(242));
   }
   if (isrising(461))
   {
      // clockedlatch (TL)
      set(469,get(305));
      set(468,get(304));
      set(467,get(303));
      set(466,get(302));
      set(465,get(301));
      set(464,get(300));
      set(463,get(299));
      set(462,get(298));
   }
   if (isrising(562))
   {
      // dff (E)
      set(563,get(558));
      set(564,(1-get(558)));
   }
   if (isrising(571))
   {
      // dff (N)
      set(572,get(565));
      set(573,(1-get(565)));
   }
   if (isrising(577))
   {
      // dff (C)
      set(578,get(566));
      set(579,(1-get(566)));
   }
   if (isrising(583))
   {
      // dff (V)
      set(584,get(567));
      set(585,(1-get(567)));
   }
   if (isrising(596))
   {
      // dff (Z)
      set(597,get(592));
      set(598,(1-get(592)));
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
      0x40,0x00,0x44,0x00,0x48,0x00,0x4C,0x00,0x50,0x00,0x53,0x00,0x59,0x00,0x5F,0x00,
      0x65,0x00,0x67,0x00,0x69,0x00,0x6B,0x00,0x6D,0x00,0x6F,0x00,0x10,0x00,0x10,0x00,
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
      0x71,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,
      0x75,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x79,0x00,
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
      0x7D,0x00,0x10,0x00,0x7E,0x00,0x10,0x00,0x7F,0x00,0x10,0x00,0x81,0x00,0x82,0x00,
      0x80,0x00,0x83,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x84,0x00,0x88,0x00,
      0x8B,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x8E,0x00,0x10,0x00,0x10,0x00,
      0x93,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,
      0x98,0x00,0x9B,0x00,0x10,0x00,0x10,0x00,0x9E,0x00,0xA1,0x00,0x10,0x00,0x10,0x00,
      0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10
   };
   memcpy(mem13 + 1, delta13_1, 511);
   // memory (UCODESTORE) init
   static const uint8_t delta14_1[] = {
      0x07,0x80,0x00,0x16,0x00,0x40,0x00,0x0F,0x8F,0x88,0x38,0x14,0x01,0x49,0x19,0x00,
      0x00,0x10,0x3C,0x00,0x00,0x09,0x19,0x00,0x00,0x1C
   };
   memcpy(mem14 + 1, delta14_1, 26);
   mem14[31] = 0x21;
   static const uint8_t delta14_64[] = {
      0x08,0x00,0x60,0x3C,0x13,0x00,0x01,0x66,0x00,0x00,0x60,0x3C,0x03,0x00,0x01,0x66,
      0x00,0x00,0x60,0x3C,0x01,0x00,0x01,0x66,0x00,0x00,0x08,0x30,0x00,0x00,0x09,0x19,
      0x00,0x00,0x10,0x34,0x00,0x00,0x09,0x19,0x00,0x00,0x1C
   };
   memcpy(mem14 + 64, delta14_64, 43);
   mem14[111] = 0x21;
   static const uint8_t delta14_128[] = {
      0x08,0x00,0x60,0x3C,0x13,0x00,0x01,0x66,0x00,0x00,0x60,0x3C,0x03,0x00,0x01,0x66,
      0x00,0x00,0x60,0x3C,0x01,0x00,0x01,0x66,0x00,0x00,0x08,0x28,0x00,0x00,0x09,0x19,
      0x00,0x00,0x10,0x2C,0x00,0x00,0x09,0x19,0x00,0x00,0x1C
   };
   memcpy(mem14 + 128, delta14_128, 43);
   static const uint8_t delta14_175[] = {
      0x21,0x00,0x00,0x1C
   };
   memcpy(mem14 + 175, delta14_175, 4);
   static const uint8_t delta14_183[] = {
      0x21,0x01,0x88,0x18,0x00,0x00,0x10,0x80,0x21,0x00,0x00,0x1C
   };
   memcpy(mem14 + 183, delta14_183, 12);
   static const uint8_t delta14_199[] = {
      0x21,0x00,0x00,0x98,0x00,0x00,0x00,0x20,0x21,0x00,0x01,0x18,0x00,0x00,0x00,0x20,
      0x21,0x01,0x00,0x1C,0x02,0x00,0x00,0x00,0x21,0x00,0x02,0x18,0x00,0x00,0x00,0x20,
      0x21,0x00,0x04,0x18,0x00,0x00,0x00,0x20,0x21,0x01,0x00,0x1C,0x03,0x00,0x00,0x00,
      0x21,0x00,0x01,0x80
   };
   memcpy(mem14 + 199, delta14_199, 52);
   static const uint8_t delta14_255[] = {
      0x04,0x01,0x00,0x1C,0x02,0x00,0x00,0x00,0x21,0x00,0x00,0x38,0x00,0x00,0x00,0x10,
      0x21,0x00,0x00,0x58,0x00,0x00,0x00,0x10,0x21,0x00,0x00,0x1C
   };
   memcpy(mem14 + 255, delta14_255, 28);
   static const uint8_t delta14_287[] = {
      0x21,0x00,0x00,0x60
   };
   memcpy(mem14 + 287, delta14_287, 4);
   static const uint8_t delta14_295[] = {
      0x08,0x00,0x00,0x1C
   };
   memcpy(mem14 + 295, delta14_295, 4);
   static const uint8_t delta14_303[] = {
      0x21,0x00,0x00,0x60,0x3C,0x11,0x00,0x01,0x66,0x00,0x00,0x1C
   };
   memcpy(mem14 + 303, delta14_303, 12);
   static const uint8_t delta14_319[] = {
      0x21,0x00,0x00,0x60,0x3C,0x13,0x00,0x01,0x66,0x00,0x00,0x1C
   };
   memcpy(mem14 + 319, delta14_319, 12);
   static const uint8_t delta14_335[] = {
      0x21,0x00,0x00,0x60,0x3C,0x11,0x00,0x01,0x66,0x00,0x00,0x60,0x3C,0x09,0x00,0x01,
      0x66,0x00,0x00,0x60,0x3C,0x0B,0x00,0x01,0x66,0x00,0x00,0x60,0x3C,0x0D,0x00,0x01,
      0x66,0x00,0x00,0x60,0x3C,0x0F,0x00,0x01,0x66,0x00,0x00,0x60,0x3C,0x13,0x00,0x01,
      0x66,0x00,0x00,0x60,0x3C,0x01,0x00,0x01,0x66,0x00,0x00,0x60,0x3C,0x03,0x00,0x01,
      0x66,0x00,0x00,0x1C
   };
   memcpy(mem14 + 335, delta14_335, 68);
   static const uint8_t delta14_407[] = {
      0x21,0x01,0x88,0x60,0x00,0x00,0x10,0x80,0x25,0x00,0x00,0x1C
   };
   memcpy(mem14 + 407, delta14_407, 12);
   static const uint8_t delta14_423[] = {
      0x21,0x0F,0x80,0x60,0x01,0xA0,0x00,0x00,0x25,0x00,0x00,0x1C
   };
   memcpy(mem14 + 423, delta14_423, 12);
   static const uint8_t delta14_439[] = {
      0x21,0x00,0x00,0x70,0x00,0x00,0x00,0x08,0x25,0x00,0x00,0x68,0x00,0x00,0x00,0x08,
      0x25,0x0F,0x80,0x60,0x01,0xA0,0x00,0x00,0x25,0x00,0x04,0x60,0x00,0x00,0x00,0x20,
      0x25,0x00,0x02,0x60,0x00,0x00,0x00,0x20,0x25,0x00,0x01,0x60,0x00,0x00,0x00,0x20,
      0x25,0x00,0x00,0xE0,0x00,0x00,0x00,0x20,0x25,0x00,0x08,0x60,0x00,0x00,0x10,0x80,
      0x25,0x00,0x00,0x1C
   };
   memcpy(mem14 + 439, delta14_439, 68);
   static const uint8_t delta14_511[] = {
      0x21,0x00,0x10,0x18,0x00,0x00,0x00,0x80,0x21,0x00,0x40,0x18,0x00,0x00,0x00,0x80,
      0x21,0x01,0x88,0x00,0x00,0x00,0x11,0x00,0x11,0x00,0x00,0x1C
   };
   memcpy(mem14 + 511, delta14_511, 28);
   static const uint8_t delta14_543[] = {
      0x21,0x00,0x10,0x00,0x00,0x14,0x01,0x00,0x00,0x00,0x40,0x18,0x00,0x00,0x00,0x80,
      0x21,0x01,0x88,0x00,0x00,0x00,0x11,0x03,0x05,0x00,0x00,0x1C
   };
   memcpy(mem14 + 543, delta14_543, 28);
   static const uint8_t delta14_575[] = {
      0x21,0x00,0x10,0x18,0x00,0x00,0x00,0x80,0x21,0x00,0x40,0x18,0x00,0x00,0x00,0x80,
      0x21,0x01,0x88,0x00,0x00,0x00,0x11,0x05,0x11,0x00,0x00,0x1C
   };
   memcpy(mem14 + 575, delta14_575, 28);
   static const uint8_t delta14_607[] = {
      0x21,0x00,0x10,0x18,0x00,0x00,0x00,0x80,0x21,0x00,0x40,0x18,0x00,0x00,0x00,0x80,
      0x21,0x01,0x88,0x00,0x00,0x00,0x11,0x06,0x11,0x00,0x00,0x1C
   };
   memcpy(mem14 + 607, delta14_607, 28);
   static const uint8_t delta14_639[] = {
      0x21,0x00,0x40,0x18,0x00,0x00,0x00,0x80,0x21,0x01,0x88,0x00,0x00,0x00,0x11,0x02,
      0x01,0x00,0x00,0x1C
   };
   memcpy(mem14 + 639, delta14_639, 20);
   static const uint8_t delta14_663[] = {
      0x21,0x00,0x10,0x18,0x00,0x00,0x00,0x80,0x21,0x00,0x40,0x18,0x00,0x00,0x00,0x80,
      0x21,0x00,0x70
   };
   memcpy(mem14 + 663, delta14_663, 19);
   static const uint8_t delta14_686[] = {
      0x08,0x31,0x00,0x40
   };
   memcpy(mem14 + 686, delta14_686, 4);
   static const uint8_t delta14_694[] = {
      0x80,0x11,0x01,0x88,0x00,0x00,0x00,0x11,0x00,0x15,0x00,0x00,0x1C
   };
   memcpy(mem14 + 694, delta14_694, 13);
   static const uint8_t delta14_711[] = {
      0x21,0x00,0x10,0x18,0x00,0x00,0x00,0x80,0x21,0x00,0x40,0x18,0x00,0x00,0x00,0x80,
      0x21,0x00,0x70
   };
   memcpy(mem14 + 711, delta14_711, 19);
   static const uint8_t delta14_734[] = {
      0x0D,0x31,0x00,0x40
   };
   memcpy(mem14 + 734, delta14_734, 4);
   static const uint8_t delta14_742[] = {
      0x85,0x11,0x01,0x88,0x00,0x00,0x00,0x11,0x00,0x15,0x00,0x00,0x1C
   };
   memcpy(mem14 + 742, delta14_742, 13);
   static const uint8_t delta14_759[] = {
      0x21,0x00,0x10,0x18,0x00,0x00,0x00,0x80,0x21,0x00,0x40,0x18,0x00,0x00,0x00,0x80,
      0x21,0x00,0x70
   };
   memcpy(mem14 + 759, delta14_759, 19);
   static const uint8_t delta14_782[] = {
      0x0E,0x31,0x00,0x40
   };
   memcpy(mem14 + 782, delta14_782, 4);
   static const uint8_t delta14_790[] = {
      0x86,0x11,0x01,0x88,0x00,0x00,0x00,0x11,0x00,0x15,0x00,0x00,0x1C
   };
   memcpy(mem14 + 790, delta14_790, 13);
   static const uint8_t delta14_807[] = {
      0x21,0x01,0x88,0x00,0x00,0x00,0x11,0x00,0x09,0x00,0x00,0x1C
   };
   memcpy(mem14 + 807, delta14_807, 12);
   static const uint8_t delta14_823[] = {
      0x21,0x01,0x88,0x00,0x00,0x00,0x11,0x00,0x0D,0x00,0x00,0x1C
   };
   memcpy(mem14 + 823, delta14_823, 12);
   static const uint8_t delta14_839[] = {
      0x21,0x01,0x89,0x80,0x00,0x00,0x11,0x00,0x29,0x00,0x00,0x1C
   };
   memcpy(mem14 + 839, delta14_839, 12);
   static const uint8_t delta14_855[] = {
      0x21,0x01,0x8E,0x00,0x00,0x00,0x11,0x00,0x2D,0x00,0x00,0x1C
   };
   memcpy(mem14 + 855, delta14_855, 12);
   static const uint8_t delta14_871[] = {
      0x21,0x01,0x89,0x80,0x3C,0x00,0x11,0x01,0x69,0x00,0x00,0x1C
   };
   memcpy(mem14 + 871, delta14_871, 12);
   static const uint8_t delta14_887[] = {
      0x21,0x01,0x8E,0x00,0x3C,0x00,0x11,0x01,0x6D,0x00,0x00,0x1C
   };
   memcpy(mem14 + 887, delta14_887, 12);
   static const uint8_t delta14_903[] = {
      0x21,0x00,0x10,0x18,0x00,0x00,0x00,0x80,0x21,0x00,0x40,0x18,0x00,0x00,0x00,0x80,
      0x21,0x00,0x01,0x80,0x00,0x00,0x02,0x03,0x08,0x01,0x00,0x1C,0x02,0x00,0x00,0x00,
      0x21,0x00,0x10,0x18,0x00,0x00,0x00,0x80,0x21,0x00,0x40,0x18,0x00,0x00,0x00,0x80,
      0x21,0x00,0x06,0x00,0x00,0x00,0x02,0x03,0x0C,0x01,0x00,0x1C,0x03,0x00,0x00,0x00,
      0x21,0x00,0x50
   };
   memcpy(mem14 + 903, delta14_903, 67);
   static const uint8_t delta14_975[] = {
      0x0C,0x00,0x06
   };
   memcpy(mem14 + 975, delta14_975, 3);
   static const uint8_t delta14_983[] = {
      0x08,0x00,0x01,0x80
   };
   memcpy(mem14 + 983, delta14_983, 4);
   static const uint8_t delta14_991[] = {
      0x10,0x00,0x00,0x1C
   };
   memcpy(mem14 + 991, delta14_991, 4);
   static const uint8_t delta14_999[] = {
      0x21,0x03,0x88,0x1C,0x00,0x10,0x89,0x00,0x21,0x03,0x88,0x1C,0x00,0x10,0x99,0x00,
      0x21,0x03,0x88,0x1C,0x00,0x10,0x9D,0x00,0x21,0x08,0x00,0x1C,0x00,0x40,0x00,0x00,
      0x21,0x02,0x00,0x1C,0x00,0x16,0x80,0x00,0x21,0x02,0x00,0x1C,0x00,0x14,0x80,0x00,
      0x21,0x08,0x00,0x1C
   };
   memcpy(mem14 + 999, delta14_999, 52);
   static const uint8_t delta14_1055[] = {
      0x21,0x00,0x00,0x68,0x00,0x00,0x00,0x08,0x25,0x00,0x00,0x70,0x00,0x00,0x00,0x08,
      0x25,0x0F,0x80,0x60,0x01,0xA0,0x00,0x00,0x25,0x00,0x00,0x1C
   };
   memcpy(mem14 + 1055, delta14_1055, 28);
   static const uint8_t delta14_1087[] = {
      0x21,0x00,0x00,0x68,0x00,0x00,0x00,0x08,0x25,0x00,0x00,0x70,0x00,0x00,0x00,0x08,
      0x25,0x00,0x00,0x1C
   };
   memcpy(mem14 + 1087, delta14_1087, 20);
   static const uint8_t delta14_1111[] = {
      0x21,0x00,0x50,0x08,0x00,0x00,0x00,0x08,0x21,0x00,0x50,0x10,0x00,0x00,0x00,0x08,
      0x31,0x00,0x00,0x1C
   };
   memcpy(mem14 + 1111, delta14_1111, 20);
   static const uint8_t delta14_1135[] = {
      0x21,0x00,0x10,0x18,0x00,0x00,0x00,0x80,0x21,0x00,0x40,0x18,0x00,0x00,0x00,0x80,
      0x21,0x00,0x00,0x08,0x00,0x00,0x00,0x08,0x31,0x00,0x00,0x10,0x00,0x00,0x00,0x08,
      0x31,0x00,0x00,0x1C
   };
   memcpy(mem14 + 1135, delta14_1135, 36);
   static const uint8_t delta14_1175[] = {
      0x21,0x00,0x10,0x18,0x00,0x00,0x00,0x80,0x21,0x00,0x40,0x18,0x00,0x00,0x00,0x80,
      0x21,0x00,0x00,0x60,0x3C,0x03,0x00,0x01,0x66,0x00,0x00,0x60,0x3C,0x01,0x00,0x01,
      0x66,0x00,0x00,0x1C
   };
   memcpy(mem14 + 1175, delta14_1175, 36);
   static const uint8_t delta14_1215[] = {
      0x31,0x00,0x40,0x18,0x48,0x00,0x00,0x80,0x21,0x00,0x00,0x1C
   };
   memcpy(mem14 + 1215, delta14_1215, 12);
   static const uint8_t delta14_1231[] = {
      0x21,0x00,0x00,0x1C,0x00,0x00,0x02,0x02,0x21,0x00,0x40,0x18,0x88,0x00,0x00,0x80,
      0x21,0x00,0x00,0x1C
   };
   memcpy(mem14 + 1231, delta14_1231, 20);
   static const uint8_t delta14_1255[] = {
      0x21,0x00,0x00,0x1C,0x00,0x00,0x02,0x02,0x21,0x00,0x40,0x19,0x48,0x00,0x00,0x80,
      0x21,0x00,0x00,0x1C
   };
   memcpy(mem14 + 1255, delta14_1255, 20);
   static const uint8_t delta14_1279[] = {
      0x21,0x00,0x00,0x1C,0x00,0x00,0x02,0x02,0x21,0x00,0x40,0x19,0x88,0x00,0x00,0x80,
      0x21,0x00,0x00,0x1C
   };
   memcpy(mem14 + 1279, delta14_1279, 20);
   static const uint8_t delta14_1303[] = {
      0x21,0x00,0x00,0x1C,0x00,0x00,0x02,0x02,0x21
   };
   memcpy(mem14 + 1303, delta14_1303, 9);
   // memory (RAM) init
   static const uint8_t delta206_4101[] = {
      0x02,0x00,0x00,0x1C
   };
   memcpy(mem206 + 4101, delta206_4101, 4);
   static const uint8_t delta206_4160[] = {
      0x10,0x50,0x10,0x51,0x10,0x52,0x10,0x53,0x10,0x54,0x10,0x55
   };
   memcpy(mem206 + 4160, delta206_4160, 12);
   static const uint8_t delta206_4177[] = {
      0x01,0x02,0x03,0x04,0x05,0x06,0x07,0x08
   };
   memcpy(mem206 + 4177, delta206_4177, 8);
   static const uint8_t delta206_4352[] = {
      0x01,0x55,0xDE
   };
   memcpy(mem206 + 4352, delta206_4352, 3);
   static const uint8_t delta206_4608[] = {
      0x81,0x00,0xDE
   };
   memcpy(mem206 + 4608, delta206_4608, 3);
   static const uint8_t delta206_65530[] = {
      0x12,0x00,0x11,0x00,0x10,0x05
   };
   memcpy(mem206 + 65530, delta206_65530, 6);
}

int ds_get_busrd()
{
   return get(34);
}

int ds_get_buswr()
{
   return get(35);
}

int ds_get_clk()
{
   return get(3);
}

int ds_get_irq()
{
   return get(123);
}

int ds_get_load()
{
   return get(76);
}

int ds_get_reset()
{
   return get(121);
}

uint32_t ds_get_A()
{
   uint32_t v = 0b00000000;
   if (get(433)) v |= 0b10000000;
   if (get(432)) v |= 0b01000000;
   if (get(431)) v |= 0b00100000;
   if (get(430)) v |= 0b00010000;
   if (get(429)) v |= 0b00001000;
   if (get(428)) v |= 0b00000100;
   if (get(427)) v |= 0b00000010;
   if (get(426)) v |= 0b00000001;
   return v;
}

uint32_t ds_get_PC()
{
   uint32_t v = 0b0000000000000000;
   if (get(335)) v |= 0b1000000000000000;
   if (get(334)) v |= 0b0100000000000000;
   if (get(333)) v |= 0b0010000000000000;
   if (get(332)) v |= 0b0001000000000000;
   if (get(331)) v |= 0b0000100000000000;
   if (get(330)) v |= 0b0000010000000000;
   if (get(329)) v |= 0b0000001000000000;
   if (get(328)) v |= 0b0000000100000000;
   if (get(349)) v |= 0b0000000010000000;
   if (get(348)) v |= 0b0000000001000000;
   if (get(347)) v |= 0b0000000000100000;
   if (get(346)) v |= 0b0000000000010000;
   if (get(345)) v |= 0b0000000000001000;
   if (get(344)) v |= 0b0000000000000100;
   if (get(343)) v |= 0b0000000000000010;
   if (get(342)) v |= 0b0000000000000001;
   return v;
}

uint32_t ds_get_SP()
{
   uint32_t v = 0b0000000000000000;
   if (get(361)) v |= 0b1000000000000000;
   if (get(360)) v |= 0b0100000000000000;
   if (get(359)) v |= 0b0010000000000000;
   if (get(358)) v |= 0b0001000000000000;
   if (get(357)) v |= 0b0000100000000000;
   if (get(356)) v |= 0b0000010000000000;
   if (get(355)) v |= 0b0000001000000000;
   if (get(354)) v |= 0b0000000100000000;
   if (get(373)) v |= 0b0000000010000000;
   if (get(372)) v |= 0b0000000001000000;
   if (get(371)) v |= 0b0000000000100000;
   if (get(370)) v |= 0b0000000000010000;
   if (get(369)) v |= 0b0000000000001000;
   if (get(368)) v |= 0b0000000000000100;
   if (get(367)) v |= 0b0000000000000010;
   if (get(366)) v |= 0b0000000000000001;
   return v;
}

uint32_t ds_get_T1()
{
   uint32_t v = 0b0000000000000000;
   if (get(445)) v |= 0b1000000000000000;
   if (get(444)) v |= 0b0100000000000000;
   if (get(443)) v |= 0b0010000000000000;
   if (get(442)) v |= 0b0001000000000000;
   if (get(441)) v |= 0b0000100000000000;
   if (get(440)) v |= 0b0000010000000000;
   if (get(439)) v |= 0b0000001000000000;
   if (get(438)) v |= 0b0000000100000000;
   if (get(469)) v |= 0b0000000010000000;
   if (get(468)) v |= 0b0000000001000000;
   if (get(467)) v |= 0b0000000000100000;
   if (get(466)) v |= 0b0000000000010000;
   if (get(465)) v |= 0b0000000000001000;
   if (get(464)) v |= 0b0000000000000100;
   if (get(463)) v |= 0b0000000000000010;
   if (get(462)) v |= 0b0000000000000001;
   return v;
}

uint32_t ds_get_T2()
{
   uint32_t v = 0b0000000000000000;
   if (get(457)) v |= 0b1000000000000000;
   if (get(456)) v |= 0b0100000000000000;
   if (get(455)) v |= 0b0010000000000000;
   if (get(454)) v |= 0b0001000000000000;
   if (get(453)) v |= 0b0000100000000000;
   if (get(452)) v |= 0b0000010000000000;
   if (get(451)) v |= 0b0000001000000000;
   if (get(450)) v |= 0b0000000100000000;
   if (get(469)) v |= 0b0000000010000000;
   if (get(468)) v |= 0b0000000001000000;
   if (get(467)) v |= 0b0000000000100000;
   if (get(466)) v |= 0b0000000000010000;
   if (get(465)) v |= 0b0000000000001000;
   if (get(464)) v |= 0b0000000000000100;
   if (get(463)) v |= 0b0000000000000010;
   if (get(462)) v |= 0b0000000000000001;
   return v;
}

uint32_t ds_get_X()
{
   uint32_t v = 0b0000000000000000;
   if (get(409)) v |= 0b1000000000000000;
   if (get(408)) v |= 0b0100000000000000;
   if (get(407)) v |= 0b0010000000000000;
   if (get(406)) v |= 0b0001000000000000;
   if (get(405)) v |= 0b0000100000000000;
   if (get(404)) v |= 0b0000010000000000;
   if (get(403)) v |= 0b0000001000000000;
   if (get(402)) v |= 0b0000000100000000;
   if (get(421)) v |= 0b0000000010000000;
   if (get(420)) v |= 0b0000000001000000;
   if (get(419)) v |= 0b0000000000100000;
   if (get(418)) v |= 0b0000000000010000;
   if (get(417)) v |= 0b0000000000001000;
   if (get(416)) v |= 0b0000000000000100;
   if (get(415)) v |= 0b0000000000000010;
   if (get(414)) v |= 0b0000000000000001;
   return v;
}

uint32_t ds_get_Y()
{
   uint32_t v = 0b0000000000000000;
   if (get(385)) v |= 0b1000000000000000;
   if (get(384)) v |= 0b0100000000000000;
   if (get(383)) v |= 0b0010000000000000;
   if (get(382)) v |= 0b0001000000000000;
   if (get(381)) v |= 0b0000100000000000;
   if (get(380)) v |= 0b0000010000000000;
   if (get(379)) v |= 0b0000001000000000;
   if (get(378)) v |= 0b0000000100000000;
   if (get(397)) v |= 0b0000000010000000;
   if (get(396)) v |= 0b0000000001000000;
   if (get(395)) v |= 0b0000000000100000;
   if (get(394)) v |= 0b0000000000010000;
   if (get(393)) v |= 0b0000000000001000;
   if (get(392)) v |= 0b0000000000000100;
   if (get(391)) v |= 0b0000000000000010;
   if (get(390)) v |= 0b0000000000000001;
   return v;
}

uint32_t ds_get_busaddr()
{
   uint32_t v = 0b0000000000000000;
   if (get(708)) v |= 0b1000000000000000;
   if (get(707)) v |= 0b0100000000000000;
   if (get(706)) v |= 0b0010000000000000;
   if (get(705)) v |= 0b0001000000000000;
   if (get(704)) v |= 0b0000100000000000;
   if (get(703)) v |= 0b0000010000000000;
   if (get(702)) v |= 0b0000001000000000;
   if (get(701)) v |= 0b0000000100000000;
   if (get(700)) v |= 0b0000000010000000;
   if (get(699)) v |= 0b0000000001000000;
   if (get(698)) v |= 0b0000000000100000;
   if (get(697)) v |= 0b0000000000010000;
   if (get(696)) v |= 0b0000000000001000;
   if (get(695)) v |= 0b0000000000000100;
   if (get(694)) v |= 0b0000000000000010;
   if (get(693)) v |= 0b0000000000000001;
   return v;
}

uint32_t ds_get_busdata()
{
   uint32_t v = 0b00000000;
   if (get(175)) v |= 0b10000000;
   if (get(174)) v |= 0b01000000;
   if (get(173)) v |= 0b00100000;
   if (get(172)) v |= 0b00010000;
   if (get(171)) v |= 0b00001000;
   if (get(170)) v |= 0b00000100;
   if (get(169)) v |= 0b00000010;
   if (get(168)) v |= 0b00000001;
   return v;
}

uint32_t ds_get_cycles()
{
   uint32_t v = 0b0000000000000000;
   if (get(207)) v |= 0b1000000000000000;
   if (get(206)) v |= 0b0100000000000000;
   if (get(205)) v |= 0b0010000000000000;
   if (get(204)) v |= 0b0001000000000000;
   if (get(203)) v |= 0b0000100000000000;
   if (get(202)) v |= 0b0000010000000000;
   if (get(201)) v |= 0b0000001000000000;
   if (get(200)) v |= 0b0000000100000000;
   if (get(199)) v |= 0b0000000010000000;
   if (get(198)) v |= 0b0000000001000000;
   if (get(197)) v |= 0b0000000000100000;
   if (get(196)) v |= 0b0000000000010000;
   if (get(195)) v |= 0b0000000000001000;
   if (get(194)) v |= 0b0000000000000100;
   if (get(193)) v |= 0b0000000000000010;
   if (get(192)) v |= 0b0000000000000001;
   return v;
}

uint32_t ds_get_flags()
{
   uint32_t v = 0b00000000;
   if (get(563)) v |= 0b00100000;
   if (get(599)) v |= 0b00010000;
   if (get(584)) v |= 0b00001000;
   if (get(578)) v |= 0b00000100;
   if (get(572)) v |= 0b00000010;
   if (get(597)) v |= 0b00000001;
   return v;
}

uint64_t ds_get_ucode()
{
   uint64_t v = 0b0000000000000000000000000000000000000000000000000000000000000;
   if (get(94)) v |= 0b1000000000000000000000000000000000000000000000000000000000000;
   if (get(93)) v |= 0b0100000000000000000000000000000000000000000000000000000000000;
   if (get(92)) v |= 0b0010000000000000000000000000000000000000000000000000000000000;
   if (get(91)) v |= 0b0001000000000000000000000000000000000000000000000000000000000;
   if (get(90)) v |= 0b0000100000000000000000000000000000000000000000000000000000000;
   if (get(89)) v |= 0b0000010000000000000000000000000000000000000000000000000000000;
   if (get(88)) v |= 0b0000001000000000000000000000000000000000000000000000000000000;
   if (get(87)) v |= 0b0000000100000000000000000000000000000000000000000000000000000;
   if (get(86)) v |= 0b0000000010000000000000000000000000000000000000000000000000000;
   if (get(85)) v |= 0b0000000001000000000000000000000000000000000000000000000000000;
   if (get(84)) v |= 0b0000000000100000000000000000000000000000000000000000000000000;
   if (get(83)) v |= 0b0000000000010000000000000000000000000000000000000000000000000;
   if (get(82)) v |= 0b0000000000001000000000000000000000000000000000000000000000000;
   if (get(81)) v |= 0b0000000000000100000000000000000000000000000000000000000000000;
   if (get(80)) v |= 0b0000000000000010000000000000000000000000000000000000000000000;
   if (get(79)) v |= 0b0000000000000001000000000000000000000000000000000000000000000;
   if (get(78)) v |= 0b0000000000000000100000000000000000000000000000000000000000000;
   if (get(77)) v |= 0b0000000000000000010000000000000000000000000000000000000000000;
   if (get(76)) v |= 0b0000000000000000001000000000000000000000000000000000000000000;
   if (get(75)) v |= 0b0000000000000000000100000000000000000000000000000000000000000;
   if (get(74)) v |= 0b0000000000000000000010000000000000000000000000000000000000000;
   if (get(73)) v |= 0b0000000000000000000001000000000000000000000000000000000000000;
   if (get(72)) v |= 0b0000000000000000000000100000000000000000000000000000000000000;
   if (get(71)) v |= 0b0000000000000000000000010000000000000000000000000000000000000;
   if (get(70)) v |= 0b0000000000000000000000001000000000000000000000000000000000000;
   if (get(69)) v |= 0b0000000000000000000000000100000000000000000000000000000000000;
   if (get(68)) v |= 0b0000000000000000000000000010000000000000000000000000000000000;
   if (get(67)) v |= 0b0000000000000000000000000001000000000000000000000000000000000;
   if (get(66)) v |= 0b0000000000000000000000000000100000000000000000000000000000000;
   if (get(65)) v |= 0b0000000000000000000000000000010000000000000000000000000000000;
   if (get(64)) v |= 0b0000000000000000000000000000001000000000000000000000000000000;
   if (get(63)) v |= 0b0000000000000000000000000000000100000000000000000000000000000;
   if (get(62)) v |= 0b0000000000000000000000000000000010000000000000000000000000000;
   if (get(61)) v |= 0b0000000000000000000000000000000001000000000000000000000000000;
   if (get(60)) v |= 0b0000000000000000000000000000000000100000000000000000000000000;
   if (get(59)) v |= 0b0000000000000000000000000000000000010000000000000000000000000;
   if (get(58)) v |= 0b0000000000000000000000000000000000001000000000000000000000000;
   if (get(57)) v |= 0b0000000000000000000000000000000000000100000000000000000000000;
   if (get(56)) v |= 0b0000000000000000000000000000000000000010000000000000000000000;
   if (get(55)) v |= 0b0000000000000000000000000000000000000001000000000000000000000;
   if (get(54)) v |= 0b0000000000000000000000000000000000000000100000000000000000000;
   if (get(53)) v |= 0b0000000000000000000000000000000000000000010000000000000000000;
   if (get(52)) v |= 0b0000000000000000000000000000000000000000001000000000000000000;
   if (get(51)) v |= 0b0000000000000000000000000000000000000000000100000000000000000;
   if (get(50)) v |= 0b0000000000000000000000000000000000000000000010000000000000000;
   if (get(49)) v |= 0b0000000000000000000000000000000000000000000001000000000000000;
   if (get(48)) v |= 0b0000000000000000000000000000000000000000000000100000000000000;
   if (get(47)) v |= 0b0000000000000000000000000000000000000000000000010000000000000;
   if (get(46)) v |= 0b0000000000000000000000000000000000000000000000001000000000000;
   if (get(45)) v |= 0b0000000000000000000000000000000000000000000000000100000000000;
   if (get(44)) v |= 0b0000000000000000000000000000000000000000000000000010000000000;
   if (get(43)) v |= 0b0000000000000000000000000000000000000000000000000001000000000;
   if (get(42)) v |= 0b0000000000000000000000000000000000000000000000000000100000000;
   if (get(41)) v |= 0b0000000000000000000000000000000000000000000000000000010000000;
   if (get(40)) v |= 0b0000000000000000000000000000000000000000000000000000001000000;
   if (get(39)) v |= 0b0000000000000000000000000000000000000000000000000000000100000;
   if (get(38)) v |= 0b0000000000000000000000000000000000000000000000000000000010000;
   if (get(37)) v |= 0b0000000000000000000000000000000000000000000000000000000001000;
   if (get(36)) v |= 0b0000000000000000000000000000000000000000000000000000000000100;
   if (get(35)) v |= 0b0000000000000000000000000000000000000000000000000000000000010;
   if (get(34)) v |= 0b0000000000000000000000000000000000000000000000000000000000001;
   return v;
}

uint32_t ds_get_ucodeaddr()
{
   uint32_t v = 0b0000000000;
   if (get(104)) v |= 0b1000000000;
   if (get(103)) v |= 0b0100000000;
   if (get(102)) v |= 0b0010000000;
   if (get(101)) v |= 0b0001000000;
   if (get(100)) v |= 0b0000100000;
   if (get(99)) v |= 0b0000010000;
   if (get(98)) v |= 0b0000001000;
   if (get(97)) v |= 0b0000000100;
   if (get(96)) v |= 0b0000000010;
   if (get(95)) v |= 0b0000000001;
   return v;
}

uint32_t ds_get_ucodenext()
{
   uint32_t v = 0b0000000000;
   if (get(134)) v |= 0b1000000000;
   if (get(133)) v |= 0b0100000000;
   if (get(132)) v |= 0b0010000000;
   if (get(131)) v |= 0b0001000000;
   if (get(130)) v |= 0b0000100000;
   if (get(129)) v |= 0b0000010000;
   if (get(128)) v |= 0b0000001000;
   if (get(127)) v |= 0b0000000100;
   if (get(126)) v |= 0b0000000010;
   if (get(125)) v |= 0b0000000001;
   return v;
}

void ds_set_irq(int v)
{
   set(wiresnow, 5, v);
}

