/* Exercise constant folding of compares between two constants: all integer
** types and their edge values, each compared both ways round with all six
** operators. Left operands here: signed char, unsigned char.
** The expected results follow the usual arithmetic conversions with 16-bit
** int and 32-bit long, and match what the same compares give at runtime.
** A compare that folds correctly leaves no code behind.
** Plain char is not tested: its signedness depends on --signed-chars.
**
** License: Public Domain
**
** This software is provided 'as-is', without any express or implied warranty.
** In no event will the authors be held liable for any damages arising from
** the use of this software.
*/

#include <stdio.h>
#include <stdlib.h>

#pragma warn(const-comparison, off)
#pragma warn(unreachable-code, off)
/* TODO: the unsuffixed literals still cause "Integer constant implies
** signed/unsigned long" warnings; there is no pragma to silence those.
*/


static unsigned failures = 0;

/* Results of v1 op v2 for <, <=, >, >=, ==, != (bits 0-5), then of v2 op v1 (bits 6-11) */
#define RESULTS(v1, v2) \
    (((v1) <  (v2)) | ((v1) <= (v2)) << 1 | ((v1) >  (v2)) << 2 | \
     ((v1) >= (v2)) << 3 | ((v1) == (v2)) << 4 | ((v1) != (v2)) << 5 | \
     ((v2) <  (v1)) << 6 | ((v2) <= (v1)) << 7 | ((v2) >  (v1)) << 8 | \
     ((v2) >= (v1)) << 9 | ((v2) == (v1)) << 10 | ((v2) != (v1)) << 11)

#define LESS     0xB23
#define EQUAL    0x69A
#define GREATER  0x8EC

#define CHECK(id, v1, want, v2) \
    if (RESULTS(v1, v2) != (want)) { \
        fail(id, RESULTS(v1, v2), want); \
    }

static void fail(unsigned id, unsigned got, unsigned want)
{
    ++failures;
    printf("failure %u (left %u, right %u): got %03X, want %03X\n", id, id / 100, id % 100, got, want);
}

static void schar_0(void)
{
    CHECK(100, (signed char)-128, EQUAL, (signed char)-128)
    CHECK(101, (signed char)-128, LESS, (signed char)-1)
    CHECK(102, (signed char)-128, LESS, (signed char)0)
    CHECK(103, (signed char)-128, LESS, (signed char)127)
    CHECK(104, (signed char)-128, LESS, (unsigned char)0)
    CHECK(105, (signed char)-128, LESS, (unsigned char)255)
    CHECK(106, (signed char)-128, GREATER, (short)-32768L)
    CHECK(107, (signed char)-128, LESS, (short)-1)
    CHECK(108, (signed char)-128, LESS, (short)0)
    CHECK(109, (signed char)-128, LESS, (short)32767)
    CHECK(110, (signed char)-128, GREATER, (unsigned short)0)
    CHECK(111, (signed char)-128, LESS, (unsigned short)65535L)
    CHECK(112, (signed char)-128, GREATER, (int)-32768L)
    CHECK(113, (signed char)-128, LESS, (int)-1)
    CHECK(114, (signed char)-128, LESS, (int)0)
    CHECK(115, (signed char)-128, LESS, (int)1)
    CHECK(116, (signed char)-128, LESS, (int)32767)
    CHECK(117, (signed char)-128, GREATER, (unsigned)0U)
    CHECK(118, (signed char)-128, GREATER, (unsigned)1U)
    CHECK(119, (signed char)-128, GREATER, (unsigned)32768U)
    CHECK(120, (signed char)-128, LESS, (unsigned)65535U)
    CHECK(121, (signed char)-128, GREATER, (long)(-2147483647L - 1))
    CHECK(122, (signed char)-128, GREATER, (long)-65536L)
    CHECK(123, (signed char)-128, GREATER, (long)-32769L)
    CHECK(124, (signed char)-128, LESS, (long)-1L)
    CHECK(125, (signed char)-128, LESS, (long)0L)
    CHECK(126, (signed char)-128, LESS, (long)65535L)
    CHECK(127, (signed char)-128, LESS, (long)65536L)
    CHECK(128, (signed char)-128, LESS, (long)2147483647L)
    CHECK(129, (signed char)-128, GREATER, (unsigned long)0UL)
    CHECK(130, (signed char)-128, GREATER, (unsigned long)65535UL)
    CHECK(131, (signed char)-128, GREATER, (unsigned long)65536UL)
    CHECK(132, (signed char)-128, GREATER, (unsigned long)2147483648UL)
    CHECK(133, (signed char)-128, LESS, (unsigned long)4294967295UL)
    CHECK(134, (signed char)-128, LESS, 32767)
    CHECK(135, (signed char)-128, LESS, 32768)
    CHECK(136, (signed char)-128, LESS, 65535)
    CHECK(137, (signed char)-128, LESS, 65536)
    CHECK(138, (signed char)-128, LESS, 2147483647)
    CHECK(139, (signed char)-128, GREATER, 2147483648)
    CHECK(140, (signed char)-128, LESS, 4294967295)
    CHECK(141, (signed char)-128, LESS, 0x7FFF)
    CHECK(142, (signed char)-128, GREATER, 0x8000)
    CHECK(143, (signed char)-128, LESS, 0xFFFF)
    CHECK(144, (signed char)-128, LESS, 0x10000)
    CHECK(145, (signed char)-128, LESS, 0x7FFFFFFF)
    CHECK(146, (signed char)-128, GREATER, 0x80000000)
    CHECK(147, (signed char)-128, LESS, 0xFFFFFFFF)
}

