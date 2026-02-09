
#include <cstdint>
#include <cstring>

uint8_t wires1[368];
uint8_t wires2[368];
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
static void(*mem14interceptor)(uint32_t address, uint16_t data);
static uint8_t mem15[8192];
static void(*mem15interceptor)(uint32_t address, uint64_t data);
static uint8_t mem213[65536];
static void(*mem213interceptor)(uint32_t address, uint8_t data);

static void ds_step()
{
   // mux (unnamed0008)
   uint32_t selector8 = 0b0000;
   if (get(78)) selector8 |= 0b1000;
   if (get(77)) selector8 |= 0b0100;
   if (get(76)) selector8 |= 0b0010;
   if (get(75)) selector8 |= 0b0001;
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
      set(19,get(613));
      break;
   case 2:
      set(19,get(20));
      break;
   case 3:
      set(19,get(584));
      break;
   case 4:
      set(19,get(21));
      break;
   case 5:
      set(19,get(590));
      break;
   case 6:
      set(19,get(22));
      break;
   case 7:
      set(19,get(596));
      break;
   case 8:
      set(19,get(23));
      break;
   case 9:
      set(19,get(615));
      break;
   case 10:
      set(19,get(24));
      break;
   }
   // not (unnamed0009)
   set(20,(1-get(613)));
   // not (unnamed0010)
   set(21,(1-get(584)));
   // not (unnamed0011)
   set(22,(1-get(590)));
   // not (unnamed0012)
   set(23,(1-get(596)));
   // not (unnamed0013)
   set(24,(1-get(615)));
   // memory (UCODEADDRSTORE)
   uint32_t address14 = 0b00000000;
   if (get(178)) address14 |= 0b10000000;
   if (get(177)) address14 |= 0b01000000;
   if (get(176)) address14 |= 0b00100000;
   if (get(175)) address14 |= 0b00010000;
   if (get(174)) address14 |= 0b00001000;
   if (get(173)) address14 |= 0b00000100;
   if (get(172)) address14 |= 0b00000010;
   if (get(171)) address14 |= 0b00000001;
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
      set(128,0);
      set(129,0);
      set(130,0);
      set(131,0);
      set(132,0);
      set(133,0);
      set(134,0);
      set(135,0);
      set(136,0);
      set(137,0);
      break;
   }
   // mux (JMPMUX)
   uint32_t selector24 = 0b0;
   if (get(19)) selector24 |= 0b1;
   switch (selector24)
   {
   case 0:
      set(138,1);
      set(139,0);
      set(140,0);
      set(141,0);
      break;
   case 1:
      set(138,get(71));
      set(139,get(72));
      set(140,get(73));
      set(141,get(74));
      break;
   }
   // not (unnamed0025)
   set(142,(1-get(5)));
   // and (unnamed0026)
   set(143,(get(575)&get(142)));
   // and (unnamed0027)
   set(144,(get(143)&get(79)));
   // not (unnamed0028)
   set(145,(1-get(4)));
   // or (unnamed0029)
   set(146,(get(145)|get(144)));
   // not (unnamed0030)
   set(147,(1-get(146)));
   // and (unnamed0031)
   set(148,(get(79)&get(147)));
   // mux (HWVECTORMUX)
   uint32_t selector32 = 0b0;
   if (get(4)) selector32 |= 0b1;
   switch (selector32)
   {
   case 0:
      set(149,0);
      set(150,0);
      set(151,0);
      set(152,0);
      set(153,0);
      set(154,0);
      set(155,0);
      set(156,0);
      set(157,0);
      set(158,0);
      break;
   case 1:
      set(149,0);
      set(150,0);
      set(151,0);
      set(152,1);
      set(153,0);
      set(154,0);
      set(155,0);
      set(156,0);
      set(157,0);
      set(158,0);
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
   set(171,(get(726)|get(625)));
   set(172,(get(727)|get(626)));
   set(173,(get(728)|get(627)));
   set(174,(get(729)|get(628)));
   set(175,(get(730)|get(629)));
   set(176,(get(731)|get(630)));
   set(177,(get(732)|get(631)));
   set(178,(get(733)|get(632)));
   // not (unnamed0036)
   set(195,(1-get(3)));
   // and (unnamed0037)
   set(196,(get(36)&get(195)));
   // adder (CYCLEADD)
   uint32_t a39 = 0b00000000000000000;
   if (get(212)) a39 |= 0b01000000000000000;
   if (get(211)) a39 |= 0b00100000000000000;
   if (get(210)) a39 |= 0b00010000000000000;
   if (get(209)) a39 |= 0b00001000000000000;
   if (get(208)) a39 |= 0b00000100000000000;
   if (get(207)) a39 |= 0b00000010000000000;
   if (get(206)) a39 |= 0b00000001000000000;
   if (get(205)) a39 |= 0b00000000100000000;
   if (get(204)) a39 |= 0b00000000010000000;
   if (get(203)) a39 |= 0b00000000001000000;
   if (get(202)) a39 |= 0b00000000000100000;
   if (get(201)) a39 |= 0b00000000000010000;
   if (get(200)) a39 |= 0b00000000000001000;
   if (get(199)) a39 |= 0b00000000000000100;
   if (get(198)) a39 |= 0b00000000000000010;
   if (get(197)) a39 |= 0b00000000000000001;
   uint32_t b39 = 0b00000000000000001;
   uint32_t c39 = 0b0;
   auto sum39 = a39 + b39 + c39;
   set(229,(sum39 & 0b10000000000000000)?1:0);
   set(228,(sum39 & 0b01000000000000000)?1:0);
   set(227,(sum39 & 0b00100000000000000)?1:0);
   set(226,(sum39 & 0b00010000000000000)?1:0);
   set(225,(sum39 & 0b00001000000000000)?1:0);
   set(224,(sum39 & 0b00000100000000000)?1:0);
   set(223,(sum39 & 0b00000010000000000)?1:0);
   set(222,(sum39 & 0b00000001000000000)?1:0);
   set(221,(sum39 & 0b00000000100000000)?1:0);
   set(220,(sum39 & 0b00000000010000000)?1:0);
   set(219,(sum39 & 0b00000000001000000)?1:0);
   set(218,(sum39 & 0b00000000000100000)?1:0);
   set(217,(sum39 & 0b00000000000010000)?1:0);
   set(216,(sum39 & 0b00000000000001000)?1:0);
   set(215,(sum39 & 0b00000000000000100)?1:0);
   set(214,(sum39 & 0b00000000000000010)?1:0);
   set(213,(sum39 & 0b00000000000000001)?1:0);
   auto sign39 = 0b1000000000000000;
   auto overflow39 = (((a39&sign39)==(b39&sign39)) && ((a39&sign39)!=(sum39&sign39)))?1:0;
   set(230,overflow39);
   // mux (CYCLEMUX)
   uint32_t selector40 = 0b0;
   if (get(4)) selector40 |= 0b1;
   switch (selector40)
   {
   case 0:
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
      set(244,0);
      set(245,0);
      set(246,0);
      break;
   case 1:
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
      set(245,get(227));
      set(246,get(228));
      break;
   }
   // mux (MUXSRCPCH)
   uint32_t selector41 = 0b0;
   if (get(46)) selector41 |= 0b1;
   switch (selector41)
   {
   case 0:
      set(247,get(649));
      set(248,get(650));
      set(249,get(651));
      set(250,get(652));
      set(251,get(653));
      set(252,get(654));
      set(253,get(655));
      set(254,get(656));
      break;
   case 1:
      set(247,get(171));
      set(248,get(172));
      set(249,get(173));
      set(250,get(174));
      set(251,get(175));
      set(252,get(176));
      set(253,get(177));
      set(254,get(178));
      break;
   }
   // mux (MUXSRCPCL)
   uint32_t selector42 = 0b0;
   if (get(46)) selector42 |= 0b1;
   switch (selector42)
   {
   case 0:
      set(255,get(641));
      set(256,get(642));
      set(257,get(643));
      set(258,get(644));
      set(259,get(645));
      set(260,get(646));
      set(261,get(647));
      set(262,get(648));
      break;
   case 1:
      set(255,get(171));
      set(256,get(172));
      set(257,get(173));
      set(258,get(174));
      set(259,get(175));
      set(260,get(176));
      set(261,get(177));
      set(262,get(178));
      break;
   }
   // mux (MUXSRCSPH)
   uint32_t selector43 = 0b0;
   if (get(47)) selector43 |= 0b1;
   switch (selector43)
   {
   case 0:
      set(263,get(649));
      set(264,get(650));
      set(265,get(651));
      set(266,get(652));
      set(267,get(653));
      set(268,get(654));
      set(269,get(655));
      set(270,get(656));
      break;
   case 1:
      set(263,get(171));
      set(264,get(172));
      set(265,get(173));
      set(266,get(174));
      set(267,get(175));
      set(268,get(176));
      set(269,get(177));
      set(270,get(178));
      break;
   }
   // mux (MUXSRCSPL)
   uint32_t selector44 = 0b0;
   if (get(47)) selector44 |= 0b1;
   switch (selector44)
   {
   case 0:
      set(271,get(641));
      set(272,get(642));
      set(273,get(643));
      set(274,get(644));
      set(275,get(645));
      set(276,get(646));
      set(277,get(647));
      set(278,get(648));
      break;
   case 1:
      set(271,get(171));
      set(272,get(172));
      set(273,get(173));
      set(274,get(174));
      set(275,get(175));
      set(276,get(176));
      set(277,get(177));
      set(278,get(178));
      break;
   }
   // mux (MUXSRCXH)
   uint32_t selector45 = 0b00;
   if (get(49)) selector45 |= 0b10;
   if (get(48)) selector45 |= 0b01;
   switch (selector45)
   {
   case 0:
      set(279,get(649));
      set(280,get(650));
      set(281,get(651));
      set(282,get(652));
      set(283,get(653));
      set(284,get(654));
      set(285,get(655));
      set(286,get(656));
      break;
   case 1:
      set(279,get(171));
      set(280,get(172));
      set(281,get(173));
      set(282,get(174));
      set(283,get(175));
      set(284,get(176));
      set(285,get(177));
      set(286,get(178));
      break;
   case 2:
      set(279,get(483));
      set(280,get(484));
      set(281,get(485));
      set(282,get(486));
      set(283,get(487));
      set(284,get(488));
      set(285,get(489));
      set(286,get(490));
      break;
   case 3:
      set(279,0);
      set(280,0);
      set(281,0);
      set(282,0);
      set(283,0);
      set(284,0);
      set(285,0);
      set(286,0);
      break;
   }
   // mux (MUXSRCXL)
   uint32_t selector46 = 0b00;
   if (get(49)) selector46 |= 0b10;
   if (get(48)) selector46 |= 0b01;
   switch (selector46)
   {
   case 0:
      set(287,get(641));
      set(288,get(642));
      set(289,get(643));
      set(290,get(644));
      set(291,get(645));
      set(292,get(646));
      set(293,get(647));
      set(294,get(648));
      break;
   case 1:
      set(287,get(171));
      set(288,get(172));
      set(289,get(173));
      set(290,get(174));
      set(291,get(175));
      set(292,get(176));
      set(293,get(177));
      set(294,get(178));
      break;
   case 2:
      set(287,get(483));
      set(288,get(484));
      set(289,get(485));
      set(290,get(486));
      set(291,get(487));
      set(292,get(488));
      set(293,get(489));
      set(294,get(490));
      break;
   case 3:
      set(287,0);
      set(288,0);
      set(289,0);
      set(290,0);
      set(291,0);
      set(292,0);
      set(293,0);
      set(294,0);
      break;
   }
   // mux (MUXSRCT2)
   uint32_t selector47 = 0b0;
   if (get(50)) selector47 |= 0b1;
   switch (selector47)
   {
   case 0:
      set(295,get(171));
      set(296,get(172));
      set(297,get(173));
      set(298,get(174));
      set(299,get(175));
      set(300,get(176));
      set(301,get(177));
      set(302,get(178));
      break;
   case 1:
      set(295,get(483));
      set(296,get(484));
      set(297,get(485));
      set(298,get(486));
      set(299,get(487));
      set(300,get(488));
      set(301,get(489));
      set(302,get(490));
      break;
   }
   // mux (MUXSRCAH)
   uint32_t selector48 = 0b00;
   if (get(52)) selector48 |= 0b10;
   if (get(51)) selector48 |= 0b01;
   switch (selector48)
   {
   case 0:
      set(303,get(649));
      set(304,get(650));
      set(305,get(651));
      set(306,get(652));
      set(307,get(653));
      set(308,get(654));
      set(309,get(655));
      set(310,get(656));
      break;
   case 1:
      set(303,get(171));
      set(304,get(172));
      set(305,get(173));
      set(306,get(174));
      set(307,get(175));
      set(308,get(176));
      set(309,get(177));
      set(310,get(178));
      break;
   case 2:
      set(303,get(483));
      set(304,get(484));
      set(305,get(485));
      set(306,get(486));
      set(307,get(487));
      set(308,get(488));
      set(309,get(489));
      set(310,get(490));
      break;
   case 3:
      set(303,0);
      set(304,0);
      set(305,0);
      set(306,0);
      set(307,0);
      set(308,0);
      set(309,0);
      set(310,0);
      break;
   }
   // mux (MUXSRCAL)
   uint32_t selector49 = 0b00;
   if (get(52)) selector49 |= 0b10;
   if (get(51)) selector49 |= 0b01;
   switch (selector49)
   {
   case 0:
      set(311,get(641));
      set(312,get(642));
      set(313,get(643));
      set(314,get(644));
      set(315,get(645));
      set(316,get(646));
      set(317,get(647));
      set(318,get(648));
      break;
   case 1:
      set(311,get(171));
      set(312,get(172));
      set(313,get(173));
      set(314,get(174));
      set(315,get(175));
      set(316,get(176));
      set(317,get(177));
      set(318,get(178));
      break;
   case 2:
      set(311,get(483));
      set(312,get(484));
      set(313,get(485));
      set(314,get(486));
      set(315,get(487));
      set(316,get(488));
      set(317,get(489));
      set(318,get(490));
      break;
   case 3:
      set(311,0);
      set(312,0);
      set(313,0);
      set(314,0);
      set(315,0);
      set(316,0);
      set(317,0);
      set(318,0);
      break;
   }
   // mux (MUXADDR)
   uint32_t selector50 = 0b0;
   if (get(53)) selector50 |= 0b1;
   switch (selector50)
   {
   case 0:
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
      set(333,get(689));
      set(334,get(690));
      break;
   case 1:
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
      set(333,get(705));
      set(334,get(706));
      break;
   }
   // not (unnamed0051)
   set(335,(1-get(146)));
   // and (unnamed0052)
   set(336,(get(80)&get(335)));
   // not (unnamed0054)
   set(338,(1-get(3)));
   // gatedlatch (unnamed0055)
   if (get(338)) set(339,get(336));
   // and (unnamed0056)
   set(340,(get(339)&get(3)));
   // not (unnamed0058)
   set(349,(1-get(146)));
   // and (unnamed0059)
   set(350,(get(81)&get(349)));
   // not (unnamed0061)
   set(352,(1-get(3)));
   // gatedlatch (unnamed0062)
   if (get(352)) set(353,get(350));
   // and (unnamed0063)
   set(354,(get(353)&get(3)));
   // not (unnamed0066)
   set(364,(1-get(3)));
   // gatedlatch (unnamed0067)
   if (get(364)) set(365,get(82));
   // and (unnamed0068)
   set(366,(get(365)&get(3)));
   // not (unnamed0071)
   set(376,(1-get(3)));
   // gatedlatch (unnamed0072)
   if (get(376)) set(377,get(83));
   // and (unnamed0073)
   set(378,(get(377)&get(3)));
   // not (unnamed0076)
   set(388,(1-get(3)));
   // gatedlatch (unnamed0077)
   if (get(388)) set(389,get(84));
   // and (unnamed0078)
   set(390,(get(389)&get(3)));
   // not (unnamed0081)
   set(400,(1-get(3)));
   // gatedlatch (unnamed0082)
   if (get(400)) set(401,get(85));
   // and (unnamed0083)
   set(402,(get(401)&get(3)));
   // not (unnamed0086)
   set(412,(1-get(3)));
   // gatedlatch (unnamed0087)
   if (get(412)) set(413,get(86));
   // and (unnamed0088)
   set(414,(get(413)&get(3)));
   // not (unnamed0091)
   set(424,(1-get(3)));
   // gatedlatch (unnamed0092)
   if (get(424)) set(425,get(87));
   // and (unnamed0093)
   set(426,(get(425)&get(3)));
   // not (unnamed0096)
   set(436,(1-get(3)));
   // gatedlatch (unnamed0097)
   if (get(436)) set(437,get(88));
   // and (unnamed0098)
   set(438,(get(437)&get(3)));
   // not (unnamed0101)
   set(448,(1-get(3)));
   // gatedlatch (unnamed0102)
   if (get(448)) set(449,get(89));
   // and (unnamed0103)
   set(450,(get(449)&get(3)));
   // not (unnamed0106)
   set(460,(1-get(3)));
   // gatedlatch (unnamed0107)
   if (get(460)) set(461,get(90));
   // and (unnamed0108)
   set(462,(get(461)&get(3)));
   // not (unnamed0111)
   set(472,(1-get(3)));
   // gatedlatch (unnamed0112)
   if (get(472)) set(473,get(91));
   // and (unnamed0113)
   set(474,(get(473)&get(3)));
   // mux (alu)
   uint32_t selector116 = 0b0000;
   if (get(59)) selector116 |= 0b1000;
   if (get(58)) selector116 |= 0b0100;
   if (get(57)) selector116 |= 0b0010;
   if (get(56)) selector116 |= 0b0001;
   switch (selector116)
   {
   case 0:
      set(483,get(616));
      set(484,get(617));
      set(485,get(618));
      set(486,get(619));
      set(487,get(620));
      set(488,get(621));
      set(489,get(622));
      set(490,get(623));
      break;
   case 1:
      set(483,get(171));
      set(484,get(172));
      set(485,get(173));
      set(486,get(174));
      set(487,get(175));
      set(488,get(176));
      set(489,get(177));
      set(490,get(178));
      break;
   case 2:
      set(483,get(538));
      set(484,get(539));
      set(485,get(540));
      set(486,get(541));
      set(487,get(542));
      set(488,get(543));
      set(489,get(544));
      set(490,get(545));
      break;
   case 3:
      set(483,get(546));
      set(484,get(547));
      set(485,get(548));
      set(486,get(549));
      set(487,get(550));
      set(488,get(551));
      set(489,get(552));
      set(490,get(553));
      break;
   case 4:
      set(483,get(554));
      set(484,get(555));
      set(485,get(556));
      set(486,get(557));
      set(487,get(558));
      set(488,get(559));
      set(489,get(560));
      set(490,get(561));
      break;
   case 5:
      set(483,get(562));
      set(484,get(563));
      set(485,get(564));
      set(486,get(565));
      set(487,get(566));
      set(488,get(567));
      set(489,get(568));
      set(490,get(569));
      break;
   case 6:
      set(483,get(510));
      set(484,get(511));
      set(485,get(512));
      set(486,get(513));
      set(487,get(514));
      set(488,get(515));
      set(489,get(516));
      set(490,get(517));
      break;
   case 7:
      set(483,get(528));
      set(484,get(529));
      set(485,get(530));
      set(486,get(531));
      set(487,get(532));
      set(488,get(533));
      set(489,get(534));
      set(490,get(535));
      break;
   case 8:
      set(483,get(624));
      set(484,get(616));
      set(485,get(617));
      set(486,get(618));
      set(487,get(619));
      set(488,get(620));
      set(489,get(621));
      set(490,get(622));
      break;
   case 9:
      set(483,get(617));
      set(484,get(618));
      set(485,get(619));
      set(486,get(620));
      set(487,get(621));
      set(488,get(622));
      set(489,get(623));
      set(490,get(624));
      break;
   case 10:
   case 11:
   case 12:
   case 13:
   case 14:
   case 15:
      set(483,0);
      set(484,0);
      set(485,0);
      set(486,0);
      set(487,0);
      set(488,0);
      set(489,0);
      set(490,0);
      break;
   }
   // mux (aluc)
   uint32_t selector117 = 0b0000;
   if (get(59)) selector117 |= 0b1000;
   if (get(58)) selector117 |= 0b0100;
   if (get(57)) selector117 |= 0b0010;
   if (get(56)) selector117 |= 0b0001;
   switch (selector117)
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
      set(491,0);
      break;
   case 6:
      set(491,get(518));
      break;
   case 7:
      set(491,get(536));
      break;
   case 8:
      set(491,get(623));
      break;
   case 9:
      set(491,get(616));
      break;
   }
   // mux (aluv)
   uint32_t selector118 = 0b0000;
   if (get(59)) selector118 |= 0b1000;
   if (get(58)) selector118 |= 0b0100;
   if (get(57)) selector118 |= 0b0010;
   if (get(56)) selector118 |= 0b0001;
   switch (selector118)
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
      set(492,0);
      break;
   case 6:
      set(492,get(519));
      break;
   case 7:
      set(492,get(537));
      break;
   }
   // adder (ALUADC)
   uint32_t a122 = 0b000000000;
   if (get(623)) a122 |= 0b010000000;
   if (get(622)) a122 |= 0b001000000;
   if (get(621)) a122 |= 0b000100000;
   if (get(620)) a122 |= 0b000010000;
   if (get(619)) a122 |= 0b000001000;
   if (get(618)) a122 |= 0b000000100;
   if (get(617)) a122 |= 0b000000010;
   if (get(616)) a122 |= 0b000000001;
   uint32_t b122 = 0b000000000;
   if (get(178)) b122 |= 0b010000000;
   if (get(177)) b122 |= 0b001000000;
   if (get(176)) b122 |= 0b000100000;
   if (get(175)) b122 |= 0b000010000;
   if (get(174)) b122 |= 0b000001000;
   if (get(173)) b122 |= 0b000000100;
   if (get(172)) b122 |= 0b000000010;
   if (get(171)) b122 |= 0b000000001;
   uint32_t c122 = 0b0;
   if (get(624)) c122 |= 0b1;
   auto sum122 = a122 + b122 + c122;
   set(518,(sum122 & 0b100000000)?1:0);
   set(517,(sum122 & 0b010000000)?1:0);
   set(516,(sum122 & 0b001000000)?1:0);
   set(515,(sum122 & 0b000100000)?1:0);
   set(514,(sum122 & 0b000010000)?1:0);
   set(513,(sum122 & 0b000001000)?1:0);
   set(512,(sum122 & 0b000000100)?1:0);
   set(511,(sum122 & 0b000000010)?1:0);
   set(510,(sum122 & 0b000000001)?1:0);
   auto sign122 = 0b10000000;
   auto overflow122 = (((a122&sign122)==(b122&sign122)) && ((a122&sign122)!=(sum122&sign122)))?1:0;
   set(519,overflow122);
   // not (unnamed0123)
   set(520,(1-get(171)));
   // not (unnamed0124)
   set(521,(1-get(172)));
   // not (unnamed0125)
   set(522,(1-get(173)));
   // not (unnamed0126)
   set(523,(1-get(174)));
   // not (unnamed0127)
   set(524,(1-get(175)));
   // not (unnamed0128)
   set(525,(1-get(176)));
   // not (unnamed0129)
   set(526,(1-get(177)));
   // not (unnamed0130)
   set(527,(1-get(178)));
   // adder (ALUSBC)
   uint32_t a131 = 0b000000000;
   if (get(623)) a131 |= 0b010000000;
   if (get(622)) a131 |= 0b001000000;
   if (get(621)) a131 |= 0b000100000;
   if (get(620)) a131 |= 0b000010000;
   if (get(619)) a131 |= 0b000001000;
   if (get(618)) a131 |= 0b000000100;
   if (get(617)) a131 |= 0b000000010;
   if (get(616)) a131 |= 0b000000001;
   uint32_t b131 = 0b000000000;
   if (get(527)) b131 |= 0b010000000;
   if (get(526)) b131 |= 0b001000000;
   if (get(525)) b131 |= 0b000100000;
   if (get(524)) b131 |= 0b000010000;
   if (get(523)) b131 |= 0b000001000;
   if (get(522)) b131 |= 0b000000100;
   if (get(521)) b131 |= 0b000000010;
   if (get(520)) b131 |= 0b000000001;
   uint32_t c131 = 0b0;
   if (get(624)) c131 |= 0b1;
   auto sum131 = a131 + b131 + c131;
   set(536,(sum131 & 0b100000000)?1:0);
   set(535,(sum131 & 0b010000000)?1:0);
   set(534,(sum131 & 0b001000000)?1:0);
   set(533,(sum131 & 0b000100000)?1:0);
   set(532,(sum131 & 0b000010000)?1:0);
   set(531,(sum131 & 0b000001000)?1:0);
   set(530,(sum131 & 0b000000100)?1:0);
   set(529,(sum131 & 0b000000010)?1:0);
   set(528,(sum131 & 0b000000001)?1:0);
   auto sign131 = 0b10000000;
   auto overflow131 = (((a131&sign131)==(b131&sign131)) && ((a131&sign131)!=(sum131&sign131)))?1:0;
   set(537,overflow131);
   // and (unnamed0132)
   set(538,(get(616)&get(171)));
   // and (unnamed0133)
   set(539,(get(617)&get(172)));
   // and (unnamed0134)
   set(540,(get(618)&get(173)));
   // and (unnamed0135)
   set(541,(get(619)&get(174)));
   // and (unnamed0136)
   set(542,(get(620)&get(175)));
   // and (unnamed0137)
   set(543,(get(621)&get(176)));
   // and (unnamed0138)
   set(544,(get(622)&get(177)));
   // and (unnamed0139)
   set(545,(get(623)&get(178)));
   // or (unnamed0140)
   set(546,(get(616)|get(171)));
   // or (unnamed0141)
   set(547,(get(617)|get(172)));
   // or (unnamed0142)
   set(548,(get(618)|get(173)));
   // or (unnamed0143)
   set(549,(get(619)|get(174)));
   // or (unnamed0144)
   set(550,(get(620)|get(175)));
   // or (unnamed0145)
   set(551,(get(621)|get(176)));
   // or (unnamed0146)
   set(552,(get(622)|get(177)));
   // or (unnamed0147)
   set(553,(get(623)|get(178)));
   // xor (unnamed0148)
   set(554,(get(616)^get(171)));
   // xor (unnamed0149)
   set(555,(get(617)^get(172)));
   // xor (unnamed0150)
   set(556,(get(618)^get(173)));
   // xor (unnamed0151)
   set(557,(get(619)^get(174)));
   // xor (unnamed0152)
   set(558,(get(620)^get(175)));
   // xor (unnamed0153)
   set(559,(get(621)^get(176)));
   // xor (unnamed0154)
   set(560,(get(622)^get(177)));
   // xor (unnamed0155)
   set(561,(get(623)^get(178)));
   // not (unnamed0156)
   set(562,(1-get(616)));
   // not (unnamed0157)
   set(563,(1-get(617)));
   // not (unnamed0158)
   set(564,(1-get(618)));
   // not (unnamed0159)
   set(565,(1-get(619)));
   // not (unnamed0160)
   set(566,(1-get(620)));
   // not (unnamed0161)
   set(567,(1-get(621)));
   // not (unnamed0162)
   set(568,(1-get(622)));
   // not (unnamed0163)
   set(569,(1-get(623)));
   // mux (EMUX)
   uint32_t selector164 = 0b0;
   if (get(65)) selector164 |= 0b1;
   switch (selector164)
   {
   case 0:
      set(570,get(66));
      break;
   case 1:
      set(570,get(176));
      break;
   }
   // not (unnamed0166)
   set(572,(1-get(3)));
   // gatedlatch (unnamed0167)
   if (get(572)) set(573,get(96));
   // and (unnamed0168)
   set(574,(get(573)&get(3)));
   // mux (FMUX)
   uint32_t selector170 = 0b0;
   if (get(67)) selector170 |= 0b1;
   switch (selector170)
   {
   case 0:
      set(577,get(490));
      set(578,get(491));
      set(579,get(492));
      break;
   case 1:
      set(577,get(172));
      set(578,get(173));
      set(579,get(174));
      break;
   }
   // not (unnamed0172)
   set(581,(1-get(3)));
   // gatedlatch (unnamed0173)
   if (get(581)) set(582,get(92));
   // and (unnamed0174)
   set(583,(get(582)&get(3)));
   // not (unnamed0177)
   set(587,(1-get(3)));
   // gatedlatch (unnamed0178)
   if (get(587)) set(588,get(94));
   // and (unnamed0179)
   set(589,(get(588)&get(3)));
   // not (unnamed0182)
   set(593,(1-get(3)));
   // gatedlatch (unnamed0183)
   if (get(593)) set(594,get(95));
   // and (unnamed0184)
   set(595,(get(594)&get(3)));
   // or (unnamed0186)
   set(598,(get(483)|get(484)|get(485)|get(486)|get(487)|get(488)|get(489)|get(490)));
   // not (unnamed0187)
   set(599,(1-get(598)));
   // or (unnamed0188)
   set(600,(get(403)|get(404)|get(405)|get(406)|get(407)|get(408)|get(409)|get(410)|get(391)|get(392)|get(393)|get(394)|get(395)|get(396)|get(397)|get(398)));
   // not (unnamed0189)
   set(601,(1-get(600)));
   // or (unnamed0190)
   set(602,(get(427)|get(428)|get(429)|get(430)|get(431)|get(432)|get(433)|get(434)|get(415)|get(416)|get(417)|get(418)|get(419)|get(420)|get(421)|get(422)));
   // not (unnamed0191)
   set(603,(1-get(602)));
   // or (unnamed0192)
   set(604,(get(287)|get(288)|get(289)|get(290)|get(291)|get(292)|get(293)|get(294)));
   // or (unnamed0193)
   set(605,(get(279)|get(280)|get(281)|get(282)|get(283)|get(284)|get(285)|get(286)));
   // or (unnamed0194)
   set(606,(get(605)|get(604)));
   // not (unnamed0195)
   set(607,(1-get(606)));
   // mux (ZMUX)
   uint32_t selector196 = 0b000;
   if (get(70)) selector196 |= 0b100;
   if (get(69)) selector196 |= 0b010;
   if (get(68)) selector196 |= 0b001;
   switch (selector196)
   {
   case 0:
      set(608,get(599));
      break;
   case 1:
      set(608,get(171));
      break;
   case 2:
      set(608,get(601));
      break;
   case 3:
      set(608,get(603));
      break;
   case 4:
      set(608,get(607));
      break;
   case 5:
   case 6:
   case 7:
      set(608,0);
      break;
   }
   // not (unnamed0198)
   set(610,(1-get(3)));
   // gatedlatch (unnamed0199)
   if (get(610)) set(611,get(93));
   // and (unnamed0200)
   set(612,(get(611)&get(3)));
   // not (unnamed0202)
   set(615,(1-get(5)));
   // mux (ALUMUXL)
   uint32_t selector203 = 0b0000;
   if (get(64)) selector203 |= 0b1000;
   if (get(63)) selector203 |= 0b0100;
   if (get(62)) selector203 |= 0b0010;
   if (get(61)) selector203 |= 0b0001;
   switch (selector203)
   {
   case 0:
      set(616,get(341));
      set(617,get(342));
      set(618,get(343));
      set(619,get(344));
      set(620,get(345));
      set(621,get(346));
      set(622,get(347));
      set(623,get(348));
      break;
   case 1:
      set(616,get(355));
      set(617,get(356));
      set(618,get(357));
      set(619,get(358));
      set(620,get(359));
      set(621,get(360));
      set(622,get(361));
      set(623,get(362));
      break;
   case 2:
      set(616,get(367));
      set(617,get(368));
      set(618,get(369));
      set(619,get(370));
      set(620,get(371));
      set(621,get(372));
      set(622,get(373));
      set(623,get(374));
      break;
   case 3:
      set(616,get(379));
      set(617,get(380));
      set(618,get(381));
      set(619,get(382));
      set(620,get(383));
      set(621,get(384));
      set(622,get(385));
      set(623,get(386));
      break;
   case 4:
      set(616,get(391));
      set(617,get(392));
      set(618,get(393));
      set(619,get(394));
      set(620,get(395));
      set(621,get(396));
      set(622,get(397));
      set(623,get(398));
      break;
   case 5:
      set(616,get(403));
      set(617,get(404));
      set(618,get(405));
      set(619,get(406));
      set(620,get(407));
      set(621,get(408));
      set(622,get(409));
      set(623,get(410));
      break;
   case 6:
      set(616,get(415));
      set(617,get(416));
      set(618,get(417));
      set(619,get(418));
      set(620,get(419));
      set(621,get(420));
      set(622,get(421));
      set(623,get(422));
      break;
   case 7:
      set(616,get(427));
      set(617,get(428));
      set(618,get(429));
      set(619,get(430));
      set(620,get(431));
      set(621,get(432));
      set(622,get(433));
      set(623,get(434));
      break;
   case 8:
      set(616,get(439));
      set(617,get(440));
      set(618,get(441));
      set(619,get(442));
      set(620,get(443));
      set(621,get(444));
      set(622,get(445));
      set(623,get(446));
      break;
   case 9:
      set(616,get(613));
      set(617,get(584));
      set(618,get(590));
      set(619,get(596));
      set(620,get(615));
      set(621,get(575));
      set(622,0);
      set(623,0);
      break;
   case 10:
      set(616,get(463));
      set(617,get(464));
      set(618,get(465));
      set(619,get(466));
      set(620,get(467));
      set(621,get(468));
      set(622,get(469));
      set(623,get(470));
      break;
   case 11:
      set(616,1);
      set(617,1);
      set(618,1);
      set(619,1);
      set(620,1);
      set(621,1);
      set(622,1);
      set(623,1);
      break;
   case 12:
   case 14:
   case 15:
      set(616,0);
      set(617,0);
      set(618,0);
      set(619,0);
      set(620,0);
      set(621,0);
      set(622,0);
      set(623,0);
      break;
   case 13:
      set(616,1);
      set(617,0);
      set(618,0);
      set(619,0);
      set(620,0);
      set(621,0);
      set(622,0);
      set(623,0);
      break;
   }
   // mux (ALUCIN)
   uint32_t selector204 = 0b00;
   if (get(55)) selector204 |= 0b10;
   if (get(54)) selector204 |= 0b01;
   switch (selector204)
   {
   case 0:
      set(624,0);
      break;
   case 1:
      set(624,1);
      break;
   case 2:
      set(624,get(590));
      break;
   case 3:
      set(624,get(584));
      break;
   }
   // driver (ALUDRV)
   if (get(60))
   {
      set(632,get(490));
      set(631,get(489));
      set(630,get(488));
      set(629,get(487));
      set(628,get(486));
      set(627,get(485));
      set(626,get(484));
      set(625,get(483));
   }
   else
   {
      set(632,0);
      set(631,0);
      set(630,0);
      set(629,0);
      set(628,0);
      set(627,0);
      set(626,0);
      set(625,0);
   }
   // mux (NEXTADD)
   uint32_t selector206 = 0b000;
   if (get(42)) selector206 |= 0b100;
   if (get(41)) selector206 |= 0b010;
   if (get(40)) selector206 |= 0b001;
   switch (selector206)
   {
   case 0:
   case 6:
   case 7:
      set(633,0);
      set(634,0);
      set(635,0);
      set(636,0);
      set(637,0);
      set(638,0);
      set(639,0);
      set(640,0);
      break;
   case 1:
      set(633,1);
      set(634,0);
      set(635,0);
      set(636,0);
      set(637,0);
      set(638,0);
      set(639,0);
      set(640,0);
      break;
   case 2:
      set(633,0);
      set(634,1);
      set(635,0);
      set(636,0);
      set(637,0);
      set(638,0);
      set(639,0);
      set(640,0);
      break;
   case 3:
      set(633,1);
      set(634,1);
      set(635,1);
      set(636,1);
      set(637,1);
      set(638,1);
      set(639,1);
      set(640,1);
      break;
   case 4:
      set(633,0);
      set(634,1);
      set(635,1);
      set(636,1);
      set(637,1);
      set(638,1);
      set(639,1);
      set(640,1);
      break;
   case 5:
      set(633,get(171));
      set(634,get(172));
      set(635,get(173));
      set(636,get(174));
      set(637,get(175));
      set(638,get(176));
      set(639,get(177));
      set(640,get(178));
      break;
   }
   // adder (unnamed0207)
   uint32_t a207 = 0b00000000000000000;
   if (get(334)) a207 |= 0b01000000000000000;
   if (get(333)) a207 |= 0b00100000000000000;
   if (get(332)) a207 |= 0b00010000000000000;
   if (get(331)) a207 |= 0b00001000000000000;
   if (get(330)) a207 |= 0b00000100000000000;
   if (get(329)) a207 |= 0b00000010000000000;
   if (get(328)) a207 |= 0b00000001000000000;
   if (get(327)) a207 |= 0b00000000100000000;
   if (get(326)) a207 |= 0b00000000010000000;
   if (get(325)) a207 |= 0b00000000001000000;
   if (get(324)) a207 |= 0b00000000000100000;
   if (get(323)) a207 |= 0b00000000000010000;
   if (get(322)) a207 |= 0b00000000000001000;
   if (get(321)) a207 |= 0b00000000000000100;
   if (get(320)) a207 |= 0b00000000000000010;
   if (get(319)) a207 |= 0b00000000000000001;
   uint32_t b207 = 0b00000000000000000;
   if (get(640)) b207 |= 0b01000000000000000;
   if (get(640)) b207 |= 0b00100000000000000;
   if (get(640)) b207 |= 0b00010000000000000;
   if (get(640)) b207 |= 0b00001000000000000;
   if (get(640)) b207 |= 0b00000100000000000;
   if (get(640)) b207 |= 0b00000010000000000;
   if (get(640)) b207 |= 0b00000001000000000;
   if (get(640)) b207 |= 0b00000000100000000;
   if (get(640)) b207 |= 0b00000000010000000;
   if (get(639)) b207 |= 0b00000000001000000;
   if (get(638)) b207 |= 0b00000000000100000;
   if (get(637)) b207 |= 0b00000000000010000;
   if (get(636)) b207 |= 0b00000000000001000;
   if (get(635)) b207 |= 0b00000000000000100;
   if (get(634)) b207 |= 0b00000000000000010;
   if (get(633)) b207 |= 0b00000000000000001;
   uint32_t c207 = 0b0;
   auto sum207 = a207 + b207 + c207;
   set(657,(sum207 & 0b10000000000000000)?1:0);
   set(656,(sum207 & 0b01000000000000000)?1:0);
   set(655,(sum207 & 0b00100000000000000)?1:0);
   set(654,(sum207 & 0b00010000000000000)?1:0);
   set(653,(sum207 & 0b00001000000000000)?1:0);
   set(652,(sum207 & 0b00000100000000000)?1:0);
   set(651,(sum207 & 0b00000010000000000)?1:0);
   set(650,(sum207 & 0b00000001000000000)?1:0);
   set(649,(sum207 & 0b00000000100000000)?1:0);
   set(648,(sum207 & 0b00000000010000000)?1:0);
   set(647,(sum207 & 0b00000000001000000)?1:0);
   set(646,(sum207 & 0b00000000000100000)?1:0);
   set(645,(sum207 & 0b00000000000010000)?1:0);
   set(644,(sum207 & 0b00000000000001000)?1:0);
   set(643,(sum207 & 0b00000000000000100)?1:0);
   set(642,(sum207 & 0b00000000000000010)?1:0);
   set(641,(sum207 & 0b00000000000000001)?1:0);
   auto sign207 = 0b1000000000000000;
   auto overflow207 = (((a207&sign207)==(b207&sign207)) && ((a207&sign207)!=(sum207&sign207)))?1:0;
   set(658,overflow207);
   // mux (ADDROFF)
   uint32_t selector208 = 0b000;
   if (get(45)) selector208 |= 0b100;
   if (get(44)) selector208 |= 0b010;
   if (get(43)) selector208 |= 0b001;
   switch (selector208)
   {
   case 0:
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
   case 1:
      set(659,get(71));
      set(660,get(72));
      set(661,get(73));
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
      set(673,get(74));
      set(674,get(74));
      break;
   case 2:
      set(659,get(475));
      set(660,get(476));
      set(661,get(477));
      set(662,get(478));
      set(663,get(479));
      set(664,get(480));
      set(665,get(481));
      set(666,get(482));
      set(667,get(482));
      set(668,get(482));
      set(669,get(482));
      set(670,get(482));
      set(671,get(482));
      set(672,get(482));
      set(673,get(482));
      set(674,get(482));
      break;
   case 3:
      set(659,get(475));
      set(660,get(476));
      set(661,get(477));
      set(662,get(478));
      set(663,get(479));
      set(664,get(480));
      set(665,get(481));
      set(666,get(482));
      set(667,0);
      set(668,0);
      set(669,0);
      set(670,0);
      set(671,0);
      set(672,0);
      set(673,0);
      set(674,0);
      break;
   case 4:
      set(659,get(475));
      set(660,get(476));
      set(661,get(477));
      set(662,get(478));
      set(663,get(479));
      set(664,get(480));
      set(665,get(481));
      set(666,get(482));
      set(667,get(451));
      set(668,get(452));
      set(669,get(453));
      set(670,get(454));
      set(671,get(455));
      set(672,get(456));
      set(673,get(457));
      set(674,get(458));
      break;
   case 5:
      set(659,get(475));
      set(660,get(476));
      set(661,get(477));
      set(662,get(478));
      set(663,get(479));
      set(664,get(480));
      set(665,get(481));
      set(666,get(482));
      set(667,get(463));
      set(668,get(464));
      set(669,get(465));
      set(670,get(466));
      set(671,get(467));
      set(672,get(468));
      set(673,get(469));
      set(674,get(470));
      break;
   case 6:
      set(659,get(403));
      set(660,get(404));
      set(661,get(405));
      set(662,get(406));
      set(663,get(407));
      set(664,get(408));
      set(665,get(409));
      set(666,get(410));
      set(667,get(391));
      set(668,get(392));
      set(669,get(393));
      set(670,get(394));
      set(671,get(395));
      set(672,get(396));
      set(673,get(397));
      set(674,get(398));
      break;
   case 7:
      set(659,get(427));
      set(660,get(428));
      set(661,get(429));
      set(662,get(430));
      set(663,get(431));
      set(664,get(432));
      set(665,get(433));
      set(666,get(434));
      set(667,get(415));
      set(668,get(416));
      set(669,get(417));
      set(670,get(418));
      set(671,get(419));
      set(672,get(420));
      set(673,get(421));
      set(674,get(422));
      break;
   }
   // mux (BASEADDR)
   uint32_t selector209 = 0b000;
   if (get(39)) selector209 |= 0b100;
   if (get(38)) selector209 |= 0b010;
   if (get(37)) selector209 |= 0b001;
   switch (selector209)
   {
   case 0:
      set(675,get(355));
      set(676,get(356));
      set(677,get(357));
      set(678,get(358));
      set(679,get(359));
      set(680,get(360));
      set(681,get(361));
      set(682,get(362));
      set(683,get(341));
      set(684,get(342));
      set(685,get(343));
      set(686,get(344));
      set(687,get(345));
      set(688,get(346));
      set(689,get(347));
      set(690,get(348));
      break;
   case 1:
      set(675,get(379));
      set(676,get(380));
      set(677,get(381));
      set(678,get(382));
      set(679,get(383));
      set(680,get(384));
      set(681,get(385));
      set(682,get(386));
      set(683,get(367));
      set(684,get(368));
      set(685,get(369));
      set(686,get(370));
      set(687,get(371));
      set(688,get(372));
      set(689,get(373));
      set(690,get(374));
      break;
   case 2:
      set(675,get(403));
      set(676,get(404));
      set(677,get(405));
      set(678,get(406));
      set(679,get(407));
      set(680,get(408));
      set(681,get(409));
      set(682,get(410));
      set(683,get(391));
      set(684,get(392));
      set(685,get(393));
      set(686,get(394));
      set(687,get(395));
      set(688,get(396));
      set(689,get(397));
      set(690,get(398));
      break;
   case 3:
      set(675,get(427));
      set(676,get(428));
      set(677,get(429));
      set(678,get(430));
      set(679,get(431));
      set(680,get(432));
      set(681,get(433));
      set(682,get(434));
      set(683,get(415));
      set(684,get(416));
      set(685,get(417));
      set(686,get(418));
      set(687,get(419));
      set(688,get(420));
      set(689,get(421));
      set(690,get(422));
      break;
   case 4:
      set(675,get(475));
      set(676,get(476));
      set(677,get(477));
      set(678,get(478));
      set(679,get(479));
      set(680,get(480));
      set(681,get(481));
      set(682,get(482));
      set(683,get(451));
      set(684,get(452));
      set(685,get(453));
      set(686,get(454));
      set(687,get(455));
      set(688,get(456));
      set(689,get(457));
      set(690,get(458));
      break;
   case 5:
      set(675,get(475));
      set(676,get(476));
      set(677,get(477));
      set(678,get(478));
      set(679,get(479));
      set(680,get(480));
      set(681,get(481));
      set(682,get(482));
      set(683,get(463));
      set(684,get(464));
      set(685,get(465));
      set(686,get(466));
      set(687,get(467));
      set(688,get(468));
      set(689,get(469));
      set(690,get(470));
      break;
   case 6:
   case 7:
      set(675,0);
      set(676,0);
      set(677,0);
      set(678,0);
      set(679,0);
      set(680,0);
      set(681,0);
      set(682,0);
      set(683,0);
      set(684,0);
      set(685,0);
      set(686,0);
      set(687,0);
      set(688,0);
      set(689,0);
      set(690,0);
      break;
   }
   // adder (ADDADR)
   uint32_t a210 = 0b00000000000000000;
   if (get(690)) a210 |= 0b01000000000000000;
   if (get(689)) a210 |= 0b00100000000000000;
   if (get(688)) a210 |= 0b00010000000000000;
   if (get(687)) a210 |= 0b00001000000000000;
   if (get(686)) a210 |= 0b00000100000000000;
   if (get(685)) a210 |= 0b00000010000000000;
   if (get(684)) a210 |= 0b00000001000000000;
   if (get(683)) a210 |= 0b00000000100000000;
   if (get(682)) a210 |= 0b00000000010000000;
   if (get(681)) a210 |= 0b00000000001000000;
   if (get(680)) a210 |= 0b00000000000100000;
   if (get(679)) a210 |= 0b00000000000010000;
   if (get(678)) a210 |= 0b00000000000001000;
   if (get(677)) a210 |= 0b00000000000000100;
   if (get(676)) a210 |= 0b00000000000000010;
   if (get(675)) a210 |= 0b00000000000000001;
   uint32_t b210 = 0b00000000000000000;
   if (get(674)) b210 |= 0b01000000000000000;
   if (get(673)) b210 |= 0b00100000000000000;
   if (get(672)) b210 |= 0b00010000000000000;
   if (get(671)) b210 |= 0b00001000000000000;
   if (get(670)) b210 |= 0b00000100000000000;
   if (get(669)) b210 |= 0b00000010000000000;
   if (get(668)) b210 |= 0b00000001000000000;
   if (get(667)) b210 |= 0b00000000100000000;
   if (get(666)) b210 |= 0b00000000010000000;
   if (get(665)) b210 |= 0b00000000001000000;
   if (get(664)) b210 |= 0b00000000000100000;
   if (get(663)) b210 |= 0b00000000000010000;
   if (get(662)) b210 |= 0b00000000000001000;
   if (get(661)) b210 |= 0b00000000000000100;
   if (get(660)) b210 |= 0b00000000000000010;
   if (get(659)) b210 |= 0b00000000000000001;
   uint32_t c210 = 0b0;
   auto sum210 = a210 + b210 + c210;
   set(707,(sum210 & 0b10000000000000000)?1:0);
   set(706,(sum210 & 0b01000000000000000)?1:0);
   set(705,(sum210 & 0b00100000000000000)?1:0);
   set(704,(sum210 & 0b00010000000000000)?1:0);
   set(703,(sum210 & 0b00001000000000000)?1:0);
   set(702,(sum210 & 0b00000100000000000)?1:0);
   set(701,(sum210 & 0b00000010000000000)?1:0);
   set(700,(sum210 & 0b00000001000000000)?1:0);
   set(699,(sum210 & 0b00000000100000000)?1:0);
   set(698,(sum210 & 0b00000000010000000)?1:0);
   set(697,(sum210 & 0b00000000001000000)?1:0);
   set(696,(sum210 & 0b00000000000100000)?1:0);
   set(695,(sum210 & 0b00000000000010000)?1:0);
   set(694,(sum210 & 0b00000000000001000)?1:0);
   set(693,(sum210 & 0b00000000000000100)?1:0);
   set(692,(sum210 & 0b00000000000000010)?1:0);
   set(691,(sum210 & 0b00000000000000001)?1:0);
   auto sign210 = 0b1000000000000000;
   auto overflow210 = (((a210&sign210)==(b210&sign210)) && ((a210&sign210)!=(sum210&sign210)))?1:0;
   set(708,overflow210);
   // driver (ADDR)
   if (get(725))
   {
      set(724,get(706));
      set(723,get(705));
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
   }
   else
   {
      set(724,0);
      set(723,0);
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
   }
   // or (unnamed0212)
   set(725,(get(35)|get(36)));
   // memory (RAM)
   uint32_t address213 = 0b0000000000000000;
   if (get(724)) address213 |= 0b1000000000000000;
   if (get(723)) address213 |= 0b0100000000000000;
   if (get(722)) address213 |= 0b0010000000000000;
   if (get(721)) address213 |= 0b0001000000000000;
   if (get(720)) address213 |= 0b0000100000000000;
   if (get(719)) address213 |= 0b0000010000000000;
   if (get(718)) address213 |= 0b0000001000000000;
   if (get(717)) address213 |= 0b0000000100000000;
   if (get(716)) address213 |= 0b0000000010000000;
   if (get(715)) address213 |= 0b0000000001000000;
   if (get(714)) address213 |= 0b0000000000100000;
   if (get(713)) address213 |= 0b0000000000010000;
   if (get(712)) address213 |= 0b0000000000001000;
   if (get(711)) address213 |= 0b0000000000000100;
   if (get(710)) address213 |= 0b0000000000000010;
   if (get(709)) address213 |= 0b0000000000000001;
   uint64_t word213 = 0;
   if (((1-get(735))&get(734)))
   {
      set(733,mem213[address213] & 0b10000000);
      set(732,mem213[address213] & 0b01000000);
      set(731,mem213[address213] & 0b00100000);
      set(730,mem213[address213] & 0b00010000);
      set(729,mem213[address213] & 0b00001000);
      set(728,mem213[address213] & 0b00000100);
      set(727,mem213[address213] & 0b00000010);
      set(726,mem213[address213++] & 0b00000001);
   }
   else
   {
      set(733,0);
      set(732,0);
      set(731,0);
      set(730,0);
      set(729,0);
      set(728,0);
      set(727,0);
      set(726,0);
   }
   if ((1-get(734)))
   {
      uint8_t word = 0;
      uint8_t fullword = 0;
      if (get(178)) word |= 0b10000000;
      if (get(177)) word |= 0b01000000;
      if (get(176)) word |= 0b00100000;
      if (get(175)) word |= 0b00010000;
      if (get(174)) word |= 0b00001000;
      if (get(173)) word |= 0b00000100;
      if (get(172)) word |= 0b00000010;
      if (get(171)) word |= 0b00000001;
      mem213[address213+0] = word;
      fullword = (fullword << 8) | word;
      if (mem213interceptor) mem213interceptor(address213, fullword);
   }
   // not (unnamed0214)
   set(734,(1-get(196)));
   // not (unnamed0215)
   set(735,(1-get(35)));
   if (isrising(3))
   {
      // reset (RESET)
      static int countdown1 = 5;
      if (countdown1 > 0)
         countdown1--;
      set(4,countdown1==0);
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
      set(212,get(246));
      set(211,get(245));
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
   }
   if (isrising(340))
   {
      // clockedlatch (PCH)
      set(348,get(254));
      set(347,get(253));
      set(346,get(252));
      set(345,get(251));
      set(344,get(250));
      set(343,get(249));
      set(342,get(248));
      set(341,get(247));
   }
   if (isrising(354))
   {
      // clockedlatch (PCL)
      set(362,get(262));
      set(361,get(261));
      set(360,get(260));
      set(359,get(259));
      set(358,get(258));
      set(357,get(257));
      set(356,get(256));
      set(355,get(255));
   }
   if (isrising(366))
   {
      // clockedlatch (SPH)
      set(374,get(270));
      set(373,get(269));
      set(372,get(268));
      set(371,get(267));
      set(370,get(266));
      set(369,get(265));
      set(368,get(264));
      set(367,get(263));
   }
   if (isrising(378))
   {
      // clockedlatch (SPL)
      set(386,get(278));
      set(385,get(277));
      set(384,get(276));
      set(383,get(275));
      set(382,get(274));
      set(381,get(273));
      set(380,get(272));
      set(379,get(271));
   }
   if (isrising(390))
   {
      // clockedlatch (XH)
      set(398,get(286));
      set(397,get(285));
      set(396,get(284));
      set(395,get(283));
      set(394,get(282));
      set(393,get(281));
      set(392,get(280));
      set(391,get(279));
   }
   if (isrising(402))
   {
      // clockedlatch (XL)
      set(410,get(294));
      set(409,get(293));
      set(408,get(292));
      set(407,get(291));
      set(406,get(290));
      set(405,get(289));
      set(404,get(288));
      set(403,get(287));
   }
   if (isrising(414))
   {
      // clockedlatch (YH)
      set(422,get(286));
      set(421,get(285));
      set(420,get(284));
      set(419,get(283));
      set(418,get(282));
      set(417,get(281));
      set(416,get(280));
      set(415,get(279));
   }
   if (isrising(426))
   {
      // clockedlatch (YL)
      set(434,get(294));
      set(433,get(293));
      set(432,get(292));
      set(431,get(291));
      set(430,get(290));
      set(429,get(289));
      set(428,get(288));
      set(427,get(287));
   }
   if (isrising(438))
   {
      // clockedlatch (A)
      set(446,get(318));
      set(445,get(317));
      set(444,get(316));
      set(443,get(315));
      set(442,get(314));
      set(441,get(313));
      set(440,get(312));
      set(439,get(311));
   }
   if (isrising(450))
   {
      // clockedlatch (TH1)
      set(458,get(310));
      set(457,get(309));
      set(456,get(308));
      set(455,get(307));
      set(454,get(306));
      set(453,get(305));
      set(452,get(304));
      set(451,get(303));
   }
   if (isrising(462))
   {
      // clockedlatch (TH2)
      set(470,get(302));
      set(469,get(301));
      set(468,get(300));
      set(467,get(299));
      set(466,get(298));
      set(465,get(297));
      set(464,get(296));
      set(463,get(295));
   }
   if (isrising(474))
   {
      // clockedlatch (TL)
      set(482,get(318));
      set(481,get(317));
      set(480,get(316));
      set(479,get(315));
      set(478,get(314));
      set(477,get(313));
      set(476,get(312));
      set(475,get(311));
   }
   if (isrising(574))
   {
      // dff (E)
      set(575,get(570));
      set(576,(1-get(570)));
   }
   if (isrising(583))
   {
      // dff (N)
      set(584,get(577));
      set(585,(1-get(577)));
   }
   if (isrising(589))
   {
      // dff (C)
      set(590,get(578));
      set(591,(1-get(578)));
   }
   if (isrising(595))
   {
      // dff (V)
      set(596,get(579));
      set(597,(1-get(579)));
   }
   if (isrising(612))
   {
      // dff (Z)
      set(613,get(608));
      set(614,(1-get(608)));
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
   static const uint8_t delta213_4096[] = {
      0x03,0x00,0x0A,0x01,0x01,0x02,0x10,0x20,0x7D
   };
   memcpy(mem213 + 4096, delta213_4096, 9);
   mem213[65534] = 0x10;
}

