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
	dev(cpu, CPU,  1)						\
	dev(hlt, HLT,  2)						\
	dev(irq, IRQ,  3)						\
	dev(mfp, MFP,  4)						\
	dev(psg, PSG,  5)						\
	dev(ram, RAM,  6)						\
	dev(reg, REG,  7)						\
	dev(rom, ROM,  8)						\
	dev(snd, SND,  9)						\
	dev(trp, TRP, 10)						\
	dev(wch, WCH, 11)						\
	dev(zro, ZRO, 12)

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