static void schar_1(void)
{
    CHECK(200, (signed char)-1, GREATER, (signed char)-128)
    CHECK(201, (signed char)-1, EQUAL, (signed char)-1)
    CHECK(202, (signed char)-1, LESS, (signed char)0)
    CHECK(203, (signed char)-1, LESS, (signed char)127)
    CHECK(204, (signed char)-1, LESS, (unsigned char)0)
    CHECK(205, (signed char)-1, LESS, (unsigned char)255)
    CHECK(206, (signed char)-1, GREATER, (short)-32768L)
    CHECK(207, (signed char)-1, EQUAL, (short)-1)
    CHECK(208, (signed char)-1, LESS, (short)0)
    CHECK(209, (signed char)-1, LESS, (short)32767)
    CHECK(210, (signed char)-1, GREATER, (unsigned short)0)
    CHECK(211, (signed char)-1, EQUAL, (unsigned short)65535L)
    CHECK(212, (signed char)-1, GREATER, (int)-32768L)
    CHECK(213, (signed char)-1, EQUAL, (int)-1)
    CHECK(214, (signed char)-1, LESS, (int)0)
    CHECK(215, (signed char)-1, LESS, (int)1)
    CHECK(216, (signed char)-1, LESS, (int)32767)
    CHECK(217, (signed char)-1, GREATER, (unsigned)0U)
    CHECK(218, (signed char)-1, GREATER, (unsigned)1U)
    CHECK(219, (signed char)-1, GREATER, (unsigned)32768U)
    CHECK(220, (signed char)-1, EQUAL, (unsigned)65535U)
    CHECK(221, (signed char)-1, GREATER, (long)(-2147483647L - 1))
    CHECK(222, (signed char)-1, GREATER, (long)-65536L)
    CHECK(223, (signed char)-1, GREATER, (long)-32769L)
    CHECK(224, (signed char)-1, EQUAL, (long)-1L)
    CHECK(225, (signed char)-1, LESS, (long)0L)
    CHECK(226, (signed char)-1, LESS, (long)65535L)
    CHECK(227, (signed char)-1, LESS, (long)65536L)
    CHECK(228, (signed char)-1, LESS, (long)2147483647L)
    CHECK(229, (signed char)-1, GREATER, (unsigned long)0UL)
    CHECK(230, (signed char)-1, GREATER, (unsigned long)65535UL)
    CHECK(231, (signed char)-1, GREATER, (unsigned long)65536UL)
    CHECK(232, (signed char)-1, GREATER, (unsigned long)2147483648UL)
    CHECK(233, (signed char)-1, EQUAL, (unsigned long)4294967295UL)
    CHECK(234, (signed char)-1, LESS, 32767)
    CHECK(235, (signed char)-1, LESS, 32768)
    CHECK(236, (signed char)-1, LESS, 65535)
    CHECK(237, (signed char)-1, LESS, 65536)
    CHECK(238, (signed char)-1, LESS, 2147483647)
    CHECK(239, (signed char)-1, GREATER, 2147483648)
    CHECK(240, (signed char)-1, EQUAL, 4294967295)
    CHECK(241, (signed char)-1, LESS, 0x7FFF)
    CHECK(242, (signed char)-1, GREATER, 0x8000)
    CHECK(243, (signed char)-1, EQUAL, 0xFFFF)
    CHECK(244, (signed char)-1, LESS, 0x10000)
    CHECK(245, (signed char)-1, LESS, 0x7FFFFFFF)
    CHECK(246, (signed char)-1, GREATER, 0x80000000)
    CHECK(247, (signed char)-1, EQUAL, 0xFFFFFFFF)
}