int ds_get_busrd()
{
   return get(35);
}

int ds_get_buswr()
{
   return get(196);
}

int ds_get_clk()
{
   return get(3);
}

int ds_get_irq()
{
   return get(5);
}

int ds_get_load()
{
   return get(79);
}

int ds_get_reset()
{
   return get(4);
}

uint32_t ds_get_A()
{
   uint32_t v = 0b00000000;
   if (get(446)) v |= 0b10000000;
   if (get(445)) v |= 0b01000000;
   if (get(444)) v |= 0b00100000;
   if (get(443)) v |= 0b00010000;
   if (get(442)) v |= 0b00001000;
   if (get(441)) v |= 0b00000100;
   if (get(440)) v |= 0b00000010;
   if (get(439)) v |= 0b00000001;
   return v;
}

uint32_t ds_get_PC()
{
   uint32_t v = 0b0000000000000000;
   if (get(348)) v |= 0b1000000000000000;
   if (get(347)) v |= 0b0100000000000000;
   if (get(346)) v |= 0b0010000000000000;
   if (get(345)) v |= 0b0001000000000000;
   if (get(344)) v |= 0b0000100000000000;
   if (get(343)) v |= 0b0000010000000000;
   if (get(342)) v |= 0b0000001000000000;
   if (get(341)) v |= 0b0000000100000000;
   if (get(362)) v |= 0b0000000010000000;
   if (get(361)) v |= 0b0000000001000000;
   if (get(360)) v |= 0b0000000000100000;
   if (get(359)) v |= 0b0000000000010000;
   if (get(358)) v |= 0b0000000000001000;
   if (get(357)) v |= 0b0000000000000100;
   if (get(356)) v |= 0b0000000000000010;
   if (get(355)) v |= 0b0000000000000001;
   return v;
}

