
#include <cstdint>
#include <string>

uint8_t wires1[365];
uint8_t wires2[365];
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
static uint8_t mem207[65536];

static void ds_step()
{
   // mux (unnamed0008)
   uint32_t selector8 = 0b0000;
   if (get(76)) selector8 |= 0b1000;
   if (get(75)) selector8 |= 0b0100;
   if (get(74)) selector8 |= 0b0010;
   if (get(73)) selector8 |= 0b0001;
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
      set(19,get(606));
      break;
   case 2:
      set(19,get(20));
      break;
   case 3:
      set(19,get(581));
      break;
   case 4:
      set(19,get(21));
      break;
   case 5:
   case 7:
   case 9:
      set(19,get(587));
      break;
   case 6:
      set(19,get(22));
      break;
   case 8:
      set(19,get(23));
      break;
   }
   // not (unnamed0009)
   set(20,(1-get(606)));
   // not (unnamed0010)
   set(21,(1-get(581)));
   // not (unnamed0011)
   set(22,(1-get(587)));
   // not (unnamed0012)
   set(23,(1-get(587)));
   // memory (UCODEADDRSTORE)
   uint32_t address13 = 0b00000000;
   if (get(176)) address13 |= 0b10000000;
   if (get(175)) address13 |= 0b01000000;
   if (get(174)) address13 |= 0b00100000;
   if (get(173)) address13 |= 0b00010000;
   if (get(172)) address13 |= 0b00001000;
   if (get(171)) address13 |= 0b00000100;
   if (get(170)) address13 |= 0b00000010;
   if (get(169)) address13 |= 0b00000001;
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
   if (get(105)) address14 |= 0b1000000000;
   if (get(104)) address14 |= 0b0100000000;
   if (get(103)) address14 |= 0b0010000000;
   if (get(102)) address14 |= 0b0001000000;
   if (get(101)) address14 |= 0b0000100000;
   if (get(100)) address14 |= 0b0000010000;
   if (get(99)) address14 |= 0b0000001000;
   if (get(98)) address14 |= 0b0000000100;
   if (get(97)) address14 |= 0b0000000010;
   if (get(96)) address14 |= 0b0000000001;
   address14 *= 8;
   uint64_t word14 = 0;
   set(95,mem14[address14] & 0b00100000);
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
   if (get(144)) selector22 |= 0b10;
   if (get(146)) selector22 |= 0b01;
   switch (selector22)
   {
   case 0:
      set(126,get(157));
      set(127,get(158));
      set(128,get(159));
      set(129,get(160));
      set(130,get(161));
      set(131,get(162));
      set(132,get(163));
      set(133,get(164));
      set(134,get(165));
      set(135,get(166));
      break;
   case 1:
      set(126,get(24));
      set(127,get(25));
      set(128,get(26));
      set(129,get(27));
      set(130,get(28));
      set(131,get(29));
      set(132,get(30));
      set(133,get(31));
      set(134,get(32));
      set(135,get(33));
      break;
   case 2:
      set(126,get(147));
      set(127,get(148));
      set(128,get(149));
      set(129,get(150));
      set(130,get(151));
      set(131,get(152));
      set(132,get(153));
      set(133,get(154));
      set(134,get(155));
      set(135,get(156));
      break;
   case 3:
      set(126,0);
      set(127,0);
      set(128,0);
      set(129,0);
      set(130,0);
      set(131,0);
      set(132,0);
      set(133,0);
      set(134,0);
      set(135,0);
      break;
   }
   // mux (JMPMUX)
   uint32_t selector23 = 0b0;
   if (get(19)) selector23 |= 0b1;
   switch (selector23)
   {
   case 0:
      set(136,1);
      set(137,0);
      set(138,0);
      set(139,0);
      break;
   case 1:
      set(136,get(69));
      set(137,get(70));
      set(138,get(71));
      set(139,get(72));
      break;
   }
   // not (unnamed0024)
   set(140,(1-get(5)));
   // and (unnamed0025)
   set(141,(get(119)&get(140)));
   // and (unnamed0026)
   set(142,(get(141)&get(77)));
   // not (unnamed0027)
   set(143,(1-get(4)));
   // or (unnamed0028)
   set(144,(get(143)|get(142)));
   // not (unnamed0029)
   set(145,(1-get(144)));
   // and (unnamed0030)
   set(146,(get(77)&get(145)));
   // mux (HWVECTORMUX)
   uint32_t selector31 = 0b0;
   if (get(4)) selector31 |= 0b1;
   switch (selector31)
   {
   case 0:
      set(147,0);
      set(148,0);
      set(149,0);
      set(150,0);
      set(151,0);
      set(152,0);
      set(153,0);
      set(154,0);
      set(155,0);
      set(156,0);
      break;
   case 1:
      set(147,0);
      set(148,0);
      set(149,0);
      set(150,1);
      set(151,0);
      set(152,0);
      set(153,0);
      set(154,0);
      set(155,0);
      set(156,0);
      break;
   }
   // adder (UADDR)
   uint32_t a32 = 0b00000000000;
   if (get(105)) a32 |= 0b01000000000;
   if (get(104)) a32 |= 0b00100000000;
   if (get(103)) a32 |= 0b00010000000;
   if (get(102)) a32 |= 0b00001000000;
   if (get(101)) a32 |= 0b00000100000;
   if (get(100)) a32 |= 0b00000010000;
   if (get(99)) a32 |= 0b00000001000;
   if (get(98)) a32 |= 0b00000000100;
   if (get(97)) a32 |= 0b00000000010;
   if (get(96)) a32 |= 0b00000000001;
   uint32_t b32 = 0b00000000000;
   if (get(139)) b32 |= 0b01000000000;
   if (get(139)) b32 |= 0b00100000000;
   if (get(139)) b32 |= 0b00010000000;
   if (get(139)) b32 |= 0b00001000000;
   if (get(139)) b32 |= 0b00000100000;
   if (get(139)) b32 |= 0b00000010000;
   if (get(139)) b32 |= 0b00000001000;
   if (get(138)) b32 |= 0b00000000100;
   if (get(137)) b32 |= 0b00000000010;
   if (get(136)) b32 |= 0b00000000001;
   uint32_t c32 = 0b0;
   auto sum32 = a32 + b32 + c32;
   set(167,(sum32 & 0b10000000000)?1:0);
   set(166,(sum32 & 0b01000000000)?1:0);
   set(165,(sum32 & 0b00100000000)?1:0);
   set(164,(sum32 & 0b00010000000)?1:0);
   set(163,(sum32 & 0b00001000000)?1:0);
   set(162,(sum32 & 0b00000100000)?1:0);
   set(161,(sum32 & 0b00000010000)?1:0);
   set(160,(sum32 & 0b00000001000)?1:0);
   set(159,(sum32 & 0b00000000100)?1:0);
   set(158,(sum32 & 0b00000000010)?1:0);
   set(157,(sum32 & 0b00000000001)?1:0);
   auto sign32 = 0b1000000000;
   auto overflow32 = (((a32&sign32)==(b32&sign32)) && ((a32&sign32)!=(sum32&sign32)))?1:0;
   set(168,overflow32);
   // bus (databus)
   set(169,(get(719)|get(618)));
   set(170,(get(720)|get(619)));
   set(171,(get(721)|get(620)));
   set(172,(get(722)|get(621)));
   set(173,(get(723)|get(622)));
   set(174,(get(724)|get(623)));
   set(175,(get(725)|get(624)));
   set(176,(get(726)|get(625)));
   // adder (CYCLEADD)
   uint32_t a36 = 0b00000000000000000;
   if (get(208)) a36 |= 0b01000000000000000;
   if (get(207)) a36 |= 0b00100000000000000;
   if (get(206)) a36 |= 0b00010000000000000;
   if (get(205)) a36 |= 0b00001000000000000;
   if (get(204)) a36 |= 0b00000100000000000;
   if (get(203)) a36 |= 0b00000010000000000;
   if (get(202)) a36 |= 0b00000001000000000;
   if (get(201)) a36 |= 0b00000000100000000;
   if (get(200)) a36 |= 0b00000000010000000;
   if (get(199)) a36 |= 0b00000000001000000;
   if (get(198)) a36 |= 0b00000000000100000;
   if (get(197)) a36 |= 0b00000000000010000;
   if (get(196)) a36 |= 0b00000000000001000;
   if (get(195)) a36 |= 0b00000000000000100;
   if (get(194)) a36 |= 0b00000000000000010;
   if (get(193)) a36 |= 0b00000000000000001;
   uint32_t b36 = 0b00000000000000001;
   uint32_t c36 = 0b0;
   auto sum36 = a36 + b36 + c36;
   set(225,(sum36 & 0b10000000000000000)?1:0);
   set(224,(sum36 & 0b01000000000000000)?1:0);
   set(223,(sum36 & 0b00100000000000000)?1:0);
   set(222,(sum36 & 0b00010000000000000)?1:0);
   set(221,(sum36 & 0b00001000000000000)?1:0);
   set(220,(sum36 & 0b00000100000000000)?1:0);
   set(219,(sum36 & 0b00000010000000000)?1:0);
   set(218,(sum36 & 0b00000001000000000)?1:0);
   set(217,(sum36 & 0b00000000100000000)?1:0);
   set(216,(sum36 & 0b00000000010000000)?1:0);
   set(215,(sum36 & 0b00000000001000000)?1:0);
   set(214,(sum36 & 0b00000000000100000)?1:0);
   set(213,(sum36 & 0b00000000000010000)?1:0);
   set(212,(sum36 & 0b00000000000001000)?1:0);
   set(211,(sum36 & 0b00000000000000100)?1:0);
   set(210,(sum36 & 0b00000000000000010)?1:0);
   set(209,(sum36 & 0b00000000000000001)?1:0);
   auto sign36 = 0b1000000000000000;
   auto overflow36 = (((a36&sign36)==(b36&sign36)) && ((a36&sign36)!=(sum36&sign36)))?1:0;
   set(226,overflow36);
   // mux (CYCLEMUX)
   uint32_t selector37 = 0b0;
   if (get(4)) selector37 |= 0b1;
   switch (selector37)
   {
   case 0:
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
      set(242,0);
      break;
   case 1:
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
      set(242,get(224));
      break;
   }
   // mux (MUXSRCPCH)
   uint32_t selector38 = 0b0;
   if (get(45)) selector38 |= 0b1;
   switch (selector38)
   {
   case 0:
      set(243,get(642));
      set(244,get(643));
      set(245,get(644));
      set(246,get(645));
      set(247,get(646));
      set(248,get(647));
      set(249,get(648));
      set(250,get(649));
      break;
   case 1:
      set(243,get(169));
      set(244,get(170));
      set(245,get(171));
      set(246,get(172));
      set(247,get(173));
      set(248,get(174));
      set(249,get(175));
      set(250,get(176));
      break;
   }
   // mux (MUXSRCPCL)
   uint32_t selector39 = 0b0;
   if (get(45)) selector39 |= 0b1;
   switch (selector39)
   {
   case 0:
      set(251,get(634));
      set(252,get(635));
      set(253,get(636));
      set(254,get(637));
      set(255,get(638));
      set(256,get(639));
      set(257,get(640));
      set(258,get(641));
      break;
   case 1:
      set(251,get(169));
      set(252,get(170));
      set(253,get(171));
      set(254,get(172));
      set(255,get(173));
      set(256,get(174));
      set(257,get(175));
      set(258,get(176));
      break;
   }
   // mux (MUXSRCSPH)
   uint32_t selector40 = 0b0;
   if (get(46)) selector40 |= 0b1;
   switch (selector40)
   {
   case 0:
      set(259,get(642));
      set(260,get(643));
      set(261,get(644));
      set(262,get(645));
      set(263,get(646));
      set(264,get(647));
      set(265,get(648));
      set(266,get(649));
      break;
   case 1:
      set(259,get(169));
      set(260,get(170));
      set(261,get(171));
      set(262,get(172));
      set(263,get(173));
      set(264,get(174));
      set(265,get(175));
      set(266,get(176));
      break;
   }
   // mux (MUXSRCSPL)
   uint32_t selector41 = 0b0;
   if (get(46)) selector41 |= 0b1;
   switch (selector41)
   {
   case 0:
      set(267,get(634));
      set(268,get(635));
      set(269,get(636));
      set(270,get(637));
      set(271,get(638));
      set(272,get(639));
      set(273,get(640));
      set(274,get(641));
      break;
   case 1:
      set(267,get(169));
      set(268,get(170));
      set(269,get(171));
      set(270,get(172));
      set(271,get(173));
      set(272,get(174));
      set(273,get(175));
      set(274,get(176));
      break;
   }
   // mux (MUXSRCXH)
   uint32_t selector42 = 0b00;
   if (get(48)) selector42 |= 0b10;
   if (get(47)) selector42 |= 0b01;
   switch (selector42)
   {
   case 0:
      set(275,get(642));
      set(276,get(643));
      set(277,get(644));
      set(278,get(645));
      set(279,get(646));
      set(280,get(647));
      set(281,get(648));
      set(282,get(649));
      break;
   case 1:
      set(275,get(169));
      set(276,get(170));
      set(277,get(171));
      set(278,get(172));
      set(279,get(173));
      set(280,get(174));
      set(281,get(175));
      set(282,get(176));
      break;
   case 2:
      set(275,get(479));
      set(276,get(480));
      set(277,get(481));
      set(278,get(482));
      set(279,get(483));
      set(280,get(484));
      set(281,get(485));
      set(282,get(486));
      break;
   case 3:
      set(275,0);
      set(276,0);
      set(277,0);
      set(278,0);
      set(279,0);
      set(280,0);
      set(281,0);
      set(282,0);
      break;
   }
   // mux (MUXSRCXL)
   uint32_t selector43 = 0b00;
   if (get(48)) selector43 |= 0b10;
   if (get(47)) selector43 |= 0b01;
   switch (selector43)
   {
   case 0:
      set(283,get(634));
      set(284,get(635));
      set(285,get(636));
      set(286,get(637));
      set(287,get(638));
      set(288,get(639));
      set(289,get(640));
      set(290,get(641));
      break;
   case 1:
      set(283,get(169));
      set(284,get(170));
      set(285,get(171));
      set(286,get(172));
      set(287,get(173));
      set(288,get(174));
      set(289,get(175));
      set(290,get(176));
      break;
   case 2:
      set(283,get(479));
      set(284,get(480));
      set(285,get(481));
      set(286,get(482));
      set(287,get(483));
      set(288,get(484));
      set(289,get(485));
      set(290,get(486));
      break;
   case 3:
      set(283,0);
      set(284,0);
      set(285,0);
      set(286,0);
      set(287,0);
      set(288,0);
      set(289,0);
      set(290,0);
      break;
   }
   // mux (MUXSRCT2)
   uint32_t selector44 = 0b0;
   if (get(49)) selector44 |= 0b1;
   switch (selector44)
   {
   case 0:
      set(291,get(169));
      set(292,get(170));
      set(293,get(171));
      set(294,get(172));
      set(295,get(173));
      set(296,get(174));
      set(297,get(175));
      set(298,get(176));
      break;
   case 1:
      set(291,get(479));
      set(292,get(480));
      set(293,get(481));
      set(294,get(482));
      set(295,get(483));
      set(296,get(484));
      set(297,get(485));
      set(298,get(486));
      break;
   }
   // mux (MUXSRCAH)
   uint32_t selector45 = 0b00;
   if (get(51)) selector45 |= 0b10;
   if (get(50)) selector45 |= 0b01;
   switch (selector45)
   {
   case 0:
      set(299,get(642));
      set(300,get(643));
      set(301,get(644));
      set(302,get(645));
      set(303,get(646));
      set(304,get(647));
      set(305,get(648));
      set(306,get(649));
      break;
   case 1:
      set(299,get(169));
      set(300,get(170));
      set(301,get(171));
      set(302,get(172));
      set(303,get(173));
      set(304,get(174));
      set(305,get(175));
      set(306,get(176));
      break;
   case 2:
      set(299,get(479));
      set(300,get(480));
      set(301,get(481));
      set(302,get(482));
      set(303,get(483));
      set(304,get(484));
      set(305,get(485));
      set(306,get(486));
      break;
   case 3:
      set(299,0);
      set(300,0);
      set(301,0);
      set(302,0);
      set(303,0);
      set(304,0);
      set(305,0);
      set(306,0);
      break;
   }
   // mux (MUXSRCAL)
   uint32_t selector46 = 0b00;
   if (get(51)) selector46 |= 0b10;
   if (get(50)) selector46 |= 0b01;
   switch (selector46)
   {
   case 0:
      set(307,get(634));
      set(308,get(635));
      set(309,get(636));
      set(310,get(637));
      set(311,get(638));
      set(312,get(639));
      set(313,get(640));
      set(314,get(641));
      break;
   case 1:
      set(307,get(169));
      set(308,get(170));
      set(309,get(171));
      set(310,get(172));
      set(311,get(173));
      set(312,get(174));
      set(313,get(175));
      set(314,get(176));
      break;
   case 2:
      set(307,get(479));
      set(308,get(480));
      set(309,get(481));
      set(310,get(482));
      set(311,get(483));
      set(312,get(484));
      set(313,get(485));
      set(314,get(486));
      break;
   case 3:
      set(307,0);
      set(308,0);
      set(309,0);
      set(310,0);
      set(311,0);
      set(312,0);
      set(313,0);
      set(314,0);
      break;
   }
   // mux (MUXADDR)
   uint32_t selector47 = 0b0;
   if (get(52)) selector47 |= 0b1;
   switch (selector47)
   {
   case 0:
      set(315,get(668));
      set(316,get(669));
      set(317,get(670));
      set(318,get(671));
      set(319,get(672));
      set(320,get(673));
      set(321,get(674));
      set(322,get(675));
      set(323,get(676));
      set(324,get(677));
      set(325,get(678));
      set(326,get(679));
      set(327,get(680));
      set(328,get(681));
      set(329,get(682));
      set(330,get(683));
      break;
   case 1:
      set(315,get(684));
      set(316,get(685));
      set(317,get(686));
      set(318,get(687));
      set(319,get(688));
      set(320,get(689));
      set(321,get(690));
      set(322,get(691));
      set(323,get(692));
      set(324,get(693));
      set(325,get(694));
      set(326,get(695));
      set(327,get(696));
      set(328,get(697));
      set(329,get(698));
      set(330,get(699));
      break;
   }
   // not (unnamed0048)
   set(331,(1-get(144)));
   // and (unnamed0049)
   set(332,(get(78)&get(331)));
   // not (unnamed0051)
   set(334,(1-get(3)));
   // gatedlatch (unnamed0052)
   if (get(334)) set(335,get(332));
   // and (unnamed0053)
   set(336,(get(335)&get(123)));
   // not (unnamed0055)
   set(345,(1-get(144)));
   // and (unnamed0056)
   set(346,(get(79)&get(345)));
   // not (unnamed0058)
   set(348,(1-get(3)));
   // gatedlatch (unnamed0059)
   if (get(348)) set(349,get(346));
   // and (unnamed0060)
   set(350,(get(349)&get(123)));
   // not (unnamed0063)
   set(360,(1-get(3)));
   // gatedlatch (unnamed0064)
   if (get(360)) set(361,get(80));
   // and (unnamed0065)
   set(362,(get(361)&get(123)));
   // not (unnamed0068)
   set(372,(1-get(3)));
   // gatedlatch (unnamed0069)
   if (get(372)) set(373,get(81));
   // and (unnamed0070)
   set(374,(get(373)&get(123)));
   // not (unnamed0073)
   set(384,(1-get(3)));
   // gatedlatch (unnamed0074)
   if (get(384)) set(385,get(82));
   // and (unnamed0075)
   set(386,(get(385)&get(123)));
   // not (unnamed0078)
   set(396,(1-get(3)));
   // gatedlatch (unnamed0079)
   if (get(396)) set(397,get(83));
   // and (unnamed0080)
   set(398,(get(397)&get(123)));
   // not (unnamed0083)
   set(408,(1-get(3)));
   // gatedlatch (unnamed0084)
   if (get(408)) set(409,get(84));
   // and (unnamed0085)
   set(410,(get(409)&get(123)));
   // not (unnamed0088)
   set(420,(1-get(3)));
   // gatedlatch (unnamed0089)
   if (get(420)) set(421,get(85));
   // and (unnamed0090)
   set(422,(get(421)&get(123)));
   // not (unnamed0093)
   set(432,(1-get(3)));
   // gatedlatch (unnamed0094)
   if (get(432)) set(433,get(86));
   // and (unnamed0095)
   set(434,(get(433)&get(123)));
   // not (unnamed0098)
   set(444,(1-get(3)));
   // gatedlatch (unnamed0099)
   if (get(444)) set(445,get(87));
   // and (unnamed0100)
   set(446,(get(445)&get(123)));
   // not (unnamed0103)
   set(456,(1-get(3)));
   // gatedlatch (unnamed0104)
   if (get(456)) set(457,get(88));
   // and (unnamed0105)
   set(458,(get(457)&get(123)));
   // not (unnamed0108)
   set(468,(1-get(3)));
   // gatedlatch (unnamed0109)
   if (get(468)) set(469,get(89));
   // and (unnamed0110)
   set(470,(get(469)&get(123)));
   // mux (alu)
   uint32_t selector113 = 0b0000;
   if (get(58)) selector113 |= 0b1000;
   if (get(57)) selector113 |= 0b0100;
   if (get(56)) selector113 |= 0b0010;
   if (get(55)) selector113 |= 0b0001;
   switch (selector113)
   {
   case 0:
      set(479,get(609));
      set(480,get(610));
      set(481,get(611));
      set(482,get(612));
      set(483,get(613));
      set(484,get(614));
      set(485,get(615));
      set(486,get(616));
      break;
   case 1:
      set(479,get(169));
      set(480,get(170));
      set(481,get(171));
      set(482,get(172));
      set(483,get(173));
      set(484,get(174));
      set(485,get(175));
      set(486,get(176));
      break;
   case 2:
      set(479,get(535));
      set(480,get(536));
      set(481,get(537));
      set(482,get(538));
      set(483,get(539));
      set(484,get(540));
      set(485,get(541));
      set(486,get(542));
      break;
   case 3:
      set(479,get(543));
      set(480,get(544));
      set(481,get(545));
      set(482,get(546));
      set(483,get(547));
      set(484,get(548));
      set(485,get(549));
      set(486,get(550));
      break;
   case 4:
      set(479,get(551));
      set(480,get(552));
      set(481,get(553));
      set(482,get(554));
      set(483,get(555));
      set(484,get(556));
      set(485,get(557));
      set(486,get(558));
      break;
   case 5:
      set(479,get(559));
      set(480,get(560));
      set(481,get(561));
      set(482,get(562));
      set(483,get(563));
      set(484,get(564));
      set(485,get(565));
      set(486,get(566));
      break;
   case 6:
      set(479,get(506));
      set(480,get(507));
      set(481,get(508));
      set(482,get(509));
      set(483,get(510));
      set(484,get(511));
      set(485,get(512));
      set(486,get(513));
      break;
   case 7:
      set(479,get(525));
      set(480,get(526));
      set(481,get(527));
      set(482,get(528));
      set(483,get(529));
      set(484,get(530));
      set(485,get(531));
      set(486,get(532));
      break;
   case 8:
      set(479,get(617));
      set(480,get(609));
      set(481,get(610));
      set(482,get(611));
      set(483,get(612));
      set(484,get(613));
      set(485,get(614));
      set(486,get(615));
      break;
   case 9:
      set(479,get(610));
      set(480,get(611));
      set(481,get(612));
      set(482,get(613));
      set(483,get(614));
      set(484,get(615));
      set(485,get(616));
      set(486,get(617));
      break;
   case 10:
   case 11:
   case 12:
   case 13:
   case 14:
   case 15:
      set(479,0);
      set(480,0);
      set(481,0);
      set(482,0);
      set(483,0);
      set(484,0);
      set(485,0);
      set(486,0);
      break;
   }
   // mux (aluc)
   uint32_t selector114 = 0b0000;
   if (get(58)) selector114 |= 0b1000;
   if (get(57)) selector114 |= 0b0100;
   if (get(56)) selector114 |= 0b0010;
   if (get(55)) selector114 |= 0b0001;
   switch (selector114)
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
      set(487,0);
      break;
   case 6:
      set(487,get(514));
      break;
   case 7:
      set(487,get(533));
      break;
   case 8:
      set(487,get(616));
      break;
   case 9:
      set(487,get(609));
      break;
   }
   // mux (aluv)
   uint32_t selector115 = 0b0000;
   if (get(58)) selector115 |= 0b1000;
   if (get(57)) selector115 |= 0b0100;
   if (get(56)) selector115 |= 0b0010;
   if (get(55)) selector115 |= 0b0001;
   switch (selector115)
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
      set(488,0);
      break;
   case 6:
      set(488,get(515));
      break;
   case 7:
      set(488,get(534));
      break;
   }
   // adder (ALUADC)
   uint32_t a119 = 0b000000000;
   if (get(616)) a119 |= 0b010000000;
   if (get(615)) a119 |= 0b001000000;
   if (get(614)) a119 |= 0b000100000;
   if (get(613)) a119 |= 0b000010000;
   if (get(612)) a119 |= 0b000001000;
   if (get(611)) a119 |= 0b000000100;
   if (get(610)) a119 |= 0b000000010;
   if (get(609)) a119 |= 0b000000001;
   uint32_t b119 = 0b000000000;
   if (get(176)) b119 |= 0b010000000;
   if (get(175)) b119 |= 0b001000000;
   if (get(174)) b119 |= 0b000100000;
   if (get(173)) b119 |= 0b000010000;
   if (get(172)) b119 |= 0b000001000;
   if (get(171)) b119 |= 0b000000100;
   if (get(170)) b119 |= 0b000000010;
   if (get(169)) b119 |= 0b000000001;
   uint32_t c119 = 0b0;
   if (get(617)) c119 |= 0b1;
   auto sum119 = a119 + b119 + c119;
   set(514,(sum119 & 0b100000000)?1:0);
   set(513,(sum119 & 0b010000000)?1:0);
   set(512,(sum119 & 0b001000000)?1:0);
   set(511,(sum119 & 0b000100000)?1:0);
   set(510,(sum119 & 0b000010000)?1:0);
   set(509,(sum119 & 0b000001000)?1:0);
   set(508,(sum119 & 0b000000100)?1:0);
   set(507,(sum119 & 0b000000010)?1:0);
   set(506,(sum119 & 0b000000001)?1:0);
   auto sign119 = 0b10000000;
   auto overflow119 = (((a119&sign119)==(b119&sign119)) && ((a119&sign119)!=(sum119&sign119)))?1:0;
   set(515,overflow119);
   // not (unnamed0120)
   set(516,(1-get(617)));
   // not (unnamed0121)
   set(517,(1-get(169)));
   // not (unnamed0122)
   set(518,(1-get(170)));
   // not (unnamed0123)
   set(519,(1-get(171)));
   // not (unnamed0124)
   set(520,(1-get(172)));
   // not (unnamed0125)
   set(521,(1-get(173)));
   // not (unnamed0126)
   set(522,(1-get(174)));
   // not (unnamed0127)
   set(523,(1-get(175)));
   // not (unnamed0128)
   set(524,(1-get(176)));
   // adder (ALUSBC)
   uint32_t a129 = 0b000000000;
   if (get(616)) a129 |= 0b010000000;
   if (get(615)) a129 |= 0b001000000;
   if (get(614)) a129 |= 0b000100000;
   if (get(613)) a129 |= 0b000010000;
   if (get(612)) a129 |= 0b000001000;
   if (get(611)) a129 |= 0b000000100;
   if (get(610)) a129 |= 0b000000010;
   if (get(609)) a129 |= 0b000000001;
   uint32_t b129 = 0b000000000;
   if (get(524)) b129 |= 0b010000000;
   if (get(523)) b129 |= 0b001000000;
   if (get(522)) b129 |= 0b000100000;
   if (get(521)) b129 |= 0b000010000;
   if (get(520)) b129 |= 0b000001000;
   if (get(519)) b129 |= 0b000000100;
   if (get(518)) b129 |= 0b000000010;
   if (get(517)) b129 |= 0b000000001;
   uint32_t c129 = 0b0;
   if (get(516)) c129 |= 0b1;
   auto sum129 = a129 + b129 + c129;
   set(533,(sum129 & 0b100000000)?1:0);
   set(532,(sum129 & 0b010000000)?1:0);
   set(531,(sum129 & 0b001000000)?1:0);
   set(530,(sum129 & 0b000100000)?1:0);
   set(529,(sum129 & 0b000010000)?1:0);
   set(528,(sum129 & 0b000001000)?1:0);
   set(527,(sum129 & 0b000000100)?1:0);
   set(526,(sum129 & 0b000000010)?1:0);
   set(525,(sum129 & 0b000000001)?1:0);
   auto sign129 = 0b10000000;
   auto overflow129 = (((a129&sign129)==(b129&sign129)) && ((a129&sign129)!=(sum129&sign129)))?1:0;
   set(534,overflow129);
   // and (unnamed0130)
   set(535,(get(489)&get(497)));
   // and (unnamed0131)
   set(536,(get(490)&get(498)));
   // and (unnamed0132)
   set(537,(get(491)&get(499)));
   // and (unnamed0133)
   set(538,(get(492)&get(500)));
   // and (unnamed0134)
   set(539,(get(493)&get(501)));
   // and (unnamed0135)
   set(540,(get(494)&get(502)));
   // and (unnamed0136)
   set(541,(get(495)&get(503)));
   // and (unnamed0137)
   set(542,(get(496)&get(504)));
   // or (unnamed0138)
   set(543,(get(489)|get(497)));
   // or (unnamed0139)
   set(544,(get(490)|get(498)));
   // or (unnamed0140)
   set(545,(get(491)|get(499)));
   // or (unnamed0141)
   set(546,(get(492)|get(500)));
   // or (unnamed0142)
   set(547,(get(493)|get(501)));
   // or (unnamed0143)
   set(548,(get(494)|get(502)));
   // or (unnamed0144)
   set(549,(get(495)|get(503)));
   // or (unnamed0145)
   set(550,(get(496)|get(504)));
   // xor (unnamed0146)
   set(551,(get(489)^get(497)));
   // xor (unnamed0147)
   set(552,(get(490)^get(498)));
   // xor (unnamed0148)
   set(553,(get(491)^get(499)));
   // xor (unnamed0149)
   set(554,(get(492)^get(500)));
   // xor (unnamed0150)
   set(555,(get(493)^get(501)));
   // xor (unnamed0151)
   set(556,(get(494)^get(502)));
   // xor (unnamed0152)
   set(557,(get(495)^get(503)));
   // xor (unnamed0153)
   set(558,(get(496)^get(504)));
   // not (unnamed0154)
   set(559,(1-get(609)));
   // not (unnamed0155)
   set(560,(1-get(610)));
   // not (unnamed0156)
   set(561,(1-get(611)));
   // not (unnamed0157)
   set(562,(1-get(612)));
   // not (unnamed0158)
   set(563,(1-get(613)));
   // not (unnamed0159)
   set(564,(1-get(614)));
   // not (unnamed0160)
   set(565,(1-get(615)));
   // not (unnamed0161)
   set(566,(1-get(616)));
   // mux (EMUX)
   uint32_t selector162 = 0b0;
   if (get(64)) selector162 |= 0b1;
   switch (selector162)
   {
   case 0:
      set(567,get(65));
      break;
   case 1:
      set(567,get(174));
      break;
   }
   // not (unnamed0164)
   set(569,(1-get(3)));
   // gatedlatch (unnamed0165)
   if (get(569)) set(570,get(94));
   // and (unnamed0166)
   set(571,(get(570)&get(123)));
   // mux (FMUX)
   uint32_t selector168 = 0b0;
   if (get(66)) selector168 |= 0b1;
   switch (selector168)
   {
   case 0:
      set(574,get(486));
      set(575,get(487));
      set(576,0);
      break;
   case 1:
      set(574,get(170));
      set(575,get(171));
      set(576,get(172));
      break;
   }
   // not (unnamed0170)
   set(578,(1-get(3)));
   // gatedlatch (unnamed0171)
   if (get(578)) set(579,get(90));
   // and (unnamed0172)
   set(580,(get(579)&get(123)));
   // not (unnamed0175)
   set(584,(1-get(3)));
   // gatedlatch (unnamed0176)
   if (get(584)) set(585,get(92));
   // and (unnamed0177)
   set(586,(get(585)&get(123)));
   // not (unnamed0180)
   set(590,(1-get(3)));
   // gatedlatch (unnamed0181)
   if (get(590)) set(591,get(93));
   // and (unnamed0182)
   set(592,(get(591)&get(123)));
   // or (unnamed0184)
   set(595,(get(479)|get(480)|get(481)|get(482)|get(483)|get(484)|get(485)|get(486)));
   // not (unnamed0185)
   set(596,(1-get(595)));
   // or (unnamed0186)
   set(597,(get(399)|get(400)|get(401)|get(402)|get(403)|get(404)|get(405)|get(406)|get(387)|get(388)|get(389)|get(390)|get(391)|get(392)|get(393)|get(394)));
   // not (unnamed0187)
   set(598,(1-get(597)));
   // or (unnamed0188)
   set(599,(get(423)|get(424)|get(425)|get(426)|get(427)|get(428)|get(429)|get(430)|get(411)|get(412)|get(413)|get(414)|get(415)|get(416)|get(417)|get(418)));
   // not (unnamed0189)
   set(600,(1-get(599)));
   // mux (ZMUX)
   uint32_t selector190 = 0b00;
   if (get(68)) selector190 |= 0b10;
   if (get(67)) selector190 |= 0b01;
   switch (selector190)
   {
   case 0:
      set(601,get(596));
      break;
   case 1:
      set(601,get(169));
      break;
   case 2:
      set(601,get(598));
      break;
   case 3:
      set(601,get(600));
      break;
   }
   // not (unnamed0192)
   set(603,(1-get(3)));
   // gatedlatch (unnamed0193)
   if (get(603)) set(604,get(91));
   // and (unnamed0194)
   set(605,(get(604)&get(123)));
   // not (unnamed0196)
   set(608,(1-get(5)));
   // mux (ALUMUXL)
   uint32_t selector197 = 0b0000;
   if (get(63)) selector197 |= 0b1000;
   if (get(62)) selector197 |= 0b0100;
   if (get(61)) selector197 |= 0b0010;
   if (get(60)) selector197 |= 0b0001;
   switch (selector197)
   {
   case 0:
      set(609,get(337));
      set(610,get(338));
      set(611,get(339));
      set(612,get(340));
      set(613,get(341));
      set(614,get(342));
      set(615,get(343));
      set(616,get(344));
      break;
   case 1:
      set(609,get(351));
      set(610,get(352));
      set(611,get(353));
      set(612,get(354));
      set(613,get(355));
      set(614,get(356));
      set(615,get(357));
      set(616,get(358));
      break;
   case 2:
      set(609,get(363));
      set(610,get(364));
      set(611,get(365));
      set(612,get(366));
      set(613,get(367));
      set(614,get(368));
      set(615,get(369));
      set(616,get(370));
      break;
   case 3:
      set(609,get(375));
      set(610,get(376));
      set(611,get(377));
      set(612,get(378));
      set(613,get(379));
      set(614,get(380));
      set(615,get(381));
      set(616,get(382));
      break;
   case 4:
      set(609,get(387));
      set(610,get(388));
      set(611,get(389));
      set(612,get(390));
      set(613,get(391));
      set(614,get(392));
      set(615,get(393));
      set(616,get(394));
      break;
   case 5:
      set(609,get(399));
      set(610,get(400));
      set(611,get(401));
      set(612,get(402));
      set(613,get(403));
      set(614,get(404));
      set(615,get(405));
      set(616,get(406));
      break;
   case 6:
      set(609,get(411));
      set(610,get(412));
      set(611,get(413));
      set(612,get(414));
      set(613,get(415));
      set(614,get(416));
      set(615,get(417));
      set(616,get(418));
      break;
   case 7:
      set(609,get(423));
      set(610,get(424));
      set(611,get(425));
      set(612,get(426));
      set(613,get(427));
      set(614,get(428));
      set(615,get(429));
      set(616,get(430));
      break;
   case 8:
      set(609,get(435));
      set(610,get(436));
      set(611,get(437));
      set(612,get(438));
      set(613,get(439));
      set(614,get(440));
      set(615,get(441));
      set(616,get(442));
      break;
   case 9:
      set(609,get(606));
      set(610,get(581));
      set(611,get(587));
      set(612,get(593));
      set(613,get(608));
      set(614,get(572));
      set(615,0);
      set(616,0);
      break;
   case 10:
      set(609,get(459));
      set(610,get(460));
      set(611,get(461));
      set(612,get(462));
      set(613,get(463));
      set(614,get(464));
      set(615,get(465));
      set(616,get(466));
      break;
   case 11:
      set(609,1);
      set(610,1);
      set(611,1);
      set(612,1);
      set(613,1);
      set(614,1);
      set(615,1);
      set(616,1);
      break;
   case 12:
   case 14:
   case 15:
      set(609,0);
      set(610,0);
      set(611,0);
      set(612,0);
      set(613,0);
      set(614,0);
      set(615,0);
      set(616,0);
      break;
   case 13:
      set(609,1);
      set(610,0);
      set(611,0);
      set(612,0);
      set(613,0);
      set(614,0);
      set(615,0);
      set(616,0);
      break;
   }
   // mux (ALUCIN)
   uint32_t selector198 = 0b00;
   if (get(54)) selector198 |= 0b10;
   if (get(53)) selector198 |= 0b01;
   switch (selector198)
   {
   case 0:
      set(617,0);
      break;
   case 1:
      set(617,1);
      break;
   case 2:
      set(617,get(587));
      break;
   case 3:
      set(617,get(581));
      break;
   }
   // driver (ALUDRV)
   if (get(59))
   {
      set(625,get(486));
      set(624,get(485));
      set(623,get(484));
      set(622,get(483));
      set(621,get(482));
      set(620,get(481));
      set(619,get(480));
      set(618,get(479));
   }
   else
   {
      set(625,0);
      set(624,0);
      set(623,0);
      set(622,0);
      set(621,0);
      set(620,0);
      set(619,0);
      set(618,0);
   }
   // mux (NEXTADD)
   uint32_t selector200 = 0b000;
   if (get(41)) selector200 |= 0b100;
   if (get(40)) selector200 |= 0b010;
   if (get(39)) selector200 |= 0b001;
   switch (selector200)
   {
   case 0:
   case 6:
   case 7:
      set(626,0);
      set(627,0);
      set(628,0);
      set(629,0);
      set(630,0);
      set(631,0);
      set(632,0);
      set(633,0);
      break;
   case 1:
      set(626,1);
      set(627,0);
      set(628,0);
      set(629,0);
      set(630,0);
      set(631,0);
      set(632,0);
      set(633,0);
      break;
   case 2:
      set(626,0);
      set(627,1);
      set(628,0);
      set(629,0);
      set(630,0);
      set(631,0);
      set(632,0);
      set(633,0);
      break;
   case 3:
      set(626,1);
      set(627,1);
      set(628,1);
      set(629,1);
      set(630,1);
      set(631,1);
      set(632,1);
      set(633,1);
      break;
   case 4:
      set(626,0);
      set(627,1);
      set(628,1);
      set(629,1);
      set(630,1);
      set(631,1);
      set(632,1);
      set(633,1);
      break;
   case 5:
      set(626,get(169));
      set(627,get(170));
      set(628,get(171));
      set(629,get(172));
      set(630,get(173));
      set(631,get(174));
      set(632,get(175));
      set(633,get(176));
      break;
   }
   // adder (unnamed0201)
   uint32_t a201 = 0b00000000000000000;
   if (get(330)) a201 |= 0b01000000000000000;
   if (get(329)) a201 |= 0b00100000000000000;
   if (get(328)) a201 |= 0b00010000000000000;
   if (get(327)) a201 |= 0b00001000000000000;
   if (get(326)) a201 |= 0b00000100000000000;
   if (get(325)) a201 |= 0b00000010000000000;
   if (get(324)) a201 |= 0b00000001000000000;
   if (get(323)) a201 |= 0b00000000100000000;
   if (get(322)) a201 |= 0b00000000010000000;
   if (get(321)) a201 |= 0b00000000001000000;
   if (get(320)) a201 |= 0b00000000000100000;
   if (get(319)) a201 |= 0b00000000000010000;
   if (get(318)) a201 |= 0b00000000000001000;
   if (get(317)) a201 |= 0b00000000000000100;
   if (get(316)) a201 |= 0b00000000000000010;
   if (get(315)) a201 |= 0b00000000000000001;
   uint32_t b201 = 0b00000000000000000;
   if (get(633)) b201 |= 0b01000000000000000;
   if (get(633)) b201 |= 0b00100000000000000;
   if (get(633)) b201 |= 0b00010000000000000;
   if (get(633)) b201 |= 0b00001000000000000;
   if (get(633)) b201 |= 0b00000100000000000;
   if (get(633)) b201 |= 0b00000010000000000;
   if (get(633)) b201 |= 0b00000001000000000;
   if (get(633)) b201 |= 0b00000000100000000;
   if (get(633)) b201 |= 0b00000000010000000;
   if (get(632)) b201 |= 0b00000000001000000;
   if (get(631)) b201 |= 0b00000000000100000;
   if (get(630)) b201 |= 0b00000000000010000;
   if (get(629)) b201 |= 0b00000000000001000;
   if (get(628)) b201 |= 0b00000000000000100;
   if (get(627)) b201 |= 0b00000000000000010;
   if (get(626)) b201 |= 0b00000000000000001;
   uint32_t c201 = 0b0;
   auto sum201 = a201 + b201 + c201;
   set(650,(sum201 & 0b10000000000000000)?1:0);
   set(649,(sum201 & 0b01000000000000000)?1:0);
   set(648,(sum201 & 0b00100000000000000)?1:0);
   set(647,(sum201 & 0b00010000000000000)?1:0);
   set(646,(sum201 & 0b00001000000000000)?1:0);
   set(645,(sum201 & 0b00000100000000000)?1:0);
   set(644,(sum201 & 0b00000010000000000)?1:0);
   set(643,(sum201 & 0b00000001000000000)?1:0);
   set(642,(sum201 & 0b00000000100000000)?1:0);
   set(641,(sum201 & 0b00000000010000000)?1:0);
   set(640,(sum201 & 0b00000000001000000)?1:0);
   set(639,(sum201 & 0b00000000000100000)?1:0);
   set(638,(sum201 & 0b00000000000010000)?1:0);
   set(637,(sum201 & 0b00000000000001000)?1:0);
   set(636,(sum201 & 0b00000000000000100)?1:0);
   set(635,(sum201 & 0b00000000000000010)?1:0);
   set(634,(sum201 & 0b00000000000000001)?1:0);
   auto sign201 = 0b1000000000000000;
   auto overflow201 = (((a201&sign201)==(b201&sign201)) && ((a201&sign201)!=(sum201&sign201)))?1:0;
   set(651,overflow201);
   // mux (ADDROFF)
   uint32_t selector202 = 0b000;
   if (get(44)) selector202 |= 0b100;
   if (get(43)) selector202 |= 0b010;
   if (get(42)) selector202 |= 0b001;
   switch (selector202)
   {
   case 0:
      set(652,0);
      set(653,0);
      set(654,0);
      set(655,0);
      set(656,0);
      set(657,0);
      set(658,0);
      set(659,0);
      set(660,0);
      set(661,0);
      set(662,0);
      set(663,0);
      set(664,0);
      set(665,0);
      set(666,0);
      set(667,0);
      break;
   case 1:
      set(652,get(69));
      set(653,get(70));
      set(654,get(71));
      set(655,get(72));
      set(656,get(72));
      set(657,get(72));
      set(658,get(72));
      set(659,get(72));
      set(660,get(72));
      set(661,get(72));
      set(662,get(72));
      set(663,get(72));
      set(664,get(72));
      set(665,get(72));
      set(666,get(72));
      set(667,get(72));
      break;
   case 2:
      set(652,get(471));
      set(653,get(472));
      set(654,get(473));
      set(655,get(474));
      set(656,get(475));
      set(657,get(476));
      set(658,get(477));
      set(659,get(478));
      set(660,get(478));
      set(661,get(478));
      set(662,get(478));
      set(663,get(478));
      set(664,get(478));
      set(665,get(478));
      set(666,get(478));
      set(667,get(478));
      break;
   case 3:
      set(652,get(471));
      set(653,get(472));
      set(654,get(473));
      set(655,get(474));
      set(656,get(475));
      set(657,get(476));
      set(658,get(477));
      set(659,get(478));
      set(660,0);
      set(661,0);
      set(662,0);
      set(663,0);
      set(664,0);
      set(665,0);
      set(666,0);
      set(667,0);
      break;
   case 4:
      set(652,get(471));
      set(653,get(472));
      set(654,get(473));
      set(655,get(474));
      set(656,get(475));
      set(657,get(476));
      set(658,get(477));
      set(659,get(478));
      set(660,get(447));
      set(661,get(448));
      set(662,get(449));
      set(663,get(450));
      set(664,get(451));
      set(665,get(452));
      set(666,get(453));
      set(667,get(454));
      break;
   case 5:
      set(652,get(471));
      set(653,get(472));
      set(654,get(473));
      set(655,get(474));
      set(656,get(475));
      set(657,get(476));
      set(658,get(477));
      set(659,get(478));
      set(660,get(459));
      set(661,get(460));
      set(662,get(461));
      set(663,get(462));
      set(664,get(463));
      set(665,get(464));
      set(666,get(465));
      set(667,get(466));
      break;
   case 6:
      set(652,get(399));
      set(653,get(400));
      set(654,get(401));
      set(655,get(402));
      set(656,get(403));
      set(657,get(404));
      set(658,get(405));
      set(659,get(406));
      set(660,get(387));
      set(661,get(388));
      set(662,get(389));
      set(663,get(390));
      set(664,get(391));
      set(665,get(392));
      set(666,get(393));
      set(667,get(394));
      break;
   case 7:
      set(652,get(423));
      set(653,get(424));
      set(654,get(425));
      set(655,get(426));
      set(656,get(427));
      set(657,get(428));
      set(658,get(429));
      set(659,get(430));
      set(660,get(411));
      set(661,get(412));
      set(662,get(413));
      set(663,get(414));
      set(664,get(415));
      set(665,get(416));
      set(666,get(417));
      set(667,get(418));
      break;
   }
   // mux (BASEADDR)
   uint32_t selector203 = 0b000;
   if (get(38)) selector203 |= 0b100;
   if (get(37)) selector203 |= 0b010;
   if (get(36)) selector203 |= 0b001;
   switch (selector203)
   {
   case 0:
      set(668,get(351));
      set(669,get(352));
      set(670,get(353));
      set(671,get(354));
      set(672,get(355));
      set(673,get(356));
      set(674,get(357));
      set(675,get(358));
      set(676,get(337));
      set(677,get(338));
      set(678,get(339));
      set(679,get(340));
      set(680,get(341));
      set(681,get(342));
      set(682,get(343));
      set(683,get(344));
      break;
   case 1:
      set(668,get(375));
      set(669,get(376));
      set(670,get(377));
      set(671,get(378));
      set(672,get(379));
      set(673,get(380));
      set(674,get(381));
      set(675,get(382));
      set(676,get(363));
      set(677,get(364));
      set(678,get(365));
      set(679,get(366));
      set(680,get(367));
      set(681,get(368));
      set(682,get(369));
      set(683,get(370));
      break;
   case 2:
      set(668,get(399));
      set(669,get(400));
      set(670,get(401));
      set(671,get(402));
      set(672,get(403));
      set(673,get(404));
      set(674,get(405));
      set(675,get(406));
      set(676,get(387));
      set(677,get(388));
      set(678,get(389));
      set(679,get(390));
      set(680,get(391));
      set(681,get(392));
      set(682,get(393));
      set(683,get(394));
      break;
   case 3:
      set(668,get(423));
      set(669,get(424));
      set(670,get(425));
      set(671,get(426));
      set(672,get(427));
      set(673,get(428));
      set(674,get(429));
      set(675,get(430));
      set(676,get(411));
      set(677,get(412));
      set(678,get(413));
      set(679,get(414));
      set(680,get(415));
      set(681,get(416));
      set(682,get(417));
      set(683,get(418));
      break;
   case 4:
      set(668,get(471));
      set(669,get(472));
      set(670,get(473));
      set(671,get(474));
      set(672,get(475));
      set(673,get(476));
      set(674,get(477));
      set(675,get(478));
      set(676,get(447));
      set(677,get(448));
      set(678,get(449));
      set(679,get(450));
      set(680,get(451));
      set(681,get(452));
      set(682,get(453));
      set(683,get(454));
      break;
   case 5:
      set(668,get(471));
      set(669,get(472));
      set(670,get(473));
      set(671,get(474));
      set(672,get(475));
      set(673,get(476));
      set(674,get(477));
      set(675,get(478));
      set(676,get(459));
      set(677,get(460));
      set(678,get(461));
      set(679,get(462));
      set(680,get(463));
      set(681,get(464));
      set(682,get(465));
      set(683,get(466));
      break;
   case 6:
   case 7:
      set(668,0);
      set(669,0);
      set(670,0);
      set(671,0);
      set(672,0);
      set(673,0);
      set(674,0);
      set(675,0);
      set(676,0);
      set(677,0);
      set(678,0);
      set(679,0);
      set(680,0);
      set(681,0);
      set(682,0);
      set(683,0);
      break;
   }
   // adder (ADDADR)
   uint32_t a204 = 0b00000000000000000;
   if (get(683)) a204 |= 0b01000000000000000;
   if (get(682)) a204 |= 0b00100000000000000;
   if (get(681)) a204 |= 0b00010000000000000;
   if (get(680)) a204 |= 0b00001000000000000;
   if (get(679)) a204 |= 0b00000100000000000;
   if (get(678)) a204 |= 0b00000010000000000;
   if (get(677)) a204 |= 0b00000001000000000;
   if (get(676)) a204 |= 0b00000000100000000;
   if (get(675)) a204 |= 0b00000000010000000;
   if (get(674)) a204 |= 0b00000000001000000;
   if (get(673)) a204 |= 0b00000000000100000;
   if (get(672)) a204 |= 0b00000000000010000;
   if (get(671)) a204 |= 0b00000000000001000;
   if (get(670)) a204 |= 0b00000000000000100;
   if (get(669)) a204 |= 0b00000000000000010;
   if (get(668)) a204 |= 0b00000000000000001;
   uint32_t b204 = 0b00000000000000000;
   if (get(667)) b204 |= 0b01000000000000000;
   if (get(666)) b204 |= 0b00100000000000000;
   if (get(665)) b204 |= 0b00010000000000000;
   if (get(664)) b204 |= 0b00001000000000000;
   if (get(663)) b204 |= 0b00000100000000000;
   if (get(662)) b204 |= 0b00000010000000000;
   if (get(661)) b204 |= 0b00000001000000000;
   if (get(660)) b204 |= 0b00000000100000000;
   if (get(659)) b204 |= 0b00000000010000000;
   if (get(658)) b204 |= 0b00000000001000000;
   if (get(657)) b204 |= 0b00000000000100000;
   if (get(656)) b204 |= 0b00000000000010000;
   if (get(655)) b204 |= 0b00000000000001000;
   if (get(654)) b204 |= 0b00000000000000100;
   if (get(653)) b204 |= 0b00000000000000010;
   if (get(652)) b204 |= 0b00000000000000001;
   uint32_t c204 = 0b0;
   auto sum204 = a204 + b204 + c204;
   set(700,(sum204 & 0b10000000000000000)?1:0);
   set(699,(sum204 & 0b01000000000000000)?1:0);
   set(698,(sum204 & 0b00100000000000000)?1:0);
   set(697,(sum204 & 0b00010000000000000)?1:0);
   set(696,(sum204 & 0b00001000000000000)?1:0);
   set(695,(sum204 & 0b00000100000000000)?1:0);
   set(694,(sum204 & 0b00000010000000000)?1:0);
   set(693,(sum204 & 0b00000001000000000)?1:0);
   set(692,(sum204 & 0b00000000100000000)?1:0);
   set(691,(sum204 & 0b00000000010000000)?1:0);
   set(690,(sum204 & 0b00000000001000000)?1:0);
   set(689,(sum204 & 0b00000000000100000)?1:0);
   set(688,(sum204 & 0b00000000000010000)?1:0);
   set(687,(sum204 & 0b00000000000001000)?1:0);
   set(686,(sum204 & 0b00000000000000100)?1:0);
   set(685,(sum204 & 0b00000000000000010)?1:0);
   set(684,(sum204 & 0b00000000000000001)?1:0);
   auto sign204 = 0b1000000000000000;
   auto overflow204 = (((a204&sign204)==(b204&sign204)) && ((a204&sign204)!=(sum204&sign204)))?1:0;
   set(701,overflow204);
   // driver (ADDR)
   if (get(718))
   {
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
      set(706,get(688));
      set(705,get(687));
      set(704,get(686));
      set(703,get(685));
      set(702,get(684));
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
      set(709,0);
      set(708,0);
      set(707,0);
      set(706,0);
      set(705,0);
      set(704,0);
      set(703,0);
      set(702,0);
   }
   // or (unnamed0206)
   set(718,(get(34)|get(35)));
   // memory (RAM)
   uint32_t address207 = 0b0000000000000000;
   if (get(717)) address207 |= 0b1000000000000000;
   if (get(716)) address207 |= 0b0100000000000000;
   if (get(715)) address207 |= 0b0010000000000000;
   if (get(714)) address207 |= 0b0001000000000000;
   if (get(713)) address207 |= 0b0000100000000000;
   if (get(712)) address207 |= 0b0000010000000000;
   if (get(711)) address207 |= 0b0000001000000000;
   if (get(710)) address207 |= 0b0000000100000000;
   if (get(709)) address207 |= 0b0000000010000000;
   if (get(708)) address207 |= 0b0000000001000000;
   if (get(707)) address207 |= 0b0000000000100000;
   if (get(706)) address207 |= 0b0000000000010000;
   if (get(705)) address207 |= 0b0000000000001000;
   if (get(704)) address207 |= 0b0000000000000100;
   if (get(703)) address207 |= 0b0000000000000010;
   if (get(702)) address207 |= 0b0000000000000001;
   address207 *= 1;
   uint64_t word207 = 0;
   if (((1-get(728))&get(727)))
   {
      set(726,mem207[address207] & 0b10000000);
      set(725,mem207[address207] & 0b01000000);
      set(724,mem207[address207] & 0b00100000);
      set(723,mem207[address207] & 0b00010000);
      set(722,mem207[address207] & 0b00001000);
      set(721,mem207[address207] & 0b00000100);
      set(720,mem207[address207] & 0b00000010);
      set(719,mem207[address207++] & 0b00000001);
   }
   else
   {
      set(726,0);
      set(725,0);
      set(724,0);
      set(723,0);
      set(722,0);
      set(721,0);
      set(720,0);
      set(719,0);
   }
   if ((1-get(727)))
   {
      uint8_t word;
      word = 0;
      if (get(176)) word |= 0b10000000;
      if (get(175)) word |= 0b01000000;
      if (get(174)) word |= 0b00100000;
      if (get(173)) word |= 0b00010000;
      if (get(172)) word |= 0b00001000;
      if (get(171)) word |= 0b00000100;
      if (get(170)) word |= 0b00000010;
      if (get(169)) word |= 0b00000001;
      mem207[address207++] = word;
   }
   // not (unnamed0208)
   set(727,(1-get(35)));
   // not (unnamed0209)
   set(728,(1-get(34)));
   if (isrising(3))
   {
      // reset (RESET)
      static int countdown1 = 5;
      if (countdown1 > 0)
         countdown1--;
      set(4, countdown1 == 0);
   }
   if (isrising(123))
   {
      // clockedlatch (unnamed0015)
      set(105,get(135));
      set(104,get(134));
      set(103,get(133));
      set(102,get(132));
      set(101,get(131));
      set(100,get(130));
      set(99,get(129));
      set(98,get(128));
      set(97,get(127));
      set(96,get(126));
      // clockedlatch (CYCLES)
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
      set(194,get(228));
      set(193,get(227));
   }
   if (isrising(336))
   {
      // clockedlatch (PCH)
      set(344,get(250));
      set(343,get(249));
      set(342,get(248));
      set(341,get(247));
      set(340,get(246));
      set(339,get(245));
      set(338,get(244));
      set(337,get(243));
   }
   if (isrising(350))
   {
      // clockedlatch (PCL)
      set(358,get(258));
      set(357,get(257));
      set(356,get(256));
      set(355,get(255));
      set(354,get(254));
      set(353,get(253));
      set(352,get(252));
      set(351,get(251));
   }
   if (isrising(362))
   {
      // clockedlatch (SPH)
      set(370,get(266));
      set(369,get(265));
      set(368,get(264));
      set(367,get(263));
      set(366,get(262));
      set(365,get(261));
      set(364,get(260));
      set(363,get(259));
   }
   if (isrising(374))
   {
      // clockedlatch (SPL)
      set(382,get(274));
      set(381,get(273));
      set(380,get(272));
      set(379,get(271));
      set(378,get(270));
      set(377,get(269));
      set(376,get(268));
      set(375,get(267));
   }
   if (isrising(386))
   {
      // clockedlatch (XH)
      set(394,get(282));
      set(393,get(281));
      set(392,get(280));
      set(391,get(279));
      set(390,get(278));
      set(389,get(277));
      set(388,get(276));
      set(387,get(275));
   }
   if (isrising(398))
   {
      // clockedlatch (XL)
      set(406,get(290));
      set(405,get(289));
      set(404,get(288));
      set(403,get(287));
      set(402,get(286));
      set(401,get(285));
      set(400,get(284));
      set(399,get(283));
   }
   if (isrising(410))
   {
      // clockedlatch (YH)
      set(418,get(282));
      set(417,get(281));
      set(416,get(280));
      set(415,get(279));
      set(414,get(278));
      set(413,get(277));
      set(412,get(276));
      set(411,get(275));
   }
   if (isrising(422))
   {
      // clockedlatch (YL)
      set(430,get(290));
      set(429,get(289));
      set(428,get(288));
      set(427,get(287));
      set(426,get(286));
      set(425,get(285));
      set(424,get(284));
      set(423,get(283));
   }
   if (isrising(434))
   {
      // clockedlatch (A)
      set(442,get(314));
      set(441,get(313));
      set(440,get(312));
      set(439,get(311));
      set(438,get(310));
      set(437,get(309));
      set(436,get(308));
      set(435,get(307));
   }
   if (isrising(446))
   {
      // clockedlatch (TH1)
      set(454,get(306));
      set(453,get(305));
      set(452,get(304));
      set(451,get(303));
      set(450,get(302));
      set(449,get(301));
      set(448,get(300));
      set(447,get(299));
   }
   if (isrising(458))
   {
      // clockedlatch (TH2)
      set(466,get(298));
      set(465,get(297));
      set(464,get(296));
      set(463,get(295));
      set(462,get(294));
      set(461,get(293));
      set(460,get(292));
      set(459,get(291));
   }
   if (isrising(470))
   {
      // clockedlatch (TL)
      set(478,get(314));
      set(477,get(313));
      set(476,get(312));
      set(475,get(311));
      set(474,get(310));
      set(473,get(309));
      set(472,get(308));
      set(471,get(307));
   }
   if (isrising(571))
   {
      // dff (E)
      set(572,get(567));
      set(573,(1-get(567)));
   }
   if (isrising(580))
   {
      // dff (N)
      set(581,get(574));
      set(582,(1-get(574)));
   }
   if (isrising(586))
   {
      // dff (C)
      set(587,get(575));
      set(588,(1-get(575)));
   }
   if (isrising(592))
   {
      // dff (V)
      set(593,get(576));
      set(594,(1-get(576)));
   }
   if (isrising(605))
   {
      // dff (Z)
      set(606,get(601));
      set(607,(1-get(601)));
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
      0x40,0x00,0x44,0x00,0x47,0x00,0x4B,0x00,0x4F,0x00,0x52,0x00,0x58,0x00,0x5E,0x00,
      0x64,0x00,0x66,0x00,0x68,0x00,0x6A,0x00,0x6C,0x00,0x6E,0x00,0x70,0x00,0x75,0x00,
      0x7A,0x00,0x7E,0x00,0x81,0x00,0x85,0x00,0x89,0x00,0x8C,0x00,0x92,0x00,0x98,0x00,
      0x9E,0x00,0xA0,0x00,0xA2,0x00,0xA4,0x00,0xA6,0x00,0xA8,0x00,0xAA,0x00,0xAF,0x00,
      0xB4,0x00,0xB9,0x00,0x10,0x00,0xBD,0x00,0xC2,0x00,0xC6,0x00,0x10,0x00,0x10,0x00,
      0xCD,0x00,0xD0,0x00,0xD3,0x00,0x10,0x00,0xD7,0x00,0x10,0x00,0xDB,0x00,0xE0,0x00,
      0xE5,0x00,0xEA,0x00,0x10,0x00,0xEE,0x00,0xF3,0x00,0xF7,0x00,0x10,0x00,0x10,0x00,
      0x10,0x00,0xFE,0x01,0x01,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x01,
      0x05,0x01,0x0A,0x01,0x0E,0x00,0x10,0x01,0x13,0x01,0x17,0x00,0x10,0x00,0x10,0x01,
      0x1E,0x01,0x21,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x01,
      0x24,0x01,0x29,0x01,0x2D,0x00,0x10,0x01,0x32,0x01,0x36,0x00,0x10,0x00,0x10,0x01,
      0x3D,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x01,
      0x40,0x01,0x44,0x01,0x48,0x01,0x4B,0x01,0x4E,0x00,0x10,0x00,0x10,0x00,0x10,0x01,
      0x51,0x01,0x55,0x01,0x59,0x01,0x5C,0x01,0x5F,0x00,0x10,0x00,0x10,0x01,0x62,0x00,
      0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,
      0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,
      0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,
      0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,
      0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,
      0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,
      0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,
      0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,
      0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,
      0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x01,
      0x66,0x00,0x10,0x01,0x67,0x00,0x10,0x01,0x68,0x00,0x10,0x01,0x6A,0x01,0x6B,0x01,
      0x69,0x01,0x6C,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x01,0x6D,0x01,0x71,0x01,
      0x74,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x01,0x77,0x00,0x10,0x00,0x10,0x01,
      0x7C,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x01,
      0x81,0x01,0x84,0x00,0x10,0x00,0x10,0x01,0x87,0x01,0x8A,0x00,0x10,0x00,0x10,0x00,
      0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10
   };
   memcpy(mem13 + 1, delta13_1, 511);
   // memory (UCODESTORE) init
   static const uint8_t delta14_1[] = {
      0x0F,0x00,0x00,0x2C,0x00,0x40,0x00,0x1F,0x1F,0x10,0x70,0x30,0x02,0x49,0x19,0x00,
      0x00,0x20,0x78,0x00,0x00,0x09,0x19,0x00,0x00,0x38
   };
   memcpy(mem14 + 1, delta14_1, 26);
   mem14[31] = 0x21;
   static const uint8_t delta14_64[] = {
      0x10,0x00,0xC0,0x78,0x26,0x00,0x01,0x66,0x00,0x00,0xC0,0x78,0x06,0x00,0x01,0x66,
      0x00,0x00,0xC0,0x78,0x02,0x00,0x01,0x66,0x00,0x00,0x10,0x60,0x00,0x00,0x09,0x19,
      0x00,0x00,0x20,0x68,0x00,0x00,0x09,0x19,0x00,0x00,0x38
   };
   memcpy(mem14 + 64, delta14_64, 43);
   mem14[111] = 0x21;
   static const uint8_t delta14_128[] = {
      0x10,0x00,0xC0,0x78,0x26,0x00,0x01,0x66,0x00,0x00,0xC0,0x78,0x06,0x00,0x01,0x66,
      0x00,0x00,0xC0,0x78,0x02,0x00,0x01,0x66,0x00,0x00,0x10,0x50,0x00,0x00,0x09,0x19,
      0x00,0x00,0x20,0x58,0x00,0x00,0x09,0x19,0x00,0x00,0x38
   };
   memcpy(mem14 + 128, delta14_128, 43);
   static const uint8_t delta14_175[] = {
      0x21,0x00,0x00,0x38
   };
   memcpy(mem14 + 175, delta14_175, 4);
   static const uint8_t delta14_183[] = {
      0x21,0x03,0x10,0x30,0x00,0x00,0x21,0x00,0x21,0x00,0x00,0x38
   };
   memcpy(mem14 + 183, delta14_183, 12);
   static const uint8_t delta14_199[] = {
      0x21,0x00,0x01,0x30,0x00,0x00,0x00,0x20,0x21,0x00,0x02,0x30,0x00,0x00,0x00,0x20,
      0x21,0x02,0x00,0x38,0x04,0x00,0x00,0x00,0x21,0x00,0x04,0x30,0x00,0x00,0x00,0x20,
      0x21,0x00,0x08,0x30,0x00,0x00,0x00,0x20,0x21,0x02,0x00,0x38,0x06,0x00,0x00,0x00,
      0x21,0x00,0x03
   };
   memcpy(mem14 + 199, delta14_199, 51);
   static const uint8_t delta14_255[] = {
      0x04,0x02,0x00,0x38,0x04,0x00,0x00,0x00,0x21,0x00,0x00,0x70,0x00,0x00,0x00,0x10,
      0x21,0x00,0x00,0xB0,0x00,0x00,0x00,0x10,0x21,0x00,0x00,0x38
   };
   memcpy(mem14 + 255, delta14_255, 28);
   static const uint8_t delta14_287[] = {
      0x21,0x00,0x00,0xC0
   };
   memcpy(mem14 + 287, delta14_287, 4);
   static const uint8_t delta14_295[] = {
      0x08,0x00,0x00,0x38
   };
   memcpy(mem14 + 295, delta14_295, 4);
   static const uint8_t delta14_303[] = {
      0x21,0x00,0x00,0xC0,0x78,0x22,0x00,0x01,0x66,0x00,0x00,0x38
   };
   memcpy(mem14 + 303, delta14_303, 12);
   static const uint8_t delta14_319[] = {
      0x21,0x00,0x00,0xC0,0x78,0x26,0x00,0x01,0x66,0x00,0x00,0x38
   };
   memcpy(mem14 + 319, delta14_319, 12);
   static const uint8_t delta14_335[] = {
      0x21,0x00,0x00,0xC0,0x78,0x22,0x00,0x01,0x66,0x00,0x00,0xC0,0x78,0x12,0x00,0x01,
      0x66,0x00,0x00,0xC0,0x78,0x16,0x00,0x01,0x66,0x00,0x00,0xC0,0x78,0x1A,0x00,0x01,
      0x66,0x00,0x00,0xC0,0x78,0x1E,0x00,0x01,0x66,0x00,0x00,0xC0,0x78,0x26,0x00,0x01,
      0x66,0x00,0x00,0xC0,0x78,0x02,0x00,0x01,0x66,0x00,0x00,0xC0,0x78,0x06,0x00,0x01,
      0x66,0x00,0x00,0x38
   };
   memcpy(mem14 + 335, delta14_335, 68);
   static const uint8_t delta14_407[] = {
      0x21,0x03,0x10,0xC0,0x00,0x00,0x21,0x00,0x25,0x00,0x00,0x38
   };
   memcpy(mem14 + 407, delta14_407, 12);
   static const uint8_t delta14_423[] = {
      0x21,0x1F,0x00,0xC0,0x03,0x40,0x00,0x00,0x25,0x00,0x00,0x38
   };
   memcpy(mem14 + 423, delta14_423, 12);
   static const uint8_t delta14_439[] = {
      0x21,0x00,0x00,0xE0,0x00,0x00,0x00,0x08,0x25,0x00,0x00,0xD0,0x00,0x00,0x00,0x08,
      0x25,0x1F,0x00,0xC0,0x03,0x40,0x00,0x00,0x25,0x00,0x08,0xC0,0x00,0x00,0x00,0x20,
      0x25,0x00,0x04,0xC0,0x00,0x00,0x00,0x20,0x25,0x00,0x02,0xC0,0x00,0x00,0x00,0x20,
      0x25,0x00,0x01,0xC0,0x00,0x00,0x00,0x20,0x25,0x00,0x10,0xC0,0x00,0x00,0x21,0x00,
      0x25,0x00,0x00,0x38
   };
   memcpy(mem14 + 439, delta14_439, 68);
   static const uint8_t delta14_511[] = {
      0x21,0x00,0x20,0x30,0x00,0x00,0x01,0x00,0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,
      0x21,0x03,0x10,0x00,0x00,0x00,0x22,0x00,0x11,0x00,0x00,0x38
   };
   memcpy(mem14 + 511, delta14_511, 28);
   static const uint8_t delta14_543[] = {
      0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,0x21,0x03,0x10,0x00,0x00,0x00,0x22,0x03,
      0x05,0x00,0x00,0x38
   };
   memcpy(mem14 + 543, delta14_543, 20);
   static const uint8_t delta14_567[] = {
      0x21,0x00,0x20,0x30,0x00,0x00,0x01,0x00,0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,
      0x21,0x03,0x10,0x00,0x00,0x00,0x22,0x06,0x11,0x00,0x00,0x38
   };
   memcpy(mem14 + 567, delta14_567, 28);
   static const uint8_t delta14_599[] = {
      0x21,0x00,0x20,0x30,0x00,0x00,0x01,0x00,0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,
      0x21,0x03,0x10,0x00,0x00,0x00,0x22,0x07,0x11,0x00,0x00,0x38
   };
   memcpy(mem14 + 599, delta14_599, 28);
   static const uint8_t delta14_631[] = {
      0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,0x21,0x03,0x10,0x00,0x00,0x00,0x22,0x02,
      0x01,0x00,0x00,0x38
   };
   memcpy(mem14 + 631, delta14_631, 20);
   static const uint8_t delta14_655[] = {
      0x21,0x00,0x20,0x30,0x00,0x00,0x01,0x00,0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,
      0x21,0x00,0xE0
   };
   memcpy(mem14 + 655, delta14_655, 19);
   static const uint8_t delta14_679[] = {
      0x31,0x00,0x80,0x00,0x00,0x00,0x01,0x00,0x11,0x03,0x10,0x00,0x00,0x00,0x22,0x00,
      0x15,0x00,0x00,0x38
   };
   memcpy(mem14 + 679, delta14_679, 20);
   static const uint8_t delta14_703[] = {
      0x21,0x00,0x20,0x30,0x00,0x00,0x01,0x00,0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,
      0x21,0x00,0xE0
   };
   memcpy(mem14 + 703, delta14_703, 19);
   static const uint8_t delta14_726[] = {
      0x06,0x31,0x00,0x80,0x00,0x00,0x00,0x01,0x06,0x11,0x03,0x10,0x00,0x00,0x00,0x22,
      0x00,0x15,0x00,0x00,0x38
   };
   memcpy(mem14 + 726, delta14_726, 21);
   static const uint8_t delta14_751[] = {
      0x21,0x00,0x20,0x30,0x00,0x00,0x01,0x00,0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,
      0x21,0x00,0xE0
   };
   memcpy(mem14 + 751, delta14_751, 19);
   static const uint8_t delta14_774[] = {
      0x07,0x31,0x00,0x80,0x00,0x00,0x00,0x01,0x07,0x11,0x03,0x10,0x00,0x00,0x00,0x22,
      0x00,0x15,0x00,0x00,0x38
   };
   memcpy(mem14 + 774, delta14_774, 21);
   static const uint8_t delta14_799[] = {
      0x21,0x03,0x10,0x00,0x00,0x00,0x22,0x00,0x09,0x00,0x00,0x38
   };
   memcpy(mem14 + 799, delta14_799, 12);
   static const uint8_t delta14_815[] = {
      0x21,0x03,0x10,0x00,0x00,0x00,0x22,0x00,0x0D,0x00,0x00,0x38
   };
   memcpy(mem14 + 815, delta14_815, 12);
   static const uint8_t delta14_831[] = {
      0x21,0x03,0x13,0x00,0x00,0x00,0x22,0x00,0x29,0x00,0x00,0x38
   };
   memcpy(mem14 + 831, delta14_831, 12);
   static const uint8_t delta14_847[] = {
      0x21,0x03,0x1C,0x00,0x00,0x00,0x22,0x00,0x2D,0x00,0x00,0x38
   };
   memcpy(mem14 + 847, delta14_847, 12);
   static const uint8_t delta14_863[] = {
      0x21,0x03,0x13,0x00,0x78,0x00,0x22,0x01,0x69,0x00,0x00,0x38
   };
   memcpy(mem14 + 863, delta14_863, 12);
   static const uint8_t delta14_879[] = {
      0x21,0x03,0x1C,0x00,0x78,0x00,0x22,0x01,0x6D,0x00,0x00,0x38
   };
   memcpy(mem14 + 879, delta14_879, 12);
   static const uint8_t delta14_895[] = {
      0x21,0x00,0x20,0x30,0x00,0x00,0x01,0x00,0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,
      0x21,0x03,0x40,0x00,0x00,0x34,0xC0,0x80,0x11
   };
   memcpy(mem14 + 895, delta14_895, 25);
   static const uint8_t delta14_924[] = {
      0x2A,0x00,0x00,0x12,0x00,0x00,0x38
   };
   memcpy(mem14 + 924, delta14_924, 7);
   static const uint8_t delta14_935[] = {
      0x21,0x00,0x20,0x30,0x00,0x00,0x01,0x00,0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,
      0x21,0x03,0x40,0x00,0x00,0x2C,0xC0,0x80,0x11
   };
   memcpy(mem14 + 935, delta14_935, 25);
   static const uint8_t delta14_964[] = {
      0x2A,0x00,0x00,0x12,0x00,0x00,0x38
   };
   memcpy(mem14 + 964, delta14_964, 7);
   static const uint8_t delta14_975[] = {
      0x21,0x00,0x20,0x30,0x00,0x00,0x01,0x00,0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,
      0x21
   };
   memcpy(mem14 + 975, delta14_975, 17);
   static const uint8_t delta14_996[] = {
      0x22,0x00,0x00,0x12,0x00,0x00,0x38
   };
   memcpy(mem14 + 996, delta14_996, 7);
   static const uint8_t delta14_1007[] = {
      0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,0x21
   };
   memcpy(mem14 + 1007, delta14_1007, 9);
   static const uint8_t delta14_1020[] = {
      0x22,0x00,0x03,0x06,0x00,0x00,0x38
   };
   memcpy(mem14 + 1020, delta14_1020, 7);
   static const uint8_t delta14_1031[] = {
      0x21,0x00,0x20,0x30,0x00,0x00,0x01,0x00,0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,
      0x21
   };
   memcpy(mem14 + 1031, delta14_1031, 17);
   static const uint8_t delta14_1052[] = {
      0x22,0x00,0x06,0x12,0x00,0x00,0x38
   };
   memcpy(mem14 + 1052, delta14_1052, 7);
   static const uint8_t delta14_1063[] = {
      0x21,0x00,0x20,0x30,0x00,0x00,0x01,0x00,0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,
      0x21
   };
   memcpy(mem14 + 1063, delta14_1063, 17);
   static const uint8_t delta14_1084[] = {
      0x22,0x00,0x07,0x12,0x00,0x00,0x38
   };
   memcpy(mem14 + 1084, delta14_1084, 7);
   static const uint8_t delta14_1095[] = {
      0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,0x21
   };
   memcpy(mem14 + 1095, delta14_1095, 9);
   static const uint8_t delta14_1108[] = {
      0x22,0x00,0x02,0x02,0x00,0x00,0x38
   };
   memcpy(mem14 + 1108, delta14_1108, 7);
   static const uint8_t delta14_1119[] = {
      0x21,0x00,0x20,0x30,0x00,0x00,0x01,0x00,0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,
      0x21,0x00,0xE0
   };
   memcpy(mem14 + 1119, delta14_1119, 19);
   static const uint8_t delta14_1143[] = {
      0x31,0x00,0x80,0x00,0x00,0x00,0x01,0x00,0x11
   };
   memcpy(mem14 + 1143, delta14_1143, 9);
   static const uint8_t delta14_1156[] = {
      0x22,0x00,0x00,0x16,0x00,0x00,0x38
   };
   memcpy(mem14 + 1156, delta14_1156, 7);
   static const uint8_t delta14_1167[] = {
      0x21,0x00,0x20,0x30,0x00,0x00,0x01,0x00,0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,
      0x21,0x00,0xE0
   };
   memcpy(mem14 + 1167, delta14_1167, 19);
   static const uint8_t delta14_1190[] = {
      0x06,0x31,0x00,0x80,0x00,0x00,0x00,0x01,0x06,0x11
   };
   memcpy(mem14 + 1190, delta14_1190, 10);
   static const uint8_t delta14_1204[] = {
      0x22,0x00,0x00,0x16,0x00,0x00,0x38
   };
   memcpy(mem14 + 1204, delta14_1204, 7);
   static const uint8_t delta14_1215[] = {
      0x21,0x00,0x20,0x30,0x00,0x00,0x01,0x00,0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,
      0x21,0x00,0xE0
   };
   memcpy(mem14 + 1215, delta14_1215, 19);
   static const uint8_t delta14_1238[] = {
      0x07,0x31,0x00,0x80,0x00,0x00,0x00,0x01,0x07,0x11
   };
   memcpy(mem14 + 1238, delta14_1238, 10);
   static const uint8_t delta14_1252[] = {
      0x22,0x00,0x00,0x16,0x00,0x00,0x38
   };
   memcpy(mem14 + 1252, delta14_1252, 7);
   mem14[1263] = 0x21;
   static const uint8_t delta14_1268[] = {
      0x22,0x00,0x00,0x0A,0x00,0x00,0x38
   };
   memcpy(mem14 + 1268, delta14_1268, 7);
   mem14[1279] = 0x21;
   static const uint8_t delta14_1284[] = {
      0x22,0x00,0x00,0x0E,0x00,0x00,0x38
   };
   memcpy(mem14 + 1284, delta14_1284, 7);
   static const uint8_t delta14_1295[] = {
      0x21,0x00,0x03,0x00,0x00,0x22,0x00,0x00,0x2A,0x00,0x00,0x38
   };
   memcpy(mem14 + 1295, delta14_1295, 12);
   static const uint8_t delta14_1311[] = {
      0x21,0x00,0x0C,0x00,0x00,0x22,0x00,0x00,0x2E,0x00,0x00,0x38
   };
   memcpy(mem14 + 1311, delta14_1311, 12);
   static const uint8_t delta14_1327[] = {
      0x21,0x00,0x03,0x00,0x78,0x22,0x00,0x01,0x6A,0x00,0x00,0x38
   };
   memcpy(mem14 + 1327, delta14_1327, 12);
   static const uint8_t delta14_1343[] = {
      0x21,0x00,0x0C,0x00,0x78,0x22,0x00,0x01,0x6E,0x00,0x00,0x38
   };
   memcpy(mem14 + 1343, delta14_1343, 12);
   static const uint8_t delta14_1359[] = {
      0x21,0x00,0x20,0x30,0x00,0x00,0x01,0x00,0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,
      0x21,0x03,0x40,0x00,0x00,0x34,0xC0,0x86,0x11
   };
   memcpy(mem14 + 1359, delta14_1359, 25);
   static const uint8_t delta14_1388[] = {
      0x2A,0x00,0x06,0x12,0x00,0x00,0x38
   };
   memcpy(mem14 + 1388, delta14_1388, 7);
   static const uint8_t delta14_1399[] = {
      0x21,0x00,0x20,0x30,0x00,0x00,0x01,0x00,0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,
      0x21,0x03,0x40,0x00,0x00,0x34,0xC0,0x87,0x11
   };
   memcpy(mem14 + 1399, delta14_1399, 25);
   static const uint8_t delta14_1428[] = {
      0x2A,0x00,0x07,0x12,0x00,0x00,0x38
   };
   memcpy(mem14 + 1428, delta14_1428, 7);
   static const uint8_t delta14_1439[] = {
      0x21,0x00,0x20,0x30,0x00,0x00,0x01,0x00,0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,
      0x21,0x00,0xA1
   };
   memcpy(mem14 + 1439, delta14_1439, 19);
   static const uint8_t delta14_1462[] = {
      0x20,0x31,0x00,0x02
   };
   memcpy(mem14 + 1462, delta14_1462, 4);
   static const uint8_t delta14_1470[] = {
      0x20,0x11,0x02,0x00,0x38,0x04,0x00,0x00,0x00,0x21,0x00,0x80,0x30,0x00,0x00,0x01,
      0x00,0x21,0x00,0xA1,0x00,0x00,0x00,0x04,0x23,0x25,0x00,0x02
   };
   memcpy(mem14 + 1470, delta14_1470, 28);
   static const uint8_t delta14_1502[] = {
      0x20,0x11,0x02,0x00,0x38,0x04,0x00,0x00,0x00,0x21,0x00,0x20,0x30,0x00,0x00,0x01,
      0x00,0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,0x21,0x00,0xA1
   };
   memcpy(mem14 + 1502, delta14_1502, 28);
   static const uint8_t delta14_1534[] = {
      0x27,0x31,0x00,0x02
   };
   memcpy(mem14 + 1534, delta14_1534, 4);
   static const uint8_t delta14_1542[] = {
      0x27,0x11,0x02,0x00,0x38,0x04,0x00,0x00,0x00,0x21,0x00,0x80,0x30,0x00,0x00,0x01,
      0x00,0x21,0x00,0xA1,0x00,0x00,0x00,0x04,0x22,0x21,0x00,0x02
   };
   memcpy(mem14 + 1542, delta14_1542, 28);
   static const uint8_t delta14_1574[] = {
      0x20,0x11,0x02,0x00,0x38,0x04,0x00,0x00,0x00,0x21,0x00,0x20,0x30,0x00,0x00,0x01,
      0x00,0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,0x21,0x00,0xE0
   };
   memcpy(mem14 + 1574, delta14_1574, 28);
   static const uint8_t delta14_1607[] = {
      0x31,0x00,0x80,0x00,0x00,0x00,0x01,0x00,0x11,0x00,0xA1
   };
   memcpy(mem14 + 1607, delta14_1607, 11);
   static const uint8_t delta14_1622[] = {
      0x20,0x35,0x00,0x02
   };
   memcpy(mem14 + 1622, delta14_1622, 4);
   static const uint8_t delta14_1630[] = {
      0x20,0x11,0x02,0x00,0x38,0x04,0x00,0x00,0x00,0x21,0x00,0xA1
   };
   memcpy(mem14 + 1630, delta14_1630, 12);
   static const uint8_t delta14_1646[] = {
      0x20,0x29,0x00,0x02
   };
   memcpy(mem14 + 1646, delta14_1646, 4);
   static const uint8_t delta14_1654[] = {
      0x20,0x11,0x02,0x00,0x38,0x04,0x00,0x00,0x00,0x21,0x00,0xA1
   };
   memcpy(mem14 + 1654, delta14_1654, 12);
   static const uint8_t delta14_1670[] = {
      0x20,0x2D,0x00,0x02
   };
   memcpy(mem14 + 1670, delta14_1670, 4);
   static const uint8_t delta14_1678[] = {
      0x20,0x11,0x02,0x00,0x38,0x04,0x00,0x00,0x00,0x21,0x00,0x20,0x30,0x00,0x00,0x01,
      0x00,0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,0x21
   };
   memcpy(mem14 + 1678, delta14_1678, 26);
   static const uint8_t delta14_1708[] = {
      0x32,0x00,0x06,0x12,0x00,0x00,0x38
   };
   memcpy(mem14 + 1708, delta14_1708, 7);
   static const uint8_t delta14_1719[] = {
      0x21,0x00,0x20,0x30,0x00,0x00,0x01,0x00,0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,
      0x21
   };
   memcpy(mem14 + 1719, delta14_1719, 17);
   static const uint8_t delta14_1740[] = {
      0x32,0x00,0x07,0x12,0x00,0x00,0x38
   };
   memcpy(mem14 + 1740, delta14_1740, 7);
   static const uint8_t delta14_1751[] = {
      0x21,0x00,0x20,0x30,0x00,0x00,0x01,0x00,0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,
      0x21,0x03,0x40,0x00,0x00,0x2C,0xC0,0x86,0x11
   };
   memcpy(mem14 + 1751, delta14_1751, 25);
   static const uint8_t delta14_1780[] = {
      0x2A,0x00,0x06,0x12,0x00,0x00,0x38
   };
   memcpy(mem14 + 1780, delta14_1780, 7);
   static const uint8_t delta14_1791[] = {
      0x21,0x00,0x20,0x30,0x00,0x00,0x01,0x00,0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,
      0x21,0x03,0x40,0x00,0x00,0x2C,0xC0,0x87,0x11
   };
   memcpy(mem14 + 1791, delta14_1791, 25);
   static const uint8_t delta14_1820[] = {
      0x2A,0x00,0x07,0x12,0x00,0x00,0x38
   };
   memcpy(mem14 + 1820, delta14_1820, 7);
   static const uint8_t delta14_1831[] = {
      0x21,0x00,0x20,0x30,0x00,0x00,0x01,0x00,0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,
      0x21
   };
   memcpy(mem14 + 1831, delta14_1831, 17);
   static const uint8_t delta14_1852[] = {
      0x12,0x00,0x00,0x12,0x00,0x00,0x00,0x08,0x16,0x00,0x01,0x12,0x00,0x00,0x38
   };
   memcpy(mem14 + 1852, delta14_1852, 15);
   static const uint8_t delta14_1871[] = {
      0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,0x21,0x00,0xA0,0x00,0x00,0x12,0x04,0x03,
      0x26
   };
   memcpy(mem14 + 1871, delta14_1871, 17);
   static const uint8_t delta14_1892[] = {
      0x16,0x00,0x00,0x12,0x00,0x00,0x38
   };
   memcpy(mem14 + 1892, delta14_1892, 7);
   static const uint8_t delta14_1903[] = {
      0x21,0x00,0x20,0x30,0x00,0x00,0x01,0x00,0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,
      0x21,0x00,0xA0,0x00,0x00,0x12,0x04,0x07,0x32
   };
   memcpy(mem14 + 1903, delta14_1903, 25);
   static const uint8_t delta14_1932[] = {
      0x16,0x00,0x00,0x12,0x00,0x00,0x38
   };
   memcpy(mem14 + 1932, delta14_1932, 7);
   static const uint8_t delta14_1943[] = {
      0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,0x21,0x00,0xA0,0x00,0x00,0x12,0x04,0x02,
      0x22
   };
   memcpy(mem14 + 1943, delta14_1943, 17);
   static const uint8_t delta14_1964[] = {
      0x16,0x00,0x00,0x12,0x00,0x00,0x38
   };
   memcpy(mem14 + 1964, delta14_1964, 7);
   static const uint8_t delta14_1975[] = {
      0x21,0x00,0x20,0x30,0x00,0x00,0x01,0x00,0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,
      0x21,0x00,0xE0
   };
   memcpy(mem14 + 1975, delta14_1975, 19);
   static const uint8_t delta14_1999[] = {
      0x31,0x00,0x80,0x00,0x00,0x00,0x01,0x00,0x11
   };
   memcpy(mem14 + 1999, delta14_1999, 9);
   static const uint8_t delta14_2012[] = {
      0x12,0x00,0x00,0x16,0x00,0x00,0x00,0x08,0x16,0x00,0x01,0x16,0x00,0x00,0x38
   };
   memcpy(mem14 + 2012, delta14_2012, 15);
   mem14[2031] = 0x21;
   static const uint8_t delta14_2036[] = {
      0x12,0x00,0x00,0x0E,0x00,0x00,0x00,0x08,0x16,0x00,0x01,0x0E,0x00,0x00,0x38
   };
   memcpy(mem14 + 2036, delta14_2036, 15);
   static const uint8_t delta14_2055[] = {
      0x21,0x00,0x20,0x30,0x00,0x00,0x01,0x00,0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,
      0x21
   };
   memcpy(mem14 + 2055, delta14_2055, 17);
   static const uint8_t delta14_2076[] = {
      0x32,0x00,0x00,0x12,0x00,0x00,0x38
   };
   memcpy(mem14 + 2076, delta14_2076, 7);
   static const uint8_t delta14_2087[] = {
      0x21,0x00,0x20,0x30,0x00,0x00,0x01,0x00,0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,
      0x21,0x00,0x04
   };
   memcpy(mem14 + 2087, delta14_2087, 19);
   static const uint8_t delta14_2110[] = {
      0x20,0x11,0x00,0x08,0x00,0x08,0x00,0x00,0x21,0x11,0x02,0x00,0x38,0x06,0x00,0x00,
      0x00,0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,0x21,0x00,0xA4,0x00,0x00,0x00,0x04,
      0x23,0x25,0x00,0x08
   };
   memcpy(mem14 + 2110, delta14_2110, 36);
   static const uint8_t delta14_2150[] = {
      0x20,0x11,0x02,0x00,0x38,0x06,0x00,0x00,0x00,0x21,0x00,0x20,0x30,0x00,0x00,0x01,
      0x00,0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,0x21,0x00,0xA4
   };
   memcpy(mem14 + 2150, delta14_2150, 28);
   static const uint8_t delta14_2182[] = {
      0x26,0x31,0x00,0x08
   };
   memcpy(mem14 + 2182, delta14_2182, 4);
   static const uint8_t delta14_2190[] = {
      0x26,0x11,0x02,0x00,0x38,0x06,0x00,0x00,0x00,0x21,0x00,0x80,0x30,0x00,0x00,0x01,
      0x00,0x21,0x00,0xA4,0x00,0x00,0x00,0x04,0x22,0x21,0x00,0x08
   };
   memcpy(mem14 + 2190, delta14_2190, 28);
   static const uint8_t delta14_2222[] = {
      0x20,0x11,0x02,0x00,0x38,0x06,0x00,0x00,0x00,0x21,0x00,0x20,0x30,0x00,0x00,0x01,
      0x00,0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,0x21,0x00,0xE0
   };
   memcpy(mem14 + 2222, delta14_2222, 28);
   static const uint8_t delta14_2255[] = {
      0x31,0x00,0x80,0x00,0x00,0x00,0x01,0x00,0x11,0x00,0xA4
   };
   memcpy(mem14 + 2255, delta14_2255, 11);
   static const uint8_t delta14_2270[] = {
      0x20,0x35,0x00,0x08
   };
   memcpy(mem14 + 2270, delta14_2270, 4);
   static const uint8_t delta14_2278[] = {
      0x20,0x11,0x02,0x00,0x38,0x06,0x00,0x00,0x00,0x21,0x00,0xA4
   };
   memcpy(mem14 + 2278, delta14_2278, 12);
   static const uint8_t delta14_2294[] = {
      0x20,0x29,0x00,0x08
   };
   memcpy(mem14 + 2294, delta14_2294, 4);
   static const uint8_t delta14_2302[] = {
      0x20,0x11,0x02,0x00,0x38,0x06,0x00,0x00,0x00,0x21,0x00,0xA4
   };
   memcpy(mem14 + 2302, delta14_2302, 12);
   static const uint8_t delta14_2318[] = {
      0x20,0x2D,0x00,0x08
   };
   memcpy(mem14 + 2318, delta14_2318, 4);
   static const uint8_t delta14_2326[] = {
      0x20,0x11,0x02,0x00,0x38,0x06,0x00,0x00,0x00,0x21,0x00,0x20,0x30,0x00,0x00,0x01,
      0x00,0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,0x21
   };
   memcpy(mem14 + 2326, delta14_2326, 26);
   static const uint8_t delta14_2356[] = {
      0x1A,0x00,0x00,0x12,0x00,0x00,0x00,0x08,0x1E,0x00,0x01,0x12,0x00,0x00,0x38
   };
   memcpy(mem14 + 2356, delta14_2356, 15);
   static const uint8_t delta14_2375[] = {
      0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,0x21,0x00,0xA0,0x00,0x00,0x1A,0x04,0x03,
      0x26
   };
   memcpy(mem14 + 2375, delta14_2375, 17);
   static const uint8_t delta14_2396[] = {
      0x1E,0x00,0x00,0x12,0x00,0x00,0x38
   };
   memcpy(mem14 + 2396, delta14_2396, 7);
   static const uint8_t delta14_2407[] = {
      0x21,0x00,0x20,0x30,0x00,0x00,0x01,0x00,0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,
      0x21,0x00,0xA0,0x00,0x00,0x1A,0x04,0x06,0x32
   };
   memcpy(mem14 + 2407, delta14_2407, 25);
   static const uint8_t delta14_2436[] = {
      0x1E,0x00,0x00,0x12,0x00,0x00,0x38
   };
   memcpy(mem14 + 2436, delta14_2436, 7);
   static const uint8_t delta14_2447[] = {
      0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,0x21,0x00,0xA0,0x00,0x00,0x1A,0x04,0x02,
      0x22
   };
   memcpy(mem14 + 2447, delta14_2447, 17);
   static const uint8_t delta14_2468[] = {
      0x1E,0x00,0x00,0x12,0x00,0x00,0x38
   };
   memcpy(mem14 + 2468, delta14_2468, 7);
   static const uint8_t delta14_2479[] = {
      0x21,0x00,0x20,0x30,0x00,0x00,0x01,0x00,0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,
      0x21,0x00,0xE0
   };
   memcpy(mem14 + 2479, delta14_2479, 19);
   static const uint8_t delta14_2503[] = {
      0x31,0x00,0x80,0x00,0x00,0x00,0x01,0x00,0x11
   };
   memcpy(mem14 + 2503, delta14_2503, 9);
   static const uint8_t delta14_2516[] = {
      0x1A,0x00,0x00,0x16,0x00,0x00,0x00,0x08,0x1E,0x00,0x01,0x16,0x00,0x00,0x38
   };
   memcpy(mem14 + 2516, delta14_2516, 15);
   mem14[2535] = 0x21;
   static const uint8_t delta14_2540[] = {
      0x1A,0x00,0x00,0x0A,0x00,0x00,0x00,0x08,0x1E,0x00,0x01,0x0A,0x00,0x00,0x38
   };
   memcpy(mem14 + 2540, delta14_2540, 15);
   static const uint8_t delta14_2559[] = {
      0x21,0x00,0x20,0x30,0x00,0x00,0x01,0x00,0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,
      0x21,0x00,0x03,0x00,0x00,0x00,0x04,0x04,0x08,0x02,0x00,0x38,0x04,0x00,0x00,0x00,
      0x21,0x00,0x20,0x30,0x00,0x00,0x01,0x00,0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,
      0x21,0x00,0x03,0x00,0x00,0x00,0x04,0x04,0x0C,0x02,0x00,0x38,0x04,0x00,0x00,0x00,
      0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,0x21,0x00,0x03,0x00,0x00,0x00,0x04,0x03,
      0x04,0x02,0x00,0x38,0x04,0x00,0x00,0x00,0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,
      0x21,0x00,0x03,0x00,0x00,0x00,0x04,0x03,0x00,0x02,0x00,0x38,0x04,0x00,0x00,0x00,
      0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,0x21,0x00,0x03,0x00,0x00,0x00,0x04,0x03,
      0x0C,0x02,0x00,0x38,0x04,0x00,0x00,0x00,0x21,0x00,0x20,0x30,0x00,0x00,0x01,0x00,
      0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,0x21,0x00,0x0C,0x00,0x00,0x00,0x04,0x04,
      0x08,0x02,0x00,0x38,0x06,0x00,0x00,0x00,0x21,0x00,0x20,0x30,0x00,0x00,0x01,0x00,
      0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,0x21,0x00,0x0C,0x00,0x00,0x00,0x04,0x04,
      0x0C,0x02,0x00,0x38,0x06,0x00,0x00,0x00,0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,
      0x21,0x00,0x0C,0x00,0x00,0x00,0x04,0x03,0x04,0x02,0x00,0x38,0x06,0x00,0x00,0x00,
      0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,0x21,0x00,0x0C,0x00,0x00,0x00,0x04,0x03,
      0x00,0x02,0x00,0x38,0x06,0x00,0x00,0x00,0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,
      0x21,0x00,0x0C,0x00,0x00,0x00,0x04,0x03,0x0C,0x02,0x00,0x38,0x06,0x00,0x00,0x00,
      0x21,0x00,0xA0
   };
   memcpy(mem14 + 2559, delta14_2559, 275);
   static const uint8_t delta14_2839[] = {
      0x0C,0x00,0x0C
   };
   memcpy(mem14 + 2839, delta14_2839, 3);
   static const uint8_t delta14_2847[] = {
      0x08,0x00,0x03
   };
   memcpy(mem14 + 2847, delta14_2847, 3);
   static const uint8_t delta14_2855[] = {
      0x10,0x00,0x00,0x38
   };
   memcpy(mem14 + 2855, delta14_2855, 4);
   static const uint8_t delta14_2863[] = {
      0x21,0x07,0x10,0x38,0x00,0x21,0x12,0x00,0x21,0x07,0x10,0x38,0x00,0x21,0x32,0x00,
      0x21,0x07,0x10,0x38,0x00,0x21,0x3A,0x00,0x21,0x10,0x00,0x38,0x00,0x80,0x00,0x00,
      0x21,0x04,0x00,0x38,0x00,0x2D,0x00,0x00,0x21,0x04,0x00,0x38,0x00,0x31,0x00,0x00,
      0x21,0x10,0x00,0x38
   };
   memcpy(mem14 + 2863, delta14_2863, 52);
   static const uint8_t delta14_2919[] = {
      0x21,0x00,0x00,0xD0,0x00,0x00,0x00,0x08,0x25,0x00,0x00,0xE0,0x00,0x00,0x00,0x08,
      0x25,0x1F,0x00,0xC0,0x03,0x40,0x00,0x00,0x25,0x00,0x00,0x38
   };
   memcpy(mem14 + 2919, delta14_2919, 28);
   static const uint8_t delta14_2951[] = {
      0x21,0x00,0x00,0xD0,0x00,0x00,0x00,0x08,0x25,0x00,0x00,0xE0,0x00,0x00,0x00,0x08,
      0x25,0x00,0x00,0x38
   };
   memcpy(mem14 + 2951, delta14_2951, 20);
   static const uint8_t delta14_2975[] = {
      0x21,0x00,0xA0,0x10,0x00,0x00,0x00,0x08,0x21,0x00,0xA0,0x20,0x00,0x00,0x00,0x08,
      0x31,0x00,0x00,0x38
   };
   memcpy(mem14 + 2975, delta14_2975, 20);
   static const uint8_t delta14_2999[] = {
      0x21,0x00,0x20,0x30,0x00,0x00,0x01,0x00,0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,
      0x21,0x00,0xA0,0x10,0x00,0x00,0x00,0x08,0x31,0x00,0x00,0x20,0x00,0x00,0x00,0x08,
      0x11,0x00,0x00,0x38
   };
   memcpy(mem14 + 2999, delta14_2999, 36);
   static const uint8_t delta14_3039[] = {
      0x21,0x00,0x20,0x30,0x00,0x00,0x01,0x00,0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,
      0x21,0x00,0x00,0xC0,0x78,0x06,0x00,0x01,0x66,0x00,0x00,0xC0,0x78,0x02,0x00,0x01,
      0x66,0x00,0x00,0x38
   };
   memcpy(mem14 + 3039, delta14_3039, 36);
   static const uint8_t delta14_3079[] = {
      0x31,0x00,0x80,0x30,0x90,0x00,0x01,0x00,0x21,0x00,0x00,0x38
   };
   memcpy(mem14 + 3079, delta14_3079, 12);
   static const uint8_t delta14_3095[] = {
      0x21,0x00,0x00,0x38,0x00,0x00,0x04,0x02,0x21,0x00,0x80,0x31,0x10,0x00,0x01,0x00,
      0x21,0x00,0x00,0x38
   };
   memcpy(mem14 + 3095, delta14_3095, 20);
   static const uint8_t delta14_3119[] = {
      0x21,0x00,0x00,0x38,0x00,0x00,0x04,0x02,0x21,0x00,0x80,0x32,0x90,0x00,0x01,0x00,
      0x21,0x00,0x00,0x38
   };
   memcpy(mem14 + 3119, delta14_3119, 20);
   static const uint8_t delta14_3143[] = {
      0x21,0x00,0x00,0x38,0x00,0x00,0x04,0x02,0x21,0x00,0x80,0x33,0x10,0x00,0x01,0x00,
      0x21,0x00,0x00,0x38
   };
   memcpy(mem14 + 3143, delta14_3143, 20);
   static const uint8_t delta14_3167[] = {
      0x21,0x00,0x00,0x38,0x00,0x00,0x04,0x02,0x21
   };
   memcpy(mem14 + 3167, delta14_3167, 9);
   // memory (RAM) init
   static const uint8_t delta207_4092[] = {
      0x12,0x34,0x00,0x00,0x50,0xFF,0xFA
   };
   memcpy(mem207 + 4092, delta207_4092, 7);
   static const uint8_t delta207_4160[] = {
      0x10,0x50,0x10,0x51,0x10,0x52,0x10,0x53,0x10,0x54,0x10,0x55
   };
   memcpy(mem207 + 4160, delta207_4160, 12);
   static const uint8_t delta207_4177[] = {
      0x01,0x02,0x03,0x84,0xF5,0x06,0x07,0x08
   };
   memcpy(mem207 + 4177, delta207_4177, 8);
   static const uint8_t delta207_4352[] = {
      0x01,0x55,0xDE
   };
   memcpy(mem207 + 4352, delta207_4352, 3);
   static const uint8_t delta207_4611[] = {
      0x81,0x00,0xDE
   };
   memcpy(mem207 + 4611, delta207_4611, 3);
   static const uint8_t delta207_65530[] = {
      0x12,0x03,0x11,0x00,0x10
   };
   memcpy(mem207 + 65530, delta207_65530, 5);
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
   return get(124);
}