static void schar_2(void)
{
    CHECK(300, (signed char)0, GREATER, (signed char)-128)
    CHECK(301, (signed char)0, GREATER, (signed char)-1)
    CHECK(302, (signed char)0, EQUAL, (signed char)0)
    CHECK(303, (signed char)0, LESS, (signed char)127)
    CHECK(304, (signed char)0, EQUAL, (unsigned char)0)
    CHECK(305, (signed char)0, LESS, (unsigned char)255)
    CHECK(306, (signed char)0, GREATER, (short)-32768L)
    CHECK(307, (signed char)0, GREATER, (short)-1)
    CHECK(308, (signed char)0, EQUAL, (short)0)
    CHECK(309, (signed char)0, LESS, (short)32767)
    CHECK(310, (signed char)0, EQUAL, (unsigned short)0)
    CHECK(311, (signed char)0, LESS, (unsigned short)65535L)
    CHECK(312, (signed char)0, GREATER, (int)-32768L)
    CHECK(313, (signed char)0, GREATER, (int)-1)
    CHECK(314, (signed char)0, EQUAL, (int)0)
    CHECK(315, (signed char)0, LESS, (int)1)
    CHECK(316, (signed char)0, LESS, (int)32767)
    CHECK(317, (signed char)0, EQUAL, (unsigned)0U)
    CHECK(318, (signed char)0, LESS, (unsigned)1U)
    CHECK(319, (signed char)0, LESS, (unsigned)32768U)
    CHECK(320, (signed char)0, LESS, (unsigned)65535U)
    CHECK(321, (signed char)0, GREATER, (long)(-2147483647L - 1))
    CHECK(322, (signed char)0, GREATER, (long)-65536L)
    CHECK(323, (signed char)0, GREATER, (long)-32769L)
    CHECK(324, (signed char)0, GREATER, (long)-1L)
    CHECK(325, (signed char)0, EQUAL, (long)0L)
    CHECK(326, (signed char)0, LESS, (long)65535L)
    CHECK(327, (signed char)0, LESS, (long)65536L)
    CHECK(328, (signed char)0, LESS, (long)2147483647L)
    CHECK(329, (signed char)0, EQUAL, (unsigned long)0UL)
    CHECK(330, (signed char)0, LESS, (unsigned long)65535UL)
    CHECK(331, (signed char)0, LESS, (unsigned long)65536UL)
    CHECK(332, (signed char)0, LESS, (unsigned long)2147483648UL)
    CHECK(333, (signed char)0, LESS, (unsigned long)4294967295UL)
    CHECK(334, (signed char)0, LESS, 32767)
    CHECK(335, (signed char)0, LESS, 32768)
    CHECK(336, (signed char)0, LESS, 65535)
    CHECK(337, (signed char)0, LESS, 65536)
    CHECK(338, (signed char)0, LESS, 2147483647)
    CHECK(339, (signed char)0, LESS, 2147483648)
    CHECK(340, (signed char)0, LESS, 4294967295)
    CHECK(341, (signed char)0, LESS, 0x7FFF)
    CHECK(342, (signed char)0, LESS, 0x8000)
    CHECK(343, (signed char)0, LESS, 0xFFFF)
    CHECK(344, (signed char)0, LESS, 0x10000)
    CHECK(345, (signed char)0, LESS, 0x7FFFFFFF)
    CHECK(346, (signed char)0, LESS, 0x80000000)
    CHECK(347, (signed char)0, LESS, 0xFFFFFFFF)
}