uint32_t ds_get_SP()
{
   uint32_t v = 0b0000000000000000;
   if (get(374)) v |= 0b1000000000000000;
   if (get(373)) v |= 0b0100000000000000;
   if (get(372)) v |= 0b0010000000000000;
   if (get(371)) v |= 0b0001000000000000;
   if (get(370)) v |= 0b0000100000000000;
   if (get(369)) v |= 0b0000010000000000;
   if (get(368)) v |= 0b0000001000000000;
   if (get(367)) v |= 0b0000000100000000;
   if (get(386)) v |= 0b0000000010000000;
   if (get(385)) v |= 0b0000000001000000;
   if (get(384)) v |= 0b0000000000100000;
   if (get(383)) v |= 0b0000000000010000;
   if (get(382)) v |= 0b0000000000001000;
   if (get(381)) v |= 0b0000000000000100;
   if (get(380)) v |= 0b0000000000000010;
   if (get(379)) v |= 0b0000000000000001;
   return v;
}

uint32_t ds_get_T1()
{
   uint32_t v = 0b0000000000000000;
   if (get(458)) v |= 0b1000000000000000;
   if (get(457)) v |= 0b0100000000000000;
   if (get(456)) v |= 0b0010000000000000;
   if (get(455)) v |= 0b0001000000000000;
   if (get(454)) v |= 0b0000100000000000;
   if (get(453)) v |= 0b0000010000000000;
   if (get(452)) v |= 0b0000001000000000;
   if (get(451)) v |= 0b0000000100000000;
   if (get(482)) v |= 0b0000000010000000;
   if (get(481)) v |= 0b0000000001000000;
   if (get(480)) v |= 0b0000000000100000;
   if (get(479)) v |= 0b0000000000010000;
   if (get(478)) v |= 0b0000000000001000;
   if (get(477)) v |= 0b0000000000000100;
   if (get(476)) v |= 0b0000000000000010;
   if (get(475)) v |= 0b0000000000000001;
   return v;
}

