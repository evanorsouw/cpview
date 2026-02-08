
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

static uint8_t mem14[512];
static uint8_t mem15[8192];
static uint8_t mem207[65536];

static void ds_step()
{
   // mux (unnamed0008)
   uint32_t selector8 = 0b0000;
   if (get(77)) selector8 |= 0b1000;
   if (get(76)) selector8 |= 0b0100;
   if (get(75)) selector8 |= 0b0010;
   if (get(74)) selector8 |= 0b0001;
   switch (selector8)
   {
   case 0:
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
      set(19,get(587));
      break;
   case 6:
      set(19,get(22));
      break;
   case 7:
      set(19,get(593));
      break;
   case 8:
      set(19,get(23));
      break;
   case 9:
      set(19,get(608));
      break;
   case 10:
      set(19,get(24));
      break;
   }
   // not (unnamed0009)
   set(20,(1-get(606)));
   // not (unnamed0010)
   set(21,(1-get(581)));
   // not (unnamed0011)
   set(22,(1-get(587)));
   // not (unnamed0012)
   set(23,(1-get(593)));
   // not (unnamed0013)
   set(24,(1-get(608)));
   // memory (UCODEADDRSTORE)
   uint32_t address14 = 0b00000000;
   if (get(177)) address14 |= 0b10000000;
   if (get(176)) address14 |= 0b01000000;
   if (get(175)) address14 |= 0b00100000;
   if (get(174)) address14 |= 0b00010000;
   if (get(173)) address14 |= 0b00001000;
   if (get(172)) address14 |= 0b00000100;
   if (get(171)) address14 |= 0b00000010;
   if (get(170)) address14 |= 0b00000001;
   address14 *= 2;
   uint64_t word14 = 0;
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
   // memory (UCODESTORE)
   uint32_t address15 = 0b0000000000;
   if (get(106)) address15 |= 0b1000000000;
   if (get(105)) address15 |= 0b0100000000;
   if (get(104)) address15 |= 0b0010000000;
   if (get(103)) address15 |= 0b0001000000;
   if (get(102)) address15 |= 0b0000100000;
   if (get(101)) address15 |= 0b0000010000;
   if (get(100)) address15 |= 0b0000001000;
   if (get(99)) address15 |= 0b0000000100;
   if (get(98)) address15 |= 0b0000000010;
   if (get(97)) address15 |= 0b0000000001;
   address15 *= 8;
   uint64_t word15 = 0;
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
   // mux (ADDRMUX)
   uint32_t selector23 = 0b00;
   if (get(145)) selector23 |= 0b10;
   if (get(147)) selector23 |= 0b01;
   switch (selector23)
   {
   case 0:
      set(127,get(158));
      set(128,get(159));
      set(129,get(160));
      set(130,get(161));
      set(131,get(162));
      set(132,get(163));
      set(133,get(164));
      set(134,get(165));
      set(135,get(166));
      set(136,get(167));
      break;
   case 1:
      set(127,get(25));
      set(128,get(26));
      set(129,get(27));
      set(130,get(28));
      set(131,get(29));
      set(132,get(30));
      set(133,get(31));
      set(134,get(32));
      set(135,get(33));
      set(136,get(34));
      break;
   case 2:
      set(127,get(148));
      set(128,get(149));
      set(129,get(150));
      set(130,get(151));
      set(131,get(152));
      set(132,get(153));
      set(133,get(154));
      set(134,get(155));
      set(135,get(156));
      set(136,get(157));
      break;
   case 3:
      set(127,0);
      set(128,0);
      set(129,0);
      set(130,0);
      set(131,0);
      set(132,0);
      set(133,0);
      set(134,0);
      set(135,0);
      set(136,0);
      break;
   }
   // mux (JMPMUX)
   uint32_t selector24 = 0b0;
   if (get(19)) selector24 |= 0b1;
   switch (selector24)
   {
   case 0:
      set(137,1);
      set(138,0);
      set(139,0);
      set(140,0);
      break;
   case 1:
      set(137,get(70));
      set(138,get(71));
      set(139,get(72));
      set(140,get(73));
      break;
   }
   // not (unnamed0025)
   set(141,(1-get(5)));
   // and (unnamed0026)
   set(142,(get(120)&get(141)));
   // and (unnamed0027)
   set(143,(get(142)&get(78)));
   // not (unnamed0028)
   set(144,(1-get(4)));
   // or (unnamed0029)
   set(145,(get(144)|get(143)));
   // not (unnamed0030)
   set(146,(1-get(145)));
   // and (unnamed0031)
   set(147,(get(78)&get(146)));
   // mux (HWVECTORMUX)
   uint32_t selector32 = 0b0;
   if (get(4)) selector32 |= 0b1;
   switch (selector32)
   {
   case 0:
      set(148,0);
      set(149,0);
      set(150,0);
      set(151,0);
      set(152,0);
      set(153,0);
      set(154,0);
      set(155,0);
      set(156,0);
      set(157,0);
      break;
   case 1:
      set(148,0);
      set(149,0);
      set(150,0);
      set(151,1);
      set(152,0);
      set(153,0);
      set(154,0);
      set(155,0);
      set(156,0);
      set(157,0);
      break;
   }
   // adder (UADDR)
   uint32_t a33 = 0b00000000000;
   if (get(106)) a33 |= 0b01000000000;
   if (get(105)) a33 |= 0b00100000000;
   if (get(104)) a33 |= 0b00010000000;
   if (get(103)) a33 |= 0b00001000000;
   if (get(102)) a33 |= 0b00000100000;
   if (get(101)) a33 |= 0b00000010000;
   if (get(100)) a33 |= 0b00000001000;
   if (get(99)) a33 |= 0b00000000100;
   if (get(98)) a33 |= 0b00000000010;
   if (get(97)) a33 |= 0b00000000001;
   uint32_t b33 = 0b00000000000;
   if (get(140)) b33 |= 0b01000000000;
   if (get(140)) b33 |= 0b00100000000;
   if (get(140)) b33 |= 0b00010000000;
   if (get(140)) b33 |= 0b00001000000;
   if (get(140)) b33 |= 0b00000100000;
   if (get(140)) b33 |= 0b00000010000;
   if (get(140)) b33 |= 0b00000001000;
   if (get(139)) b33 |= 0b00000000100;
   if (get(138)) b33 |= 0b00000000010;
   if (get(137)) b33 |= 0b00000000001;
   uint32_t c33 = 0b0;
   auto sum33 = a33 + b33 + c33;
   set(168,(sum33 & 0b10000000000)?1:0);
   set(167,(sum33 & 0b01000000000)?1:0);
   set(166,(sum33 & 0b00100000000)?1:0);
   set(165,(sum33 & 0b00010000000)?1:0);
   set(164,(sum33 & 0b00001000000)?1:0);
   set(163,(sum33 & 0b00000100000)?1:0);
   set(162,(sum33 & 0b00000010000)?1:0);
   set(161,(sum33 & 0b00000001000)?1:0);
   set(160,(sum33 & 0b00000000100)?1:0);
   set(159,(sum33 & 0b00000000010)?1:0);
   set(158,(sum33 & 0b00000000001)?1:0);
   auto sign33 = 0b1000000000;
   auto overflow33 = (((a33&sign33)==(b33&sign33)) && ((a33&sign33)!=(sum33&sign33)))?1:0;
   set(169,overflow33);
   // bus (databus)
   set(170,(get(719)|get(618)));
   set(171,(get(720)|get(619)));
   set(172,(get(721)|get(620)));
   set(173,(get(722)|get(621)));
   set(174,(get(723)|get(622)));
   set(175,(get(724)|get(623)));
   set(176,(get(725)|get(624)));
   set(177,(get(726)|get(625)));
   // adder (CYCLEADD)
   uint32_t a37 = 0b00000000000000000;
   if (get(209)) a37 |= 0b01000000000000000;
   if (get(208)) a37 |= 0b00100000000000000;
   if (get(207)) a37 |= 0b00010000000000000;
   if (get(206)) a37 |= 0b00001000000000000;
   if (get(205)) a37 |= 0b00000100000000000;
   if (get(204)) a37 |= 0b00000010000000000;
   if (get(203)) a37 |= 0b00000001000000000;
   if (get(202)) a37 |= 0b00000000100000000;
   if (get(201)) a37 |= 0b00000000010000000;
   if (get(200)) a37 |= 0b00000000001000000;
   if (get(199)) a37 |= 0b00000000000100000;
   if (get(198)) a37 |= 0b00000000000010000;
   if (get(197)) a37 |= 0b00000000000001000;
   if (get(196)) a37 |= 0b00000000000000100;
   if (get(195)) a37 |= 0b00000000000000010;
   if (get(194)) a37 |= 0b00000000000000001;
   uint32_t b37 = 0b00000000000000001;
   uint32_t c37 = 0b0;
   auto sum37 = a37 + b37 + c37;
   set(226,(sum37 & 0b10000000000000000)?1:0);
   set(225,(sum37 & 0b01000000000000000)?1:0);
   set(224,(sum37 & 0b00100000000000000)?1:0);
   set(223,(sum37 & 0b00010000000000000)?1:0);
   set(222,(sum37 & 0b00001000000000000)?1:0);
   set(221,(sum37 & 0b00000100000000000)?1:0);
   set(220,(sum37 & 0b00000010000000000)?1:0);
   set(219,(sum37 & 0b00000001000000000)?1:0);
   set(218,(sum37 & 0b00000000100000000)?1:0);
   set(217,(sum37 & 0b00000000010000000)?1:0);
   set(216,(sum37 & 0b00000000001000000)?1:0);
   set(215,(sum37 & 0b00000000000100000)?1:0);
   set(214,(sum37 & 0b00000000000010000)?1:0);
   set(213,(sum37 & 0b00000000000001000)?1:0);
   set(212,(sum37 & 0b00000000000000100)?1:0);
   set(211,(sum37 & 0b00000000000000010)?1:0);
   set(210,(sum37 & 0b00000000000000001)?1:0);
   auto sign37 = 0b1000000000000000;
   auto overflow37 = (((a37&sign37)==(b37&sign37)) && ((a37&sign37)!=(sum37&sign37)))?1:0;
   set(227,overflow37);
   // mux (CYCLEMUX)
   uint32_t selector38 = 0b0;
   if (get(4)) selector38 |= 0b1;
   switch (selector38)
   {
   case 0:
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
      set(243,0);
      break;
   case 1:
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
      set(243,get(225));
      break;
   }
   // mux (MUXSRCPCH)
   uint32_t selector39 = 0b0;
   if (get(46)) selector39 |= 0b1;
   switch (selector39)
   {
   case 0:
      set(244,get(642));
      set(245,get(643));
      set(246,get(644));
      set(247,get(645));
      set(248,get(646));
      set(249,get(647));
      set(250,get(648));
      set(251,get(649));
      break;
   case 1:
      set(244,get(170));
      set(245,get(171));
      set(246,get(172));
      set(247,get(173));
      set(248,get(174));
      set(249,get(175));
      set(250,get(176));
      set(251,get(177));
      break;
   }
   // mux (MUXSRCPCL)
   uint32_t selector40 = 0b0;
   if (get(46)) selector40 |= 0b1;
   switch (selector40)
   {
   case 0:
      set(252,get(634));
      set(253,get(635));
      set(254,get(636));
      set(255,get(637));
      set(256,get(638));
      set(257,get(639));
      set(258,get(640));
      set(259,get(641));
      break;
   case 1:
      set(252,get(170));
      set(253,get(171));
      set(254,get(172));
      set(255,get(173));
      set(256,get(174));
      set(257,get(175));
      set(258,get(176));
      set(259,get(177));
      break;
   }
   // mux (MUXSRCSPH)
   uint32_t selector41 = 0b0;
   if (get(47)) selector41 |= 0b1;
   switch (selector41)
   {
   case 0:
      set(260,get(642));
      set(261,get(643));
      set(262,get(644));
      set(263,get(645));
      set(264,get(646));
      set(265,get(647));
      set(266,get(648));
      set(267,get(649));
      break;
   case 1:
      set(260,get(170));
      set(261,get(171));
      set(262,get(172));
      set(263,get(173));
      set(264,get(174));
      set(265,get(175));
      set(266,get(176));
      set(267,get(177));
      break;
   }
   // mux (MUXSRCSPL)
   uint32_t selector42 = 0b0;
   if (get(47)) selector42 |= 0b1;
   switch (selector42)
   {
   case 0:
      set(268,get(634));
      set(269,get(635));
      set(270,get(636));
      set(271,get(637));
      set(272,get(638));
      set(273,get(639));
      set(274,get(640));
      set(275,get(641));
      break;
   case 1:
      set(268,get(170));
      set(269,get(171));
      set(270,get(172));
      set(271,get(173));
      set(272,get(174));
      set(273,get(175));
      set(274,get(176));
      set(275,get(177));
      break;
   }
   // mux (MUXSRCXH)
   uint32_t selector43 = 0b00;
   if (get(49)) selector43 |= 0b10;
   if (get(48)) selector43 |= 0b01;
   switch (selector43)
   {
   case 0:
      set(276,get(642));
      set(277,get(643));
      set(278,get(644));
      set(279,get(645));
      set(280,get(646));
      set(281,get(647));
      set(282,get(648));
      set(283,get(649));
      break;
   case 1:
      set(276,get(170));
      set(277,get(171));
      set(278,get(172));
      set(279,get(173));
      set(280,get(174));
      set(281,get(175));
      set(282,get(176));
      set(283,get(177));
      break;
   case 2:
      set(276,get(480));
      set(277,get(481));
      set(278,get(482));
      set(279,get(483));
      set(280,get(484));
      set(281,get(485));
      set(282,get(486));
      set(283,get(487));
      break;
   case 3:
      set(276,0);
      set(277,0);
      set(278,0);
      set(279,0);
      set(280,0);
      set(281,0);
      set(282,0);
      set(283,0);
      break;
   }
   // mux (MUXSRCXL)
   uint32_t selector44 = 0b00;
   if (get(49)) selector44 |= 0b10;
   if (get(48)) selector44 |= 0b01;
   switch (selector44)
   {
   case 0:
      set(284,get(634));
      set(285,get(635));
      set(286,get(636));
      set(287,get(637));
      set(288,get(638));
      set(289,get(639));
      set(290,get(640));
      set(291,get(641));
      break;
   case 1:
      set(284,get(170));
      set(285,get(171));
      set(286,get(172));
      set(287,get(173));
      set(288,get(174));
      set(289,get(175));
      set(290,get(176));
      set(291,get(177));
      break;
   case 2:
      set(284,get(480));
      set(285,get(481));
      set(286,get(482));
      set(287,get(483));
      set(288,get(484));
      set(289,get(485));
      set(290,get(486));
      set(291,get(487));
      break;
   case 3:
      set(284,0);
      set(285,0);
      set(286,0);
      set(287,0);
      set(288,0);
      set(289,0);
      set(290,0);
      set(291,0);
      break;
   }
   // mux (MUXSRCT2)
   uint32_t selector45 = 0b0;
   if (get(50)) selector45 |= 0b1;
   switch (selector45)
   {
   case 0:
      set(292,get(170));
      set(293,get(171));
      set(294,get(172));
      set(295,get(173));
      set(296,get(174));
      set(297,get(175));
      set(298,get(176));
      set(299,get(177));
      break;
   case 1:
      set(292,get(480));
      set(293,get(481));
      set(294,get(482));
      set(295,get(483));
      set(296,get(484));
      set(297,get(485));
      set(298,get(486));
      set(299,get(487));
      break;
   }
   // mux (MUXSRCAH)
   uint32_t selector46 = 0b00;
   if (get(52)) selector46 |= 0b10;
   if (get(51)) selector46 |= 0b01;
   switch (selector46)
   {
   case 0:
      set(300,get(642));
      set(301,get(643));
      set(302,get(644));
      set(303,get(645));
      set(304,get(646));
      set(305,get(647));
      set(306,get(648));
      set(307,get(649));
      break;
   case 1:
      set(300,get(170));
      set(301,get(171));
      set(302,get(172));
      set(303,get(173));
      set(304,get(174));
      set(305,get(175));
      set(306,get(176));
      set(307,get(177));
      break;
   case 2:
      set(300,get(480));
      set(301,get(481));
      set(302,get(482));
      set(303,get(483));
      set(304,get(484));
      set(305,get(485));
      set(306,get(486));
      set(307,get(487));
      break;
   case 3:
      set(300,0);
      set(301,0);
      set(302,0);
      set(303,0);
      set(304,0);
      set(305,0);
      set(306,0);
      set(307,0);
      break;
   }
   // mux (MUXSRCAL)
   uint32_t selector47 = 0b00;
   if (get(52)) selector47 |= 0b10;
   if (get(51)) selector47 |= 0b01;
   switch (selector47)
   {
   case 0:
      set(308,get(634));
      set(309,get(635));
      set(310,get(636));
      set(311,get(637));
      set(312,get(638));
      set(313,get(639));
      set(314,get(640));
      set(315,get(641));
      break;
   case 1:
      set(308,get(170));
      set(309,get(171));
      set(310,get(172));
      set(311,get(173));
      set(312,get(174));
      set(313,get(175));
      set(314,get(176));
      set(315,get(177));
      break;
   case 2:
      set(308,get(480));
      set(309,get(481));
      set(310,get(482));
      set(311,get(483));
      set(312,get(484));
      set(313,get(485));
      set(314,get(486));
      set(315,get(487));
      break;
   case 3:
      set(308,0);
      set(309,0);
      set(310,0);
      set(311,0);
      set(312,0);
      set(313,0);
      set(314,0);
      set(315,0);
      break;
   }
   // mux (MUXADDR)
   uint32_t selector48 = 0b0;
   if (get(53)) selector48 |= 0b1;
   switch (selector48)
   {
   case 0:
      set(316,get(668));
      set(317,get(669));
      set(318,get(670));
      set(319,get(671));
      set(320,get(672));
      set(321,get(673));
      set(322,get(674));
      set(323,get(675));
      set(324,get(676));
      set(325,get(677));
      set(326,get(678));
      set(327,get(679));
      set(328,get(680));
      set(329,get(681));
      set(330,get(682));
      set(331,get(683));
      break;
   case 1:
      set(316,get(684));
      set(317,get(685));
      set(318,get(686));
      set(319,get(687));
      set(320,get(688));
      set(321,get(689));
      set(322,get(690));
      set(323,get(691));
      set(324,get(692));
      set(325,get(693));
      set(326,get(694));
      set(327,get(695));
      set(328,get(696));
      set(329,get(697));
      set(330,get(698));
      set(331,get(699));
      break;
   }
   // not (unnamed0049)
   set(332,(1-get(145)));
   // and (unnamed0050)
   set(333,(get(79)&get(332)));
   // not (unnamed0052)
   set(335,(1-get(3)));
   // gatedlatch (unnamed0053)
   if (get(335)) set(336,get(333));
   // and (unnamed0054)
   set(337,(get(336)&get(124)));
   // not (unnamed0056)
   set(346,(1-get(145)));
   // and (unnamed0057)
   set(347,(get(80)&get(346)));
   // not (unnamed0059)
   set(349,(1-get(3)));
   // gatedlatch (unnamed0060)
   if (get(349)) set(350,get(347));
   // and (unnamed0061)
   set(351,(get(350)&get(124)));
   // not (unnamed0064)
   set(361,(1-get(3)));
   // gatedlatch (unnamed0065)
   if (get(361)) set(362,get(81));
   // and (unnamed0066)
   set(363,(get(362)&get(124)));
   // not (unnamed0069)
   set(373,(1-get(3)));
   // gatedlatch (unnamed0070)
   if (get(373)) set(374,get(82));
   // and (unnamed0071)
   set(375,(get(374)&get(124)));
   // not (unnamed0074)
   set(385,(1-get(3)));
   // gatedlatch (unnamed0075)
   if (get(385)) set(386,get(83));
   // and (unnamed0076)
   set(387,(get(386)&get(124)));
   // not (unnamed0079)
   set(397,(1-get(3)));
   // gatedlatch (unnamed0080)
   if (get(397)) set(398,get(84));
   // and (unnamed0081)
   set(399,(get(398)&get(124)));
   // not (unnamed0084)
   set(409,(1-get(3)));
   // gatedlatch (unnamed0085)
   if (get(409)) set(410,get(85));
   // and (unnamed0086)
   set(411,(get(410)&get(124)));
   // not (unnamed0089)
   set(421,(1-get(3)));
   // gatedlatch (unnamed0090)
   if (get(421)) set(422,get(86));
   // and (unnamed0091)
   set(423,(get(422)&get(124)));
   // not (unnamed0094)
   set(433,(1-get(3)));
   // gatedlatch (unnamed0095)
   if (get(433)) set(434,get(87));
   // and (unnamed0096)
   set(435,(get(434)&get(124)));
   // not (unnamed0099)
   set(445,(1-get(3)));
   // gatedlatch (unnamed0100)
   if (get(445)) set(446,get(88));
   // and (unnamed0101)
   set(447,(get(446)&get(124)));
   // not (unnamed0104)
   set(457,(1-get(3)));
   // gatedlatch (unnamed0105)
   if (get(457)) set(458,get(89));
   // and (unnamed0106)
   set(459,(get(458)&get(124)));
   // not (unnamed0109)
   set(469,(1-get(3)));
   // gatedlatch (unnamed0110)
   if (get(469)) set(470,get(90));
   // and (unnamed0111)
   set(471,(get(470)&get(124)));
   // mux (alu)
   uint32_t selector114 = 0b0000;
   if (get(59)) selector114 |= 0b1000;
   if (get(58)) selector114 |= 0b0100;
   if (get(57)) selector114 |= 0b0010;
   if (get(56)) selector114 |= 0b0001;
   switch (selector114)
   {
   case 0:
      set(480,get(609));
      set(481,get(610));
      set(482,get(611));
      set(483,get(612));
      set(484,get(613));
      set(485,get(614));
      set(486,get(615));
      set(487,get(616));
      break;
   case 1:
      set(480,get(170));
      set(481,get(171));
      set(482,get(172));
      set(483,get(173));
      set(484,get(174));
      set(485,get(175));
      set(486,get(176));
      set(487,get(177));
      break;
   case 2:
      set(480,get(535));
      set(481,get(536));
      set(482,get(537));
      set(483,get(538));
      set(484,get(539));
      set(485,get(540));
      set(486,get(541));
      set(487,get(542));
      break;
   case 3:
      set(480,get(543));
      set(481,get(544));
      set(482,get(545));
      set(483,get(546));
      set(484,get(547));
      set(485,get(548));
      set(486,get(549));
      set(487,get(550));
      break;
   case 4:
      set(480,get(551));
      set(481,get(552));
      set(482,get(553));
      set(483,get(554));
      set(484,get(555));
      set(485,get(556));
      set(486,get(557));
      set(487,get(558));
      break;
   case 5:
      set(480,get(559));
      set(481,get(560));
      set(482,get(561));
      set(483,get(562));
      set(484,get(563));
      set(485,get(564));
      set(486,get(565));
      set(487,get(566));
      break;
   case 6:
      set(480,get(507));
      set(481,get(508));
      set(482,get(509));
      set(483,get(510));
      set(484,get(511));
      set(485,get(512));
      set(486,get(513));
      set(487,get(514));
      break;
   case 7:
      set(480,get(525));
      set(481,get(526));
      set(482,get(527));
      set(483,get(528));
      set(484,get(529));
      set(485,get(530));
      set(486,get(531));
      set(487,get(532));
      break;
   case 8:
      set(480,get(617));
      set(481,get(609));
      set(482,get(610));
      set(483,get(611));
      set(484,get(612));
      set(485,get(613));
      set(486,get(614));
      set(487,get(615));
      break;
   case 9:
      set(480,get(610));
      set(481,get(611));
      set(482,get(612));
      set(483,get(613));
      set(484,get(614));
      set(485,get(615));
      set(486,get(616));
      set(487,get(617));
      break;
   case 10:
   case 11:
   case 12:
   case 13:
   case 14:
   case 15:
      set(480,0);
      set(481,0);
      set(482,0);
      set(483,0);
      set(484,0);
      set(485,0);
      set(486,0);
      set(487,0);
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
      set(488,get(533));
      break;
   case 8:
      set(488,get(616));
      break;
   case 9:
      set(488,get(609));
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
   case 10:
   case 11:
   case 12:
   case 13:
   case 14:
   case 15:
      set(489,0);
      break;
   case 6:
      set(489,get(516));
      break;
   case 7:
      set(489,get(534));
      break;
   }
   // adder (ALUADC)
   uint32_t a120 = 0b000000000;
   if (get(616)) a120 |= 0b010000000;
   if (get(615)) a120 |= 0b001000000;
   if (get(614)) a120 |= 0b000100000;
   if (get(613)) a120 |= 0b000010000;
   if (get(612)) a120 |= 0b000001000;
   if (get(611)) a120 |= 0b000000100;
   if (get(610)) a120 |= 0b000000010;
   if (get(609)) a120 |= 0b000000001;
   uint32_t b120 = 0b000000000;
   if (get(177)) b120 |= 0b010000000;
   if (get(176)) b120 |= 0b001000000;
   if (get(175)) b120 |= 0b000100000;
   if (get(174)) b120 |= 0b000010000;
   if (get(173)) b120 |= 0b000001000;
   if (get(172)) b120 |= 0b000000100;
   if (get(171)) b120 |= 0b000000010;
   if (get(170)) b120 |= 0b000000001;
   uint32_t c120 = 0b0;
   if (get(617)) c120 |= 0b1;
   auto sum120 = a120 + b120 + c120;
   set(515,(sum120 & 0b100000000)?1:0);
   set(514,(sum120 & 0b010000000)?1:0);
   set(513,(sum120 & 0b001000000)?1:0);
   set(512,(sum120 & 0b000100000)?1:0);
   set(511,(sum120 & 0b000010000)?1:0);
   set(510,(sum120 & 0b000001000)?1:0);
   set(509,(sum120 & 0b000000100)?1:0);
   set(508,(sum120 & 0b000000010)?1:0);
   set(507,(sum120 & 0b000000001)?1:0);
   auto sign120 = 0b10000000;
   auto overflow120 = (((a120&sign120)==(b120&sign120)) && ((a120&sign120)!=(sum120&sign120)))?1:0;
   set(516,overflow120);
   // not (unnamed0121)
   set(517,(1-get(170)));
   // not (unnamed0122)
   set(518,(1-get(171)));
   // not (unnamed0123)
   set(519,(1-get(172)));
   // not (unnamed0124)
   set(520,(1-get(173)));
   // not (unnamed0125)
   set(521,(1-get(174)));
   // not (unnamed0126)
   set(522,(1-get(175)));
   // not (unnamed0127)
   set(523,(1-get(176)));
   // not (unnamed0128)
   set(524,(1-get(177)));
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
   if (get(617)) c129 |= 0b1;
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
   set(535,(get(490)&get(498)));
   // and (unnamed0131)
   set(536,(get(491)&get(499)));
   // and (unnamed0132)
   set(537,(get(492)&get(500)));
   // and (unnamed0133)
   set(538,(get(493)&get(501)));
   // and (unnamed0134)
   set(539,(get(494)&get(502)));
   // and (unnamed0135)
   set(540,(get(495)&get(503)));
   // and (unnamed0136)
   set(541,(get(496)&get(504)));
   // and (unnamed0137)
   set(542,(get(497)&get(505)));
   // or (unnamed0138)
   set(543,(get(490)|get(498)));
   // or (unnamed0139)
   set(544,(get(491)|get(499)));
   // or (unnamed0140)
   set(545,(get(492)|get(500)));
   // or (unnamed0141)
   set(546,(get(493)|get(501)));
   // or (unnamed0142)
   set(547,(get(494)|get(502)));
   // or (unnamed0143)
   set(548,(get(495)|get(503)));
   // or (unnamed0144)
   set(549,(get(496)|get(504)));
   // or (unnamed0145)
   set(550,(get(497)|get(505)));
   // xor (unnamed0146)
   set(551,(get(490)^get(498)));
   // xor (unnamed0147)
   set(552,(get(491)^get(499)));
   // xor (unnamed0148)
   set(553,(get(492)^get(500)));
   // xor (unnamed0149)
   set(554,(get(493)^get(501)));
   // xor (unnamed0150)
   set(555,(get(494)^get(502)));
   // xor (unnamed0151)
   set(556,(get(495)^get(503)));
   // xor (unnamed0152)
   set(557,(get(496)^get(504)));
   // xor (unnamed0153)
   set(558,(get(497)^get(505)));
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
   if (get(65)) selector162 |= 0b1;
   switch (selector162)
   {
   case 0:
      set(567,get(66));
      break;
   case 1:
      set(567,get(175));
      break;
   }
   // not (unnamed0164)
   set(569,(1-get(3)));
   // gatedlatch (unnamed0165)
   if (get(569)) set(570,get(95));
   // and (unnamed0166)
   set(571,(get(570)&get(124)));
   // mux (FMUX)
   uint32_t selector168 = 0b0;
   if (get(67)) selector168 |= 0b1;
   switch (selector168)
   {
   case 0:
      set(574,get(487));
      set(575,get(488));
      set(576,get(489));
      break;
   case 1:
      set(574,get(171));
      set(575,get(172));
      set(576,get(173));
      break;
   }
   // not (unnamed0170)
   set(578,(1-get(3)));
   // gatedlatch (unnamed0171)
   if (get(578)) set(579,get(91));
   // and (unnamed0172)
   set(580,(get(579)&get(124)));
   // not (unnamed0175)
   set(584,(1-get(3)));
   // gatedlatch (unnamed0176)
   if (get(584)) set(585,get(93));
   // and (unnamed0177)
   set(586,(get(585)&get(124)));
   // not (unnamed0180)
   set(590,(1-get(3)));
   // gatedlatch (unnamed0181)
   if (get(590)) set(591,get(94));
   // and (unnamed0182)
   set(592,(get(591)&get(124)));
   // or (unnamed0184)
   set(595,(get(480)|get(481)|get(482)|get(483)|get(484)|get(485)|get(486)|get(487)));
   // not (unnamed0185)
   set(596,(1-get(595)));
   // or (unnamed0186)
   set(597,(get(400)|get(401)|get(402)|get(403)|get(404)|get(405)|get(406)|get(407)|get(388)|get(389)|get(390)|get(391)|get(392)|get(393)|get(394)|get(395)));
   // not (unnamed0187)
   set(598,(1-get(597)));
   // or (unnamed0188)
   set(599,(get(424)|get(425)|get(426)|get(427)|get(428)|get(429)|get(430)|get(431)|get(412)|get(413)|get(414)|get(415)|get(416)|get(417)|get(418)|get(419)));
   // not (unnamed0189)
   set(600,(1-get(599)));
   // mux (ZMUX)
   uint32_t selector190 = 0b00;
   if (get(69)) selector190 |= 0b10;
   if (get(68)) selector190 |= 0b01;
   switch (selector190)
   {
   case 0:
      set(601,get(596));
      break;
   case 1:
      set(601,get(170));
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
   if (get(603)) set(604,get(92));
   // and (unnamed0194)
   set(605,(get(604)&get(124)));
   // not (unnamed0196)
   set(608,(1-get(5)));
   // mux (ALUMUXL)
   uint32_t selector197 = 0b0000;
   if (get(64)) selector197 |= 0b1000;
   if (get(63)) selector197 |= 0b0100;
   if (get(62)) selector197 |= 0b0010;
   if (get(61)) selector197 |= 0b0001;
   switch (selector197)
   {
   case 0:
      set(609,get(338));
      set(610,get(339));
      set(611,get(340));
      set(612,get(341));
      set(613,get(342));
      set(614,get(343));
      set(615,get(344));
      set(616,get(345));
      break;
   case 1:
      set(609,get(352));
      set(610,get(353));
      set(611,get(354));
      set(612,get(355));
      set(613,get(356));
      set(614,get(357));
      set(615,get(358));
      set(616,get(359));
      break;
   case 2:
      set(609,get(364));
      set(610,get(365));
      set(611,get(366));
      set(612,get(367));
      set(613,get(368));
      set(614,get(369));
      set(615,get(370));
      set(616,get(371));
      break;
   case 3:
      set(609,get(376));
      set(610,get(377));
      set(611,get(378));
      set(612,get(379));
      set(613,get(380));
      set(614,get(381));
      set(615,get(382));
      set(616,get(383));
      break;
   case 4:
      set(609,get(388));
      set(610,get(389));
      set(611,get(390));
      set(612,get(391));
      set(613,get(392));
      set(614,get(393));
      set(615,get(394));
      set(616,get(395));
      break;
   case 5:
      set(609,get(400));
      set(610,get(401));
      set(611,get(402));
      set(612,get(403));
      set(613,get(404));
      set(614,get(405));
      set(615,get(406));
      set(616,get(407));
      break;
   case 6:
      set(609,get(412));
      set(610,get(413));
      set(611,get(414));
      set(612,get(415));
      set(613,get(416));
      set(614,get(417));
      set(615,get(418));
      set(616,get(419));
      break;
   case 7:
      set(609,get(424));
      set(610,get(425));
      set(611,get(426));
      set(612,get(427));
      set(613,get(428));
      set(614,get(429));
      set(615,get(430));
      set(616,get(431));
      break;
   case 8:
      set(609,get(436));
      set(610,get(437));
      set(611,get(438));
      set(612,get(439));
      set(613,get(440));
      set(614,get(441));
      set(615,get(442));
      set(616,get(443));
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
      set(609,get(460));
      set(610,get(461));
      set(611,get(462));
      set(612,get(463));
      set(613,get(464));
      set(614,get(465));
      set(615,get(466));
      set(616,get(467));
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
   if (get(55)) selector198 |= 0b10;
   if (get(54)) selector198 |= 0b01;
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
   if (get(60))
   {
      set(625,get(487));
      set(624,get(486));
      set(623,get(485));
      set(622,get(484));
      set(621,get(483));
      set(620,get(482));
      set(619,get(481));
      set(618,get(480));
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
   if (get(42)) selector200 |= 0b100;
   if (get(41)) selector200 |= 0b010;
   if (get(40)) selector200 |= 0b001;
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
      set(626,get(170));
      set(627,get(171));
      set(628,get(172));
      set(629,get(173));
      set(630,get(174));
      set(631,get(175));
      set(632,get(176));
      set(633,get(177));
      break;
   }
   // adder (unnamed0201)
   uint32_t a201 = 0b00000000000000000;
   if (get(331)) a201 |= 0b01000000000000000;
   if (get(330)) a201 |= 0b00100000000000000;
   if (get(329)) a201 |= 0b00010000000000000;
   if (get(328)) a201 |= 0b00001000000000000;
   if (get(327)) a201 |= 0b00000100000000000;
   if (get(326)) a201 |= 0b00000010000000000;
   if (get(325)) a201 |= 0b00000001000000000;
   if (get(324)) a201 |= 0b00000000100000000;
   if (get(323)) a201 |= 0b00000000010000000;
   if (get(322)) a201 |= 0b00000000001000000;
   if (get(321)) a201 |= 0b00000000000100000;
   if (get(320)) a201 |= 0b00000000000010000;
   if (get(319)) a201 |= 0b00000000000001000;
   if (get(318)) a201 |= 0b00000000000000100;
   if (get(317)) a201 |= 0b00000000000000010;
   if (get(316)) a201 |= 0b00000000000000001;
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
   if (get(45)) selector202 |= 0b100;
   if (get(44)) selector202 |= 0b010;
   if (get(43)) selector202 |= 0b001;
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
      set(652,get(70));
      set(653,get(71));
      set(654,get(72));
      set(655,get(73));
      set(656,get(73));
      set(657,get(73));
      set(658,get(73));
      set(659,get(73));
      set(660,get(73));
      set(661,get(73));
      set(662,get(73));
      set(663,get(73));
      set(664,get(73));
      set(665,get(73));
      set(666,get(73));
      set(667,get(73));
      break;
   case 2:
      set(652,get(472));
      set(653,get(473));
      set(654,get(474));
      set(655,get(475));
      set(656,get(476));
      set(657,get(477));
      set(658,get(478));
      set(659,get(479));
      set(660,get(479));
      set(661,get(479));
      set(662,get(479));
      set(663,get(479));
      set(664,get(479));
      set(665,get(479));
      set(666,get(479));
      set(667,get(479));
      break;
   case 3:
      set(652,get(472));
      set(653,get(473));
      set(654,get(474));
      set(655,get(475));
      set(656,get(476));
      set(657,get(477));
      set(658,get(478));
      set(659,get(479));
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
      set(652,get(472));
      set(653,get(473));
      set(654,get(474));
      set(655,get(475));
      set(656,get(476));
      set(657,get(477));
      set(658,get(478));
      set(659,get(479));
      set(660,get(448));
      set(661,get(449));
      set(662,get(450));
      set(663,get(451));
      set(664,get(452));
      set(665,get(453));
      set(666,get(454));
      set(667,get(455));
      break;
   case 5:
      set(652,get(472));
      set(653,get(473));
      set(654,get(474));
      set(655,get(475));
      set(656,get(476));
      set(657,get(477));
      set(658,get(478));
      set(659,get(479));
      set(660,get(460));
      set(661,get(461));
      set(662,get(462));
      set(663,get(463));
      set(664,get(464));
      set(665,get(465));
      set(666,get(466));
      set(667,get(467));
      break;
   case 6:
      set(652,get(400));
      set(653,get(401));
      set(654,get(402));
      set(655,get(403));
      set(656,get(404));
      set(657,get(405));
      set(658,get(406));
      set(659,get(407));
      set(660,get(388));
      set(661,get(389));
      set(662,get(390));
      set(663,get(391));
      set(664,get(392));
      set(665,get(393));
      set(666,get(394));
      set(667,get(395));
      break;
   case 7:
      set(652,get(424));
      set(653,get(425));
      set(654,get(426));
      set(655,get(427));
      set(656,get(428));
      set(657,get(429));
      set(658,get(430));
      set(659,get(431));
      set(660,get(412));
      set(661,get(413));
      set(662,get(414));
      set(663,get(415));
      set(664,get(416));
      set(665,get(417));
      set(666,get(418));
      set(667,get(419));
      break;
   }
   // mux (BASEADDR)
   uint32_t selector203 = 0b000;
   if (get(39)) selector203 |= 0b100;
   if (get(38)) selector203 |= 0b010;
   if (get(37)) selector203 |= 0b001;
   switch (selector203)
   {
   case 0:
      set(668,get(352));
      set(669,get(353));
      set(670,get(354));
      set(671,get(355));
      set(672,get(356));
      set(673,get(357));
      set(674,get(358));
      set(675,get(359));
      set(676,get(338));
      set(677,get(339));
      set(678,get(340));
      set(679,get(341));
      set(680,get(342));
      set(681,get(343));
      set(682,get(344));
      set(683,get(345));
      break;
   case 1:
      set(668,get(376));
      set(669,get(377));
      set(670,get(378));
      set(671,get(379));
      set(672,get(380));
      set(673,get(381));
      set(674,get(382));
      set(675,get(383));
      set(676,get(364));
      set(677,get(365));
      set(678,get(366));
      set(679,get(367));
      set(680,get(368));
      set(681,get(369));
      set(682,get(370));
      set(683,get(371));
      break;
   case 2:
      set(668,get(400));
      set(669,get(401));
      set(670,get(402));
      set(671,get(403));
      set(672,get(404));
      set(673,get(405));
      set(674,get(406));
      set(675,get(407));
      set(676,get(388));
      set(677,get(389));
      set(678,get(390));
      set(679,get(391));
      set(680,get(392));
      set(681,get(393));
      set(682,get(394));
      set(683,get(395));
      break;
   case 3:
      set(668,get(424));
      set(669,get(425));
      set(670,get(426));
      set(671,get(427));
      set(672,get(428));
      set(673,get(429));
      set(674,get(430));
      set(675,get(431));
      set(676,get(412));
      set(677,get(413));
      set(678,get(414));
      set(679,get(415));
      set(680,get(416));
      set(681,get(417));
      set(682,get(418));
      set(683,get(419));
      break;
   case 4:
      set(668,get(472));
      set(669,get(473));
      set(670,get(474));
      set(671,get(475));
      set(672,get(476));
      set(673,get(477));
      set(674,get(478));
      set(675,get(479));
      set(676,get(448));
      set(677,get(449));
      set(678,get(450));
      set(679,get(451));
      set(680,get(452));
      set(681,get(453));
      set(682,get(454));
      set(683,get(455));
      break;
   case 5:
      set(668,get(472));
      set(669,get(473));
      set(670,get(474));
      set(671,get(475));
      set(672,get(476));
      set(673,get(477));
      set(674,get(478));
      set(675,get(479));
      set(676,get(460));
      set(677,get(461));
      set(678,get(462));
      set(679,get(463));
      set(680,get(464));
      set(681,get(465));
      set(682,get(466));
      set(683,get(467));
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
   set(718,(get(35)|get(36)));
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
      if (get(177)) word |= 0b10000000;
      if (get(176)) word |= 0b01000000;
      if (get(175)) word |= 0b00100000;
      if (get(174)) word |= 0b00010000;
      if (get(173)) word |= 0b00001000;
      if (get(172)) word |= 0b00000100;
      if (get(171)) word |= 0b00000010;
      if (get(170)) word |= 0b00000001;
      mem207[address207++] = word;
   }
   // not (unnamed0208)
   set(727,(1-get(36)));
   // not (unnamed0209)
   set(728,(1-get(35)));
   if (isrising(3))
   {
      // reset (RESET)
      static int countdown1 = 5;
      if (countdown1 > 0)
         countdown1--;
      set(4, countdown1 == 0);
   }
   if (isrising(124))
   {
      // clockedlatch (unnamed0016)
      set(106,get(136));
      set(105,get(135));
      set(104,get(134));
      set(103,get(133));
      set(102,get(132));
      set(101,get(131));
      set(100,get(130));
      set(99,get(129));
      set(98,get(128));
      set(97,get(127));
      // clockedlatch (CYCLES)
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
      set(194,get(228));
   }
   if (isrising(337))
   {
      // clockedlatch (PCH)
      set(345,get(251));
      set(344,get(250));
      set(343,get(249));
      set(342,get(248));
      set(341,get(247));
      set(340,get(246));
      set(339,get(245));
      set(338,get(244));
   }
   if (isrising(351))
   {
      // clockedlatch (PCL)
      set(359,get(259));
      set(358,get(258));
      set(357,get(257));
      set(356,get(256));
      set(355,get(255));
      set(354,get(254));
      set(353,get(253));
      set(352,get(252));
   }
   if (isrising(363))
   {
      // clockedlatch (SPH)
      set(371,get(267));
      set(370,get(266));
      set(369,get(265));
      set(368,get(264));
      set(367,get(263));
      set(366,get(262));
      set(365,get(261));
      set(364,get(260));
   }
   if (isrising(375))
   {
      // clockedlatch (SPL)
      set(383,get(275));
      set(382,get(274));
      set(381,get(273));
      set(380,get(272));
      set(379,get(271));
      set(378,get(270));
      set(377,get(269));
      set(376,get(268));
   }
   if (isrising(387))
   {
      // clockedlatch (XH)
      set(395,get(283));
      set(394,get(282));
      set(393,get(281));
      set(392,get(280));
      set(391,get(279));
      set(390,get(278));
      set(389,get(277));
      set(388,get(276));
   }
   if (isrising(399))
   {
      // clockedlatch (XL)
      set(407,get(291));
      set(406,get(290));
      set(405,get(289));
      set(404,get(288));
      set(403,get(287));
      set(402,get(286));
      set(401,get(285));
      set(400,get(284));
   }
   if (isrising(411))
   {
      // clockedlatch (YH)
      set(419,get(283));
      set(418,get(282));
      set(417,get(281));
      set(416,get(280));
      set(415,get(279));
      set(414,get(278));
      set(413,get(277));
      set(412,get(276));
   }
   if (isrising(423))
   {
      // clockedlatch (YL)
      set(431,get(291));
      set(430,get(290));
      set(429,get(289));
      set(428,get(288));
      set(427,get(287));
      set(426,get(286));
      set(425,get(285));
      set(424,get(284));
   }
   if (isrising(435))
   {
      // clockedlatch (A)
      set(443,get(315));
      set(442,get(314));
      set(441,get(313));
      set(440,get(312));
      set(439,get(311));
      set(438,get(310));
      set(437,get(309));
      set(436,get(308));
   }
   if (isrising(447))
   {
      // clockedlatch (TH1)
      set(455,get(307));
      set(454,get(306));
      set(453,get(305));
      set(452,get(304));
      set(451,get(303));
      set(450,get(302));
      set(449,get(301));
      set(448,get(300));
   }
   if (isrising(459))
   {
      // clockedlatch (TH2)
      set(467,get(299));
      set(466,get(298));
      set(465,get(297));
      set(464,get(296));
      set(463,get(295));
      set(462,get(294));
      set(461,get(293));
      set(460,get(292));
   }
   if (isrising(471))
   {
      // clockedlatch (TL)
      set(479,get(315));
      set(478,get(314));
      set(477,get(313));
      set(476,get(312));
      set(475,get(311));
      set(474,get(310));
      set(473,get(309));
      set(472,get(308));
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
      0x5E,0x01,0x62,0x01,0x66,0x01,0x69,0x01,0x6C,0x00,0x10,0x00,0x10,0x00,0x10,0x01,
      0x6F,0x01,0x73,0x01,0x77,0x01,0x7A,0x00,0x10,0x00,0x10,0x00,0x10,0x01,0x7D,0x01,
      0x81,0x01,0x85,0x01,0x88,0x01,0x8C,0x01,0x90,0x01,0x93,0x01,0x99,0x01,0x9F,0x01,
      0xA5,0x01,0xA7,0x01,0xA9,0x01,0xAB,0x01,0xAD,0x01,0xAF,0x01,0xB1,0x00,0x10,0x01,
      0xB3,0x01,0xB7,0x01,0xBA,0x01,0xBE,0x01,0xC2,0x01,0xC5,0x01,0xCB,0x01,0xD1,0x01,
      0xD7,0x01,0xD9,0x01,0xDB,0x01,0xDD,0x01,0xDF,0x01,0xE1,0x01,0xE3,0x00,0x10,0x01,
      0xE5,0x01,0xE9,0x01,0xEC,0x01,0xF0,0x01,0xF4,0x01,0xF7,0x01,0xFD,0x02,0x03,0x02,
      0x09,0x02,0x0B,0x02,0x0D,0x02,0x0F,0x02,0x11,0x02,0x13,0x02,0x15,0x00,0x10,0x02,
      0x17,0x02,0x1B,0x02,0x1E,0x02,0x22,0x02,0x26,0x02,0x29,0x02,0x2F,0x02,0x35,0x02,
      0x3B,0x02,0x3D,0x02,0x3F,0x02,0x41,0x02,0x43,0x02,0x45,0x02,0x47,0x00,0x10,0x02,
      0x49,0x02,0x4D,0x02,0x50,0x02,0x54,0x02,0x58,0x02,0x5B,0x02,0x61,0x02,0x67,0x02,
      0x6D,0x02,0x6F,0x02,0x71,0x02,0x73,0x02,0x75,0x02,0x77,0x02,0x79,0x00,0x10,0x02,
      0x83,0x02,0x84,0x02,0x85,0x02,0x86,0x02,0x87,0x00,0x10,0x02,0x89,0x02,0x8A,0x02,
      0x88,0x02,0x8B,0x00,0x10,0x00,0x10,0x02,0x7B,0x02,0x80,0x02,0x8C,0x02,0x90,0x02,
      0x93,0x00,0x10,0x02,0x96,0x02,0x99,0x00,0x10,0x02,0x9C,0x02,0xA1,0x02,0xA6,0x02,
      0xAB,0x00,0x10,0x02,0xB0,0x02,0xB5,0x00,0x10,0x02,0xBA,0x00,0x10,0x00,0x10,0x02,
      0xC1,0x02,0xC5,0x02,0xC8,0x02,0xCC,0x02,0xD0,0x02,0xD3,0x02,0xD9,0x02,0xDF,0x02,
      0xE5,0x02,0xE7,0x02,0xE9,0x02,0xEB,0x02,0xED,0x02,0xEF,0x02,0xF1,0x00,0x10
   };
   memcpy(mem14 + 1, delta14_1, 511);
   // memory (UCODESTORE) init
   static const uint8_t delta15_1[] = {
      0x0F,0x00,0x00,0x2C,0x00,0x40,0x00,0x1F,0x1F,0x10,0x70,0x30,0x02,0x49,0x19,0x00,
      0x00,0x20,0x78,0x00,0x00,0x09,0x19,0x00,0x00,0x38
   };
   memcpy(mem15 + 1, delta15_1, 26);
   mem15[31] = 0x21;
   static const uint8_t delta15_64[] = {
      0x10,0x00,0xC0,0x78,0x26,0x00,0x01,0x66,0x00,0x00,0xC0,0x78,0x06,0x00,0x01,0x66,
      0x00,0x00,0xC0,0x78,0x02,0x00,0x01,0x66,0x00,0x00,0x10,0x60,0x00,0x00,0x09,0x19,
      0x00,0x00,0x20,0x68,0x00,0x00,0x09,0x19,0x00,0x00,0x38
   };
   memcpy(mem15 + 64, delta15_64, 43);
   mem15[111] = 0x21;
   static const uint8_t delta15_128[] = {
      0x10,0x00,0xC0,0x78,0x26,0x00,0x01,0x66,0x00,0x00,0xC0,0x78,0x06,0x00,0x01,0x66,
      0x00,0x00,0xC0,0x78,0x02,0x00,0x01,0x66,0x00,0x00,0x10,0x50,0x00,0x00,0x09,0x19,
      0x00,0x00,0x20,0x58,0x00,0x00,0x09,0x19,0x00,0x00,0x38
   };
   memcpy(mem15 + 128, delta15_128, 43);
   static const uint8_t delta15_175[] = {
      0x21,0x00,0x00,0x38
   };
   memcpy(mem15 + 175, delta15_175, 4);
   static const uint8_t delta15_183[] = {
      0x21,0x03,0x10,0x30,0x00,0x00,0x21,0x00,0x21,0x00,0x00,0x38
   };
   memcpy(mem15 + 183, delta15_183, 12);
   static const uint8_t delta15_199[] = {
      0x21,0x00,0x01,0x30,0x00,0x00,0x00,0x20,0x21,0x00,0x02,0x30,0x00,0x00,0x00,0x20,
      0x21,0x02,0x00,0x38,0x04,0x00,0x00,0x00,0x21,0x00,0x04,0x30,0x00,0x00,0x00,0x20,
      0x21,0x00,0x08,0x30,0x00,0x00,0x00,0x20,0x21,0x02,0x00,0x38,0x06,0x00,0x00,0x00,
      0x21,0x00,0x03
   };
   memcpy(mem15 + 199, delta15_199, 51);
   static const uint8_t delta15_255[] = {
      0x04,0x02,0x00,0x38,0x04,0x00,0x00,0x00,0x21,0x00,0x00,0x70,0x00,0x00,0x00,0x10,
      0x21,0x00,0x00,0xB0,0x00,0x00,0x00,0x10,0x21,0x00,0x00,0x38
   };
   memcpy(mem15 + 255, delta15_255, 28);
   static const uint8_t delta15_287[] = {
      0x21,0x00,0x00,0xC0
   };
   memcpy(mem15 + 287, delta15_287, 4);
   static const uint8_t delta15_295[] = {
      0x08,0x00,0x00,0x38
   };
   memcpy(mem15 + 295, delta15_295, 4);
   static const uint8_t delta15_303[] = {
      0x21,0x00,0x00,0xC0,0x78,0x22,0x00,0x01,0x66,0x00,0x00,0x38
   };
   memcpy(mem15 + 303, delta15_303, 12);
   static const uint8_t delta15_319[] = {
      0x21,0x00,0x00,0xC0,0x78,0x26,0x00,0x01,0x66,0x00,0x00,0x38
   };
   memcpy(mem15 + 319, delta15_319, 12);
   static const uint8_t delta15_335[] = {
      0x21,0x00,0x00,0xC0,0x78,0x22,0x00,0x01,0x66,0x00,0x00,0xC0,0x78,0x12,0x00,0x01,
      0x66,0x00,0x00,0xC0,0x78,0x16,0x00,0x01,0x66,0x00,0x00,0xC0,0x78,0x1A,0x00,0x01,
      0x66,0x00,0x00,0xC0,0x78,0x1E,0x00,0x01,0x66,0x00,0x00,0xC0,0x78,0x26,0x00,0x01,
      0x66,0x00,0x00,0xC0,0x78,0x02,0x00,0x01,0x66,0x00,0x00,0xC0,0x78,0x06,0x00,0x01,
      0x66,0x00,0x00,0x38
   };
   memcpy(mem15 + 335, delta15_335, 68);
   static const uint8_t delta15_407[] = {
      0x21,0x03,0x10,0xC0,0x00,0x00,0x21,0x00,0x25,0x00,0x00,0x38
   };
   memcpy(mem15 + 407, delta15_407, 12);
   static const uint8_t delta15_423[] = {
      0x21,0x1F,0x00,0xC0,0x03,0x40,0x00,0x00,0x25,0x00,0x00,0x38
   };
   memcpy(mem15 + 423, delta15_423, 12);
   static const uint8_t delta15_439[] = {
      0x21,0x00,0x00,0xE0,0x00,0x00,0x00,0x08,0x25,0x00,0x00,0xD0,0x00,0x00,0x00,0x08,
      0x25,0x1F,0x00,0xC0,0x03,0x40,0x00,0x00,0x25,0x00,0x08,0xC0,0x00,0x00,0x00,0x20,
      0x25,0x00,0x04,0xC0,0x00,0x00,0x00,0x20,0x25,0x00,0x02,0xC0,0x00,0x00,0x00,0x20,
      0x25,0x00,0x01,0xC0,0x00,0x00,0x00,0x20,0x25,0x00,0x10,0xC0,0x00,0x00,0x21,0x00,
      0x25,0x00,0x00,0x38
   };
   memcpy(mem15 + 439, delta15_439, 68);
   static const uint8_t delta15_511[] = {
      0x21,0x00,0x20,0x30,0x00,0x00,0x01,0x00,0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,
      0x21,0x03,0x10,0x00,0x00,0x00,0x22,0x00,0x11,0x00,0x00,0x38
   };
   memcpy(mem15 + 511, delta15_511, 28);
   static const uint8_t delta15_543[] = {
      0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,0x21,0x03,0x10,0x00,0x00,0x00,0x22,0x03,
      0x05,0x00,0x00,0x38
   };
   memcpy(mem15 + 543, delta15_543, 20);
   static const uint8_t delta15_567[] = {
      0x21,0x00,0x20,0x30,0x00,0x00,0x01,0x00,0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,
      0x21,0x03,0x10,0x00,0x00,0x00,0x22,0x06,0x11,0x00,0x00,0x38
   };
   memcpy(mem15 + 567, delta15_567, 28);
   static const uint8_t delta15_599[] = {
      0x21,0x00,0x20,0x30,0x00,0x00,0x01,0x00,0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,
      0x21,0x03,0x10,0x00,0x00,0x00,0x22,0x07,0x11,0x00,0x00,0x38
   };
   memcpy(mem15 + 599, delta15_599, 28);
   static const uint8_t delta15_631[] = {
      0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,0x21,0x03,0x10,0x00,0x00,0x00,0x22,0x02,
      0x01,0x00,0x00,0x38
   };
   memcpy(mem15 + 631, delta15_631, 20);
   static const uint8_t delta15_655[] = {
      0x21,0x00,0x20,0x30,0x00,0x00,0x01,0x00,0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,
      0x21,0x00,0xE0
   };
   memcpy(mem15 + 655, delta15_655, 19);
   static const uint8_t delta15_679[] = {
      0x31,0x00,0x80,0x00,0x00,0x00,0x01,0x00,0x11,0x03,0x10,0x00,0x00,0x00,0x22,0x00,
      0x15,0x00,0x00,0x38
   };
   memcpy(mem15 + 679, delta15_679, 20);
   static const uint8_t delta15_703[] = {
      0x21,0x00,0x20,0x30,0x00,0x00,0x01,0x00,0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,
      0x21,0x00,0xE0
   };
   memcpy(mem15 + 703, delta15_703, 19);
   static const uint8_t delta15_726[] = {
      0x06,0x31,0x00,0x80,0x00,0x00,0x00,0x01,0x06,0x11,0x03,0x10,0x00,0x00,0x00,0x22,
      0x00,0x15,0x00,0x00,0x38
   };
   memcpy(mem15 + 726, delta15_726, 21);
   static const uint8_t delta15_751[] = {
      0x21,0x00,0x20,0x30,0x00,0x00,0x01,0x00,0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,
      0x21,0x00,0xE0
   };
   memcpy(mem15 + 751, delta15_751, 19);
   static const uint8_t delta15_774[] = {
      0x07,0x31,0x00,0x80,0x00,0x00,0x00,0x01,0x07,0x11,0x03,0x10,0x00,0x00,0x00,0x22,
      0x00,0x15,0x00,0x00,0x38
   };
   memcpy(mem15 + 774, delta15_774, 21);
   static const uint8_t delta15_799[] = {
      0x21,0x03,0x10,0x00,0x00,0x00,0x22,0x00,0x09,0x00,0x00,0x38
   };
   memcpy(mem15 + 799, delta15_799, 12);
   static const uint8_t delta15_815[] = {
      0x21,0x03,0x10,0x00,0x00,0x00,0x22,0x00,0x0D,0x00,0x00,0x38
   };
   memcpy(mem15 + 815, delta15_815, 12);
   static const uint8_t delta15_831[] = {
      0x21,0x03,0x13,0x00,0x00,0x00,0x22,0x00,0x29,0x00,0x00,0x38
   };
   memcpy(mem15 + 831, delta15_831, 12);
   static const uint8_t delta15_847[] = {
      0x21,0x03,0x1C,0x00,0x00,0x00,0x22,0x00,0x2D,0x00,0x00,0x38
   };
   memcpy(mem15 + 847, delta15_847, 12);
   static const uint8_t delta15_863[] = {
      0x21,0x03,0x13,0x00,0x78,0x00,0x22,0x01,0x69,0x00,0x00,0x38
   };
   memcpy(mem15 + 863, delta15_863, 12);
   static const uint8_t delta15_879[] = {
      0x21,0x03,0x1C,0x00,0x78,0x00,0x22,0x01,0x6D,0x00,0x00,0x38
   };
   memcpy(mem15 + 879, delta15_879, 12);
   static const uint8_t delta15_895[] = {
      0x21,0x00,0x20,0x30,0x00,0x00,0x01,0x00,0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,
      0x21,0x03,0x40,0x00,0x00,0x34,0xC0,0x80,0x11
   };
   memcpy(mem15 + 895, delta15_895, 25);
   static const uint8_t delta15_924[] = {
      0x2A,0x00,0x00,0x12,0x00,0x00,0x38
   };
   memcpy(mem15 + 924, delta15_924, 7);
   static const uint8_t delta15_935[] = {
      0x21,0x00,0x20,0x30,0x00,0x00,0x01,0x00,0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,
      0x21,0x03,0x40,0x00,0x00,0x2C,0xC0,0x80,0x11
   };
   memcpy(mem15 + 935, delta15_935, 25);
   static const uint8_t delta15_964[] = {
      0x2A,0x00,0x00,0x12,0x00,0x00,0x38
   };
   memcpy(mem15 + 964, delta15_964, 7);
   static const uint8_t delta15_975[] = {
      0x21,0x00,0x20,0x30,0x00,0x00,0x01,0x00,0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,
      0x21
   };
   memcpy(mem15 + 975, delta15_975, 17);
   static const uint8_t delta15_996[] = {
      0x22,0x00,0x00,0x12,0x00,0x00,0x38
   };
   memcpy(mem15 + 996, delta15_996, 7);
   static const uint8_t delta15_1007[] = {
      0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,0x21
   };
   memcpy(mem15 + 1007, delta15_1007, 9);
   static const uint8_t delta15_1020[] = {
      0x22,0x00,0x03,0x06,0x00,0x00,0x38
   };
   memcpy(mem15 + 1020, delta15_1020, 7);
   static const uint8_t delta15_1031[] = {
      0x21,0x00,0x20,0x30,0x00,0x00,0x01,0x00,0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,
      0x21
   };
   memcpy(mem15 + 1031, delta15_1031, 17);
   static const uint8_t delta15_1052[] = {
      0x22,0x00,0x06,0x12,0x00,0x00,0x38
   };
   memcpy(mem15 + 1052, delta15_1052, 7);
   static const uint8_t delta15_1063[] = {
      0x21,0x00,0x20,0x30,0x00,0x00,0x01,0x00,0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,
      0x21
   };
   memcpy(mem15 + 1063, delta15_1063, 17);
   static const uint8_t delta15_1084[] = {
      0x22,0x00,0x07,0x12,0x00,0x00,0x38
   };
   memcpy(mem15 + 1084, delta15_1084, 7);
   static const uint8_t delta15_1095[] = {
      0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,0x21
   };
   memcpy(mem15 + 1095, delta15_1095, 9);
   static const uint8_t delta15_1108[] = {
      0x22,0x00,0x02,0x02,0x00,0x00,0x38
   };
   memcpy(mem15 + 1108, delta15_1108, 7);
   static const uint8_t delta15_1119[] = {
      0x21,0x00,0x20,0x30,0x00,0x00,0x01,0x00,0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,
      0x21,0x00,0xE0
   };
   memcpy(mem15 + 1119, delta15_1119, 19);
   static const uint8_t delta15_1143[] = {
      0x31,0x00,0x80,0x00,0x00,0x00,0x01,0x00,0x11
   };
   memcpy(mem15 + 1143, delta15_1143, 9);
   static const uint8_t delta15_1156[] = {
      0x22,0x00,0x00,0x16,0x00,0x00,0x38
   };
   memcpy(mem15 + 1156, delta15_1156, 7);
   static const uint8_t delta15_1167[] = {
      0x21,0x00,0x20,0x30,0x00,0x00,0x01,0x00,0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,
      0x21,0x00,0xE0
   };
   memcpy(mem15 + 1167, delta15_1167, 19);
   static const uint8_t delta15_1190[] = {
      0x06,0x31,0x00,0x80,0x00,0x00,0x00,0x01,0x06,0x11
   };
   memcpy(mem15 + 1190, delta15_1190, 10);
   static const uint8_t delta15_1204[] = {
      0x22,0x00,0x00,0x16,0x00,0x00,0x38
   };
   memcpy(mem15 + 1204, delta15_1204, 7);
   static const uint8_t delta15_1215[] = {
      0x21,0x00,0x20,0x30,0x00,0x00,0x01,0x00,0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,
      0x21,0x00,0xE0
   };
   memcpy(mem15 + 1215, delta15_1215, 19);
   static const uint8_t delta15_1238[] = {
      0x07,0x31,0x00,0x80,0x00,0x00,0x00,0x01,0x07,0x11
   };
   memcpy(mem15 + 1238, delta15_1238, 10);
   static const uint8_t delta15_1252[] = {
      0x22,0x00,0x00,0x16,0x00,0x00,0x38
   };
   memcpy(mem15 + 1252, delta15_1252, 7);
   mem15[1263] = 0x21;
   static const uint8_t delta15_1268[] = {
      0x22,0x00,0x00,0x0A,0x00,0x00,0x38
   };
   memcpy(mem15 + 1268, delta15_1268, 7);
   mem15[1279] = 0x21;
   static const uint8_t delta15_1284[] = {
      0x22,0x00,0x00,0x0E,0x00,0x00,0x38
   };
   memcpy(mem15 + 1284, delta15_1284, 7);
   static const uint8_t delta15_1295[] = {
      0x21,0x00,0x03,0x00,0x00,0x22,0x00,0x00,0x2A,0x00,0x00,0x38
   };
   memcpy(mem15 + 1295, delta15_1295, 12);
   static const uint8_t delta15_1311[] = {
      0x21,0x00,0x0C,0x00,0x00,0x22,0x00,0x00,0x2E,0x00,0x00,0x38
   };
   memcpy(mem15 + 1311, delta15_1311, 12);
   static const uint8_t delta15_1327[] = {
      0x21,0x00,0x03,0x00,0x78,0x22,0x00,0x01,0x6A,0x00,0x00,0x38
   };
   memcpy(mem15 + 1327, delta15_1327, 12);
   static const uint8_t delta15_1343[] = {
      0x21,0x00,0x0C,0x00,0x78,0x22,0x00,0x01,0x6E,0x00,0x00,0x38
   };
   memcpy(mem15 + 1343, delta15_1343, 12);
   static const uint8_t delta15_1359[] = {
      0x21,0x00,0x20,0x30,0x00,0x00,0x01,0x00,0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,
      0x21,0x03,0x40,0x00,0x00,0x34,0xC0,0x86,0x11
   };
   memcpy(mem15 + 1359, delta15_1359, 25);
   static const uint8_t delta15_1388[] = {
      0x2A,0x00,0x06,0x12,0x00,0x00,0x38
   };
   memcpy(mem15 + 1388, delta15_1388, 7);
   static const uint8_t delta15_1399[] = {
      0x21,0x00,0x20,0x30,0x00,0x00,0x01,0x00,0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,
      0x21,0x03,0x40,0x00,0x00,0x34,0xC0,0x87,0x11
   };
   memcpy(mem15 + 1399, delta15_1399, 25);
   static const uint8_t delta15_1428[] = {
      0x2A,0x00,0x07,0x12,0x00,0x00,0x38
   };
   memcpy(mem15 + 1428, delta15_1428, 7);
   static const uint8_t delta15_1439[] = {
      0x21,0x00,0x20,0x30,0x00,0x00,0x01,0x00,0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,
      0x21,0x00,0xA1
   };
   memcpy(mem15 + 1439, delta15_1439, 19);
   static const uint8_t delta15_1462[] = {
      0x20,0x31,0x00,0x02
   };
   memcpy(mem15 + 1462, delta15_1462, 4);
   static const uint8_t delta15_1470[] = {
      0x20,0x11,0x02,0x00,0x38,0x04,0x00,0x00,0x00,0x21,0x00,0x80,0x30,0x00,0x00,0x01,
      0x00,0x21,0x00,0xA1,0x00,0x00,0x00,0x04,0x23,0x25,0x00,0x02
   };
   memcpy(mem15 + 1470, delta15_1470, 28);
   static const uint8_t delta15_1502[] = {
      0x20,0x11,0x02,0x00,0x38,0x04,0x00,0x00,0x00,0x21,0x00,0x20,0x30,0x00,0x00,0x01,
      0x00,0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,0x21,0x00,0xA1
   };
   memcpy(mem15 + 1502, delta15_1502, 28);
   static const uint8_t delta15_1534[] = {
      0x27,0x31,0x00,0x02
   };
   memcpy(mem15 + 1534, delta15_1534, 4);
   static const uint8_t delta15_1542[] = {
      0x27,0x11,0x02,0x00,0x38,0x04,0x00,0x00,0x00,0x21,0x00,0x80,0x30,0x00,0x00,0x01,
      0x00,0x21,0x00,0xA1,0x00,0x00,0x00,0x04,0x22,0x21,0x00,0x02
   };
   memcpy(mem15 + 1542, delta15_1542, 28);
   static const uint8_t delta15_1574[] = {
      0x20,0x11,0x02,0x00,0x38,0x04,0x00,0x00,0x00,0x21,0x00,0x20,0x30,0x00,0x00,0x01,
      0x00,0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,0x21,0x00,0xE0
   };
   memcpy(mem15 + 1574, delta15_1574, 28);
   static const uint8_t delta15_1607[] = {
      0x31,0x00,0x80,0x00,0x00,0x00,0x01,0x00,0x11,0x00,0xA1
   };
   memcpy(mem15 + 1607, delta15_1607, 11);
   static const uint8_t delta15_1622[] = {
      0x20,0x35,0x00,0x02
   };
   memcpy(mem15 + 1622, delta15_1622, 4);
   static const uint8_t delta15_1630[] = {
      0x20,0x11,0x02,0x00,0x38,0x04,0x00,0x00,0x00,0x21,0x00,0xA1
   };
   memcpy(mem15 + 1630, delta15_1630, 12);
   static const uint8_t delta15_1646[] = {
      0x20,0x29,0x00,0x02
   };
   memcpy(mem15 + 1646, delta15_1646, 4);
   static const uint8_t delta15_1654[] = {
      0x20,0x11,0x02,0x00,0x38,0x04,0x00,0x00,0x00,0x21,0x00,0xA1
   };
   memcpy(mem15 + 1654, delta15_1654, 12);
   static const uint8_t delta15_1670[] = {
      0x20,0x2D,0x00,0x02
   };
   memcpy(mem15 + 1670, delta15_1670, 4);
   static const uint8_t delta15_1678[] = {
      0x20,0x11,0x02,0x00,0x38,0x04,0x00,0x00,0x00,0x21,0x00,0x20,0x30,0x00,0x00,0x01,
      0x00,0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,0x21
   };
   memcpy(mem15 + 1678, delta15_1678, 26);
   static const uint8_t delta15_1708[] = {
      0x32,0x00,0x06,0x12,0x00,0x00,0x38
   };
   memcpy(mem15 + 1708, delta15_1708, 7);
   static const uint8_t delta15_1719[] = {
      0x21,0x00,0x20,0x30,0x00,0x00,0x01,0x00,0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,
      0x21
   };
   memcpy(mem15 + 1719, delta15_1719, 17);
   static const uint8_t delta15_1740[] = {
      0x32,0x00,0x07,0x12,0x00,0x00,0x38
   };
   memcpy(mem15 + 1740, delta15_1740, 7);
   static const uint8_t delta15_1751[] = {
      0x21,0x00,0x20,0x30,0x00,0x00,0x01,0x00,0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,
      0x21,0x03,0x40,0x00,0x00,0x2C,0xC0,0x86,0x11
   };
   memcpy(mem15 + 1751, delta15_1751, 25);
   static const uint8_t delta15_1780[] = {
      0x2A,0x00,0x06,0x12,0x00,0x00,0x38
   };
   memcpy(mem15 + 1780, delta15_1780, 7);
   static const uint8_t delta15_1791[] = {
      0x21,0x00,0x20,0x30,0x00,0x00,0x01,0x00,0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,
      0x21,0x03,0x40,0x00,0x00,0x2C,0xC0,0x87,0x11
   };
   memcpy(mem15 + 1791, delta15_1791, 25);
   static const uint8_t delta15_1820[] = {
      0x2A,0x00,0x07,0x12,0x00,0x00,0x38
   };
   memcpy(mem15 + 1820, delta15_1820, 7);
   static const uint8_t delta15_1831[] = {
      0x21,0x00,0x20,0x30,0x00,0x00,0x01,0x00,0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,
      0x21
   };
   memcpy(mem15 + 1831, delta15_1831, 17);
   static const uint8_t delta15_1852[] = {
      0x12,0x00,0x00,0x12,0x00,0x00,0x00,0x08,0x16,0x00,0x01,0x12,0x00,0x00,0x38
   };
   memcpy(mem15 + 1852, delta15_1852, 15);
   static const uint8_t delta15_1871[] = {
      0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,0x21,0x00,0xA0,0x00,0x00,0x12,0x04,0x03,
      0x26
   };
   memcpy(mem15 + 1871, delta15_1871, 17);
   static const uint8_t delta15_1892[] = {
      0x16,0x00,0x00,0x12,0x00,0x00,0x38
   };
   memcpy(mem15 + 1892, delta15_1892, 7);
   static const uint8_t delta15_1903[] = {
      0x21,0x00,0x20,0x30,0x00,0x00,0x01,0x00,0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,
      0x21,0x00,0xA0,0x00,0x00,0x12,0x04,0x07,0x32
   };
   memcpy(mem15 + 1903, delta15_1903, 25);
   static const uint8_t delta15_1932[] = {
      0x16,0x00,0x00,0x12,0x00,0x00,0x38
   };
   memcpy(mem15 + 1932, delta15_1932, 7);
   static const uint8_t delta15_1943[] = {
      0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,0x21,0x00,0xA0,0x00,0x00,0x12,0x04,0x02,
      0x22
   };
   memcpy(mem15 + 1943, delta15_1943, 17);
   static const uint8_t delta15_1964[] = {
      0x16,0x00,0x00,0x12,0x00,0x00,0x38
   };
   memcpy(mem15 + 1964, delta15_1964, 7);
   static const uint8_t delta15_1975[] = {
      0x21,0x00,0x20,0x30,0x00,0x00,0x01,0x00,0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,
      0x21,0x00,0xE0
   };
   memcpy(mem15 + 1975, delta15_1975, 19);
   static const uint8_t delta15_1999[] = {
      0x31,0x00,0x80,0x00,0x00,0x00,0x01,0x00,0x11
   };
   memcpy(mem15 + 1999, delta15_1999, 9);
   static const uint8_t delta15_2012[] = {
      0x12,0x00,0x00,0x16,0x00,0x00,0x00,0x08,0x16,0x00,0x01,0x16,0x00,0x00,0x38
   };
   memcpy(mem15 + 2012, delta15_2012, 15);
   mem15[2031] = 0x21;
   static const uint8_t delta15_2036[] = {
      0x12,0x00,0x00,0x0E,0x00,0x00,0x00,0x08,0x16,0x00,0x01,0x0E,0x00,0x00,0x38
   };
   memcpy(mem15 + 2036, delta15_2036, 15);
   static const uint8_t delta15_2055[] = {
      0x21,0x00,0x20,0x30,0x00,0x00,0x01,0x00,0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,
      0x21
   };
   memcpy(mem15 + 2055, delta15_2055, 17);
   static const uint8_t delta15_2076[] = {
      0x32,0x00,0x00,0x12,0x00,0x00,0x38
   };
   memcpy(mem15 + 2076, delta15_2076, 7);
   static const uint8_t delta15_2087[] = {
      0x21,0x00,0x80,0x30,0x90,0x00,0x01,0x00,0x21,0x00,0x00,0x38
   };
   memcpy(mem15 + 2087, delta15_2087, 12);
   static const uint8_t delta15_2103[] = {
      0x21,0x00,0x00,0x38,0x00,0x00,0x04,0x02,0x21,0x00,0x80,0x31,0x10,0x00,0x01,0x00,
      0x21,0x00,0x00,0x38
   };
   memcpy(mem15 + 2103, delta15_2103, 20);
   static const uint8_t delta15_2127[] = {
      0x21,0x00,0x00,0x38,0x00,0x00,0x04,0x02,0x21,0x00,0x80,0x31,0x90,0x00,0x01,0x00,
      0x21,0x00,0x00,0x38
   };
   memcpy(mem15 + 2127, delta15_2127, 20);
   static const uint8_t delta15_2151[] = {
      0x21,0x00,0x00,0x38,0x00,0x00,0x04,0x02,0x21,0x00,0x80,0x32,0x10,0x00,0x01,0x00,
      0x21,0x00,0x00,0x38
   };
   memcpy(mem15 + 2151, delta15_2151, 20);
   static const uint8_t delta15_2175[] = {
      0x21,0x00,0x00,0x38,0x00,0x00,0x04,0x02,0x21,0x00,0x20,0x30,0x00,0x00,0x01,0x00,
      0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,0x21,0x00,0x04
   };
   memcpy(mem15 + 2175, delta15_2175, 27);
   static const uint8_t delta15_2206[] = {
      0x20,0x11,0x00,0x08,0x00,0x08,0x00,0x00,0x21,0x11,0x02,0x00,0x38,0x06,0x00,0x00,
      0x00,0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,0x21,0x00,0xA4,0x00,0x00,0x00,0x04,
      0x23,0x25,0x00,0x08
   };
   memcpy(mem15 + 2206, delta15_2206, 36);
   static const uint8_t delta15_2246[] = {
      0x20,0x11,0x02,0x00,0x38,0x06,0x00,0x00,0x00,0x21,0x00,0x20,0x30,0x00,0x00,0x01,
      0x00,0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,0x21,0x00,0xA4
   };
   memcpy(mem15 + 2246, delta15_2246, 28);
   static const uint8_t delta15_2278[] = {
      0x26,0x31,0x00,0x08
   };
   memcpy(mem15 + 2278, delta15_2278, 4);
   static const uint8_t delta15_2286[] = {
      0x26,0x11,0x02,0x00,0x38,0x06,0x00,0x00,0x00,0x21,0x00,0x80,0x30,0x00,0x00,0x01,
      0x00,0x21,0x00,0xA4,0x00,0x00,0x00,0x04,0x22,0x21,0x00,0x08
   };
   memcpy(mem15 + 2286, delta15_2286, 28);
   static const uint8_t delta15_2318[] = {
      0x20,0x11,0x02,0x00,0x38,0x06,0x00,0x00,0x00,0x21,0x00,0x20,0x30,0x00,0x00,0x01,
      0x00,0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,0x21,0x00,0xE0
   };
   memcpy(mem15 + 2318, delta15_2318, 28);
   static const uint8_t delta15_2351[] = {
      0x31,0x00,0x80,0x00,0x00,0x00,0x01,0x00,0x11,0x00,0xA4
   };
   memcpy(mem15 + 2351, delta15_2351, 11);
   static const uint8_t delta15_2366[] = {
      0x20,0x35,0x00,0x08
   };
   memcpy(mem15 + 2366, delta15_2366, 4);
   static const uint8_t delta15_2374[] = {
      0x20,0x11,0x02,0x00,0x38,0x06,0x00,0x00,0x00,0x21,0x00,0xA4
   };
   memcpy(mem15 + 2374, delta15_2374, 12);
   static const uint8_t delta15_2390[] = {
      0x20,0x29,0x00,0x08
   };
   memcpy(mem15 + 2390, delta15_2390, 4);
   static const uint8_t delta15_2398[] = {
      0x20,0x11,0x02,0x00,0x38,0x06,0x00,0x00,0x00,0x21,0x00,0xA4
   };
   memcpy(mem15 + 2398, delta15_2398, 12);
   static const uint8_t delta15_2414[] = {
      0x20,0x2D,0x00,0x08
   };
   memcpy(mem15 + 2414, delta15_2414, 4);
   static const uint8_t delta15_2422[] = {
      0x20,0x11,0x02,0x00,0x38,0x06,0x00,0x00,0x00,0x21,0x00,0x80,0x32,0x90,0x00,0x01,
      0x00,0x21,0x00,0x00,0x38
   };
   memcpy(mem15 + 2422, delta15_2422, 21);
   static const uint8_t delta15_2447[] = {
      0x21,0x00,0x00,0x38,0x00,0x00,0x04,0x02,0x21,0x00,0x80,0x33,0x10,0x00,0x01,0x00,
      0x21,0x00,0x00,0x38
   };
   memcpy(mem15 + 2447, delta15_2447, 20);
   static const uint8_t delta15_2471[] = {
      0x21,0x00,0x00,0x38,0x00,0x00,0x04,0x02,0x21,0x00,0x80,0x33,0x90,0x00,0x01,0x00,
      0x21,0x00,0x00,0x38
   };
   memcpy(mem15 + 2471, delta15_2471, 20);
   static const uint8_t delta15_2495[] = {
      0x21,0x00,0x00,0x38,0x00,0x00,0x04,0x02,0x21,0x00,0x80,0x34,0x10,0x00,0x01,0x00,
      0x21,0x00,0x00,0x38
   };
   memcpy(mem15 + 2495, delta15_2495, 20);
   static const uint8_t delta15_2519[] = {
      0x21,0x00,0x00,0x38,0x00,0x00,0x04,0x02,0x21,0x00,0x20,0x30,0x00,0x00,0x01,0x00,
      0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,0x21
   };
   memcpy(mem15 + 2519, delta15_2519, 25);
   static const uint8_t delta15_2548[] = {
      0x1A,0x00,0x00,0x12,0x00,0x00,0x00,0x08,0x1E,0x00,0x01,0x12,0x00,0x00,0x38
   };
   memcpy(mem15 + 2548, delta15_2548, 15);
   static const uint8_t delta15_2567[] = {
      0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,0x21,0x00,0xA0,0x00,0x00,0x1A,0x04,0x03,
      0x26
   };
   memcpy(mem15 + 2567, delta15_2567, 17);
   static const uint8_t delta15_2588[] = {
      0x1E,0x00,0x00,0x12,0x00,0x00,0x38
   };
   memcpy(mem15 + 2588, delta15_2588, 7);
   static const uint8_t delta15_2599[] = {
      0x21,0x00,0x20,0x30,0x00,0x00,0x01,0x00,0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,
      0x21,0x00,0xA0,0x00,0x00,0x1A,0x04,0x06,0x32
   };
   memcpy(mem15 + 2599, delta15_2599, 25);
   static const uint8_t delta15_2628[] = {
      0x1E,0x00,0x00,0x12,0x00,0x00,0x38
   };
   memcpy(mem15 + 2628, delta15_2628, 7);
   static const uint8_t delta15_2639[] = {
      0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,0x21,0x00,0xA0,0x00,0x00,0x1A,0x04,0x02,
      0x22
   };
   memcpy(mem15 + 2639, delta15_2639, 17);
   static const uint8_t delta15_2660[] = {
      0x1E,0x00,0x00,0x12,0x00,0x00,0x38
   };
   memcpy(mem15 + 2660, delta15_2660, 7);
   static const uint8_t delta15_2671[] = {
      0x21,0x00,0x20,0x30,0x00,0x00,0x01,0x00,0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,
      0x21,0x00,0xE0
   };
   memcpy(mem15 + 2671, delta15_2671, 19);
   static const uint8_t delta15_2695[] = {
      0x31,0x00,0x80,0x00,0x00,0x00,0x01,0x00,0x11
   };
   memcpy(mem15 + 2695, delta15_2695, 9);
   static const uint8_t delta15_2708[] = {
      0x1A,0x00,0x00,0x16,0x00,0x00,0x00,0x08,0x1E,0x00,0x01,0x16,0x00,0x00,0x38
   };
   memcpy(mem15 + 2708, delta15_2708, 15);
   mem15[2727] = 0x21;
   static const uint8_t delta15_2732[] = {
      0x1A,0x00,0x00,0x0A,0x00,0x00,0x00,0x08,0x1E,0x00,0x01,0x0A,0x00,0x00,0x38
   };
   memcpy(mem15 + 2732, delta15_2732, 15);
   static const uint8_t delta15_2751[] = {
      0x21,0x00,0x80,0x34,0x90,0x00,0x01,0x00,0x21,0x00,0x00,0x38
   };
   memcpy(mem15 + 2751, delta15_2751, 12);
   static const uint8_t delta15_2767[] = {
      0x21,0x00,0x00,0x38,0x00,0x00,0x04,0x02,0x21,0x00,0x80,0x35,0x10,0x00,0x01,0x00,
      0x21,0x00,0x00,0x38
   };
   memcpy(mem15 + 2767, delta15_2767, 20);
   static const uint8_t delta15_2791[] = {
      0x21,0x00,0x00,0x38,0x00,0x00,0x04,0x02,0x21,0x00,0x20,0x30,0x00,0x00,0x01,0x00,
      0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,0x21,0x00,0x03,0x00,0x00,0x00,0x04,0x04,
      0x08,0x02,0x00,0x38,0x04,0x00,0x00,0x00,0x21,0x00,0x20,0x30,0x00,0x00,0x01,0x00,
      0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,0x21,0x00,0x03,0x00,0x00,0x00,0x04,0x04,
      0x0C,0x02,0x00,0x38,0x04,0x00,0x00,0x00,0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,
      0x21,0x00,0x03,0x00,0x00,0x00,0x04,0x03,0x04,0x02,0x00,0x38,0x04,0x00,0x00,0x00,
      0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,0x21,0x00,0x03,0x00,0x00,0x00,0x04,0x03,
      0x00,0x02,0x00,0x38,0x04,0x00,0x00,0x00,0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,
      0x21,0x00,0x00,0xC0,0x00,0x00,0x04,0x03,0x04,0x00,0x00,0x38
   };
   memcpy(mem15 + 2791, delta15_2791, 140);
   static const uint8_t delta15_2935[] = {
      0x21,0x00,0x20,0x30,0x00,0x00,0x01,0x00,0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,
      0x21,0x00,0x0C,0x00,0x00,0x00,0x04,0x04,0x08,0x02,0x00,0x38,0x06,0x00,0x00,0x00,
      0x21,0x00,0x20,0x30,0x00,0x00,0x01,0x00,0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,
      0x21,0x00,0x0C,0x00,0x00,0x00,0x04,0x04,0x0C,0x02,0x00,0x38,0x06,0x00,0x00,0x00,
      0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,0x21,0x00,0x0C,0x00,0x00,0x00,0x04,0x03,
      0x04,0x02,0x00,0x38,0x06,0x00,0x00,0x00,0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,
      0x21,0x00,0x0C,0x00,0x00,0x00,0x04,0x03,0x00,0x02,0x00,0x38,0x06,0x00,0x00,0x00,
      0x21,0x00,0xA0
   };
   memcpy(mem15 + 2935, delta15_2935, 115);
   static const uint8_t delta15_3055[] = {
      0x0C,0x00,0x0C
   };
   memcpy(mem15 + 3055, delta15_3055, 3);
   static const uint8_t delta15_3063[] = {
      0x08,0x00,0x03
   };
   memcpy(mem15 + 3063, delta15_3063, 3);
   static const uint8_t delta15_3071[] = {
      0x10,0x00,0x00,0x38
   };
   memcpy(mem15 + 3071, delta15_3071, 4);
   static const uint8_t delta15_3079[] = {
      0x21,0x00,0x20,0x30,0x00,0x00,0x01,0x00,0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,
      0x21,0x0F,0x10,0x00,0x00,0x20,0xD2,0x00,0x11,0x00,0x00,0x38
   };
   memcpy(mem15 + 3079, delta15_3079, 28);
   static const uint8_t delta15_3111[] = {
      0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,0x21,0x0F,0x10,0x00,0x00,0x20,0xD2,0x03,
      0x05,0x00,0x00,0x38
   };
   memcpy(mem15 + 3111, delta15_3111, 20);
   static const uint8_t delta15_3135[] = {
      0x21,0x00,0x20,0x30,0x00,0x00,0x01,0x00,0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,
      0x21,0x0F,0x10,0x00,0x00,0x20,0xD2,0x06,0x11,0x00,0x00,0x38
   };
   memcpy(mem15 + 3135, delta15_3135, 28);
   static const uint8_t delta15_3167[] = {
      0x21,0x00,0x20,0x30,0x00,0x00,0x01,0x00,0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,
      0x21,0x0F,0x10,0x00,0x00,0x20,0xD2,0x07,0x11,0x00,0x00,0x38
   };
   memcpy(mem15 + 3167, delta15_3167, 28);
   static const uint8_t delta15_3199[] = {
      0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,0x21,0x0F,0x10,0x00,0x00,0x20,0xD2,0x02,
      0x01,0x00,0x00,0x38
   };
   memcpy(mem15 + 3199, delta15_3199, 20);
   static const uint8_t delta15_3223[] = {
      0x21,0x00,0x20,0x30,0x00,0x00,0x01,0x00,0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,
      0x21,0x00,0xE0
   };
   memcpy(mem15 + 3223, delta15_3223, 19);
   static const uint8_t delta15_3247[] = {
      0x31,0x00,0x80,0x00,0x00,0x00,0x01,0x00,0x11,0x0F,0x10,0x00,0x00,0x20,0xD2,0x00,
      0x15,0x00,0x00,0x38
   };
   memcpy(mem15 + 3247, delta15_3247, 20);
   static const uint8_t delta15_3271[] = {
      0x21,0x00,0x20,0x30,0x00,0x00,0x01,0x00,0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,
      0x21,0x00,0xE0
   };
   memcpy(mem15 + 3271, delta15_3271, 19);
   static const uint8_t delta15_3294[] = {
      0x06,0x31,0x00,0x80,0x00,0x00,0x00,0x01,0x06,0x11,0x0F,0x10,0x00,0x00,0x20,0xD2,
      0x00,0x15,0x00,0x00,0x38
   };
   memcpy(mem15 + 3294, delta15_3294, 21);
   static const uint8_t delta15_3319[] = {
      0x21,0x00,0x20,0x30,0x00,0x00,0x01,0x00,0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,
      0x21,0x00,0xE0
   };
   memcpy(mem15 + 3319, delta15_3319, 19);
   static const uint8_t delta15_3342[] = {
      0x07,0x31,0x00,0x80,0x00,0x00,0x00,0x01,0x07,0x11,0x0F,0x10,0x00,0x00,0x20,0xD2,
      0x00,0x15,0x00,0x00,0x38
   };
   memcpy(mem15 + 3342, delta15_3342, 21);
   static const uint8_t delta15_3367[] = {
      0x21,0x0F,0x10,0x00,0x00,0x20,0xD2,0x00,0x09,0x00,0x00,0x38
   };
   memcpy(mem15 + 3367, delta15_3367, 12);
   static const uint8_t delta15_3383[] = {
      0x21,0x0F,0x10,0x00,0x00,0x20,0xD2,0x00,0x0D,0x00,0x00,0x38
   };
   memcpy(mem15 + 3383, delta15_3383, 12);
   static const uint8_t delta15_3399[] = {
      0x21,0x0F,0x13,0x00,0x00,0x20,0xD2,0x00,0x29,0x00,0x00,0x38
   };
   memcpy(mem15 + 3399, delta15_3399, 12);
   static const uint8_t delta15_3415[] = {
      0x21,0x0F,0x1C,0x00,0x00,0x20,0xD2,0x00,0x2D,0x00,0x00,0x38
   };
   memcpy(mem15 + 3415, delta15_3415, 12);
   static const uint8_t delta15_3431[] = {
      0x21,0x0F,0x13,0x00,0x78,0x20,0xD2,0x01,0x69,0x00,0x00,0x38
   };
   memcpy(mem15 + 3431, delta15_3431, 12);
   static const uint8_t delta15_3447[] = {
      0x21,0x0F,0x1C,0x00,0x78,0x20,0xD2,0x01,0x6D,0x00,0x00,0x38
   };
   memcpy(mem15 + 3447, delta15_3447, 12);
   static const uint8_t delta15_3463[] = {
      0x21,0x0F,0x10,0x30,0x00,0x20,0xD2,0x00,0x21,0x00,0x00,0x38
   };
   memcpy(mem15 + 3463, delta15_3463, 12);
   static const uint8_t delta15_3479[] = {
      0x21,0x00,0x20,0x30,0x00,0x00,0x01,0x00,0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,
      0x21,0x03,0x10,0x00,0x00,0x20,0x42,0x00,0x11,0x00,0x00,0x38
   };
   memcpy(mem15 + 3479, delta15_3479, 28);
   static const uint8_t delta15_3511[] = {
      0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,0x21,0x03,0x10,0x00,0x00,0x20,0x42,0x03,
      0x05,0x00,0x00,0x38
   };
   memcpy(mem15 + 3511, delta15_3511, 20);
   static const uint8_t delta15_3535[] = {
      0x21,0x00,0x20,0x30,0x00,0x00,0x01,0x00,0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,
      0x21,0x03,0x10,0x00,0x00,0x20,0x42,0x06,0x11,0x00,0x00,0x38
   };
   memcpy(mem15 + 3535, delta15_3535, 28);
   static const uint8_t delta15_3567[] = {
      0x21,0x00,0x20,0x30,0x00,0x00,0x01,0x00,0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,
      0x21,0x03,0x10,0x00,0x00,0x20,0x42,0x07,0x11,0x00,0x00,0x38
   };
   memcpy(mem15 + 3567, delta15_3567, 28);
   static const uint8_t delta15_3599[] = {
      0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,0x21,0x03,0x10,0x00,0x00,0x20,0x42,0x02,
      0x01,0x00,0x00,0x38
   };
   memcpy(mem15 + 3599, delta15_3599, 20);
   static const uint8_t delta15_3623[] = {
      0x21,0x00,0x20,0x30,0x00,0x00,0x01,0x00,0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,
      0x21,0x00,0xE0
   };
   memcpy(mem15 + 3623, delta15_3623, 19);
   static const uint8_t delta15_3647[] = {
      0x31,0x00,0x80,0x00,0x00,0x00,0x01,0x00,0x11,0x03,0x10,0x00,0x00,0x20,0x42,0x00,
      0x15,0x00,0x00,0x38
   };
   memcpy(mem15 + 3647, delta15_3647, 20);
   static const uint8_t delta15_3671[] = {
      0x21,0x00,0x20,0x30,0x00,0x00,0x01,0x00,0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,
      0x21,0x00,0xE0
   };
   memcpy(mem15 + 3671, delta15_3671, 19);
   static const uint8_t delta15_3694[] = {
      0x06,0x31,0x00,0x80,0x00,0x00,0x00,0x01,0x06,0x11,0x03,0x10,0x00,0x00,0x20,0x42,
      0x00,0x15,0x00,0x00,0x38
   };
   memcpy(mem15 + 3694, delta15_3694, 21);
   static const uint8_t delta15_3719[] = {
      0x21,0x00,0x20,0x30,0x00,0x00,0x01,0x00,0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,
      0x21,0x00,0xE0
   };
   memcpy(mem15 + 3719, delta15_3719, 19);
   static const uint8_t delta15_3742[] = {
      0x07,0x31,0x00,0x80,0x00,0x00,0x00,0x01,0x07,0x11,0x03,0x10,0x00,0x00,0x20,0x42,
      0x00,0x15,0x00,0x00,0x38
   };
   memcpy(mem15 + 3742, delta15_3742, 21);
   static const uint8_t delta15_3767[] = {
      0x21,0x03,0x10,0x00,0x00,0x20,0x42,0x00,0x09,0x00,0x00,0x38
   };
   memcpy(mem15 + 3767, delta15_3767, 12);
   static const uint8_t delta15_3783[] = {
      0x21,0x03,0x10,0x00,0x00,0x20,0x42,0x00,0x0D,0x00,0x00,0x38
   };
   memcpy(mem15 + 3783, delta15_3783, 12);
   static const uint8_t delta15_3799[] = {
      0x21,0x03,0x13,0x00,0x00,0x20,0x42,0x00,0x29,0x00,0x00,0x38
   };
   memcpy(mem15 + 3799, delta15_3799, 12);
   static const uint8_t delta15_3815[] = {
      0x21,0x03,0x1C,0x00,0x00,0x20,0x42,0x00,0x2D,0x00,0x00,0x38
   };
   memcpy(mem15 + 3815, delta15_3815, 12);
   static const uint8_t delta15_3831[] = {
      0x21,0x03,0x13,0x00,0x78,0x20,0x42,0x01,0x69,0x00,0x00,0x38
   };
   memcpy(mem15 + 3831, delta15_3831, 12);
   static const uint8_t delta15_3847[] = {
      0x21,0x03,0x1C,0x00,0x78,0x20,0x42,0x01,0x6D,0x00,0x00,0x38
   };
   memcpy(mem15 + 3847, delta15_3847, 12);
   static const uint8_t delta15_3863[] = {
      0x21,0x03,0x10,0x30,0x00,0x20,0x42,0x00,0x21,0x00,0x00,0x38
   };
   memcpy(mem15 + 3863, delta15_3863, 12);
   static const uint8_t delta15_3879[] = {
      0x21,0x00,0x20,0x30,0x00,0x00,0x01,0x00,0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,
      0x21,0x03,0x10,0x00,0x00,0x20,0x62,0x00,0x11,0x00,0x00,0x38
   };
   memcpy(mem15 + 3879, delta15_3879, 28);
   static const uint8_t delta15_3911[] = {
      0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,0x21,0x03,0x10,0x00,0x00,0x20,0x62,0x03,
      0x05,0x00,0x00,0x38
   };
   memcpy(mem15 + 3911, delta15_3911, 20);
   static const uint8_t delta15_3935[] = {
      0x21,0x00,0x20,0x30,0x00,0x00,0x01,0x00,0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,
      0x21,0x03,0x10,0x00,0x00,0x20,0x62,0x06,0x11,0x00,0x00,0x38
   };
   memcpy(mem15 + 3935, delta15_3935, 28);
   static const uint8_t delta15_3967[] = {
      0x21,0x00,0x20,0x30,0x00,0x00,0x01,0x00,0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,
      0x21,0x03,0x10,0x00,0x00,0x20,0x62,0x07,0x11,0x00,0x00,0x38
   };
   memcpy(mem15 + 3967, delta15_3967, 28);
   static const uint8_t delta15_3999[] = {
      0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,0x21,0x03,0x10,0x00,0x00,0x20,0x62,0x02,
      0x01,0x00,0x00,0x38
   };
   memcpy(mem15 + 3999, delta15_3999, 20);
   static const uint8_t delta15_4023[] = {
      0x21,0x00,0x20,0x30,0x00,0x00,0x01,0x00,0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,
      0x21,0x00,0xE0
   };
   memcpy(mem15 + 4023, delta15_4023, 19);
   static const uint8_t delta15_4047[] = {
      0x31,0x00,0x80,0x00,0x00,0x00,0x01,0x00,0x11,0x03,0x10,0x00,0x00,0x20,0x62,0x00,
      0x15,0x00,0x00,0x38
   };
   memcpy(mem15 + 4047, delta15_4047, 20);
   static const uint8_t delta15_4071[] = {
      0x21,0x00,0x20,0x30,0x00,0x00,0x01,0x00,0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,
      0x21,0x00,0xE0
   };
   memcpy(mem15 + 4071, delta15_4071, 19);
   static const uint8_t delta15_4094[] = {
      0x06,0x31,0x00,0x80,0x00,0x00,0x00,0x01,0x06,0x11,0x03,0x10,0x00,0x00,0x20,0x62,
      0x00,0x15,0x00,0x00,0x38
   };
   memcpy(mem15 + 4094, delta15_4094, 21);
   static const uint8_t delta15_4119[] = {
      0x21,0x00,0x20,0x30,0x00,0x00,0x01,0x00,0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,
      0x21,0x00,0xE0
   };
   memcpy(mem15 + 4119, delta15_4119, 19);
   static const uint8_t delta15_4142[] = {
      0x07,0x31,0x00,0x80,0x00,0x00,0x00,0x01,0x07,0x11,0x03,0x10,0x00,0x00,0x20,0x62,
      0x00,0x15,0x00,0x00,0x38
   };
   memcpy(mem15 + 4142, delta15_4142, 21);
   static const uint8_t delta15_4167[] = {
      0x21,0x03,0x10,0x00,0x00,0x20,0x62,0x00,0x09,0x00,0x00,0x38
   };
   memcpy(mem15 + 4167, delta15_4167, 12);
   static const uint8_t delta15_4183[] = {
      0x21,0x03,0x10,0x00,0x00,0x20,0x62,0x00,0x0D,0x00,0x00,0x38
   };
   memcpy(mem15 + 4183, delta15_4183, 12);
   static const uint8_t delta15_4199[] = {
      0x21,0x03,0x13,0x00,0x00,0x20,0x62,0x00,0x29,0x00,0x00,0x38
   };
   memcpy(mem15 + 4199, delta15_4199, 12);
   static const uint8_t delta15_4215[] = {
      0x21,0x03,0x1C,0x00,0x00,0x20,0x62,0x00,0x2D,0x00,0x00,0x38
   };
   memcpy(mem15 + 4215, delta15_4215, 12);
   static const uint8_t delta15_4231[] = {
      0x21,0x03,0x13,0x00,0x78,0x20,0x62,0x01,0x69,0x00,0x00,0x38
   };
   memcpy(mem15 + 4231, delta15_4231, 12);
   static const uint8_t delta15_4247[] = {
      0x21,0x03,0x1C,0x00,0x78,0x20,0x62,0x01,0x6D,0x00,0x00,0x38
   };
   memcpy(mem15 + 4247, delta15_4247, 12);
   static const uint8_t delta15_4263[] = {
      0x21,0x03,0x10,0x30,0x00,0x20,0x62,0x00,0x21,0x00,0x00,0x38
   };
   memcpy(mem15 + 4263, delta15_4263, 12);
   static const uint8_t delta15_4279[] = {
      0x21,0x00,0x20,0x30,0x00,0x00,0x01,0x00,0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,
      0x21,0x03,0x10,0x00,0x00,0x20,0x82,0x00,0x11,0x00,0x00,0x38
   };
   memcpy(mem15 + 4279, delta15_4279, 28);
   static const uint8_t delta15_4311[] = {
      0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,0x21,0x03,0x10,0x00,0x00,0x20,0x82,0x03,
      0x05,0x00,0x00,0x38
   };
   memcpy(mem15 + 4311, delta15_4311, 20);
   static const uint8_t delta15_4335[] = {
      0x21,0x00,0x20,0x30,0x00,0x00,0x01,0x00,0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,
      0x21,0x03,0x10,0x00,0x00,0x20,0x82,0x06,0x11,0x00,0x00,0x38
   };
   memcpy(mem15 + 4335, delta15_4335, 28);
   static const uint8_t delta15_4367[] = {
      0x21,0x00,0x20,0x30,0x00,0x00,0x01,0x00,0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,
      0x21,0x03,0x10,0x00,0x00,0x20,0x82,0x07,0x11,0x00,0x00,0x38
   };
   memcpy(mem15 + 4367, delta15_4367, 28);
   static const uint8_t delta15_4399[] = {
      0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,0x21,0x03,0x10,0x00,0x00,0x20,0x82,0x02,
      0x01,0x00,0x00,0x38
   };
   memcpy(mem15 + 4399, delta15_4399, 20);
   static const uint8_t delta15_4423[] = {
      0x21,0x00,0x20,0x30,0x00,0x00,0x01,0x00,0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,
      0x21,0x00,0xE0
   };
   memcpy(mem15 + 4423, delta15_4423, 19);
   static const uint8_t delta15_4447[] = {
      0x31,0x00,0x80,0x00,0x00,0x00,0x01,0x00,0x11,0x03,0x10,0x00,0x00,0x20,0x82,0x00,
      0x15,0x00,0x00,0x38
   };
   memcpy(mem15 + 4447, delta15_4447, 20);
   static const uint8_t delta15_4471[] = {
      0x21,0x00,0x20,0x30,0x00,0x00,0x01,0x00,0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,
      0x21,0x00,0xE0
   };
   memcpy(mem15 + 4471, delta15_4471, 19);
   static const uint8_t delta15_4494[] = {
      0x06,0x31,0x00,0x80,0x00,0x00,0x00,0x01,0x06,0x11,0x03,0x10,0x00,0x00,0x20,0x82,
      0x00,0x15,0x00,0x00,0x38
   };
   memcpy(mem15 + 4494, delta15_4494, 21);
   static const uint8_t delta15_4519[] = {
      0x21,0x00,0x20,0x30,0x00,0x00,0x01,0x00,0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,
      0x21,0x00,0xE0
   };
   memcpy(mem15 + 4519, delta15_4519, 19);
   static const uint8_t delta15_4542[] = {
      0x07,0x31,0x00,0x80,0x00,0x00,0x00,0x01,0x07,0x11,0x03,0x10,0x00,0x00,0x20,0x82,
      0x00,0x15,0x00,0x00,0x38
   };
   memcpy(mem15 + 4542, delta15_4542, 21);
   static const uint8_t delta15_4567[] = {
      0x21,0x03,0x10,0x00,0x00,0x20,0x82,0x00,0x09,0x00,0x00,0x38
   };
   memcpy(mem15 + 4567, delta15_4567, 12);
   static const uint8_t delta15_4583[] = {
      0x21,0x03,0x10,0x00,0x00,0x20,0x82,0x00,0x0D,0x00,0x00,0x38
   };
   memcpy(mem15 + 4583, delta15_4583, 12);
   static const uint8_t delta15_4599[] = {
      0x21,0x03,0x13,0x00,0x00,0x20,0x82,0x00,0x29,0x00,0x00,0x38
   };
   memcpy(mem15 + 4599, delta15_4599, 12);
   static const uint8_t delta15_4615[] = {
      0x21,0x03,0x1C,0x00,0x00,0x20,0x82,0x00,0x2D,0x00,0x00,0x38
   };
   memcpy(mem15 + 4615, delta15_4615, 12);
   static const uint8_t delta15_4631[] = {
      0x21,0x03,0x13,0x00,0x78,0x20,0x82,0x01,0x69,0x00,0x00,0x38
   };
   memcpy(mem15 + 4631, delta15_4631, 12);
   static const uint8_t delta15_4647[] = {
      0x21,0x03,0x1C,0x00,0x78,0x20,0x82,0x01,0x6D,0x00,0x00,0x38
   };
   memcpy(mem15 + 4647, delta15_4647, 12);
   static const uint8_t delta15_4663[] = {
      0x21,0x03,0x10,0x30,0x00,0x20,0x82,0x00,0x21,0x00,0x00,0x38
   };
   memcpy(mem15 + 4663, delta15_4663, 12);
   static const uint8_t delta15_4679[] = {
      0x21,0x00,0x20,0x30,0x00,0x00,0x01,0x00,0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,
      0x21,0x0F,0x10,0x00,0x00,0x20,0xF2,0x00,0x11,0x00,0x00,0x38
   };
   memcpy(mem15 + 4679, delta15_4679, 28);
   static const uint8_t delta15_4711[] = {
      0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,0x21,0x0F,0x10,0x00,0x00,0x20,0xF2,0x03,
      0x05,0x00,0x00,0x38
   };
   memcpy(mem15 + 4711, delta15_4711, 20);
   static const uint8_t delta15_4735[] = {
      0x21,0x00,0x20,0x30,0x00,0x00,0x01,0x00,0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,
      0x21,0x0F,0x10,0x00,0x00,0x20,0xF2,0x06,0x11,0x00,0x00,0x38
   };
   memcpy(mem15 + 4735, delta15_4735, 28);
   static const uint8_t delta15_4767[] = {
      0x21,0x00,0x20,0x30,0x00,0x00,0x01,0x00,0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,
      0x21,0x0F,0x10,0x00,0x00,0x20,0xF2,0x07,0x11,0x00,0x00,0x38
   };
   memcpy(mem15 + 4767, delta15_4767, 28);
   static const uint8_t delta15_4799[] = {
      0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,0x21,0x0F,0x10,0x00,0x00,0x20,0xF2,0x02,
      0x01,0x00,0x00,0x38
   };
   memcpy(mem15 + 4799, delta15_4799, 20);
   static const uint8_t delta15_4823[] = {
      0x21,0x00,0x20,0x30,0x00,0x00,0x01,0x00,0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,
      0x21,0x00,0xE0
   };
   memcpy(mem15 + 4823, delta15_4823, 19);
   static const uint8_t delta15_4847[] = {
      0x31,0x00,0x80,0x00,0x00,0x00,0x01,0x00,0x11,0x0F,0x10,0x00,0x00,0x20,0xF2,0x00,
      0x15,0x00,0x00,0x38
   };
   memcpy(mem15 + 4847, delta15_4847, 20);
   static const uint8_t delta15_4871[] = {
      0x21,0x00,0x20,0x30,0x00,0x00,0x01,0x00,0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,
      0x21,0x00,0xE0
   };
   memcpy(mem15 + 4871, delta15_4871, 19);
   static const uint8_t delta15_4894[] = {
      0x06,0x31,0x00,0x80,0x00,0x00,0x00,0x01,0x06,0x11,0x0F,0x10,0x00,0x00,0x20,0xF2,
      0x00,0x15,0x00,0x00,0x38
   };
   memcpy(mem15 + 4894, delta15_4894, 21);
   static const uint8_t delta15_4919[] = {
      0x21,0x00,0x20,0x30,0x00,0x00,0x01,0x00,0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,
      0x21,0x00,0xE0
   };
   memcpy(mem15 + 4919, delta15_4919, 19);
   static const uint8_t delta15_4942[] = {
      0x07,0x31,0x00,0x80,0x00,0x00,0x00,0x01,0x07,0x11,0x0F,0x10,0x00,0x00,0x20,0xF2,
      0x00,0x15,0x00,0x00,0x38
   };
   memcpy(mem15 + 4942, delta15_4942, 21);
   static const uint8_t delta15_4967[] = {
      0x21,0x0F,0x10,0x00,0x00,0x20,0xF2,0x00,0x09,0x00,0x00,0x38
   };
   memcpy(mem15 + 4967, delta15_4967, 12);
   static const uint8_t delta15_4983[] = {
      0x21,0x0F,0x10,0x00,0x00,0x20,0xF2,0x00,0x0D,0x00,0x00,0x38
   };
   memcpy(mem15 + 4983, delta15_4983, 12);
   static const uint8_t delta15_4999[] = {
      0x21,0x0F,0x13,0x00,0x00,0x20,0xF2,0x00,0x29,0x00,0x00,0x38
   };
   memcpy(mem15 + 4999, delta15_4999, 12);
   static const uint8_t delta15_5015[] = {
      0x21,0x0F,0x1C,0x00,0x00,0x20,0xF2,0x00,0x2D,0x00,0x00,0x38
   };
   memcpy(mem15 + 5015, delta15_5015, 12);
   static const uint8_t delta15_5031[] = {
      0x21,0x0F,0x13,0x00,0x78,0x20,0xF2,0x01,0x69,0x00,0x00,0x38
   };
   memcpy(mem15 + 5031, delta15_5031, 12);
   static const uint8_t delta15_5047[] = {
      0x21,0x0F,0x1C,0x00,0x78,0x20,0xF2,0x01,0x6D,0x00,0x00,0x38
   };
   memcpy(mem15 + 5047, delta15_5047, 12);
   static const uint8_t delta15_5063[] = {
      0x21,0x0F,0x10,0x30,0x00,0x20,0xF2,0x00,0x21,0x00,0x00,0x38
   };
   memcpy(mem15 + 5063, delta15_5063, 12);
   static const uint8_t delta15_5079[] = {
      0x21,0x00,0x20,0x30,0x00,0x00,0x01,0x00,0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,
      0x21,0x02,0x00,0x00,0x00,0x20,0x40,0x00,0x11
   };
   memcpy(mem15 + 5079, delta15_5079, 25);
   static const uint8_t delta15_5108[] = {
      0x22,0x62,0x00,0x12,0x00,0x00,0x38
   };
   memcpy(mem15 + 5108, delta15_5108, 7);
   static const uint8_t delta15_5119[] = {
      0x21,0x02,0x00,0x00,0x00,0x20,0x40,0x00,0x09
   };
   memcpy(mem15 + 5119, delta15_5119, 9);
   static const uint8_t delta15_5132[] = {
      0x22,0x62,0x00,0x0A,0x00,0x00,0x38
   };
   memcpy(mem15 + 5132, delta15_5132, 7);
   static const uint8_t delta15_5143[] = {
      0x21,0x07,0x10,0x38,0x00,0x21,0x02,0x00,0x21,0x07,0x10,0x38,0x00,0x21,0x12,0x00,
      0x21,0x07,0x10,0x38,0x00,0x21,0x32,0x00,0x21,0x07,0x10,0x38,0x00,0x21,0x32,0x00,
      0x21,0x07,0x10,0x38,0x00,0x21,0x3A,0x00,0x21,0x10,0x00,0x38,0x00,0x80,0x00,0x00,
      0x21,0x04,0x00,0x38,0x00,0x2D,0x00,0x00,0x21,0x04,0x00,0x38,0x00,0x31,0x00,0x00,
      0x21,0x10,0x00,0x38
   };
   memcpy(mem15 + 5143, delta15_5143, 68);
   static const uint8_t delta15_5215[] = {
      0x21,0x00,0x00,0xD0,0x00,0x00,0x00,0x08,0x25,0x00,0x00,0xE0,0x00,0x00,0x00,0x08,
      0x25,0x1F,0x00,0xC0,0x03,0x40,0x00,0x00,0x25,0x00,0x00,0x38
   };
   memcpy(mem15 + 5215, delta15_5215, 28);
   static const uint8_t delta15_5247[] = {
      0x21,0x00,0x00,0xD0,0x00,0x00,0x00,0x08,0x25,0x00,0x00,0xE0,0x00,0x00,0x00,0x08,
      0x25,0x00,0x00,0x38
   };
   memcpy(mem15 + 5247, delta15_5247, 20);
   static const uint8_t delta15_5271[] = {
      0x21,0x00,0xA0,0x10,0x00,0x00,0x00,0x08,0x21,0x00,0xA0,0x20,0x00,0x00,0x00,0x08,
      0x31,0x00,0x00,0x38
   };
   memcpy(mem15 + 5271, delta15_5271, 20);
   static const uint8_t delta15_5295[] = {
      0x21,0x00,0xA0,0x10,0x00,0x00,0x00,0x08,0x21,0x00,0xA0,0x20,0x00,0x00,0x00,0x08,
      0x11,0x00,0x00,0x38,0x00,0x00,0x04,0x06,0x21,0x00,0xA0,0x10,0x00,0x00,0x00,0x08,
      0x21,0x00,0xA0,0x20,0x00,0x00,0x00,0x08,0x11,0x00,0x00,0x38,0x00,0x00,0x04,0x07,
      0x21,0x00,0x20,0x30,0x00,0x00,0x01,0x00,0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,
      0x01,0x00,0xA0,0x10,0x00,0x00,0x00,0x08,0x31,0x00,0xA0,0x20,0x00,0x00,0x00,0x08,
      0x11,0x00,0x00,0x38
   };
   memcpy(mem15 + 5295, delta15_5295, 84);
   static const uint8_t delta15_5383[] = {
      0x21,0x00,0x20,0x30,0x00,0x00,0x01,0x00,0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,
      0x01,0x00,0xA0,0x10,0x00,0x00,0x00,0x0E,0x31,0x00,0xA0,0x20,0x00,0x00,0x00,0x0E,
      0x11,0x00,0x00,0x38
   };
   memcpy(mem15 + 5383, delta15_5383, 36);
   static const uint8_t delta15_5423[] = {
      0x21,0x00,0x20,0x30,0x00,0x00,0x01,0x00,0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,
      0x01,0x00,0xA0,0x10,0x00,0x00,0x00,0x0F,0x31,0x00,0xA0,0x20,0x00,0x00,0x00,0x0F,
      0x11,0x00,0x00,0x38
   };
   memcpy(mem15 + 5423, delta15_5423, 36);
   static const uint8_t delta15_5463[] = {
      0x21,0x00,0x20,0x30,0x00,0x00,0x01,0x00,0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,
      0x21,0x00,0x00,0xC0,0x78,0x06,0x00,0x01,0x66,0x00,0x00,0xC0,0x78,0x02,0x00,0x01,
      0x66,0x00,0x00,0x38
   };
   memcpy(mem15 + 5463, delta15_5463, 36);
   static const uint8_t delta15_5503[] = {
      0x31,0x00,0x20,0x30,0x00,0x00,0x01,0x00,0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,
      0x21,0x00,0x00,0xC0,0x78,0x06,0x00,0x01,0x66,0x00,0x00,0xC0,0x78,0x02,0x00,0x01,
      0x66,0x00,0x00,0x38,0x00,0x00,0x04,0x06,0x31,0x00,0x20,0x30,0x00,0x00,0x01,0x00,
      0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,0x21,0x00,0x00,0xC0,0x78,0x06,0x00,0x01,
      0x66,0x00,0x00,0xC0,0x78,0x02,0x00,0x01,0x66,0x00,0x00,0x38,0x00,0x00,0x04,0x07,
      0x31,0x00,0x20,0x30,0x00,0x00,0x01,0x00,0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,
      0x21,0x00,0x00,0xC0,0x78,0x06,0x00,0x01,0x66,0x00,0x00,0xC0,0x78,0x02,0x00,0x01,
      0x66,0x00,0xA0,0x10,0x00,0x00,0x00,0x08,0x31,0x00,0xA0,0x20,0x00,0x00,0x00,0x08,
      0x11,0x00,0x00,0x38
   };
   memcpy(mem15 + 5503, delta15_5503, 132);
   static const uint8_t delta15_5639[] = {
      0x21,0x00,0x20,0x30,0x00,0x00,0x01,0x00,0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,
      0x21,0x0F,0x00,0x00,0x00,0x20,0xE8,0x00,0x11,0x00,0x00,0x38
   };
   memcpy(mem15 + 5639, delta15_5639, 28);
   static const uint8_t delta15_5671[] = {
      0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,0x21,0x0F,0x00,0x00,0x00,0x20,0xE8,0x03,
      0x05,0x00,0x00,0x38
   };
   memcpy(mem15 + 5671, delta15_5671, 20);
   static const uint8_t delta15_5695[] = {
      0x21,0x00,0x20,0x30,0x00,0x00,0x01,0x00,0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,
      0x21,0x0F,0x00,0x00,0x00,0x20,0xE8,0x06,0x11,0x00,0x00,0x38
   };
   memcpy(mem15 + 5695, delta15_5695, 28);
   static const uint8_t delta15_5727[] = {
      0x21,0x00,0x20,0x30,0x00,0x00,0x01,0x00,0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,
      0x21,0x0F,0x00,0x00,0x00,0x20,0xE8,0x07,0x11,0x00,0x00,0x38
   };
   memcpy(mem15 + 5727, delta15_5727, 28);
   static const uint8_t delta15_5759[] = {
      0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,0x21,0x0F,0x00,0x00,0x00,0x20,0xE8,0x02,
      0x01,0x00,0x00,0x38
   };
   memcpy(mem15 + 5759, delta15_5759, 20);
   static const uint8_t delta15_5783[] = {
      0x21,0x00,0x20,0x30,0x00,0x00,0x01,0x00,0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,
      0x21,0x00,0xE0
   };
   memcpy(mem15 + 5783, delta15_5783, 19);
   static const uint8_t delta15_5807[] = {
      0x31,0x00,0x80,0x00,0x00,0x00,0x01,0x00,0x11,0x0F,0x00,0x00,0x00,0x20,0xE8,0x00,
      0x15,0x00,0x00,0x38
   };
   memcpy(mem15 + 5807, delta15_5807, 20);
   static const uint8_t delta15_5831[] = {
      0x21,0x00,0x20,0x30,0x00,0x00,0x01,0x00,0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,
      0x21,0x00,0xE0
   };
   memcpy(mem15 + 5831, delta15_5831, 19);
   static const uint8_t delta15_5854[] = {
      0x06,0x31,0x00,0x80,0x00,0x00,0x00,0x01,0x06,0x11,0x0F,0x00,0x00,0x00,0x20,0xE8,
      0x00,0x15,0x00,0x00,0x38
   };
   memcpy(mem15 + 5854, delta15_5854, 21);
   static const uint8_t delta15_5879[] = {
      0x21,0x00,0x20,0x30,0x00,0x00,0x01,0x00,0x21,0x00,0x80,0x30,0x00,0x00,0x01,0x00,
      0x21,0x00,0xE0
   };
   memcpy(mem15 + 5879, delta15_5879, 19);
   static const uint8_t delta15_5902[] = {
      0x07,0x31,0x00,0x80,0x00,0x00,0x00,0x01,0x07,0x11,0x0F,0x00,0x00,0x00,0x20,0xE8,
      0x00,0x15,0x00,0x00,0x38
   };
   memcpy(mem15 + 5902, delta15_5902, 21);
   static const uint8_t delta15_5927[] = {
      0x21,0x0F,0x00,0x00,0x00,0x20,0xE8,0x00,0x09,0x00,0x00,0x38
   };
   memcpy(mem15 + 5927, delta15_5927, 12);
   static const uint8_t delta15_5943[] = {
      0x21,0x0F,0x00,0x00,0x00,0x20,0xE8,0x00,0x0D,0x00,0x00,0x38
   };
   memcpy(mem15 + 5943, delta15_5943, 12);
   static const uint8_t delta15_5959[] = {
      0x21,0x0F,0x03,0x00,0x00,0x20,0xE8,0x00,0x29,0x00,0x00,0x38
   };
   memcpy(mem15 + 5959, delta15_5959, 12);
   static const uint8_t delta15_5975[] = {
      0x21,0x0F,0x0C,0x00,0x00,0x20,0xE8,0x00,0x2D,0x00,0x00,0x38
   };
   memcpy(mem15 + 5975, delta15_5975, 12);
   static const uint8_t delta15_5991[] = {
      0x21,0x0F,0x03,0x00,0x78,0x20,0xE8,0x01,0x69,0x00,0x00,0x38
   };
   memcpy(mem15 + 5991, delta15_5991, 12);
   static const uint8_t delta15_6007[] = {
      0x21,0x0F,0x0C,0x00,0x78,0x20,0xE8,0x01,0x6D,0x00,0x00,0x38
   };
   memcpy(mem15 + 6007, delta15_6007, 12);
   static const uint8_t delta15_6023[] = {
      0x21,0x0F,0x00,0x30,0x00,0x20,0xE8,0x00,0x21,0x00,0x00,0x38
   };
   memcpy(mem15 + 6023, delta15_6023, 12);
   mem15[6039] = 0x21;
   // memory (RAM) init
   mem207[1024] = 0x20;
   static const uint8_t delta207_4096[] = {
      0x05,0x08,0x00,0xED,0x04,0x00,0x01,0x01
   };
   memcpy(mem207 + 4096, delta207_4096, 8);
   mem207[65534] = 0x10;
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
   return get(125);
}

int ds_get_load()
{
   return get(78);
}

int ds_get_reset()
{
   return get(123);
}

uint32_t ds_get_A()
{
   uint32_t v = 0b00000000;
   if (get(443)) v |= 0b10000000;
   if (get(442)) v |= 0b01000000;
   if (get(441)) v |= 0b00100000;
   if (get(440)) v |= 0b00010000;
   if (get(439)) v |= 0b00001000;
   if (get(438)) v |= 0b00000100;
   if (get(437)) v |= 0b00000010;
   if (get(436)) v |= 0b00000001;
   return v;
}

uint32_t ds_get_PC()
{
   uint32_t v = 0b0000000000000000;
   if (get(345)) v |= 0b1000000000000000;
   if (get(344)) v |= 0b0100000000000000;
   if (get(343)) v |= 0b0010000000000000;
   if (get(342)) v |= 0b0001000000000000;
   if (get(341)) v |= 0b0000100000000000;
   if (get(340)) v |= 0b0000010000000000;
   if (get(339)) v |= 0b0000001000000000;
   if (get(338)) v |= 0b0000000100000000;
   if (get(359)) v |= 0b0000000010000000;
   if (get(358)) v |= 0b0000000001000000;
   if (get(357)) v |= 0b0000000000100000;
   if (get(356)) v |= 0b0000000000010000;
   if (get(355)) v |= 0b0000000000001000;
   if (get(354)) v |= 0b0000000000000100;
   if (get(353)) v |= 0b0000000000000010;
   if (get(352)) v |= 0b0000000000000001;
   return v;
}

uint32_t ds_get_SP()
{
   uint32_t v = 0b0000000000000000;
   if (get(371)) v |= 0b1000000000000000;
   if (get(370)) v |= 0b0100000000000000;
   if (get(369)) v |= 0b0010000000000000;
   if (get(368)) v |= 0b0001000000000000;
   if (get(367)) v |= 0b0000100000000000;
   if (get(366)) v |= 0b0000010000000000;
   if (get(365)) v |= 0b0000001000000000;
   if (get(364)) v |= 0b0000000100000000;
   if (get(383)) v |= 0b0000000010000000;
   if (get(382)) v |= 0b0000000001000000;
   if (get(381)) v |= 0b0000000000100000;
   if (get(380)) v |= 0b0000000000010000;
   if (get(379)) v |= 0b0000000000001000;
   if (get(378)) v |= 0b0000000000000100;
   if (get(377)) v |= 0b0000000000000010;
   if (get(376)) v |= 0b0000000000000001;
   return v;
}

uint32_t ds_get_T1()
{
   uint32_t v = 0b0000000000000000;
   if (get(455)) v |= 0b1000000000000000;
   if (get(454)) v |= 0b0100000000000000;
   if (get(453)) v |= 0b0010000000000000;
   if (get(452)) v |= 0b0001000000000000;
   if (get(451)) v |= 0b0000100000000000;
   if (get(450)) v |= 0b0000010000000000;
   if (get(449)) v |= 0b0000001000000000;
   if (get(448)) v |= 0b0000000100000000;
   if (get(479)) v |= 0b0000000010000000;
   if (get(478)) v |= 0b0000000001000000;
   if (get(477)) v |= 0b0000000000100000;
   if (get(476)) v |= 0b0000000000010000;
   if (get(475)) v |= 0b0000000000001000;
   if (get(474)) v |= 0b0000000000000100;
   if (get(473)) v |= 0b0000000000000010;
   if (get(472)) v |= 0b0000000000000001;
   return v;
}

uint32_t ds_get_T2()
{
   uint32_t v = 0b0000000000000000;
   if (get(467)) v |= 0b1000000000000000;
   if (get(466)) v |= 0b0100000000000000;
   if (get(465)) v |= 0b0010000000000000;
   if (get(464)) v |= 0b0001000000000000;
   if (get(463)) v |= 0b0000100000000000;
   if (get(462)) v |= 0b0000010000000000;
   if (get(461)) v |= 0b0000001000000000;
   if (get(460)) v |= 0b0000000100000000;
   if (get(479)) v |= 0b0000000010000000;
   if (get(478)) v |= 0b0000000001000000;
   if (get(477)) v |= 0b0000000000100000;
   if (get(476)) v |= 0b0000000000010000;
   if (get(475)) v |= 0b0000000000001000;
   if (get(474)) v |= 0b0000000000000100;
   if (get(473)) v |= 0b0000000000000010;
   if (get(472)) v |= 0b0000000000000001;
   return v;
}

uint32_t ds_get_X()
{
   uint32_t v = 0b0000000000000000;
   if (get(419)) v |= 0b1000000000000000;
   if (get(418)) v |= 0b0100000000000000;
   if (get(417)) v |= 0b0010000000000000;
   if (get(416)) v |= 0b0001000000000000;
   if (get(415)) v |= 0b0000100000000000;
   if (get(414)) v |= 0b0000010000000000;
   if (get(413)) v |= 0b0000001000000000;
   if (get(412)) v |= 0b0000000100000000;
   if (get(431)) v |= 0b0000000010000000;
   if (get(430)) v |= 0b0000000001000000;
   if (get(429)) v |= 0b0000000000100000;
   if (get(428)) v |= 0b0000000000010000;
   if (get(427)) v |= 0b0000000000001000;
   if (get(426)) v |= 0b0000000000000100;
   if (get(425)) v |= 0b0000000000000010;
   if (get(424)) v |= 0b0000000000000001;
   return v;
}

uint32_t ds_get_Y()
{
   uint32_t v = 0b0000000000000000;
   if (get(395)) v |= 0b1000000000000000;
   if (get(394)) v |= 0b0100000000000000;
   if (get(393)) v |= 0b0010000000000000;
   if (get(392)) v |= 0b0001000000000000;
   if (get(391)) v |= 0b0000100000000000;
   if (get(390)) v |= 0b0000010000000000;
   if (get(389)) v |= 0b0000001000000000;
   if (get(388)) v |= 0b0000000100000000;
   if (get(407)) v |= 0b0000000010000000;
   if (get(406)) v |= 0b0000000001000000;
   if (get(405)) v |= 0b0000000000100000;
   if (get(404)) v |= 0b0000000000010000;
   if (get(403)) v |= 0b0000000000001000;
   if (get(402)) v |= 0b0000000000000100;
   if (get(401)) v |= 0b0000000000000010;
   if (get(400)) v |= 0b0000000000000001;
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
   if (get(177)) v |= 0b10000000;
   if (get(176)) v |= 0b01000000;
   if (get(175)) v |= 0b00100000;
   if (get(174)) v |= 0b00010000;
   if (get(173)) v |= 0b00001000;
   if (get(172)) v |= 0b00000100;
   if (get(171)) v |= 0b00000010;
   if (get(170)) v |= 0b00000001;
   return v;
}

uint32_t ds_get_cycles()
{
   uint32_t v = 0b0000000000000000;
   if (get(209)) v |= 0b1000000000000000;
   if (get(208)) v |= 0b0100000000000000;
   if (get(207)) v |= 0b0010000000000000;
   if (get(206)) v |= 0b0001000000000000;
   if (get(205)) v |= 0b0000100000000000;
   if (get(204)) v |= 0b0000010000000000;
   if (get(203)) v |= 0b0000001000000000;
   if (get(202)) v |= 0b0000000100000000;
   if (get(201)) v |= 0b0000000010000000;
   if (get(200)) v |= 0b0000000001000000;
   if (get(199)) v |= 0b0000000000100000;
   if (get(198)) v |= 0b0000000000010000;
   if (get(197)) v |= 0b0000000000001000;
   if (get(196)) v |= 0b0000000000000100;
   if (get(195)) v |= 0b0000000000000010;
   if (get(194)) v |= 0b0000000000000001;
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
   if (get(96)) v |= 0b10000000000000000000000000000000000000000000000000000000000000;
   if (get(95)) v |= 0b01000000000000000000000000000000000000000000000000000000000000;
   if (get(94)) v |= 0b00100000000000000000000000000000000000000000000000000000000000;
   if (get(93)) v |= 0b00010000000000000000000000000000000000000000000000000000000000;
   if (get(92)) v |= 0b00001000000000000000000000000000000000000000000000000000000000;
   if (get(91)) v |= 0b00000100000000000000000000000000000000000000000000000000000000;
   if (get(90)) v |= 0b00000010000000000000000000000000000000000000000000000000000000;
   if (get(89)) v |= 0b00000001000000000000000000000000000000000000000000000000000000;
   if (get(88)) v |= 0b00000000100000000000000000000000000000000000000000000000000000;
   if (get(87)) v |= 0b00000000010000000000000000000000000000000000000000000000000000;
   if (get(86)) v |= 0b00000000001000000000000000000000000000000000000000000000000000;
   if (get(85)) v |= 0b00000000000100000000000000000000000000000000000000000000000000;
   if (get(84)) v |= 0b00000000000010000000000000000000000000000000000000000000000000;
   if (get(83)) v |= 0b00000000000001000000000000000000000000000000000000000000000000;
   if (get(82)) v |= 0b00000000000000100000000000000000000000000000000000000000000000;
   if (get(81)) v |= 0b00000000000000010000000000000000000000000000000000000000000000;
   if (get(80)) v |= 0b00000000000000001000000000000000000000000000000000000000000000;
   if (get(79)) v |= 0b00000000000000000100000000000000000000000000000000000000000000;
   if (get(78)) v |= 0b00000000000000000010000000000000000000000000000000000000000000;
   if (get(77)) v |= 0b00000000000000000001000000000000000000000000000000000000000000;
   if (get(76)) v |= 0b00000000000000000000100000000000000000000000000000000000000000;
   if (get(75)) v |= 0b00000000000000000000010000000000000000000000000000000000000000;
   if (get(74)) v |= 0b00000000000000000000001000000000000000000000000000000000000000;
   if (get(73)) v |= 0b00000000000000000000000100000000000000000000000000000000000000;
   if (get(72)) v |= 0b00000000000000000000000010000000000000000000000000000000000000;
   if (get(71)) v |= 0b00000000000000000000000001000000000000000000000000000000000000;
   if (get(70)) v |= 0b00000000000000000000000000100000000000000000000000000000000000;
   if (get(69)) v |= 0b00000000000000000000000000010000000000000000000000000000000000;
   if (get(68)) v |= 0b00000000000000000000000000001000000000000000000000000000000000;
   if (get(67)) v |= 0b00000000000000000000000000000100000000000000000000000000000000;
   if (get(66)) v |= 0b00000000000000000000000000000010000000000000000000000000000000;
   if (get(65)) v |= 0b00000000000000000000000000000001000000000000000000000000000000;
   if (get(64)) v |= 0b00000000000000000000000000000000100000000000000000000000000000;
   if (get(63)) v |= 0b00000000000000000000000000000000010000000000000000000000000000;
   if (get(62)) v |= 0b00000000000000000000000000000000001000000000000000000000000000;
   if (get(61)) v |= 0b00000000000000000000000000000000000100000000000000000000000000;
   if (get(60)) v |= 0b00000000000000000000000000000000000010000000000000000000000000;
   if (get(59)) v |= 0b00000000000000000000000000000000000001000000000000000000000000;
   if (get(58)) v |= 0b00000000000000000000000000000000000000100000000000000000000000;
   if (get(57)) v |= 0b00000000000000000000000000000000000000010000000000000000000000;
   if (get(56)) v |= 0b00000000000000000000000000000000000000001000000000000000000000;
   if (get(55)) v |= 0b00000000000000000000000000000000000000000100000000000000000000;
   if (get(54)) v |= 0b00000000000000000000000000000000000000000010000000000000000000;
   if (get(53)) v |= 0b00000000000000000000000000000000000000000001000000000000000000;
   if (get(52)) v |= 0b00000000000000000000000000000000000000000000100000000000000000;
   if (get(51)) v |= 0b00000000000000000000000000000000000000000000010000000000000000;
   if (get(50)) v |= 0b00000000000000000000000000000000000000000000001000000000000000;
   if (get(49)) v |= 0b00000000000000000000000000000000000000000000000100000000000000;
   if (get(48)) v |= 0b00000000000000000000000000000000000000000000000010000000000000;
   if (get(47)) v |= 0b00000000000000000000000000000000000000000000000001000000000000;
   if (get(46)) v |= 0b00000000000000000000000000000000000000000000000000100000000000;
   if (get(45)) v |= 0b00000000000000000000000000000000000000000000000000010000000000;
   if (get(44)) v |= 0b00000000000000000000000000000000000000000000000000001000000000;
   if (get(43)) v |= 0b00000000000000000000000000000000000000000000000000000100000000;
   if (get(42)) v |= 0b00000000000000000000000000000000000000000000000000000010000000;
   if (get(41)) v |= 0b00000000000000000000000000000000000000000000000000000001000000;
   if (get(40)) v |= 0b00000000000000000000000000000000000000000000000000000000100000;
   if (get(39)) v |= 0b00000000000000000000000000000000000000000000000000000000010000;
   if (get(38)) v |= 0b00000000000000000000000000000000000000000000000000000000001000;
   if (get(37)) v |= 0b00000000000000000000000000000000000000000000000000000000000100;
   if (get(36)) v |= 0b00000000000000000000000000000000000000000000000000000000000010;
   if (get(35)) v |= 0b00000000000000000000000000000000000000000000000000000000000001;
   return v;
}

uint32_t ds_get_ucodeaddr()
{
   uint32_t v = 0b0000000000;
   if (get(106)) v |= 0b1000000000;
   if (get(105)) v |= 0b0100000000;
   if (get(104)) v |= 0b0010000000;
   if (get(103)) v |= 0b0001000000;
   if (get(102)) v |= 0b0000100000;
   if (get(101)) v |= 0b0000010000;
   if (get(100)) v |= 0b0000001000;
   if (get(99)) v |= 0b0000000100;
   if (get(98)) v |= 0b0000000010;
   if (get(97)) v |= 0b0000000001;
   return v;
}

uint32_t ds_get_ucodenext()
{
   uint32_t v = 0b0000000000;
   if (get(136)) v |= 0b1000000000;
   if (get(135)) v |= 0b0100000000;
   if (get(134)) v |= 0b0010000000;
   if (get(133)) v |= 0b0001000000;
   if (get(132)) v |= 0b0000100000;
   if (get(131)) v |= 0b0000010000;
   if (get(130)) v |= 0b0000001000;
   if (get(129)) v |= 0b0000000100;
   if (get(128)) v |= 0b0000000010;
   if (get(127)) v |= 0b0000000001;
   return v;
}

void ds_set_irq(int v)
{
   set(wiresnow, 5, v);
}

