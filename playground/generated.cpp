
#include <cstdint>
#include <string>

uint8_t wires1[354];
uint8_t wires2[354];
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
      set(19,get(584));
      break;
   case 2:
      set(19,get(20));
      break;
   case 3:
      set(19,get(559));
      break;
   case 4:
      set(19,get(21));
      break;
   case 5:
   case 7:
   case 9:
      set(19,get(565));
      break;
   case 6:
      set(19,get(22));
      break;
   case 8:
      set(19,get(23));
      break;
   }
   // not (unnamed0009)
   set(20,(1-get(584)));
   // not (unnamed0010)
   set(21,(1-get(559)));
   // not (unnamed0011)
   set(22,(1-get(565)));
   // not (unnamed0012)
   set(23,(1-get(565)));
   // memory (UCODEADDRSTORE)
   uint32_t address13 = 0b00000000;
   if (get(174)) address13 |= 0b10000000;
   if (get(173)) address13 |= 0b01000000;
   if (get(172)) address13 |= 0b00100000;
   if (get(171)) address13 |= 0b00010000;
   if (get(170)) address13 |= 0b00001000;
   if (get(169)) address13 |= 0b00000100;
   if (get(168)) address13 |= 0b00000010;
   if (get(167)) address13 |= 0b00000001;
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
   if (get(103)) address14 |= 0b1000000000;
   if (get(102)) address14 |= 0b0100000000;
   if (get(101)) address14 |= 0b0010000000;
   if (get(100)) address14 |= 0b0001000000;
   if (get(99)) address14 |= 0b0000100000;
   if (get(98)) address14 |= 0b0000010000;
   if (get(97)) address14 |= 0b0000001000;
   if (get(96)) address14 |= 0b0000000100;
   if (get(95)) address14 |= 0b0000000010;
   if (get(94)) address14 |= 0b0000000001;
   address14 *= 8;
   uint64_t word14 = 0;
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
   if (get(142)) selector22 |= 0b10;
   if (get(144)) selector22 |= 0b01;
   switch (selector22)
   {
   case 0:
      set(124,get(155));
      set(125,get(156));
      set(126,get(157));
      set(127,get(158));
      set(128,get(159));
      set(129,get(160));
      set(130,get(161));
      set(131,get(162));
      set(132,get(163));
      set(133,get(164));
      break;
   case 1:
      set(124,get(24));
      set(125,get(25));
      set(126,get(26));
      set(127,get(27));
      set(128,get(28));
      set(129,get(29));
      set(130,get(30));
      set(131,get(31));
      set(132,get(32));
      set(133,get(33));
      break;
   case 2:
      set(124,get(145));
      set(125,get(146));
      set(126,get(147));
      set(127,get(148));
      set(128,get(149));
      set(129,get(150));
      set(130,get(151));
      set(131,get(152));
      set(132,get(153));
      set(133,get(154));
      break;
   case 3:
      set(124,0);
      set(125,0);
      set(126,0);
      set(127,0);
      set(128,0);
      set(129,0);
      set(130,0);
      set(131,0);
      set(132,0);
      set(133,0);
      break;
   }
   // mux (JMPMUX)
   uint32_t selector23 = 0b0;
   if (get(19)) selector23 |= 0b1;
   switch (selector23)
   {
   case 0:
      set(134,1);
      set(135,0);
      set(136,0);
      set(137,0);
      break;
   case 1:
      set(134,get(68));
      set(135,get(69));
      set(136,get(70));
      set(137,get(71));
      break;
   }
   // not (unnamed0024)
   set(138,(1-get(5)));
   // and (unnamed0025)
   set(139,(get(117)&get(138)));
   // and (unnamed0026)
   set(140,(get(139)&get(76)));
   // not (unnamed0027)
   set(141,(1-get(4)));
   // or (unnamed0028)
   set(142,(get(141)|get(140)));
   // not (unnamed0029)
   set(143,(1-get(142)));
   // and (unnamed0030)
   set(144,(get(76)&get(143)));
   // mux (HWVECTORMUX)
   uint32_t selector31 = 0b0;
   if (get(4)) selector31 |= 0b1;
   switch (selector31)
   {
   case 0:
      set(145,0);
      set(146,0);
      set(147,0);
      set(148,0);
      set(149,0);
      set(150,0);
      set(151,0);
      set(152,0);
      set(153,0);
      set(154,0);
      break;
   case 1:
      set(145,0);
      set(146,0);
      set(147,0);
      set(148,1);
      set(149,0);
      set(150,0);
      set(151,0);
      set(152,0);
      set(153,0);
      set(154,0);
      break;
   }
   // adder (UADDR)
   uint32_t a32 = 0b00000000000;
   if (get(103)) a32 |= 0b01000000000;
   if (get(102)) a32 |= 0b00100000000;
   if (get(101)) a32 |= 0b00010000000;
   if (get(100)) a32 |= 0b00001000000;
   if (get(99)) a32 |= 0b00000100000;
   if (get(98)) a32 |= 0b00000010000;
   if (get(97)) a32 |= 0b00000001000;
   if (get(96)) a32 |= 0b00000000100;
   if (get(95)) a32 |= 0b00000000010;
   if (get(94)) a32 |= 0b00000000001;
   uint32_t b32 = 0b00000000000;
   if (get(137)) b32 |= 0b01000000000;
   if (get(137)) b32 |= 0b00100000000;
   if (get(137)) b32 |= 0b00010000000;
   if (get(137)) b32 |= 0b00001000000;
   if (get(137)) b32 |= 0b00000100000;
   if (get(137)) b32 |= 0b00000010000;
   if (get(137)) b32 |= 0b00000001000;
   if (get(136)) b32 |= 0b00000000100;
   if (get(135)) b32 |= 0b00000000010;
   if (get(134)) b32 |= 0b00000000001;
   uint32_t c32 = 0b0;
   auto sum32 = a32 + b32 + c32;
   set(165,(sum32 & 0b10000000000)?1:0);
   set(164,(sum32 & 0b01000000000)?1:0);
   set(163,(sum32 & 0b00100000000)?1:0);
   set(162,(sum32 & 0b00010000000)?1:0);
   set(161,(sum32 & 0b00001000000)?1:0);
   set(160,(sum32 & 0b00000100000)?1:0);
   set(159,(sum32 & 0b00000010000)?1:0);
   set(158,(sum32 & 0b00000001000)?1:0);
   set(157,(sum32 & 0b00000000100)?1:0);
   set(156,(sum32 & 0b00000000010)?1:0);
   set(155,(sum32 & 0b00000000001)?1:0);
   auto sign32 = 0b1000000000;
   auto overflow32 = (((a32&sign32)==(b32&sign32)) && ((a32&sign32)!=(sum32&sign32)))?1:0;
   set(166,overflow32);
   // bus (databus)
   set(167,(get(697)|get(596)));
   set(168,(get(698)|get(597)));
   set(169,(get(699)|get(598)));
   set(170,(get(700)|get(599)));
   set(171,(get(701)|get(600)));
   set(172,(get(702)|get(601)));
   set(173,(get(703)|get(602)));
   set(174,(get(704)|get(603)));
   // adder (CYCLEADD)
   uint32_t a36 = 0b00000000000000000;
   if (get(206)) a36 |= 0b01000000000000000;
   if (get(205)) a36 |= 0b00100000000000000;
   if (get(204)) a36 |= 0b00010000000000000;
   if (get(203)) a36 |= 0b00001000000000000;
   if (get(202)) a36 |= 0b00000100000000000;
   if (get(201)) a36 |= 0b00000010000000000;
   if (get(200)) a36 |= 0b00000001000000000;
   if (get(199)) a36 |= 0b00000000100000000;
   if (get(198)) a36 |= 0b00000000010000000;
   if (get(197)) a36 |= 0b00000000001000000;
   if (get(196)) a36 |= 0b00000000000100000;
   if (get(195)) a36 |= 0b00000000000010000;
   if (get(194)) a36 |= 0b00000000000001000;
   if (get(193)) a36 |= 0b00000000000000100;
   if (get(192)) a36 |= 0b00000000000000010;
   if (get(191)) a36 |= 0b00000000000000001;
   uint32_t b36 = 0b00000000000000001;
   uint32_t c36 = 0b0;
   auto sum36 = a36 + b36 + c36;
   set(223,(sum36 & 0b10000000000000000)?1:0);
   set(222,(sum36 & 0b01000000000000000)?1:0);
   set(221,(sum36 & 0b00100000000000000)?1:0);
   set(220,(sum36 & 0b00010000000000000)?1:0);
   set(219,(sum36 & 0b00001000000000000)?1:0);
   set(218,(sum36 & 0b00000100000000000)?1:0);
   set(217,(sum36 & 0b00000010000000000)?1:0);
   set(216,(sum36 & 0b00000001000000000)?1:0);
   set(215,(sum36 & 0b00000000100000000)?1:0);
   set(214,(sum36 & 0b00000000010000000)?1:0);
   set(213,(sum36 & 0b00000000001000000)?1:0);
   set(212,(sum36 & 0b00000000000100000)?1:0);
   set(211,(sum36 & 0b00000000000010000)?1:0);
   set(210,(sum36 & 0b00000000000001000)?1:0);
   set(209,(sum36 & 0b00000000000000100)?1:0);
   set(208,(sum36 & 0b00000000000000010)?1:0);
   set(207,(sum36 & 0b00000000000000001)?1:0);
   auto sign36 = 0b1000000000000000;
   auto overflow36 = (((a36&sign36)==(b36&sign36)) && ((a36&sign36)!=(sum36&sign36)))?1:0;
   set(224,overflow36);
   // mux (CYCLEMUX)
   uint32_t selector37 = 0b0;
   if (get(4)) selector37 |= 0b1;
   switch (selector37)
   {
   case 0:
      set(225,0);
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
      break;
   case 1:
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
      set(240,get(222));
      break;
   }
   // mux (MUXSRCPCH)
   uint32_t selector38 = 0b0;
   if (get(45)) selector38 |= 0b1;
   switch (selector38)
   {
   case 0:
      set(241,get(620));
      set(242,get(621));
      set(243,get(622));
      set(244,get(623));
      set(245,get(624));
      set(246,get(625));
      set(247,get(626));
      set(248,get(627));
      break;
   case 1:
      set(241,get(167));
      set(242,get(168));
      set(243,get(169));
      set(244,get(170));
      set(245,get(171));
      set(246,get(172));
      set(247,get(173));
      set(248,get(174));
      break;
   }
   // mux (MUXSRCPCL)
   uint32_t selector39 = 0b0;
   if (get(45)) selector39 |= 0b1;
   switch (selector39)
   {
   case 0:
      set(249,get(612));
      set(250,get(613));
      set(251,get(614));
      set(252,get(615));
      set(253,get(616));
      set(254,get(617));
      set(255,get(618));
      set(256,get(619));
      break;
   case 1:
      set(249,get(167));
      set(250,get(168));
      set(251,get(169));
      set(252,get(170));
      set(253,get(171));
      set(254,get(172));
      set(255,get(173));
      set(256,get(174));
      break;
   }
   // mux (MUXSRCSPH)
   uint32_t selector40 = 0b0;
   if (get(46)) selector40 |= 0b1;
   switch (selector40)
   {
   case 0:
      set(257,get(620));
      set(258,get(621));
      set(259,get(622));
      set(260,get(623));
      set(261,get(624));
      set(262,get(625));
      set(263,get(626));
      set(264,get(627));
      break;
   case 1:
      set(257,get(167));
      set(258,get(168));
      set(259,get(169));
      set(260,get(170));
      set(261,get(171));
      set(262,get(172));
      set(263,get(173));
      set(264,get(174));
      break;
   }
   // mux (MUXSRCSPL)
   uint32_t selector41 = 0b0;
   if (get(46)) selector41 |= 0b1;
   switch (selector41)
   {
   case 0:
      set(265,get(612));
      set(266,get(613));
      set(267,get(614));
      set(268,get(615));
      set(269,get(616));
      set(270,get(617));
      set(271,get(618));
      set(272,get(619));
      break;
   case 1:
      set(265,get(167));
      set(266,get(168));
      set(267,get(169));
      set(268,get(170));
      set(269,get(171));
      set(270,get(172));
      set(271,get(173));
      set(272,get(174));
      break;
   }
   // mux (MUXSRCXH)
   uint32_t selector42 = 0b00;
   if (get(48)) selector42 |= 0b10;
   if (get(47)) selector42 |= 0b01;
   switch (selector42)
   {
   case 0:
      set(273,get(620));
      set(274,get(621));
      set(275,get(622));
      set(276,get(623));
      set(277,get(624));
      set(278,get(625));
      set(279,get(626));
      set(280,get(627));
      break;
   case 1:
      set(273,get(167));
      set(274,get(168));
      set(275,get(169));
      set(276,get(170));
      set(277,get(171));
      set(278,get(172));
      set(279,get(173));
      set(280,get(174));
      break;
   case 2:
      set(273,get(457));
      set(274,get(458));
      set(275,get(459));
      set(276,get(460));
      set(277,get(461));
      set(278,get(462));
      set(279,get(463));
      set(280,get(464));
      break;
   case 3:
      set(273,0);
      set(274,0);
      set(275,0);
      set(276,0);
      set(277,0);
      set(278,0);
      set(279,0);
      set(280,0);
      break;
   }
   // mux (MUXSRCXL)
   uint32_t selector43 = 0b00;
   if (get(48)) selector43 |= 0b10;
   if (get(47)) selector43 |= 0b01;
   switch (selector43)
   {
   case 0:
      set(281,get(612));
      set(282,get(613));
      set(283,get(614));
      set(284,get(615));
      set(285,get(616));
      set(286,get(617));
      set(287,get(618));
      set(288,get(619));
      break;
   case 1:
      set(281,get(167));
      set(282,get(168));
      set(283,get(169));
      set(284,get(170));
      set(285,get(171));
      set(286,get(172));
      set(287,get(173));
      set(288,get(174));
      break;
   case 2:
      set(281,get(457));
      set(282,get(458));
      set(283,get(459));
      set(284,get(460));
      set(285,get(461));
      set(286,get(462));
      set(287,get(463));
      set(288,get(464));
      break;
   case 3:
      set(281,0);
      set(282,0);
      set(283,0);
      set(284,0);
      set(285,0);
      set(286,0);
      set(287,0);
      set(288,0);
      break;
   }
   // mux (MUXSRCAH)
   uint32_t selector44 = 0b00;
   if (get(50)) selector44 |= 0b10;
   if (get(49)) selector44 |= 0b01;
   switch (selector44)
   {
   case 0:
      set(289,get(620));
      set(290,get(621));
      set(291,get(622));
      set(292,get(623));
      set(293,get(624));
      set(294,get(625));
      set(295,get(626));
      set(296,get(627));
      break;
   case 1:
      set(289,get(167));
      set(290,get(168));
      set(291,get(169));
      set(292,get(170));
      set(293,get(171));
      set(294,get(172));
      set(295,get(173));
      set(296,get(174));
      break;
   case 2:
      set(289,get(457));
      set(290,get(458));
      set(291,get(459));
      set(292,get(460));
      set(293,get(461));
      set(294,get(462));
      set(295,get(463));
      set(296,get(464));
      break;
   case 3:
      set(289,0);
      set(290,0);
      set(291,0);
      set(292,0);
      set(293,0);
      set(294,0);
      set(295,0);
      set(296,0);
      break;
   }
   // mux (MUXSRCAL)
   uint32_t selector45 = 0b00;
   if (get(50)) selector45 |= 0b10;
   if (get(49)) selector45 |= 0b01;
   switch (selector45)
   {
   case 0:
      set(297,get(612));
      set(298,get(613));
      set(299,get(614));
      set(300,get(615));
      set(301,get(616));
      set(302,get(617));
      set(303,get(618));
      set(304,get(619));
      break;
   case 1:
      set(297,get(167));
      set(298,get(168));
      set(299,get(169));
      set(300,get(170));
      set(301,get(171));
      set(302,get(172));
      set(303,get(173));
      set(304,get(174));
      break;
   case 2:
      set(297,get(457));
      set(298,get(458));
      set(299,get(459));
      set(300,get(460));
      set(301,get(461));
      set(302,get(462));
      set(303,get(463));
      set(304,get(464));
      break;
   case 3:
      set(297,0);
      set(298,0);
      set(299,0);
      set(300,0);
      set(301,0);
      set(302,0);
      set(303,0);
      set(304,0);
      break;
   }
   // mux (MUXADDR)
   uint32_t selector46 = 0b0;
   if (get(51)) selector46 |= 0b1;
   switch (selector46)
   {
   case 0:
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
      set(320,get(661));
      break;
   case 1:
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
      set(320,get(677));
      break;
   }
   // not (unnamed0047)
   set(321,(1-get(142)));
   // and (unnamed0048)
   set(322,(get(77)&get(321)));
   // not (unnamed0050)
   set(324,(1-get(3)));
   // gatedlatch (unnamed0051)
   if (get(324)) set(325,get(322));
   // and (unnamed0052)
   set(326,(get(325)&get(121)));
   // not (unnamed0054)
   set(335,(1-get(142)));
   // and (unnamed0055)
   set(336,(get(78)&get(335)));
   // not (unnamed0057)
   set(338,(1-get(3)));
   // gatedlatch (unnamed0058)
   if (get(338)) set(339,get(336));
   // and (unnamed0059)
   set(340,(get(339)&get(121)));
   // not (unnamed0062)
   set(350,(1-get(3)));
   // gatedlatch (unnamed0063)
   if (get(350)) set(351,get(79));
   // and (unnamed0064)
   set(352,(get(351)&get(121)));
   // not (unnamed0067)
   set(362,(1-get(3)));
   // gatedlatch (unnamed0068)
   if (get(362)) set(363,get(80));
   // and (unnamed0069)
   set(364,(get(363)&get(121)));
   // not (unnamed0072)
   set(374,(1-get(3)));
   // gatedlatch (unnamed0073)
   if (get(374)) set(375,get(81));
   // and (unnamed0074)
   set(376,(get(375)&get(121)));
   // not (unnamed0077)
   set(386,(1-get(3)));
   // gatedlatch (unnamed0078)
   if (get(386)) set(387,get(82));
   // and (unnamed0079)
   set(388,(get(387)&get(121)));
   // not (unnamed0082)
   set(398,(1-get(3)));
   // gatedlatch (unnamed0083)
   if (get(398)) set(399,get(83));
   // and (unnamed0084)
   set(400,(get(399)&get(121)));
   // not (unnamed0087)
   set(410,(1-get(3)));
   // gatedlatch (unnamed0088)
   if (get(410)) set(411,get(84));
   // and (unnamed0089)
   set(412,(get(411)&get(121)));
   // not (unnamed0092)
   set(422,(1-get(3)));
   // gatedlatch (unnamed0093)
   if (get(422)) set(423,get(85));
   // and (unnamed0094)
   set(424,(get(423)&get(121)));
   // not (unnamed0097)
   set(434,(1-get(3)));
   // gatedlatch (unnamed0098)
   if (get(434)) set(435,get(86));
   // and (unnamed0099)
   set(436,(get(435)&get(121)));
   // not (unnamed0102)
   set(446,(1-get(3)));
   // gatedlatch (unnamed0103)
   if (get(446)) set(447,get(87));
   // and (unnamed0104)
   set(448,(get(447)&get(121)));
   // mux (alu)
   uint32_t selector107 = 0b0000;
   if (get(57)) selector107 |= 0b1000;
   if (get(56)) selector107 |= 0b0100;
   if (get(55)) selector107 |= 0b0010;
   if (get(54)) selector107 |= 0b0001;
   switch (selector107)
   {
   case 0:
      set(457,get(587));
      set(458,get(588));
      set(459,get(589));
      set(460,get(590));
      set(461,get(591));
      set(462,get(592));
      set(463,get(593));
      set(464,get(594));
      break;
   case 1:
      set(457,get(167));
      set(458,get(168));
      set(459,get(169));
      set(460,get(170));
      set(461,get(171));
      set(462,get(172));
      set(463,get(173));
      set(464,get(174));
      break;
   case 2:
      set(457,get(513));
      set(458,get(514));
      set(459,get(515));
      set(460,get(516));
      set(461,get(517));
      set(462,get(518));
      set(463,get(519));
      set(464,get(520));
      break;
   case 3:
      set(457,get(521));
      set(458,get(522));
      set(459,get(523));
      set(460,get(524));
      set(461,get(525));
      set(462,get(526));
      set(463,get(527));
      set(464,get(528));
      break;
   case 4:
      set(457,get(529));
      set(458,get(530));
      set(459,get(531));
      set(460,get(532));
      set(461,get(533));
      set(462,get(534));
      set(463,get(535));
      set(464,get(536));
      break;
   case 5:
      set(457,get(537));
      set(458,get(538));
      set(459,get(539));
      set(460,get(540));
      set(461,get(541));
      set(462,get(542));
      set(463,get(543));
      set(464,get(544));
      break;
   case 6:
      set(457,get(484));
      set(458,get(485));
      set(459,get(486));
      set(460,get(487));
      set(461,get(488));
      set(462,get(489));
      set(463,get(490));
      set(464,get(491));
      break;
   case 7:
      set(457,get(503));
      set(458,get(504));
      set(459,get(505));
      set(460,get(506));
      set(461,get(507));
      set(462,get(508));
      set(463,get(509));
      set(464,get(510));
      break;
   case 8:
      set(457,get(595));
      set(458,get(587));
      set(459,get(588));
      set(460,get(589));
      set(461,get(590));
      set(462,get(591));
      set(463,get(592));
      set(464,get(593));
      break;
   case 9:
      set(457,get(588));
      set(458,get(589));
      set(459,get(590));
      set(460,get(591));
      set(461,get(592));
      set(462,get(593));
      set(463,get(594));
      set(464,get(595));
      break;
   case 10:
   case 11:
   case 12:
   case 13:
   case 14:
   case 15:
      set(457,0);
      set(458,0);
      set(459,0);
      set(460,0);
      set(461,0);
      set(462,0);
      set(463,0);
      set(464,0);
      break;
   }
   // mux (aluc)
   uint32_t selector108 = 0b0000;
   if (get(57)) selector108 |= 0b1000;
   if (get(56)) selector108 |= 0b0100;
   if (get(55)) selector108 |= 0b0010;
   if (get(54)) selector108 |= 0b0001;
   switch (selector108)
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
      set(465,0);
      break;
   case 6:
      set(465,get(492));
      break;
   case 7:
      set(465,get(511));
      break;
   case 8:
      set(465,get(594));
      break;
   case 9:
      set(465,get(587));
      break;
   }
   // mux (aluv)
   uint32_t selector109 = 0b0000;
   if (get(57)) selector109 |= 0b1000;
   if (get(56)) selector109 |= 0b0100;
   if (get(55)) selector109 |= 0b0010;
   if (get(54)) selector109 |= 0b0001;
   switch (selector109)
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
      set(466,0);
      break;
   case 6:
      set(466,get(493));
      break;
   case 7:
      set(466,get(512));
      break;
   }
   // adder (ALUADC)
   uint32_t a113 = 0b000000000;
   if (get(594)) a113 |= 0b010000000;
   if (get(593)) a113 |= 0b001000000;
   if (get(592)) a113 |= 0b000100000;
   if (get(591)) a113 |= 0b000010000;
   if (get(590)) a113 |= 0b000001000;
   if (get(589)) a113 |= 0b000000100;
   if (get(588)) a113 |= 0b000000010;
   if (get(587)) a113 |= 0b000000001;
   uint32_t b113 = 0b000000000;
   if (get(174)) b113 |= 0b010000000;
   if (get(173)) b113 |= 0b001000000;
   if (get(172)) b113 |= 0b000100000;
   if (get(171)) b113 |= 0b000010000;
   if (get(170)) b113 |= 0b000001000;
   if (get(169)) b113 |= 0b000000100;
   if (get(168)) b113 |= 0b000000010;
   if (get(167)) b113 |= 0b000000001;
   uint32_t c113 = 0b0;
   if (get(595)) c113 |= 0b1;
   auto sum113 = a113 + b113 + c113;
   set(492,(sum113 & 0b100000000)?1:0);
   set(491,(sum113 & 0b010000000)?1:0);
   set(490,(sum113 & 0b001000000)?1:0);
   set(489,(sum113 & 0b000100000)?1:0);
   set(488,(sum113 & 0b000010000)?1:0);
   set(487,(sum113 & 0b000001000)?1:0);
   set(486,(sum113 & 0b000000100)?1:0);
   set(485,(sum113 & 0b000000010)?1:0);
   set(484,(sum113 & 0b000000001)?1:0);
   auto sign113 = 0b10000000;
   auto overflow113 = (((a113&sign113)==(b113&sign113)) && ((a113&sign113)!=(sum113&sign113)))?1:0;
   set(493,overflow113);
   // not (unnamed0114)
   set(494,(1-get(595)));
   // not (unnamed0115)
   set(495,(1-get(167)));
   // not (unnamed0116)
   set(496,(1-get(168)));
   // not (unnamed0117)
   set(497,(1-get(169)));
   // not (unnamed0118)
   set(498,(1-get(170)));
   // not (unnamed0119)
   set(499,(1-get(171)));
   // not (unnamed0120)
   set(500,(1-get(172)));
   // not (unnamed0121)
   set(501,(1-get(173)));
   // not (unnamed0122)
   set(502,(1-get(174)));
   // adder (ALUSBC)
   uint32_t a123 = 0b000000000;
   if (get(594)) a123 |= 0b010000000;
   if (get(593)) a123 |= 0b001000000;
   if (get(592)) a123 |= 0b000100000;
   if (get(591)) a123 |= 0b000010000;
   if (get(590)) a123 |= 0b000001000;
   if (get(589)) a123 |= 0b000000100;
   if (get(588)) a123 |= 0b000000010;
   if (get(587)) a123 |= 0b000000001;
   uint32_t b123 = 0b000000000;
   if (get(502)) b123 |= 0b010000000;
   if (get(501)) b123 |= 0b001000000;
   if (get(500)) b123 |= 0b000100000;
   if (get(499)) b123 |= 0b000010000;
   if (get(498)) b123 |= 0b000001000;
   if (get(497)) b123 |= 0b000000100;
   if (get(496)) b123 |= 0b000000010;
   if (get(495)) b123 |= 0b000000001;
   uint32_t c123 = 0b0;
   if (get(494)) c123 |= 0b1;
   auto sum123 = a123 + b123 + c123;
   set(511,(sum123 & 0b100000000)?1:0);
   set(510,(sum123 & 0b010000000)?1:0);
   set(509,(sum123 & 0b001000000)?1:0);
   set(508,(sum123 & 0b000100000)?1:0);
   set(507,(sum123 & 0b000010000)?1:0);
   set(506,(sum123 & 0b000001000)?1:0);
   set(505,(sum123 & 0b000000100)?1:0);
   set(504,(sum123 & 0b000000010)?1:0);
   set(503,(sum123 & 0b000000001)?1:0);
   auto sign123 = 0b10000000;
   auto overflow123 = (((a123&sign123)==(b123&sign123)) && ((a123&sign123)!=(sum123&sign123)))?1:0;
   set(512,overflow123);
   // and (unnamed0124)
   set(513,(get(467)&get(475)));
   // and (unnamed0125)
   set(514,(get(468)&get(476)));
   // and (unnamed0126)
   set(515,(get(469)&get(477)));
   // and (unnamed0127)
   set(516,(get(470)&get(478)));
   // and (unnamed0128)
   set(517,(get(471)&get(479)));
   // and (unnamed0129)
   set(518,(get(472)&get(480)));
   // and (unnamed0130)
   set(519,(get(473)&get(481)));
   // and (unnamed0131)
   set(520,(get(474)&get(482)));
   // or (unnamed0132)
   set(521,(get(467)|get(475)));
   // or (unnamed0133)
   set(522,(get(468)|get(476)));
   // or (unnamed0134)
   set(523,(get(469)|get(477)));
   // or (unnamed0135)
   set(524,(get(470)|get(478)));
   // or (unnamed0136)
   set(525,(get(471)|get(479)));
   // or (unnamed0137)
   set(526,(get(472)|get(480)));
   // or (unnamed0138)
   set(527,(get(473)|get(481)));
   // or (unnamed0139)
   set(528,(get(474)|get(482)));
   // xor (unnamed0140)
   set(529,(get(467)^get(475)));
   // xor (unnamed0141)
   set(530,(get(468)^get(476)));
   // xor (unnamed0142)
   set(531,(get(469)^get(477)));
   // xor (unnamed0143)
   set(532,(get(470)^get(478)));
   // xor (unnamed0144)
   set(533,(get(471)^get(479)));
   // xor (unnamed0145)
   set(534,(get(472)^get(480)));
   // xor (unnamed0146)
   set(535,(get(473)^get(481)));
   // xor (unnamed0147)
   set(536,(get(474)^get(482)));
   // not (unnamed0148)
   set(537,(1-get(587)));
   // not (unnamed0149)
   set(538,(1-get(588)));
   // not (unnamed0150)
   set(539,(1-get(589)));
   // not (unnamed0151)
   set(540,(1-get(590)));
   // not (unnamed0152)
   set(541,(1-get(591)));
   // not (unnamed0153)
   set(542,(1-get(592)));
   // not (unnamed0154)
   set(543,(1-get(593)));
   // not (unnamed0155)
   set(544,(1-get(594)));
   // mux (EMUX)
   uint32_t selector156 = 0b0;
   if (get(63)) selector156 |= 0b1;
   switch (selector156)
   {
   case 0:
      set(545,get(64));
      break;
   case 1:
      set(545,get(172));
      break;
   }
   // not (unnamed0158)
   set(547,(1-get(3)));
   // gatedlatch (unnamed0159)
   if (get(547)) set(548,get(92));
   // and (unnamed0160)
   set(549,(get(548)&get(121)));
   // mux (FMUX)
   uint32_t selector162 = 0b0;
   if (get(65)) selector162 |= 0b1;
   switch (selector162)
   {
   case 0:
      set(552,get(464));
      set(553,get(465));
      set(554,0);
      break;
   case 1:
      set(552,get(168));
      set(553,get(169));
      set(554,get(170));
      break;
   }
   // not (unnamed0164)
   set(556,(1-get(3)));
   // gatedlatch (unnamed0165)
   if (get(556)) set(557,get(88));
   // and (unnamed0166)
   set(558,(get(557)&get(121)));
   // not (unnamed0169)
   set(562,(1-get(3)));
   // gatedlatch (unnamed0170)
   if (get(562)) set(563,get(90));
   // and (unnamed0171)
   set(564,(get(563)&get(121)));
   // not (unnamed0174)
   set(568,(1-get(3)));
   // gatedlatch (unnamed0175)
   if (get(568)) set(569,get(91));
   // and (unnamed0176)
   set(570,(get(569)&get(121)));
   // or (unnamed0178)
   set(573,(get(457)|get(458)|get(459)|get(460)|get(461)|get(462)|get(463)|get(464)));
   // not (unnamed0179)
   set(574,(1-get(573)));
   // or (unnamed0180)
   set(575,(get(389)|get(390)|get(391)|get(392)|get(393)|get(394)|get(395)|get(396)|get(377)|get(378)|get(379)|get(380)|get(381)|get(382)|get(383)|get(384)));
   // not (unnamed0181)
   set(576,(1-get(575)));
   // or (unnamed0182)
   set(577,(get(413)|get(414)|get(415)|get(416)|get(417)|get(418)|get(419)|get(420)|get(401)|get(402)|get(403)|get(404)|get(405)|get(406)|get(407)|get(408)));
   // not (unnamed0183)
   set(578,(1-get(577)));
   // mux (ZMUX)
   uint32_t selector184 = 0b00;
   if (get(67)) selector184 |= 0b10;
   if (get(66)) selector184 |= 0b01;
   switch (selector184)
   {
   case 0:
      set(579,get(574));
      break;
   case 1:
      set(579,get(167));
      break;
   case 2:
      set(579,get(576));
      break;
   case 3:
      set(579,get(578));
      break;
   }
   // not (unnamed0186)
   set(581,(1-get(3)));
   // gatedlatch (unnamed0187)
   if (get(581)) set(582,get(89));
   // and (unnamed0188)
   set(583,(get(582)&get(121)));
   // not (unnamed0190)
   set(586,(1-get(5)));
   // mux (ALUMUXL)
   uint32_t selector191 = 0b0000;
   if (get(62)) selector191 |= 0b1000;
   if (get(61)) selector191 |= 0b0100;
   if (get(60)) selector191 |= 0b0010;
   if (get(59)) selector191 |= 0b0001;
   switch (selector191)
   {
   case 0:
      set(587,get(327));
      set(588,get(328));
      set(589,get(329));
      set(590,get(330));
      set(591,get(331));
      set(592,get(332));
      set(593,get(333));
      set(594,get(334));
      break;
   case 1:
      set(587,get(341));
      set(588,get(342));
      set(589,get(343));
      set(590,get(344));
      set(591,get(345));
      set(592,get(346));
      set(593,get(347));
      set(594,get(348));
      break;
   case 2:
      set(587,get(353));
      set(588,get(354));
      set(589,get(355));
      set(590,get(356));
      set(591,get(357));
      set(592,get(358));
      set(593,get(359));
      set(594,get(360));
      break;
   case 3:
      set(587,get(365));
      set(588,get(366));
      set(589,get(367));
      set(590,get(368));
      set(591,get(369));
      set(592,get(370));
      set(593,get(371));
      set(594,get(372));
      break;
   case 4:
      set(587,get(377));
      set(588,get(378));
      set(589,get(379));
      set(590,get(380));
      set(591,get(381));
      set(592,get(382));
      set(593,get(383));
      set(594,get(384));
      break;
   case 5:
      set(587,get(389));
      set(588,get(390));
      set(589,get(391));
      set(590,get(392));
      set(591,get(393));
      set(592,get(394));
      set(593,get(395));
      set(594,get(396));
      break;
   case 6:
      set(587,get(401));
      set(588,get(402));
      set(589,get(403));
      set(590,get(404));
      set(591,get(405));
      set(592,get(406));
      set(593,get(407));
      set(594,get(408));
      break;
   case 7:
      set(587,get(413));
      set(588,get(414));
      set(589,get(415));
      set(590,get(416));
      set(591,get(417));
      set(592,get(418));
      set(593,get(419));
      set(594,get(420));
      break;
   case 8:
      set(587,get(425));
      set(588,get(426));
      set(589,get(427));
      set(590,get(428));
      set(591,get(429));
      set(592,get(430));
      set(593,get(431));
      set(594,get(432));
      break;
   case 9:
      set(587,get(584));
      set(588,get(559));
      set(589,get(565));
      set(590,get(571));
      set(591,get(586));
      set(592,get(550));
      set(593,0);
      set(594,0);
      break;
   case 10:
   case 12:
   case 13:
   case 14:
   case 15:
      set(587,0);
      set(588,0);
      set(589,0);
      set(590,0);
      set(591,0);
      set(592,0);
      set(593,0);
      set(594,0);
      break;
   case 11:
      set(587,1);
      set(588,1);
      set(589,1);
      set(590,1);
      set(591,1);
      set(592,1);
      set(593,1);
      set(594,1);
      break;
   }
   // mux (ALUCIN)
   uint32_t selector192 = 0b00;
   if (get(53)) selector192 |= 0b10;
   if (get(52)) selector192 |= 0b01;
   switch (selector192)
   {
   case 0:
      set(595,0);
      break;
   case 1:
      set(595,1);
      break;
   case 2:
      set(595,get(565));
      break;
   case 3:
      set(595,get(559));
      break;
   }
   // driver (ALUDRV)
   if (get(58))
   {
      set(603,get(464));
      set(602,get(463));
      set(601,get(462));
      set(600,get(461));
      set(599,get(460));
      set(598,get(459));
      set(597,get(458));
      set(596,get(457));
   }
   else
   {
      set(603,0);
      set(602,0);
      set(601,0);
      set(600,0);
      set(599,0);
      set(598,0);
      set(597,0);
      set(596,0);
   }
   // mux (NEXTADD)
   uint32_t selector194 = 0b000;
   if (get(41)) selector194 |= 0b100;
   if (get(40)) selector194 |= 0b010;
   if (get(39)) selector194 |= 0b001;
   switch (selector194)
   {
   case 0:
   case 6:
   case 7:
      set(604,0);
      set(605,0);
      set(606,0);
      set(607,0);
      set(608,0);
      set(609,0);
      set(610,0);
      set(611,0);
      break;
   case 1:
      set(604,1);
      set(605,0);
      set(606,0);
      set(607,0);
      set(608,0);
      set(609,0);
      set(610,0);
      set(611,0);
      break;
   case 2:
      set(604,0);
      set(605,1);
      set(606,0);
      set(607,0);
      set(608,0);
      set(609,0);
      set(610,0);
      set(611,0);
      break;
   case 3:
      set(604,1);
      set(605,1);
      set(606,1);
      set(607,1);
      set(608,1);
      set(609,1);
      set(610,1);
      set(611,1);
      break;
   case 4:
      set(604,0);
      set(605,1);
      set(606,1);
      set(607,1);
      set(608,1);
      set(609,1);
      set(610,1);
      set(611,1);
      break;
   case 5:
      set(604,get(167));
      set(605,get(168));
      set(606,get(169));
      set(607,get(170));
      set(608,get(171));
      set(609,get(172));
      set(610,get(173));
      set(611,get(174));
      break;
   }
   // adder (unnamed0195)
   uint32_t a195 = 0b00000000000000000;
   if (get(320)) a195 |= 0b01000000000000000;
   if (get(319)) a195 |= 0b00100000000000000;
   if (get(318)) a195 |= 0b00010000000000000;
   if (get(317)) a195 |= 0b00001000000000000;
   if (get(316)) a195 |= 0b00000100000000000;
   if (get(315)) a195 |= 0b00000010000000000;
   if (get(314)) a195 |= 0b00000001000000000;
   if (get(313)) a195 |= 0b00000000100000000;
   if (get(312)) a195 |= 0b00000000010000000;
   if (get(311)) a195 |= 0b00000000001000000;
   if (get(310)) a195 |= 0b00000000000100000;
   if (get(309)) a195 |= 0b00000000000010000;
   if (get(308)) a195 |= 0b00000000000001000;
   if (get(307)) a195 |= 0b00000000000000100;
   if (get(306)) a195 |= 0b00000000000000010;
   if (get(305)) a195 |= 0b00000000000000001;
   uint32_t b195 = 0b00000000000000000;
   if (get(611)) b195 |= 0b01000000000000000;
   if (get(611)) b195 |= 0b00100000000000000;
   if (get(611)) b195 |= 0b00010000000000000;
   if (get(611)) b195 |= 0b00001000000000000;
   if (get(611)) b195 |= 0b00000100000000000;
   if (get(611)) b195 |= 0b00000010000000000;
   if (get(611)) b195 |= 0b00000001000000000;
   if (get(611)) b195 |= 0b00000000100000000;
   if (get(611)) b195 |= 0b00000000010000000;
   if (get(610)) b195 |= 0b00000000001000000;
   if (get(609)) b195 |= 0b00000000000100000;
   if (get(608)) b195 |= 0b00000000000010000;
   if (get(607)) b195 |= 0b00000000000001000;
   if (get(606)) b195 |= 0b00000000000000100;
   if (get(605)) b195 |= 0b00000000000000010;
   if (get(604)) b195 |= 0b00000000000000001;
   uint32_t c195 = 0b0;
   auto sum195 = a195 + b195 + c195;
   set(628,(sum195 & 0b10000000000000000)?1:0);
   set(627,(sum195 & 0b01000000000000000)?1:0);
   set(626,(sum195 & 0b00100000000000000)?1:0);
   set(625,(sum195 & 0b00010000000000000)?1:0);
   set(624,(sum195 & 0b00001000000000000)?1:0);
   set(623,(sum195 & 0b00000100000000000)?1:0);
   set(622,(sum195 & 0b00000010000000000)?1:0);
   set(621,(sum195 & 0b00000001000000000)?1:0);
   set(620,(sum195 & 0b00000000100000000)?1:0);
   set(619,(sum195 & 0b00000000010000000)?1:0);
   set(618,(sum195 & 0b00000000001000000)?1:0);
   set(617,(sum195 & 0b00000000000100000)?1:0);
   set(616,(sum195 & 0b00000000000010000)?1:0);
   set(615,(sum195 & 0b00000000000001000)?1:0);
   set(614,(sum195 & 0b00000000000000100)?1:0);
   set(613,(sum195 & 0b00000000000000010)?1:0);
   set(612,(sum195 & 0b00000000000000001)?1:0);
   auto sign195 = 0b1000000000000000;
   auto overflow195 = (((a195&sign195)==(b195&sign195)) && ((a195&sign195)!=(sum195&sign195)))?1:0;
   set(629,overflow195);
   // mux (ADDROFF)
   uint32_t selector196 = 0b000;
   if (get(44)) selector196 |= 0b100;
   if (get(43)) selector196 |= 0b010;
   if (get(42)) selector196 |= 0b001;
   switch (selector196)
   {
   case 0:
   case 6:
   case 7:
      set(630,0);
      set(631,0);
      set(632,0);
      set(633,0);
      set(634,0);
      set(635,0);
      set(636,0);
      set(637,0);
      set(638,0);
      set(639,0);
      set(640,0);
      set(641,0);
      set(642,0);
      set(643,0);
      set(644,0);
      set(645,0);
      break;
   case 1:
      set(630,get(68));
      set(631,get(69));
      set(632,get(70));
      set(633,get(71));
      set(634,get(71));
      set(635,get(71));
      set(636,get(71));
      set(637,get(71));
      set(638,get(71));
      set(639,get(71));
      set(640,get(71));
      set(641,get(71));
      set(642,get(71));
      set(643,get(71));
      set(644,get(71));
      set(645,get(71));
      break;
   case 2:
      set(630,get(449));
      set(631,get(450));
      set(632,get(451));
      set(633,get(452));
      set(634,get(453));
      set(635,get(454));
      set(636,get(455));
      set(637,get(456));
      set(638,get(456));
      set(639,get(456));
      set(640,get(456));
      set(641,get(456));
      set(642,get(456));
      set(643,get(456));
      set(644,get(456));
      set(645,get(456));
      break;
   case 3:
      set(630,get(449));
      set(631,get(450));
      set(632,get(451));
      set(633,get(452));
      set(634,get(453));
      set(635,get(454));
      set(636,get(455));
      set(637,get(456));
      set(638,get(437));
      set(639,get(438));
      set(640,get(439));
      set(641,get(440));
      set(642,get(441));
      set(643,get(442));
      set(644,get(443));
      set(645,get(444));
      break;
   case 4:
      set(630,get(389));
      set(631,get(390));
      set(632,get(391));
      set(633,get(392));
      set(634,get(393));
      set(635,get(394));
      set(636,get(395));
      set(637,get(396));
      set(638,get(377));
      set(639,get(378));
      set(640,get(379));
      set(641,get(380));
      set(642,get(381));
      set(643,get(382));
      set(644,get(383));
      set(645,get(384));
      break;
   case 5:
      set(630,get(413));
      set(631,get(414));
      set(632,get(415));
      set(633,get(416));
      set(634,get(417));
      set(635,get(418));
      set(636,get(419));
      set(637,get(420));
      set(638,get(401));
      set(639,get(402));
      set(640,get(403));
      set(641,get(404));
      set(642,get(405));
      set(643,get(406));
      set(644,get(407));
      set(645,get(408));
      break;
   }
   // mux (BASEADDR)
   uint32_t selector197 = 0b000;
   if (get(38)) selector197 |= 0b100;
   if (get(37)) selector197 |= 0b010;
   if (get(36)) selector197 |= 0b001;
   switch (selector197)
   {
   case 0:
   case 6:
   case 7:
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
      set(659,0);
      set(660,0);
      set(661,0);
      break;
   case 1:
      set(646,get(341));
      set(647,get(342));
      set(648,get(343));
      set(649,get(344));
      set(650,get(345));
      set(651,get(346));
      set(652,get(347));
      set(653,get(348));
      set(654,get(327));
      set(655,get(328));
      set(656,get(329));
      set(657,get(330));
      set(658,get(331));
      set(659,get(332));
      set(660,get(333));
      set(661,get(334));
      break;
   case 2:
      set(646,get(365));
      set(647,get(366));
      set(648,get(367));
      set(649,get(368));
      set(650,get(369));
      set(651,get(370));
      set(652,get(371));
      set(653,get(372));
      set(654,get(353));
      set(655,get(354));
      set(656,get(355));
      set(657,get(356));
      set(658,get(357));
      set(659,get(358));
      set(660,get(359));
      set(661,get(360));
      break;
   case 3:
      set(646,get(389));
      set(647,get(390));
      set(648,get(391));
      set(649,get(392));
      set(650,get(393));
      set(651,get(394));
      set(652,get(395));
      set(653,get(396));
      set(654,get(377));
      set(655,get(378));
      set(656,get(379));
      set(657,get(380));
      set(658,get(381));
      set(659,get(382));
      set(660,get(383));
      set(661,get(384));
      break;
   case 4:
      set(646,get(413));
      set(647,get(414));
      set(648,get(415));
      set(649,get(416));
      set(650,get(417));
      set(651,get(418));
      set(652,get(419));
      set(653,get(420));
      set(654,get(401));
      set(655,get(402));
      set(656,get(403));
      set(657,get(404));
      set(658,get(405));
      set(659,get(406));
      set(660,get(407));
      set(661,get(408));
      break;
   case 5:
      set(646,get(449));
      set(647,get(450));
      set(648,get(451));
      set(649,get(452));
      set(650,get(453));
      set(651,get(454));
      set(652,get(455));
      set(653,get(456));
      set(654,get(437));
      set(655,get(438));
      set(656,get(439));
      set(657,get(440));
      set(658,get(441));
      set(659,get(442));
      set(660,get(443));
      set(661,get(444));
      break;
   }
   // adder (ADDADR)
   uint32_t a198 = 0b00000000000000000;
   if (get(661)) a198 |= 0b01000000000000000;
   if (get(660)) a198 |= 0b00100000000000000;
   if (get(659)) a198 |= 0b00010000000000000;
   if (get(658)) a198 |= 0b00001000000000000;
   if (get(657)) a198 |= 0b00000100000000000;
   if (get(656)) a198 |= 0b00000010000000000;
   if (get(655)) a198 |= 0b00000001000000000;
   if (get(654)) a198 |= 0b00000000100000000;
   if (get(653)) a198 |= 0b00000000010000000;
   if (get(652)) a198 |= 0b00000000001000000;
   if (get(651)) a198 |= 0b00000000000100000;
   if (get(650)) a198 |= 0b00000000000010000;
   if (get(649)) a198 |= 0b00000000000001000;
   if (get(648)) a198 |= 0b00000000000000100;
   if (get(647)) a198 |= 0b00000000000000010;
   if (get(646)) a198 |= 0b00000000000000001;
   uint32_t b198 = 0b00000000000000000;
   if (get(645)) b198 |= 0b01000000000000000;
   if (get(644)) b198 |= 0b00100000000000000;
   if (get(643)) b198 |= 0b00010000000000000;
   if (get(642)) b198 |= 0b00001000000000000;
   if (get(641)) b198 |= 0b00000100000000000;
   if (get(640)) b198 |= 0b00000010000000000;
   if (get(639)) b198 |= 0b00000001000000000;
   if (get(638)) b198 |= 0b00000000100000000;
   if (get(637)) b198 |= 0b00000000010000000;
   if (get(636)) b198 |= 0b00000000001000000;
   if (get(635)) b198 |= 0b00000000000100000;
   if (get(634)) b198 |= 0b00000000000010000;
   if (get(633)) b198 |= 0b00000000000001000;
   if (get(632)) b198 |= 0b00000000000000100;
   if (get(631)) b198 |= 0b00000000000000010;
   if (get(630)) b198 |= 0b00000000000000001;
   uint32_t c198 = 0b0;
   auto sum198 = a198 + b198 + c198;
   set(678,(sum198 & 0b10000000000000000)?1:0);
   set(677,(sum198 & 0b01000000000000000)?1:0);
   set(676,(sum198 & 0b00100000000000000)?1:0);
   set(675,(sum198 & 0b00010000000000000)?1:0);
   set(674,(sum198 & 0b00001000000000000)?1:0);
   set(673,(sum198 & 0b00000100000000000)?1:0);
   set(672,(sum198 & 0b00000010000000000)?1:0);
   set(671,(sum198 & 0b00000001000000000)?1:0);
   set(670,(sum198 & 0b00000000100000000)?1:0);
   set(669,(sum198 & 0b00000000010000000)?1:0);
   set(668,(sum198 & 0b00000000001000000)?1:0);
   set(667,(sum198 & 0b00000000000100000)?1:0);
   set(666,(sum198 & 0b00000000000010000)?1:0);
   set(665,(sum198 & 0b00000000000001000)?1:0);
   set(664,(sum198 & 0b00000000000000100)?1:0);
   set(663,(sum198 & 0b00000000000000010)?1:0);
   set(662,(sum198 & 0b00000000000000001)?1:0);
   auto sign198 = 0b1000000000000000;
   auto overflow198 = (((a198&sign198)==(b198&sign198)) && ((a198&sign198)!=(sum198&sign198)))?1:0;
   set(679,overflow198);
   // driver (ADDR)
   if (get(696))
   {
      set(695,get(677));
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
   }
   else
   {
      set(695,0);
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
   }
   // or (unnamed0200)
   set(696,(get(34)|get(35)));
   // memory (RAM)
   uint32_t address201 = 0b0000000000000000;
   if (get(695)) address201 |= 0b1000000000000000;
   if (get(694)) address201 |= 0b0100000000000000;
   if (get(693)) address201 |= 0b0010000000000000;
   if (get(692)) address201 |= 0b0001000000000000;
   if (get(691)) address201 |= 0b0000100000000000;
   if (get(690)) address201 |= 0b0000010000000000;
   if (get(689)) address201 |= 0b0000001000000000;
   if (get(688)) address201 |= 0b0000000100000000;
   if (get(687)) address201 |= 0b0000000010000000;
   if (get(686)) address201 |= 0b0000000001000000;
   if (get(685)) address201 |= 0b0000000000100000;
   if (get(684)) address201 |= 0b0000000000010000;
   if (get(683)) address201 |= 0b0000000000001000;
   if (get(682)) address201 |= 0b0000000000000100;
   if (get(681)) address201 |= 0b0000000000000010;
   if (get(680)) address201 |= 0b0000000000000001;
   address201 *= 1;
   uint64_t word201 = 0;
   if (((1-get(706))&get(705)))
   {
      set(704,mem201[address201] & 0b10000000);
      set(703,mem201[address201] & 0b01000000);
      set(702,mem201[address201] & 0b00100000);
      set(701,mem201[address201] & 0b00010000);
      set(700,mem201[address201] & 0b00001000);
      set(699,mem201[address201] & 0b00000100);
      set(698,mem201[address201] & 0b00000010);
      set(697,mem201[address201++] & 0b00000001);
   }
   else
   {
      set(704,0);
      set(703,0);
      set(702,0);
      set(701,0);
      set(700,0);
      set(699,0);
      set(698,0);
      set(697,0);
   }
   if ((1-get(705)))
   {
      uint8_t word;
      word = 0;
      if (get(174)) word |= 0b10000000;
      if (get(173)) word |= 0b01000000;
      if (get(172)) word |= 0b00100000;
      if (get(171)) word |= 0b00010000;
      if (get(170)) word |= 0b00001000;
      if (get(169)) word |= 0b00000100;
      if (get(168)) word |= 0b00000010;
      if (get(167)) word |= 0b00000001;
      mem201[address201++] = word;
   }
   // not (unnamed0202)
   set(705,(1-get(35)));
   // not (unnamed0203)
   set(706,(1-get(34)));
   if (isrising(3))
   {
      // reset (RESET)
      static int countdown1 = 5;
      if (countdown1 > 0)
         countdown1--;
      set(4, countdown1 == 0);
   }
   if (isrising(121))
   {
      // clockedlatch (unnamed0015)
      set(103,get(133));
      set(102,get(132));
      set(101,get(131));
      set(100,get(130));
      set(99,get(129));
      set(98,get(128));
      set(97,get(127));
      set(96,get(126));
      set(95,get(125));
      set(94,get(124));
      // clockedlatch (CYCLES)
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
      set(191,get(225));
   }
   if (isrising(326))
   {
      // clockedlatch (PCH)
      set(334,get(248));
      set(333,get(247));
      set(332,get(246));
      set(331,get(245));
      set(330,get(244));
      set(329,get(243));
      set(328,get(242));
      set(327,get(241));
   }
   if (isrising(340))
   {
      // clockedlatch (PCL)
      set(348,get(256));
      set(347,get(255));
      set(346,get(254));
      set(345,get(253));
      set(344,get(252));
      set(343,get(251));
      set(342,get(250));
      set(341,get(249));
   }
   if (isrising(352))
   {
      // clockedlatch (SPH)
      set(360,get(264));
      set(359,get(263));
      set(358,get(262));
      set(357,get(261));
      set(356,get(260));
      set(355,get(259));
      set(354,get(258));
      set(353,get(257));
   }
   if (isrising(364))
   {
      // clockedlatch (SPL)
      set(372,get(272));
      set(371,get(271));
      set(370,get(270));
      set(369,get(269));
      set(368,get(268));
      set(367,get(267));
      set(366,get(266));
      set(365,get(265));
   }
   if (isrising(376))
   {
      // clockedlatch (XH)
      set(384,get(280));
      set(383,get(279));
      set(382,get(278));
      set(381,get(277));
      set(380,get(276));
      set(379,get(275));
      set(378,get(274));
      set(377,get(273));
   }
   if (isrising(388))
   {
      // clockedlatch (XL)
      set(396,get(288));
      set(395,get(287));
      set(394,get(286));
      set(393,get(285));
      set(392,get(284));
      set(391,get(283));
      set(390,get(282));
      set(389,get(281));
   }
   if (isrising(400))
   {
      // clockedlatch (YH)
      set(408,get(280));
      set(407,get(279));
      set(406,get(278));
      set(405,get(277));
      set(404,get(276));
      set(403,get(275));
      set(402,get(274));
      set(401,get(273));
   }
   if (isrising(412))
   {
      // clockedlatch (YL)
      set(420,get(288));
      set(419,get(287));
      set(418,get(286));
      set(417,get(285));
      set(416,get(284));
      set(415,get(283));
      set(414,get(282));
      set(413,get(281));
   }
   if (isrising(424))
   {
      // clockedlatch (A)
      set(432,get(304));
      set(431,get(303));
      set(430,get(302));
      set(429,get(301));
      set(428,get(300));
      set(427,get(299));
      set(426,get(298));
      set(425,get(297));
   }
   if (isrising(436))
   {
      // clockedlatch (TH)
      set(444,get(296));
      set(443,get(295));
      set(442,get(294));
      set(441,get(293));
      set(440,get(292));
      set(439,get(291));
      set(438,get(290));
      set(437,get(289));
   }
   if (isrising(448))
   {
      // clockedlatch (TL)
      set(456,get(304));
      set(455,get(303));
      set(454,get(302));
      set(453,get(301));
      set(452,get(300));
      set(451,get(299));
      set(450,get(298));
      set(449,get(297));
   }
   if (isrising(549))
   {
      // dff (E)
      set(550,get(545));
      set(551,(1-get(545)));
   }
   if (isrising(558))
   {
      // dff (N)
      set(559,get(552));
      set(560,(1-get(552)));
   }
   if (isrising(564))
   {
      // dff (C)
      set(565,get(553));
      set(566,(1-get(553)));
   }
   if (isrising(570))
   {
      // dff (V)
      set(571,get(554));
      set(572,(1-get(554)));
   }
   if (isrising(583))
   {
      // dff (Z)
      set(584,get(579));
      set(585,(1-get(579)));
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
      0x40,0x00,0x44,0x00,0x48,0x00,0x4C,0x00,0x50,0x00,0x53,0x00,0x10,0x00,0x10,0x00,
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
      0x57,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,
      0x5B,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x5F,0x00,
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
      0x63,0x00,0x10,0x00,0x64,0x00,0x10,0x00,0x65,0x00,0x10,0x00,0x67,0x00,0x68,0x00,
      0x66,0x00,0x69,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x6A,0x00,0x6E,0x00,
      0x71,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x74,0x00,0x10,0x00,0x10,0x00,
      0x79,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,0x10,0x00,
      0x7E,0x00,0x81,0x00,0x10,0x00,0x10,0x00,0x84,0x00,0x87,0x00,0x10,0x00,0x10,0x00,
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
      0x04,0x00,0x60,0x3C,0x13,0x00,0x01,0x6A,0x00,0x00,0x60,0x3C,0x03,0x00,0x01,0x6A,
      0x00,0x00,0x60,0x3C,0x01,0x00,0x01,0x6A,0x00,0x00,0x08,0x28,0x00,0x00,0x09,0x01,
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
      0x25,0x00,0xC8,0x00,0x00,0x00,0x11,0x04,0x15,0x00,0x00,0x1C
   };
   memcpy(mem14 + 575, delta14_575, 28);
   static const uint8_t delta14_607[] = {
      0x25,0x00,0x10,0x18,0x00,0x00,0x00,0x80,0x25,0x00,0x20,0x18,0x00,0x00,0x00,0x80,
      0x25,0x00,0xC8,0x00,0x00,0x00,0x11,0x05,0x15,0x00,0x00,0x1C
   };
   memcpy(mem14 + 607, delta14_607, 28);
   static const uint8_t delta14_639[] = {
      0x25,0x00,0x20,0x18,0x00,0x00,0x00,0x80,0x25,0x00,0xC8,0x00,0x00,0x00,0x11,0x02,
      0x05,0x00,0x00,0x1C
   };
   memcpy(mem14 + 639, delta14_639, 20);
   static const uint8_t delta14_663[] = {
      0x25,0x00,0x10,0x18,0x00,0x00,0x00,0x80,0x25,0x00,0x20,0x18,0x00,0x00,0x00,0x80,
      0x25,0x00,0xC8,0x00,0x00,0x00,0x11,0x00,0x15,0x00,0x00,0x1C
   };
   memcpy(mem14 + 663, delta14_663, 28);
   static const uint8_t delta14_695[] = {
      0x25,0x00,0x10,0x18,0x00,0x00,0x00,0x80,0x25,0x00,0x20,0x18,0x00,0x00,0x00,0x80,
      0x25,0x00,0x01,0x80,0x00,0x00,0x02,0x03,0x0C,0x00,0x80,0x1C,0x02,0x00,0x00,0x00,
      0x25,0x00,0x10,0x18,0x00,0x00,0x00,0x80,0x25,0x00,0x20,0x18,0x00,0x00,0x00,0x80,
      0x25,0x00,0x06,0x00,0x00,0x00,0x02,0x03,0x10,0x00,0x80,0x1C,0x03,0x00,0x00,0x00,
      0x25,0x00,0x30
   };
   memcpy(mem14 + 695, delta14_695, 67);
   static const uint8_t delta14_767[] = {
      0x10,0x00,0x06
   };
   memcpy(mem14 + 767, delta14_767, 3);
   static const uint8_t delta14_775[] = {
      0x0C,0x00,0x01,0x80
   };
   memcpy(mem14 + 775, delta14_775, 4);
   static const uint8_t delta14_783[] = {
      0x14,0x00,0x00,0x1C
   };
   memcpy(mem14 + 783, delta14_783, 4);
   static const uint8_t delta14_791[] = {
      0x25,0x01,0xC8,0x1C,0x00,0x10,0x89,0x00,0x25,0x01,0xC8,0x1C,0x00,0x10,0x99,0x00,
      0x25,0x01,0xC8,0x1C,0x00,0x10,0x9D,0x00,0x25,0x04,0x00,0x1C,0x00,0x40,0x00,0x00,
      0x25,0x01,0x00,0x1C,0x00,0x16,0x80,0x00,0x25,0x01,0x00,0x1C,0x00,0x14,0x80,0x00,
      0x25,0x04,0x00,0x1C
   };
   memcpy(mem14 + 791, delta14_791, 52);
   static const uint8_t delta14_847[] = {
      0x25,0x00,0x00,0x68,0x00,0x00,0x00,0x08,0x29,0x00,0x00,0x70,0x00,0x00,0x00,0x08,
      0x29,0x07,0xC0,0x60,0x01,0xA0,0x00,0x00,0x29,0x00,0x00,0x1C
   };
   memcpy(mem14 + 847, delta14_847, 28);
   static const uint8_t delta14_879[] = {
      0x25,0x00,0x00,0x68,0x00,0x00,0x00,0x08,0x29,0x00,0x00,0x70,0x00,0x00,0x00,0x08,
      0x29,0x00,0x00,0x1C
   };
   memcpy(mem14 + 879, delta14_879, 20);
   static const uint8_t delta14_903[] = {
      0x25,0x00,0x30,0x08,0x00,0x00,0x00,0x08,0x25,0x00,0x30,0x10,0x00,0x00,0x00,0x08,
      0x35,0x00,0x00,0x1C
   };
   memcpy(mem14 + 903, delta14_903, 20);
   static const uint8_t delta14_927[] = {
      0x25,0x00,0x10,0x18,0x00,0x00,0x00,0x80,0x25,0x00,0x20,0x18,0x00,0x00,0x00,0x80,
      0x25,0x00,0x00,0x08,0x00,0x00,0x00,0x08,0x35,0x00,0x00,0x10,0x00,0x00,0x00,0x08,
      0x35,0x00,0x00,0x1C
   };
   memcpy(mem14 + 927, delta14_927, 36);
   static const uint8_t delta14_967[] = {
      0x25,0x00,0x10,0x18,0x00,0x00,0x00,0x80,0x25,0x00,0x20,0x18,0x00,0x00,0x00,0x80,
      0x25,0x00,0x00,0x60,0x3C,0x03,0x00,0x01,0x6A,0x00,0x00,0x60,0x3C,0x01,0x00,0x01,
      0x6A,0x00,0x00,0x1C
   };
   memcpy(mem14 + 967, delta14_967, 36);
   static const uint8_t delta14_1007[] = {
      0x35,0x00,0x20,0x18,0x48,0x00,0x00,0x80,0x25,0x00,0x00,0x1C
   };
   memcpy(mem14 + 1007, delta14_1007, 12);
   static const uint8_t delta14_1023[] = {
      0x25,0x00,0x00,0x1C,0x00,0x00,0x02,0x02,0x25,0x00,0x20,0x18,0x88,0x00,0x00,0x80,
      0x25,0x00,0x00,0x1C
   };
   memcpy(mem14 + 1023, delta14_1023, 20);
   static const uint8_t delta14_1047[] = {
      0x25,0x00,0x00,0x1C,0x00,0x00,0x02,0x02,0x25,0x00,0x20,0x19,0x48,0x00,0x00,0x80,
      0x25,0x00,0x00,0x1C
   };
   memcpy(mem14 + 1047, delta14_1047, 20);
   static const uint8_t delta14_1071[] = {
      0x25,0x00,0x00,0x1C,0x00,0x00,0x02,0x02,0x25,0x00,0x20,0x19,0x88,0x00,0x00,0x80,
      0x25,0x00,0x00,0x1C
   };
   memcpy(mem14 + 1071, delta14_1071, 20);
   static const uint8_t delta14_1095[] = {
      0x25,0x00,0x00,0x1C,0x00,0x00,0x02,0x02,0x25
   };
   memcpy(mem14 + 1095, delta14_1095, 9);
   // memory (RAM) init
   static const uint8_t delta201_4096[] = {
      0x05,0x08,0x00,0x14,0xFB,0xD8,0xF0,0x02,0x01,0x01,0x01,0x02
   };
   memcpy(mem201 + 4096, delta201_4096, 12);
   static const uint8_t delta201_4352[] = {
      0x01,0x55,0xDE
   };
   memcpy(mem201 + 4352, delta201_4352, 3);
   mem201[4610] = 0xDE;
   static const uint8_t delta201_65530[] = {
      0x12,0x00,0x11,0x00,0x10
   };
   memcpy(mem201 + 65530, delta201_65530, 5);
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
   return get(122);
}