uint32_t ds_get_T2()
{
   uint32_t v = 0b0000000000000000;
   if (get(470)) v |= 0b1000000000000000;
   if (get(469)) v |= 0b0100000000000000;
   if (get(468)) v |= 0b0010000000000000;
   if (get(467)) v |= 0b0001000000000000;
   if (get(466)) v |= 0b0000100000000000;
   if (get(465)) v |= 0b0000010000000000;
   if (get(464)) v |= 0b0000001000000000;
   if (get(463)) v |= 0b0000000100000000;
   if (get(482)) v |= 0b0000000010000000;
   if (get(481)) v |= 0b0000000001000000;
   if (get(480)) v |= 0b0000000000100000;
   if (get(479)) v |= 0b0000000000010000;
   if (get(478)) v |= 0b0000000000001000;
   if (get(477)) v |= 0b0000000000000100;
   if (get(476)) v |= 0b0000000000000010;
   if (get(475)) v |= 0b0000000000000001;
   return v;
}

uint32_t ds_get_X()
{
   uint32_t v = 0b0000000000000000;
   if (get(398)) v |= 0b1000000000000000;
   if (get(397)) v |= 0b0100000000000000;
   if (get(396)) v |= 0b0010000000000000;
   if (get(395)) v |= 0b0001000000000000;
   if (get(394)) v |= 0b0000100000000000;
   if (get(393)) v |= 0b0000010000000000;
   if (get(392)) v |= 0b0000001000000000;
   if (get(391)) v |= 0b0000000100000000;
   if (get(410)) v |= 0b0000000010000000;
   if (get(409)) v |= 0b0000000001000000;
   if (get(408)) v |= 0b0000000000100000;
   if (get(407)) v |= 0b0000000000010000;
   if (get(406)) v |= 0b0000000000001000;
   if (get(405)) v |= 0b0000000000000100;
   if (get(404)) v |= 0b0000000000000010;
   if (get(403)) v |= 0b0000000000000001;
   return v;
}