int ds_get_load()
{
   return get(77);
}

int ds_get_reset()
{
   return get(122);
}

uint32_t ds_get_A()
{
   uint32_t v = 0b00000000;
   if (get(442)) v |= 0b10000000;
   if (get(441)) v |= 0b01000000;
   if (get(440)) v |= 0b00100000;
   if (get(439)) v |= 0b00010000;
   if (get(438)) v |= 0b00001000;
   if (get(437)) v |= 0b00000100;
   if (get(436)) v |= 0b00000010;
   if (get(435)) v |= 0b00000001;
   return v;
}

uint32_t ds_get_PC()
{
   uint32_t v = 0b0000000000000000;
   if (get(344)) v |= 0b1000000000000000;
   if (get(343)) v |= 0b0100000000000000;
   if (get(342)) v |= 0b0010000000000000;
   if (get(341)) v |= 0b0001000000000000;
   if (get(340)) v |= 0b0000100000000000;
   if (get(339)) v |= 0b0000010000000000;
   if (get(338)) v |= 0b0000001000000000;
   if (get(337)) v |= 0b0000000100000000;
   if (get(358)) v |= 0b0000000010000000;
   if (get(357)) v |= 0b0000000001000000;
   if (get(356)) v |= 0b0000000000100000;
   if (get(355)) v |= 0b0000000000010000;
   if (get(354)) v |= 0b0000000000001000;
   if (get(353)) v |= 0b0000000000000100;
   if (get(352)) v |= 0b0000000000000010;
   if (get(351)) v |= 0b0000000000000001;
   return v;
}