int ds_get_load()
{
   return get(76);
}

int ds_get_reset()
{
   return get(120);
}

uint32_t ds_get_A()
{
   uint32_t v = 0b00000000;
   if (get(432)) v |= 0b10000000;
   if (get(431)) v |= 0b01000000;
   if (get(430)) v |= 0b00100000;
   if (get(429)) v |= 0b00010000;
   if (get(428)) v |= 0b00001000;
   if (get(427)) v |= 0b00000100;
   if (get(426)) v |= 0b00000010;
   if (get(425)) v |= 0b00000001;
   return v;
}

uint32_t ds_get_PC()
{
   uint32_t v = 0b0000000000000000;
   if (get(334)) v |= 0b1000000000000000;
   if (get(333)) v |= 0b0100000000000000;
   if (get(332)) v |= 0b0010000000000000;
   if (get(331)) v |= 0b0001000000000000;
   if (get(330)) v |= 0b0000100000000000;
   if (get(329)) v |= 0b0000010000000000;
   if (get(328)) v |= 0b0000001000000000;
   if (get(327)) v |= 0b0000000100000000;
   if (get(348)) v |= 0b0000000010000000;
   if (get(347)) v |= 0b0000000001000000;
   if (get(346)) v |= 0b0000000000100000;
   if (get(345)) v |= 0b0000000000010000;
   if (get(344)) v |= 0b0000000000001000;
   if (get(343)) v |= 0b0000000000000100;
   if (get(342)) v |= 0b0000000000000010;
   if (get(341)) v |= 0b0000000000000001;
   return v;
}

