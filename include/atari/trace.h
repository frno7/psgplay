// SPDX-License-Identifier: GPL-2.0
/*
 * Copyright (C) 2021 Fredrik Noring
 */

#ifndef ATARI_TRACE_H
#define ATARI_TRACE_H

#include <stdio.h>
#include <stdint.h>

#define TRACE_DEVICE(dev)						\
	dev(all, ALL,  0)						\
	dev(blt, BLT,  1)						\
	dev(cpu, CPU,  2)						\
	dev(hlt, HLT,  3)						\
	dev(irq, IRQ,  4)						\
	dev(mfp, MFP,  5)						\
	dev(psg, PSG,  6)						\
	dev(ram, RAM,  7)						\
	dev(reg, REG,  8)						\
	dev(rom, ROM,  9)						\
	dev(snd, SND, 10)						\
	dev(trp, TRP, 11)						\
	dev(wch, WCH, 12)						\
	dev(zro, ZRO, 13)

enum trace_device {
	TRACE_DEVICE_NONE = 0,
#define TRACE_DEVICE_ENUM(symbol_, label_, id_)				\
	TRACE_DEVICE_##label_ = !id_ ? -1 : 1 << (id_ - 1),
TRACE_DEVICE(TRACE_DEVICE_ENUM)
};

#define TRACE_ENABLE(trace_mode_, label_)				\
	((trace_mode_) && ((trace_mode_)->m & TRACE_DEVICE_ ## label_))

struct trace_mode {
	uint32_t m;
	FILE *file;
	const char *output;
	struct {
		uint32_t stack_bounds : 1;
	} once;
};

#endif /* ATARI_TRACE_H */