uint32_t ds_get_Y()
{
   uint32_t v = 0b0000000000000000;
   if (get(422)) v |= 0b1000000000000000;
   if (get(421)) v |= 0b0100000000000000;
   if (get(420)) v |= 0b0010000000000000;
   if (get(419)) v |= 0b0001000000000000;
   if (get(418)) v |= 0b0000100000000000;
   if (get(417)) v |= 0b0000010000000000;
   if (get(416)) v |= 0b0000001000000000;
   if (get(415)) v |= 0b0000000100000000;
   if (get(434)) v |= 0b0000000010000000;
   if (get(433)) v |= 0b0000000001000000;
   if (get(432)) v |= 0b0000000000100000;
   if (get(431)) v |= 0b0000000000010000;
   if (get(430)) v |= 0b0000000000001000;
   if (get(429)) v |= 0b0000000000000100;
   if (get(428)) v |= 0b0000000000000010;
   if (get(427)) v |= 0b0000000000000001;
   return v;
}

uint32_t ds_get_busaddr()
{
   uint32_t v = 0b0000000000000000;
   if (get(724)) v |= 0b1000000000000000;
   if (get(723)) v |= 0b0100000000000000;
   if (get(722)) v |= 0b0010000000000000;
   if (get(721)) v |= 0b0001000000000000;
   if (get(720)) v |= 0b0000100000000000;
   if (get(719)) v |= 0b0000010000000000;
   if (get(718)) v |= 0b0000001000000000;
   if (get(717)) v |= 0b0000000100000000;
   if (get(716)) v |= 0b0000000010000000;
   if (get(715)) v |= 0b0000000001000000;
   if (get(714)) v |= 0b0000000000100000;
   if (get(713)) v |= 0b0000000000010000;
   if (get(712)) v |= 0b0000000000001000;
   if (get(711)) v |= 0b0000000000000100;
   if (get(710)) v |= 0b0000000000000010;
   if (get(709)) v |= 0b0000000000000001;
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
   if (get(212)) v |= 0b1000000000000000;
   if (get(211)) v |= 0b0100000000000000;
   if (get(210)) v |= 0b0010000000000000;
   if (get(209)) v |= 0b0001000000000000;
   if (get(208)) v |= 0b0000100000000000;
   if (get(207)) v |= 0b0000010000000000;
   if (get(206)) v |= 0b0000001000000000;
   if (get(205)) v |= 0b0000000100000000;
   if (get(204)) v |= 0b0000000010000000;
   if (get(203)) v |= 0b0000000001000000;
   if (get(202)) v |= 0b0000000000100000;
   if (get(201)) v |= 0b0000000000010000;
   if (get(200)) v |= 0b0000000000001000;
   if (get(199)) v |= 0b0000000000000100;
   if (get(198)) v |= 0b0000000000000010;
   if (get(197)) v |= 0b0000000000000001;
   return v;
}

uint32_t ds_get_flags()
{
   uint32_t v = 0b00000000;
   if (get(575)) v |= 0b00100000;
   if (get(615)) v |= 0b00010000;
   if (get(596)) v |= 0b00001000;
   if (get(590)) v |= 0b00000100;
   if (get(584)) v |= 0b00000010;
   if (get(613)) v |= 0b00000001;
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

uint8_t ds_get_ram(uint32_t address)
{
   return mem213[address&0b1111111111111111];
}

void ds_set_ram(uint32_t address, uint8_t data)
{
   mem213[address&0b1111111111111111] = data;
}

void ds_intercept_ram(void(*interceptor)(uint32_t address, uint8_t data))
{
   mem213interceptor = interceptor;
}

void ds_set_irq(int v)
{
   set(wiresnow, 5, v);
}