static void schar_3(void)
{
    CHECK(400, (signed char)127, GREATER, (signed char)-128)
    CHECK(401, (signed char)127, GREATER, (signed char)-1)
    CHECK(402, (signed char)127, GREATER, (signed char)0)
    CHECK(403, (signed char)127, EQUAL, (signed char)127)
    CHECK(404, (signed char)127, GREATER, (unsigned char)0)
    CHECK(405, (signed char)127, LESS, (unsigned char)255)
    CHECK(406, (signed char)127, GREATER, (short)-32768L)
    CHECK(407, (signed char)127, GREATER, (short)-1)
    CHECK(408, (signed char)127, GREATER, (short)0)
    CHECK(409, (signed char)127, LESS, (short)32767)
    CHECK(410, (signed char)127, GREATER, (unsigned short)0)
    CHECK(411, (signed char)127, LESS, (unsigned short)65535L)
    CHECK(412, (signed char)127, GREATER, (int)-32768L)
    CHECK(413, (signed char)127, GREATER, (int)-1)
    CHECK(414, (signed char)127, GREATER, (int)0)
    CHECK(415, (signed char)127, GREATER, (int)1)
    CHECK(416, (signed char)127, LESS, (int)32767)
    CHECK(417, (signed char)127, GREATER, (unsigned)0U)
    CHECK(418, (signed char)127, GREATER, (unsigned)1U)
    CHECK(419, (signed char)127, LESS, (unsigned)32768U)
    CHECK(420, (signed char)127, LESS, (unsigned)65535U)
    CHECK(421, (signed char)127, GREATER, (long)(-2147483647L - 1))
    CHECK(422, (signed char)127, GREATER, (long)-65536L)
    CHECK(423, (signed char)127, GREATER, (long)-32769L)
    CHECK(424, (signed char)127, GREATER, (long)-1L)
    CHECK(425, (signed char)127, GREATER, (long)0L)
    CHECK(426, (signed char)127, LESS, (long)65535L)
    CHECK(427, (signed char)127, LESS, (long)65536L)
    CHECK(428, (signed char)127, LESS, (long)2147483647L)
    CHECK(429, (signed char)127, GREATER, (unsigned long)0UL)
    CHECK(430, (signed char)127, LESS, (unsigned long)65535UL)
    CHECK(431, (signed char)127, LESS, (unsigned long)65536UL)
    CHECK(432, (signed char)127, LESS, (unsigned long)2147483648UL)
    CHECK(433, (signed char)127, LESS, (unsigned long)4294967295UL)
    CHECK(434, (signed char)127, LESS, 32767)
    CHECK(435, (signed char)127, LESS, 32768)
    CHECK(436, (signed char)127, LESS, 65535)
    CHECK(437, (signed char)127, LESS, 65536)
    CHECK(438, (signed char)127, LESS, 2147483647)
    CHECK(439, (signed char)127, LESS, 2147483648)
    CHECK(440, (signed char)127, LESS, 4294967295)
    CHECK(441, (signed char)127, LESS, 0x7FFF)
    CHECK(442, (signed char)127, LESS, 0x8000)
    CHECK(443, (signed char)127, LESS, 0xFFFF)
    CHECK(444, (signed char)127, LESS, 0x10000)
    CHECK(445, (signed char)127, LESS, 0x7FFFFFFF)
    CHECK(446, (signed char)127, LESS, 0x80000000)
    CHECK(447, (signed char)127, LESS, 0xFFFFFFFF)
}