uint32_t ds_get_SP()
{
   uint32_t v = 0b0000000000000000;
   if (get(360)) v |= 0b1000000000000000;
   if (get(359)) v |= 0b0100000000000000;
   if (get(358)) v |= 0b0010000000000000;
   if (get(357)) v |= 0b0001000000000000;
   if (get(356)) v |= 0b0000100000000000;
   if (get(355)) v |= 0b0000010000000000;
   if (get(354)) v |= 0b0000001000000000;
   if (get(353)) v |= 0b0000000100000000;
   if (get(372)) v |= 0b0000000010000000;
   if (get(371)) v |= 0b0000000001000000;
   if (get(370)) v |= 0b0000000000100000;
   if (get(369)) v |= 0b0000000000010000;
   if (get(368)) v |= 0b0000000000001000;
   if (get(367)) v |= 0b0000000000000100;
   if (get(366)) v |= 0b0000000000000010;
   if (get(365)) v |= 0b0000000000000001;
   return v;
}

uint32_t ds_get_T()
{
   uint32_t v = 0b0000000000000000;
   if (get(444)) v |= 0b1000000000000000;
   if (get(443)) v |= 0b0100000000000000;
   if (get(442)) v |= 0b0010000000000000;
   if (get(441)) v |= 0b0001000000000000;
   if (get(440)) v |= 0b0000100000000000;
   if (get(439)) v |= 0b0000010000000000;
   if (get(438)) v |= 0b0000001000000000;
   if (get(437)) v |= 0b0000000100000000;
   if (get(456)) v |= 0b0000000010000000;
   if (get(455)) v |= 0b0000000001000000;
   if (get(454)) v |= 0b0000000000100000;
   if (get(453)) v |= 0b0000000000010000;
   if (get(452)) v |= 0b0000000000001000;
   if (get(451)) v |= 0b0000000000000100;
   if (get(450)) v |= 0b0000000000000010;
   if (get(449)) v |= 0b0000000000000001;
   return v;
}