uint32_t ds_get_SP()
{
   uint32_t v = 0b0000000000000000;
   if (get(370)) v |= 0b1000000000000000;
   if (get(369)) v |= 0b0100000000000000;
   if (get(368)) v |= 0b0010000000000000;
   if (get(367)) v |= 0b0001000000000000;
   if (get(366)) v |= 0b0000100000000000;
   if (get(365)) v |= 0b0000010000000000;
   if (get(364)) v |= 0b0000001000000000;
   if (get(363)) v |= 0b0000000100000000;
   if (get(382)) v |= 0b0000000010000000;
   if (get(381)) v |= 0b0000000001000000;
   if (get(380)) v |= 0b0000000000100000;
   if (get(379)) v |= 0b0000000000010000;
   if (get(378)) v |= 0b0000000000001000;
   if (get(377)) v |= 0b0000000000000100;
   if (get(376)) v |= 0b0000000000000010;
   if (get(375)) v |= 0b0000000000000001;
   return v;
}

uint32_t ds_get_T1()
{
   uint32_t v = 0b0000000000000000;
   if (get(454)) v |= 0b1000000000000000;
   if (get(453)) v |= 0b0100000000000000;
   if (get(452)) v |= 0b0010000000000000;
   if (get(451)) v |= 0b0001000000000000;
   if (get(450)) v |= 0b0000100000000000;
   if (get(449)) v |= 0b0000010000000000;
   if (get(448)) v |= 0b0000001000000000;
   if (get(447)) v |= 0b0000000100000000;
   if (get(478)) v |= 0b0000000010000000;
   if (get(477)) v |= 0b0000000001000000;
   if (get(476)) v |= 0b0000000000100000;
   if (get(475)) v |= 0b0000000000010000;
   if (get(474)) v |= 0b0000000000001000;
   if (get(473)) v |= 0b0000000000000100;
   if (get(472)) v |= 0b0000000000000010;
   if (get(471)) v |= 0b0000000000000001;
   return v;
}