static void uchar_0(void)
{
    CHECK(500, (unsigned char)0, GREATER, (signed char)-128)
    CHECK(501, (unsigned char)0, GREATER, (signed char)-1)
    CHECK(502, (unsigned char)0, EQUAL, (signed char)0)
    CHECK(503, (unsigned char)0, LESS, (signed char)127)
    CHECK(504, (unsigned char)0, EQUAL, (unsigned char)0)
    CHECK(505, (unsigned char)0, LESS, (unsigned char)255)
    CHECK(506, (unsigned char)0, GREATER, (short)-32768L)
    CHECK(507, (unsigned char)0, GREATER, (short)-1)
    CHECK(508, (unsigned char)0, EQUAL, (short)0)
    CHECK(509, (unsigned char)0, LESS, (short)32767)
    CHECK(510, (unsigned char)0, EQUAL, (unsigned short)0)
    CHECK(511, (unsigned char)0, LESS, (unsigned short)65535L)
    CHECK(512, (unsigned char)0, GREATER, (int)-32768L)
    CHECK(513, (unsigned char)0, GREATER, (int)-1)
    CHECK(514, (unsigned char)0, EQUAL, (int)0)
    CHECK(515, (unsigned char)0, LESS, (int)1)
    CHECK(516, (unsigned char)0, LESS, (int)32767)
    CHECK(517, (unsigned char)0, EQUAL, (unsigned)0U)
    CHECK(518, (unsigned char)0, LESS, (unsigned)1U)
    CHECK(519, (unsigned char)0, LESS, (unsigned)32768U)
    CHECK(520, (unsigned char)0, LESS, (unsigned)65535U)
    CHECK(521, (unsigned char)0, GREATER, (long)(-2147483647L - 1))
    CHECK(522, (unsigned char)0, GREATER, (long)-65536L)
    CHECK(523, (unsigned char)0, GREATER, (long)-32769L)
    CHECK(524, (unsigned char)0, GREATER, (long)-1L)
    CHECK(525, (unsigned char)0, EQUAL, (long)0L)
    CHECK(526, (unsigned char)0, LESS, (long)65535L)
    CHECK(527, (unsigned char)0, LESS, (long)65536L)
    CHECK(528, (unsigned char)0, LESS, (long)2147483647L)
    CHECK(529, (unsigned char)0, EQUAL, (unsigned long)0UL)
    CHECK(530, (unsigned char)0, LESS, (unsigned long)65535UL)
    CHECK(531, (unsigned char)0, LESS, (unsigned long)65536UL)
    CHECK(532, (unsigned char)0, LESS, (unsigned long)2147483648UL)
    CHECK(533, (unsigned char)0, LESS, (unsigned long)4294967295UL)
    CHECK(534, (unsigned char)0, LESS, 32767)
    CHECK(535, (unsigned char)0, LESS, 32768)
    CHECK(536, (unsigned char)0, LESS, 65535)
    CHECK(537, (unsigned char)0, LESS, 65536)
    CHECK(538, (unsigned char)0, LESS, 2147483647)
    CHECK(539, (unsigned char)0, LESS, 2147483648)
    CHECK(540, (unsigned char)0, LESS, 4294967295)
    CHECK(541, (unsigned char)0, LESS, 0x7FFF)
    CHECK(542, (unsigned char)0, LESS, 0x8000)
    CHECK(543, (unsigned char)0, LESS, 0xFFFF)
    CHECK(544, (unsigned char)0, LESS, 0x10000)
    CHECK(545, (unsigned char)0, LESS, 0x7FFFFFFF)
    CHECK(546, (unsigned char)0, LESS, 0x80000000)
    CHECK(547, (unsigned char)0, LESS, 0xFFFFFFFF)
}