uint32_t ds_get_X()
{
   uint32_t v = 0b0000000000000000;
   if (get(408)) v |= 0b1000000000000000;
   if (get(407)) v |= 0b0100000000000000;
   if (get(406)) v |= 0b0010000000000000;
   if (get(405)) v |= 0b0001000000000000;
   if (get(404)) v |= 0b0000100000000000;
   if (get(403)) v |= 0b0000010000000000;
   if (get(402)) v |= 0b0000001000000000;
   if (get(401)) v |= 0b0000000100000000;
   if (get(420)) v |= 0b0000000010000000;
   if (get(419)) v |= 0b0000000001000000;
   if (get(418)) v |= 0b0000000000100000;
   if (get(417)) v |= 0b0000000000010000;
   if (get(416)) v |= 0b0000000000001000;
   if (get(415)) v |= 0b0000000000000100;
   if (get(414)) v |= 0b0000000000000010;
   if (get(413)) v |= 0b0000000000000001;
   return v;
}

uint32_t ds_get_Y()
{
   uint32_t v = 0b0000000000000000;
   if (get(384)) v |= 0b1000000000000000;
   if (get(383)) v |= 0b0100000000000000;
   if (get(382)) v |= 0b0010000000000000;
   if (get(381)) v |= 0b0001000000000000;
   if (get(380)) v |= 0b0000100000000000;
   if (get(379)) v |= 0b0000010000000000;
   if (get(378)) v |= 0b0000001000000000;
   if (get(377)) v |= 0b0000000100000000;
   if (get(396)) v |= 0b0000000010000000;
   if (get(395)) v |= 0b0000000001000000;
   if (get(394)) v |= 0b0000000000100000;
   if (get(393)) v |= 0b0000000000010000;
   if (get(392)) v |= 0b0000000000001000;
   if (get(391)) v |= 0b0000000000000100;
   if (get(390)) v |= 0b0000000000000010;
   if (get(389)) v |= 0b0000000000000001;
   return v;
}