uint32_t ds_get_T2()
{
   uint32_t v = 0b0000000000000000;
   if (get(466)) v |= 0b1000000000000000;
   if (get(465)) v |= 0b0100000000000000;
   if (get(464)) v |= 0b0010000000000000;
   if (get(463)) v |= 0b0001000000000000;
   if (get(462)) v |= 0b0000100000000000;
   if (get(461)) v |= 0b0000010000000000;
   if (get(460)) v |= 0b0000001000000000;
   if (get(459)) v |= 0b0000000100000000;
   if (get(478)) v |= 0b0000000010000000;
   if (get(477)) v |= 0b0000000001000000;
   if (get(476)) v |= 0b0000000000100000;
   if (get(475)) v |= 0b0000000000010000;
   if (get(474)) v |= 0b0000000000001000;
   if (get(473)) v |= 0b0000000000000100;
   if (get(472)) v |= 0b0000000000000010;
   if (get(471)) v |= 0b0000000000000001;
   return v;
}

uint32_t ds_get_X()
{
   uint32_t v = 0b0000000000000000;
   if (get(418)) v |= 0b1000000000000000;
   if (get(417)) v |= 0b0100000000000000;
   if (get(416)) v |= 0b0010000000000000;
   if (get(415)) v |= 0b0001000000000000;
   if (get(414)) v |= 0b0000100000000000;
   if (get(413)) v |= 0b0000010000000000;
   if (get(412)) v |= 0b0000001000000000;
   if (get(411)) v |= 0b0000000100000000;
   if (get(430)) v |= 0b0000000010000000;
   if (get(429)) v |= 0b0000000001000000;
   if (get(428)) v |= 0b0000000000100000;
   if (get(427)) v |= 0b0000000000010000;
   if (get(426)) v |= 0b0000000000001000;
   if (get(425)) v |= 0b0000000000000100;
   if (get(424)) v |= 0b0000000000000010;
   if (get(423)) v |= 0b0000000000000001;
   return v;
}

