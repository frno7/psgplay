// SPDX-License-Identifier: GPL-2.0
/*
 * Copyright (C) 2026 Fredrik Noring
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "toslibc/asm/machine.h"

#include "internal/compare.h"
#include "internal/macro.h"

#include "atari/bus.h"
#include "atari/device.h"
#include "atari/irq.h"
#include "atari/glue.h"
#include "atari/machine.h"
#include "atari/mfp.h"
#include "atari/mmu.h"
#include "atari/ram.h"
#include "atari/blitter.h"

#define BLITTER_FREQUENCY (ATARI_STE_EXT_OSC / 4)

static inline struct cf9092_clk cf9092_clk_from_device(
	struct device_cycle cycle)
{
	return cf9092_clk_cd(cycle.c, 1 /* FIXME */);
}

static void blitter_dma(struct machine *machine, const struct device *device)
{
	struct cf9092_module *cf9092 = &machine->blitter.cf9092;
	const struct device_cycle blitter_cycle = device_cycle(machine, device);
	struct cf9092_clk module_cycle =
		cf9092_clk_from_device(blitter_cycle);

	enum { max_dma_ops = 256 * 1024 };	/* FIXME: Lift limit */

	for (size_t i = 0; i < max_dma_ops; i++) {
		struct cf9092_event event = cf9092_event(cf9092, module_cycle);

		switch (event.e) {
		case CF9092_EVENT_IDLE:
			return;

		case CF9092_EVENT_DMA_RD:
			cf9092_dma_rd16(cf9092, module_cycle,
				dma_read_memory_16(machine, event.dma.address));

			machine->cpu.m68k.m68ki_remaining_cycles -= 1;
			continue;

		case CF9092_EVENT_DMA_WR:
			dma_write_memory_16(machine, event.dma.address,
				cf9092_dma_wr16(cf9092, module_cycle));

			machine->cpu.m68k.m68ki_remaining_cycles -= 1;
			continue;

		default:
			return;
		}
	}
}

static uint8_t blitter_rd_u8(struct machine *machine, const struct device *device,
	uint32_t dev_address)
{
	struct cf9092_module *cf9092 = &machine->blitter.cf9092;
	const struct device_cycle blitter_cycle = device_cycle(machine, device);
	struct cf9092_clk module_cycle =
		cf9092_clk_from_device(blitter_cycle);

	return cf9092_rd8(cf9092, module_cycle, dev_address);
}

static uint16_t blitter_rd_u16(struct machine *machine, const struct device *device,
	uint32_t dev_address)
{
	struct cf9092_module *cf9092 = &machine->blitter.cf9092;
	const struct device_cycle blitter_cycle = device_cycle(machine, device);
	struct cf9092_clk module_cycle =
		cf9092_clk_from_device(blitter_cycle);

	return cf9092_rd16(cf9092, module_cycle, dev_address);
}

static void blitter_wr_u8(struct machine *machine, const struct device *device,
	uint32_t dev_address, uint8_t data)
{
	struct cf9092_module *cf9092 = &machine->blitter.cf9092;
	const struct device_cycle blitter_cycle = device_cycle(machine, device);
	struct cf9092_clk module_cycle =
		cf9092_clk_from_device(blitter_cycle);

	cf9092_wr8(cf9092, module_cycle, dev_address, data);

	blitter_dma(machine, device);
}

static void blitter_wr_u16(struct machine *machine, const struct device *device,
	uint32_t dev_address, uint16_t data)
{
	struct cf9092_module *cf9092 = &machine->blitter.cf9092;
	const struct device_cycle blitter_cycle = device_cycle(machine, device);
	struct cf9092_clk module_cycle =
		cf9092_clk_from_device(blitter_cycle);

	cf9092_wr16(cf9092, module_cycle, dev_address, data);

	blitter_dma(machine, device);
}

static size_t blitter_id_u8(struct machine *machine, const struct device *device,
	uint32_t dev_address, char *buf, size_t size)
{
	const char *name;

	switch (dev_address) {
#define CF9092_REG8_NAME(register_, symbol_, label_, description_)	\
	case register_: name = #symbol_; break;
CF9092_REGS8(CF9092_REG8_NAME)
	default:
		name = "";
	}

	if (!name[0])
		snprintf(buf, size, "%2u", dev_address);
	else
		snprintf(buf, size, "%s", name);

	return strlen(buf);
}

static size_t blitter_id_u16(struct machine *machine, const struct device *device,
	uint32_t dev_address, char *buf, size_t size)
{
	const char *name;

	switch (dev_address) {
#define CF9092_REG16_NAME(register_, symbol_, label_, description_)	\
	case register_: name = #symbol_; break;
CF9092_REGS16(CF9092_REG16_NAME)
	default:
		name = "";
	}

	if (!name[0])
		snprintf(buf, size, "%2u", dev_address);
	else
		snprintf(buf, size, "%s", name);

	return strlen(buf);
}

static void blitter_reset(struct machine *machine, const struct device *device)
{
	struct cf9092_module *cf9092 = &machine->blitter.cf9092;
	const struct device_cycle blitter_cycle = device_cycle(machine, device);

	struct cf9092_clk module_cycle =
		cf9092_clk_from_device(blitter_cycle);

	*cf9092 = cf9092_init(module_cycle);
}

const struct device blitter_device = {
	.name = "blt",
	.clk = {
		.frequency = BLITTER_FREQUENCY,
		.divisor = 1
	},
	.bus = {
		.address = 0xff8a00,
		.size = 64,
	},
	.reset = blitter_reset,
	.rd_u8  = blitter_rd_u8,
	.rd_u16 = blitter_rd_u16,
	.wr_u8  = blitter_wr_u8,
	.wr_u16 = blitter_wr_u16,
	.id_u8  = blitter_id_u8,
	.id_u16 = blitter_id_u16,
};