uint32_t ds_get_busaddr()
{
   uint32_t v = 0b0000000000000000;
   if (get(695)) v |= 0b1000000000000000;
   if (get(694)) v |= 0b0100000000000000;
   if (get(693)) v |= 0b0010000000000000;
   if (get(692)) v |= 0b0001000000000000;
   if (get(691)) v |= 0b0000100000000000;
   if (get(690)) v |= 0b0000010000000000;
   if (get(689)) v |= 0b0000001000000000;
   if (get(688)) v |= 0b0000000100000000;
   if (get(687)) v |= 0b0000000010000000;
   if (get(686)) v |= 0b0000000001000000;
   if (get(685)) v |= 0b0000000000100000;
   if (get(684)) v |= 0b0000000000010000;
   if (get(683)) v |= 0b0000000000001000;
   if (get(682)) v |= 0b0000000000000100;
   if (get(681)) v |= 0b0000000000000010;
   if (get(680)) v |= 0b0000000000000001;
   return v;
}

uint32_t ds_get_busdata()
{
   uint32_t v = 0b00000000;
   if (get(174)) v |= 0b10000000;
   if (get(173)) v |= 0b01000000;
   if (get(172)) v |= 0b00100000;
   if (get(171)) v |= 0b00010000;
   if (get(170)) v |= 0b00001000;
   if (get(169)) v |= 0b00000100;
   if (get(168)) v |= 0b00000010;
   if (get(167)) v |= 0b00000001;
   return v;
}