uint32_t ds_get_Y()
{
   uint32_t v = 0b0000000000000000;
   if (get(394)) v |= 0b1000000000000000;
   if (get(393)) v |= 0b0100000000000000;
   if (get(392)) v |= 0b0010000000000000;
   if (get(391)) v |= 0b0001000000000000;
   if (get(390)) v |= 0b0000100000000000;
   if (get(389)) v |= 0b0000010000000000;
   if (get(388)) v |= 0b0000001000000000;
   if (get(387)) v |= 0b0000000100000000;
   if (get(406)) v |= 0b0000000010000000;
   if (get(405)) v |= 0b0000000001000000;
   if (get(404)) v |= 0b0000000000100000;
   if (get(403)) v |= 0b0000000000010000;
   if (get(402)) v |= 0b0000000000001000;
   if (get(401)) v |= 0b0000000000000100;
   if (get(400)) v |= 0b0000000000000010;
   if (get(399)) v |= 0b0000000000000001;
   return v;
}

uint32_t ds_get_busaddr()
{
   uint32_t v = 0b0000000000000000;
   if (get(717)) v |= 0b1000000000000000;
   if (get(716)) v |= 0b0100000000000000;
   if (get(715)) v |= 0b0010000000000000;
   if (get(714)) v |= 0b0001000000000000;
   if (get(713)) v |= 0b0000100000000000;
   if (get(712)) v |= 0b0000010000000000;
   if (get(711)) v |= 0b0000001000000000;
   if (get(710)) v |= 0b0000000100000000;
   if (get(709)) v |= 0b0000000010000000;
   if (get(708)) v |= 0b0000000001000000;
   if (get(707)) v |= 0b0000000000100000;
   if (get(706)) v |= 0b0000000000010000;
   if (get(705)) v |= 0b0000000000001000;
   if (get(704)) v |= 0b0000000000000100;
   if (get(703)) v |= 0b0000000000000010;
   if (get(702)) v |= 0b0000000000000001;
   return v;
}