static void uchar_1(void)
{
    CHECK(600, (unsigned char)255, GREATER, (signed char)-128)
    CHECK(601, (unsigned char)255, GREATER, (signed char)-1)
    CHECK(602, (unsigned char)255, GREATER, (signed char)0)
    CHECK(603, (unsigned char)255, GREATER, (signed char)127)
    CHECK(604, (unsigned char)255, GREATER, (unsigned char)0)
    CHECK(605, (unsigned char)255, EQUAL, (unsigned char)255)
    CHECK(606, (unsigned char)255, GREATER, (short)-32768L)
    CHECK(607, (unsigned char)255, GREATER, (short)-1)
    CHECK(608, (unsigned char)255, GREATER, (short)0)
    CHECK(609, (unsigned char)255, LESS, (short)32767)
    CHECK(610, (unsigned char)255, GREATER, (unsigned short)0)
    CHECK(611, (unsigned char)255, LESS, (unsigned short)65535L)
    CHECK(612, (unsigned char)255, GREATER, (int)-32768L)
    CHECK(613, (unsigned char)255, GREATER, (int)-1)
    CHECK(614, (unsigned char)255, GREATER, (int)0)
    CHECK(615, (unsigned char)255, GREATER, (int)1)
    CHECK(616, (unsigned char)255, LESS, (int)32767)
    CHECK(617, (unsigned char)255, GREATER, (unsigned)0U)
    CHECK(618, (unsigned char)255, GREATER, (unsigned)1U)
    CHECK(619, (unsigned char)255, LESS, (unsigned)32768U)
    CHECK(620, (unsigned char)255, LESS, (unsigned)65535U)
    CHECK(621, (unsigned char)255, GREATER, (long)(-2147483647L - 1))
    CHECK(622, (unsigned char)255, GREATER, (long)-65536L)
    CHECK(623, (unsigned char)255, GREATER, (long)-32769L)
    CHECK(624, (unsigned char)255, GREATER, (long)-1L)
    CHECK(625, (unsigned char)255, GREATER, (long)0L)
    CHECK(626, (unsigned char)255, LESS, (long)65535L)
    CHECK(627, (unsigned char)255, LESS, (long)65536L)
    CHECK(628, (unsigned char)255, LESS, (long)2147483647L)
    CHECK(629, (unsigned char)255, GREATER, (unsigned long)0UL)
    CHECK(630, (unsigned char)255, LESS, (unsigned long)65535UL)
    CHECK(631, (unsigned char)255, LESS, (unsigned long)65536UL)
    CHECK(632, (unsigned char)255, LESS, (unsigned long)2147483648UL)
    CHECK(633, (unsigned char)255, LESS, (unsigned long)4294967295UL)
    CHECK(634, (unsigned char)255, LESS, 32767)
    CHECK(635, (unsigned char)255, LESS, 32768)
    CHECK(636, (unsigned char)255, LESS, 65535)
    CHECK(637, (unsigned char)255, LESS, 65536)
    CHECK(638, (unsigned char)255, LESS, 2147483647)
    CHECK(639, (unsigned char)255, LESS, 2147483648)
    CHECK(640, (unsigned char)255, LESS, 4294967295)
    CHECK(641, (unsigned char)255, LESS, 0x7FFF)
    CHECK(642, (unsigned char)255, LESS, 0x8000)
    CHECK(643, (unsigned char)255, LESS, 0xFFFF)
    CHECK(644, (unsigned char)255, LESS, 0x10000)
    CHECK(645, (unsigned char)255, LESS, 0x7FFFFFFF)
    CHECK(646, (unsigned char)255, LESS, 0x80000000)
    CHECK(647, (unsigned char)255, LESS, 0xFFFFFFFF)
}

int main(void)
{
    schar_0();
    schar_1();
    schar_2();
    schar_3();
    uchar_0();
    uchar_1();

    if (failures != 0) {
        printf("%u failures\n", failures);
    }
    return failures != 0 ? EXIT_FAILURE : EXIT_SUCCESS;
}