uint32_t ds_get_cycles()
{
   uint32_t v = 0b0000000000000000;
   if (get(206)) v |= 0b1000000000000000;
   if (get(205)) v |= 0b0100000000000000;
   if (get(204)) v |= 0b0010000000000000;
   if (get(203)) v |= 0b0001000000000000;
   if (get(202)) v |= 0b0000100000000000;
   if (get(201)) v |= 0b0000010000000000;
   if (get(200)) v |= 0b0000001000000000;
   if (get(199)) v |= 0b0000000100000000;
   if (get(198)) v |= 0b0000000010000000;
   if (get(197)) v |= 0b0000000001000000;
   if (get(196)) v |= 0b0000000000100000;
   if (get(195)) v |= 0b0000000000010000;
   if (get(194)) v |= 0b0000000000001000;
   if (get(193)) v |= 0b0000000000000100;
   if (get(192)) v |= 0b0000000000000010;
   if (get(191)) v |= 0b0000000000000001;
   return v;
}

uint32_t ds_get_flags()
{
   uint32_t v = 0b00000000;
   if (get(550)) v |= 0b00100000;
   if (get(586)) v |= 0b00010000;
   if (get(571)) v |= 0b00001000;
   if (get(565)) v |= 0b00000100;
   if (get(559)) v |= 0b00000010;
   if (get(584)) v |= 0b00000001;
   return v;
}