uint32_t ds_get_busdata()
{
   uint32_t v = 0b00000000;
   if (get(176)) v |= 0b10000000;
   if (get(175)) v |= 0b01000000;
   if (get(174)) v |= 0b00100000;
   if (get(173)) v |= 0b00010000;
   if (get(172)) v |= 0b00001000;
   if (get(171)) v |= 0b00000100;
   if (get(170)) v |= 0b00000010;
   if (get(169)) v |= 0b00000001;
   return v;
}

uint32_t ds_get_cycles()
{
   uint32_t v = 0b0000000000000000;
   if (get(208)) v |= 0b1000000000000000;
   if (get(207)) v |= 0b0100000000000000;
   if (get(206)) v |= 0b0010000000000000;
   if (get(205)) v |= 0b0001000000000000;
   if (get(204)) v |= 0b0000100000000000;
   if (get(203)) v |= 0b0000010000000000;
   if (get(202)) v |= 0b0000001000000000;
   if (get(201)) v |= 0b0000000100000000;
   if (get(200)) v |= 0b0000000010000000;
   if (get(199)) v |= 0b0000000001000000;
   if (get(198)) v |= 0b0000000000100000;
   if (get(197)) v |= 0b0000000000010000;
   if (get(196)) v |= 0b0000000000001000;
   if (get(195)) v |= 0b0000000000000100;
   if (get(194)) v |= 0b0000000000000010;
   if (get(193)) v |= 0b0000000000000001;
   return v;
}

