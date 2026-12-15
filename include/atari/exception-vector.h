// SPDX-License-Identifier: GPL-2.0

#ifndef ATARI_EXCEPTION_VECTOR_H
#define ATARI_EXCEPTION_VECTOR_H

#include "internal/types.h"

#define EXCEPTION_VECTOR(e)						\
	e(  0, "reset initial interrupt stack pointer")			\
	e(  1, "reset initial program counter")				\
	e(  2, "access fault")						\
	e(  3, "address error")						\
	e(  4, "illegal instruction")					\
	e(  5, "integer divide by zero")				\
	e(  6, "chk instruction")					\
	e(  7, "trapv instruction")					\
	e(  8, "privilege violation")					\
	e(  9, "trace")							\
	e( 10, "line 1010 emulator")					\
	e( 11, "line 1111 emulator")					\
	e( 12, "reserved")						\
	e( 13, "reserved")						\
	e( 14, "reserved")						\
	e( 15, "uninitialized interrupt")				\
	e( 16, "reserved")						\
	e( 17, "reserved")						\
	e( 18, "reserved")						\
	e( 19, "reserved")						\
	e( 20, "reserved")						\
	e( 21, "reserved")						\
	e( 22, "reserved")						\
	e( 23, "reserved")						\
	e( 24, "spurious interrupt")					\
	e( 25, "interrupt level 1")					\
	e( 26, "interrupt level 2 hbl")					\
	e( 27, "interrupt level 3")					\
	e( 28, "interrupt level 4 vbl")					\
	e( 29, "interrupt level 5")					\
	e( 30, "interrupt level 6 mfp")					\
	e( 31, "interrupt level 7")					\
	e( 32, "trap 0 -")						\
	e( 33, "trap 1 gemdos")						\
	e( 34, "trap 2 xgemdos")					\
	e( 35, "trap 3 -")						\
	e( 36, "trap 4 -")						\
	e( 37, "trap 5 -")						\
	e( 38, "trap 6 -")						\
	e( 39, "trap 7 -")						\
	e( 40, "trap 8 -")						\
	e( 41, "trap 9 -")						\
	e( 42, "trap 10 -")						\
	e( 43, "trap 11 -")						\
	e( 44, "trap 12 -")						\
	e( 45, "trap 13 bios")						\
	e( 46, "trap 14 xbios")						\
	e( 47, "trap 15 -")						\
	e( 48, "reserved")						\
	e( 49, "reserved")						\
	e( 50, "reserved")						\
	e( 51, "reserved")						\
	e( 52, "reserved")						\
	e( 53, "reserved")						\
	e( 54, "reserved")						\
	e( 55, "reserved")						\
	e( 56, "reserved")						\
	e( 57, "reserved")						\
	e( 58, "reserved")						\
	e( 59, "reserved")						\
	e( 60, "reserved")						\
	e( 61, "reserved")						\
	e( 62, "reserved")						\
	e( 63, "reserved")						\
	e( 64, "centronics busy")					\
	e( 65, "rs-232 carrier detect")					\
	e( 66, "rs-232 clear to send")					\
	e( 67, "blitter done")						\
	e( 68, "mfp timer d")						\
	e( 69, "mfp timer c")						\
	e( 70, "acia keyboard processor")				\
	e( 71, "polled fdc/hdc")					\
	e( 72, "mfp timer b")						\
	e( 73, "rs-232 transmit error")					\
	e( 74, "rs-232 transmit buffer empty")				\
	e( 75, "rs-232 receive error")					\
	e( 76, "rs-232 receive buffer full")				\
	e( 77, "mfp timer a")						\
	e( 78, "rs-232 ring indicator")					\
	e( 79, "monochrome monitor detect")				\
	e( 80, "reserved")						\
	e( 81, "reserved")						\
	e( 82, "reserved")						\
	e( 83, "reserved")						\
	e( 84, "reserved")						\
	e( 85, "reserved")						\
	e( 86, "reserved")						\
	e( 87, "reserved")						\
	e( 88, "reserved")						\
	e( 89, "reserved")						\
	e( 90, "reserved")						\
	e( 91, "reserved")						\
	e( 92, "reserved")						\
	e( 93, "reserved")						\
	e( 94, "reserved")						\
	e( 95, "reserved")						\
	e( 96, "reserved")						\
	e( 97, "reserved")						\
	e( 98, "reserved")						\
	e( 99, "reserved")						\
	e(100, "reserved")						\
	e(101, "reserved")						\
	e(102, "reserved")						\
	e(103, "reserved")						\
	e(104, "reserved")						\
	e(105, "reserved")						\
	e(106, "reserved")						\
	e(107, "reserved")						\
	e(108, "reserved")						\
	e(109, "reserved")						\
	e(110, "reserved")						\
	e(111, "reserved")						\
	e(112, "reserved")						\
	e(113, "reserved")						\
	e(114, "reserved")						\
	e(115, "reserved")						\
	e(116, "reserved")						\
	e(117, "reserved")						\
	e(118, "reserved")						\
	e(119, "reserved")						\
	e(120, "reserved")						\
	e(121, "reserved")						\
	e(122, "reserved")						\
	e(123, "reserved")						\
	e(124, "reserved")						\
	e(125, "reserved")						\
	e(126, "reserved")						\
	e(127, "reserved")						\

const char *exception_vector_description(uint32_t address);

#endif /* ATARI_EXCEPTION_VECTOR_H */