uint64_t ds_get_ucode()
{
   uint64_t v = 0b000000000000000000000000000000000000000000000000000000000000;
   if (get(93)) v |= 0b100000000000000000000000000000000000000000000000000000000000;
   if (get(92)) v |= 0b010000000000000000000000000000000000000000000000000000000000;
   if (get(91)) v |= 0b001000000000000000000000000000000000000000000000000000000000;
   if (get(90)) v |= 0b000100000000000000000000000000000000000000000000000000000000;
   if (get(89)) v |= 0b000010000000000000000000000000000000000000000000000000000000;
   if (get(88)) v |= 0b000001000000000000000000000000000000000000000000000000000000;
   if (get(87)) v |= 0b000000100000000000000000000000000000000000000000000000000000;
   if (get(86)) v |= 0b000000010000000000000000000000000000000000000000000000000000;
   if (get(85)) v |= 0b000000001000000000000000000000000000000000000000000000000000;
   if (get(84)) v |= 0b000000000100000000000000000000000000000000000000000000000000;
   if (get(83)) v |= 0b000000000010000000000000000000000000000000000000000000000000;
   if (get(82)) v |= 0b000000000001000000000000000000000000000000000000000000000000;
   if (get(81)) v |= 0b000000000000100000000000000000000000000000000000000000000000;
   if (get(80)) v |= 0b000000000000010000000000000000000000000000000000000000000000;
   if (get(79)) v |= 0b000000000000001000000000000000000000000000000000000000000000;
   if (get(78)) v |= 0b000000000000000100000000000000000000000000000000000000000000;
   if (get(77)) v |= 0b000000000000000010000000000000000000000000000000000000000000;
   if (get(76)) v |= 0b000000000000000001000000000000000000000000000000000000000000;
   if (get(75)) v |= 0b000000000000000000100000000000000000000000000000000000000000;
   if (get(74)) v |= 0b000000000000000000010000000000000000000000000000000000000000;
   if (get(73)) v |= 0b000000000000000000001000000000000000000000000000000000000000;
   if (get(72)) v |= 0b000000000000000000000100000000000000000000000000000000000000;
   if (get(71)) v |= 0b000000000000000000000010000000000000000000000000000000000000;
   if (get(70)) v |= 0b000000000000000000000001000000000000000000000000000000000000;
   if (get(69)) v |= 0b000000000000000000000000100000000000000000000000000000000000;
   if (get(68)) v |= 0b000000000000000000000000010000000000000000000000000000000000;
   if (get(67)) v |= 0b000000000000000000000000001000000000000000000000000000000000;
   if (get(66)) v |= 0b000000000000000000000000000100000000000000000000000000000000;
   if (get(65)) v |= 0b000000000000000000000000000010000000000000000000000000000000;
   if (get(64)) v |= 0b000000000000000000000000000001000000000000000000000000000000;
   if (get(63)) v |= 0b000000000000000000000000000000100000000000000000000000000000;
   if (get(62)) v |= 0b000000000000000000000000000000010000000000000000000000000000;
   if (get(61)) v |= 0b000000000000000000000000000000001000000000000000000000000000;
   if (get(60)) v |= 0b000000000000000000000000000000000100000000000000000000000000;
   if (get(59)) v |= 0b000000000000000000000000000000000010000000000000000000000000;
   if (get(58)) v |= 0b000000000000000000000000000000000001000000000000000000000000;
   if (get(57)) v |= 0b000000000000000000000000000000000000100000000000000000000000;
   if (get(56)) v |= 0b000000000000000000000000000000000000010000000000000000000000;
   if (get(55)) v |= 0b000000000000000000000000000000000000001000000000000000000000;
   if (get(54)) v |= 0b000000000000000000000000000000000000000100000000000000000000;
   if (get(53)) v |= 0b000000000000000000000000000000000000000010000000000000000000;
   if (get(52)) v |= 0b000000000000000000000000000000000000000001000000000000000000;
   if (get(51)) v |= 0b000000000000000000000000000000000000000000100000000000000000;
   if (get(50)) v |= 0b000000000000000000000000000000000000000000010000000000000000;
   if (get(49)) v |= 0b000000000000000000000000000000000000000000001000000000000000;
   if (get(48)) v |= 0b000000000000000000000000000000000000000000000100000000000000;
   if (get(47)) v |= 0b000000000000000000000000000000000000000000000010000000000000;
   if (get(46)) v |= 0b000000000000000000000000000000000000000000000001000000000000;
   if (get(45)) v |= 0b000000000000000000000000000000000000000000000000100000000000;
   if (get(44)) v |= 0b000000000000000000000000000000000000000000000000010000000000;
   if (get(43)) v |= 0b000000000000000000000000000000000000000000000000001000000000;
   if (get(42)) v |= 0b000000000000000000000000000000000000000000000000000100000000;
   if (get(41)) v |= 0b000000000000000000000000000000000000000000000000000010000000;
   if (get(40)) v |= 0b000000000000000000000000000000000000000000000000000001000000;
   if (get(39)) v |= 0b000000000000000000000000000000000000000000000000000000100000;
   if (get(38)) v |= 0b000000000000000000000000000000000000000000000000000000010000;
   if (get(37)) v |= 0b000000000000000000000000000000000000000000000000000000001000;
   if (get(36)) v |= 0b000000000000000000000000000000000000000000000000000000000100;
   if (get(35)) v |= 0b000000000000000000000000000000000000000000000000000000000010;
   if (get(34)) v |= 0b000000000000000000000000000000000000000000000000000000000001;
   return v;
}