uint32_t ds_get_flags()
{
   uint32_t v = 0b00000000;
   if (get(572)) v |= 0b00100000;
   if (get(608)) v |= 0b00010000;
   if (get(593)) v |= 0b00001000;
   if (get(587)) v |= 0b00000100;
   if (get(581)) v |= 0b00000010;
   if (get(606)) v |= 0b00000001;
   return v;
}

uint64_t ds_get_ucode()
{
   uint64_t v = 0b00000000000000000000000000000000000000000000000000000000000000;
   if (get(95)) v |= 0b10000000000000000000000000000000000000000000000000000000000000;
   if (get(94)) v |= 0b01000000000000000000000000000000000000000000000000000000000000;
   if (get(93)) v |= 0b00100000000000000000000000000000000000000000000000000000000000;
   if (get(92)) v |= 0b00010000000000000000000000000000000000000000000000000000000000;
   if (get(91)) v |= 0b00001000000000000000000000000000000000000000000000000000000000;
   if (get(90)) v |= 0b00000100000000000000000000000000000000000000000000000000000000;
   if (get(89)) v |= 0b00000010000000000000000000000000000000000000000000000000000000;
   if (get(88)) v |= 0b00000001000000000000000000000000000000000000000000000000000000;
   if (get(87)) v |= 0b00000000100000000000000000000000000000000000000000000000000000;
   if (get(86)) v |= 0b00000000010000000000000000000000000000000000000000000000000000;
   if (get(85)) v |= 0b00000000001000000000000000000000000000000000000000000000000000;
   if (get(84)) v |= 0b00000000000100000000000000000000000000000000000000000000000000;
   if (get(83)) v |= 0b00000000000010000000000000000000000000000000000000000000000000;
   if (get(82)) v |= 0b00000000000001000000000000000000000000000000000000000000000000;
   if (get(81)) v |= 0b00000000000000100000000000000000000000000000000000000000000000;
   if (get(80)) v |= 0b00000000000000010000000000000000000000000000000000000000000000;
   if (get(79)) v |= 0b00000000000000001000000000000000000000000000000000000000000000;
   if (get(78)) v |= 0b00000000000000000100000000000000000000000000000000000000000000;
   if (get(77)) v |= 0b00000000000000000010000000000000000000000000000000000000000000;
   if (get(76)) v |= 0b00000000000000000001000000000000000000000000000000000000000000;
   if (get(75)) v |= 0b00000000000000000000100000000000000000000000000000000000000000;
   if (get(74)) v |= 0b00000000000000000000010000000000000000000000000000000000000000;
   if (get(73)) v |= 0b00000000000000000000001000000000000000000000000000000000000000;
   if (get(72)) v |= 0b00000000000000000000000100000000000000000000000000000000000000;
   if (get(71)) v |= 0b00000000000000000000000010000000000000000000000000000000000000;
   if (get(70)) v |= 0b00000000000000000000000001000000000000000000000000000000000000;
   if (get(69)) v |= 0b00000000000000000000000000100000000000000000000000000000000000;
   if (get(68)) v |= 0b00000000000000000000000000010000000000000000000000000000000000;
   if (get(67)) v |= 0b00000000000000000000000000001000000000000000000000000000000000;
   if (get(66)) v |= 0b00000000000000000000000000000100000000000000000000000000000000;
   if (get(65)) v |= 0b00000000000000000000000000000010000000000000000000000000000000;
   if (get(64)) v |= 0b00000000000000000000000000000001000000000000000000000000000000;
   if (get(63)) v |= 0b00000000000000000000000000000000100000000000000000000000000000;
   if (get(62)) v |= 0b00000000000000000000000000000000010000000000000000000000000000;
   if (get(61)) v |= 0b00000000000000000000000000000000001000000000000000000000000000;
   if (get(60)) v |= 0b00000000000000000000000000000000000100000000000000000000000000;
   if (get(59)) v |= 0b00000000000000000000000000000000000010000000000000000000000000;
   if (get(58)) v |= 0b00000000000000000000000000000000000001000000000000000000000000;
   if (get(57)) v |= 0b00000000000000000000000000000000000000100000000000000000000000;
   if (get(56)) v |= 0b00000000000000000000000000000000000000010000000000000000000000;
   if (get(55)) v |= 0b00000000000000000000000000000000000000001000000000000000000000;
   if (get(54)) v |= 0b00000000000000000000000000000000000000000100000000000000000000;
   if (get(53)) v |= 0b00000000000000000000000000000000000000000010000000000000000000;
   if (get(52)) v |= 0b00000000000000000000000000000000000000000001000000000000000000;
   if (get(51)) v |= 0b00000000000000000000000000000000000000000000100000000000000000;
   if (get(50)) v |= 0b00000000000000000000000000000000000000000000010000000000000000;
   if (get(49)) v |= 0b00000000000000000000000000000000000000000000001000000000000000;
   if (get(48)) v |= 0b00000000000000000000000000000000000000000000000100000000000000;
   if (get(47)) v |= 0b00000000000000000000000000000000000000000000000010000000000000;
   if (get(46)) v |= 0b00000000000000000000000000000000000000000000000001000000000000;
   if (get(45)) v |= 0b00000000000000000000000000000000000000000000000000100000000000;
   if (get(44)) v |= 0b00000000000000000000000000000000000000000000000000010000000000;
   if (get(43)) v |= 0b00000000000000000000000000000000000000000000000000001000000000;
   if (get(42)) v |= 0b00000000000000000000000000000000000000000000000000000100000000;
   if (get(41)) v |= 0b00000000000000000000000000000000000000000000000000000010000000;
   if (get(40)) v |= 0b00000000000000000000000000000000000000000000000000000001000000;
   if (get(39)) v |= 0b00000000000000000000000000000000000000000000000000000000100000;
   if (get(38)) v |= 0b00000000000000000000000000000000000000000000000000000000010000;
   if (get(37)) v |= 0b00000000000000000000000000000000000000000000000000000000001000;
   if (get(36)) v |= 0b00000000000000000000000000000000000000000000000000000000000100;
   if (get(35)) v |= 0b00000000000000000000000000000000000000000000000000000000000010;
   if (get(34)) v |= 0b00000000000000000000000000000000000000000000000000000000000001;
   return v;
}

uint32_t ds_get_ucodeaddr()
{
   uint32_t v = 0b0000000000;
   if (get(105)) v |= 0b1000000000;
   if (get(104)) v |= 0b0100000000;
   if (get(103)) v |= 0b0010000000;
   if (get(102)) v |= 0b0001000000;
   if (get(101)) v |= 0b0000100000;
   if (get(100)) v |= 0b0000010000;
   if (get(99)) v |= 0b0000001000;
   if (get(98)) v |= 0b0000000100;
   if (get(97)) v |= 0b0000000010;
   if (get(96)) v |= 0b0000000001;
   return v;
}

uint32_t ds_get_ucodenext()
{
   uint32_t v = 0b0000000000;
   if (get(135)) v |= 0b1000000000;
   if (get(134)) v |= 0b0100000000;
   if (get(133)) v |= 0b0010000000;
   if (get(132)) v |= 0b0001000000;
   if (get(131)) v |= 0b0000100000;
   if (get(130)) v |= 0b0000010000;
   if (get(129)) v |= 0b0000001000;
   if (get(128)) v |= 0b0000000100;
   if (get(127)) v |= 0b0000000010;
   if (get(126)) v |= 0b0000000001;
   return v;
}

void ds_set_irq(int v)
{
   set(wiresnow, 5, v);
}