uint32_t ds_get_ucodeaddr()
{
   uint32_t v = 0b0000000000;
   if (get(103)) v |= 0b1000000000;
   if (get(102)) v |= 0b0100000000;
   if (get(101)) v |= 0b0010000000;
   if (get(100)) v |= 0b0001000000;
   if (get(99)) v |= 0b0000100000;
   if (get(98)) v |= 0b0000010000;
   if (get(97)) v |= 0b0000001000;
   if (get(96)) v |= 0b0000000100;
   if (get(95)) v |= 0b0000000010;
   if (get(94)) v |= 0b0000000001;
   return v;
}

uint32_t ds_get_ucodenext()
{
   uint32_t v = 0b0000000000;
   if (get(133)) v |= 0b1000000000;
   if (get(132)) v |= 0b0100000000;
   if (get(131)) v |= 0b0010000000;
   if (get(130)) v |= 0b0001000000;
   if (get(129)) v |= 0b0000100000;
   if (get(128)) v |= 0b0000010000;
   if (get(127)) v |= 0b0000001000;
   if (get(126)) v |= 0b0000000100;
   if (get(125)) v |= 0b0000000010;
   if (get(124)) v |= 0b0000000001;
   return v;
}

void ds_set_irq(int v)
{
   set(wiresnow, 5, v);
}

