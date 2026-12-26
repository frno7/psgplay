// SPDX-License-Identifier: GPL-2.0
/*
 * Copyright (C) 2019 Fredrik Noring
 */

#ifndef PSGPLAY_SNDH_H
#define PSGPLAY_SNDH_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define SNDH_PROLOGUE_SIZE 20

#define SNDH_FLAG(f)							\
	f('0', EDMA6,   "STE DMA 6.26 kHz")				\
	f('1', EDMA12,  "STE DMA 12.5 kHz")				\
	f('2', EDMA25,  "STE DMA 25.0 kHz")				\
	f('3', EDMA50,  "STE DMA 50.1 kHz")				\
	f('4', FDMA12,  "Falcon DMA 12.3 kHz")				\
	f('5', FDMA14,  "Falcon DMA 14.0 kHz")				\
	f('6', FDMA16,  "Falcon DMA 16.4 kHz")				\
	f('7', FDMA19,  "Falcon DMA 19.7 kHz")				\
	f('8', FDMA24,  "Falcon DMA 24.6 kHz")				\
	f('9', FDMA32,  "Falcon DMA 32.8 kHz")				\
	f('A', FDMA49,  "Falcon DMA 49.2 kHz")				\
	f('B', BLITTER, "Blitter")					\
	f('C', 68020,   "68020")					\
	f('F', FILTER,  "Filters")					\
	f('S', STEREO,  "Stereo")					\
	f('a', MFP_TA,  "MFP timer A")					\
	f('b', MFP_TB,  "MFP timer B")					\
	f('c', MFP_TC,  "MFP timer C")					\
	f('d', MFP_TD,  "MFP timer D")					\
	f('e', STE,     "Atari STE")					\
	f('f', SFX,     "SFX")						\
	f('g', DIGITAL, "Digital")					\
	f('h', HBL,     "Horizontal blank")				\
	f('j', JINGLES, "Jingles")					\
	f('k', KILLSYS, "Kill System")					\
	f('l', LMC1992, "LMC1992")					\
	f('p', AGA,     "Amiga AGA")					\
	f('s', DSP56K,  "DSP 56001")					\
	f('t', BLITTER, "Blitter")					\
	f('x', SFX,     "SFX")						\
	f('y', YM2149,  "YM2149")

/**
 * enum sndh_timer_type - SNDH timer type
 * @SNDH_TIMER_A: MFP timer A
 * @SNDH_TIMER_B: MFP timer B
 * @SNDH_TIMER_C: MFP timer C
 * @SNDH_TIMER_D: MFP timer D
 * @SNDH_TIMER_V: vertical blank (VBL)
 */
enum sndh_timer_type {
	SNDH_TIMER_A = 'A',
	SNDH_TIMER_B = 'B',
	SNDH_TIMER_C = 'C',
	SNDH_TIMER_D = 'D',
	SNDH_TIMER_V = 'V',
};

/**
 * struct sndh_timer - SNDH timer type and frequency
 * @type: type of SNDH timer
 * @frequency: timer frequency in Hz
 */
struct sndh_timer {
	enum sndh_timer_type type;
	int frequency;
};

/**
 * sndh_identify - is data SNDH?
 * @data: data
 * @size: size of data in octets, or greater
 *
 * Return: %true if data seems to be SNDH, otherwise %false.
 */
bool sndh_identify(const void *data, size_t size);

/**
 * sndh_tag_subtune_count - get SNDH subtune count
 * @subtune_count: SNDH subtune count result, if determined
 * @data: SNDH data
 * @size: size of SNDH data in octets
 *
 * Return: %true on success, otherwise %false.
 */
bool sndh_tag_subtune_count(int *subtune_count,
	const void *data, const size_t size);

/**
 * sndh_tag_default_subtune - get SNDH default subtune
 * @default_subtune: default SNDH subtune result, if determined
 * @data: SNDH data
 * @size: size of SNDH data in octets
 *
 * Return: %true on success, otherwise %false.
 */
bool sndh_tag_default_subtune(int *default_subtune,
	const void *data, const size_t size);

/**
 * sndh_tag_subtune_time - get SNDH subtune duration time
 * @duration: result of SNDH subtune duration in seconds, if determined
 * @subtune: subtune number, from 1
 * @data: SNDH data
 * @size: size of SNDH data in octets
 *
 * Return: %true on success, otherwise %false.
 */
bool sndh_tag_subtune_time(float *duration, int subtune,
	const void *data, const size_t size);

/**
 * sndh_tag_timer - get SNDH timer
 * @timer: SNDH timer result, if determined
 * @data: SNDH data
 * @size: size of SNDH data in octets
 *
 * Return: %true on success, otherwise %false.
 */
bool sndh_tag_timer(struct sndh_timer *timer,
	const void *data, const size_t size);

/**
 * sndh_tag_title - get SNDH title
 * @title: SNDH title result, UTF-8 encoded, if determined
 * @length: maximum length of title buffer including %NUL
 * @data: SNDH data
 * @size: size of SNDH data in octets
 *
 * Return: %true on success, otherwise %false.
 */
bool sndh_tag_title(char *title, size_t length,
	const void *data, const size_t size);

/**
 * sndh_tag_composer - get SNDH composer
 * @composer: SNDH composer result, UTF-8 encoded, if determined
 * @length: maximum length of composer buffer including %NUL
 * @data: SNDH data
 * @size: size of SNDH data in octets
 *
 * Return: %true on success, otherwise %false.
 */
bool sndh_tag_composer(char *composer, size_t length,
	const void *data, const size_t size);

/**
 * sndh_tag_year - get SNDH year
 * @year: SNDH year result, typically an integer string, if determined
 * @length: maximum length of year buffer including %NUL
 * @data: SNDH data
 * @size: size of SNDH data in octets
 *
 * Return: %true on success, otherwise %false.
 */
bool sndh_tag_year(char *year, size_t length,
	const void *data, const size_t size);

/**
 * sndh_tag_subtune_name - get SNDH subtune name
 * @name: SNDH subtune name result, UTF-8 encoded, if determined
 * @length: maximum length of name buffer including %NUL
 * @subtune: subtune number, from 1
 * @data: SNDH data
 * @size: size of SNDH data in octets
 *
 * Return: %true on success, otherwise %false.
 */
bool sndh_tag_subtune_name(char *name, size_t length,
	int subtune, const void *data, const size_t size);

/**
 * sndh_init_address - SNDH init address relative start of data
 * @data: SNDH data
 * @size: size of SNDH data in octets
 *
 * Return: Address offset relative start of data, otherwise zero.
 */
size_t sndh_init_address(const void *data, const size_t size);

/**
 * sndh_exit_address - SNDH exit address relative start of data
 * @data: SNDH data
 * @size: size of SNDH data in octets
 *
 * Return: Address offset relative start of data, otherwise zero.
 */
size_t sndh_exit_address(const void *data, const size_t size);

/**
 * sndh_play_address - SNDH play address relative start of data
 * @data: SNDH data
 * @size: size of SNDH data in octets
 *
 * Return: Address offset relative start of data, otherwise zero.
 */
size_t sndh_play_address(const void *data, const size_t size);

#if !defined(__cplusplus) /* Advanced SNDH tag API is not yet ready for C++. */

/**
 * DOC: Advanced SNDH tag iteration
 *
 * The following optional functions can be used to iterate over SNDH tags.
 */

/**
 * sndh_tag_name - SNDH tag name
 *
 * Use with sndh_for_each_tag(),
 * sndh_for_each_tag_with_diagnostic(),
 * sndh_for_each_tag_with_header_size() or
 * sndh_for_each_tag_with_header_size_and_diagnostic().
 */
#define sndh_tag_name (sndh_cursor__.tag->name)

/**
 * sndh_tag_text - SNDH tag UTF-8 text representation
 *
 * Use with sndh_for_each_tag(),
 * sndh_for_each_tag_with_diagnostic(),
 * sndh_for_each_tag_with_header_size() or
 * sndh_for_each_tag_with_header_size_and_diagnostic().
 */
#define sndh_tag_text (sndh_cursor__.text)

/**
 * sndh_tag_value - SNDH tag raw string representation
 *
 * Use with sndh_for_each_tag(),
 * sndh_for_each_tag_with_diagnostic(),
 * sndh_for_each_tag_with_header_size() or
 * sndh_for_each_tag_with_header_size_and_diagnostic().
 */
#define sndh_tag_value (sndh_cursor__.value)

/**
 * sndh_tag_integer - SNDH tag integer representation
 *
 * Use with sndh_for_each_tag(),
 * sndh_for_each_tag_with_diagnostic(),
 * sndh_for_each_tag_with_header_size() or
 * sndh_for_each_tag_with_header_size_and_diagnostic().
 */
#define sndh_tag_integer (sndh_cursor__.integer)

/**
 * sndh_for_each_tag - iterate over SNDH tags
 * @data: SNDH data
 * @size: size of SNDH data in octets
 *
 * Note: Some tags such as "TIME" and "!#SN" may have multiple values
 * and may be given more than once.
 *
 * Example: Print all SNDH tags:
 *  sndh_for_each_tag (sndh_data, sndh_size)
 *          printf("%s %s\n", sndh_tag_name, sndh_tag_text);
 */
#define sndh_for_each_tag(data, size)					\
	sndh_for_each_tag_with_header_size_and_diagnostic((data), (size), NULL, NULL)

/**
 * sndh_for_each_tag_with_diagnostic - iterate over SNDH tags with diagnostic
 * @data: SNDH data
 * @size: size of SNDH data in octets
 * @diag: pointer to &struct sndh_diagnostic with callbacks, or %NULL to ignore
 *
 * Note: Some tags such as "TIME" and "!#SN" may have multiple values
 * and may be given more than once.
 */
#define sndh_for_each_tag_with_diagnostic(data, size, diag)		\
	sndh_for_each_tag_with_header_size_and_diagnostic((data), (size), NULL, (diag))

/**
 * sndh_for_each_tag_with_header_size - iterate over SNDH tags and compute SNDH header size
 * @data: SNDH data
 * @size: size of SNDH data in octets
 * @header_size: pointer to &size_t to store SNDH header size, or %NULL to ignore
 *
 * Note: Some tags such as "TIME" and "!#SN" may have multiple values
 * and may be given more than once.
 */
#define sndh_for_each_tag_with_header_size(data, size, header_size)	\
	sndh_for_each_tag_with_header_size_and_diagnostic((data), (size), (header_size), NULL)

/**
 * sndh_for_each_tag_with_header_size_and_diagnostic - iterate over SNDH tags and compute size with diagnostic
 * @data: SNDH data
 * @size: size of SNDH data in octets
 * @header_size: pointer to &size_t to store SNDH header size, or %NULL to ignore
 * @diag: pointer to &struct sndh_diagnostic with callbacks, or %NULL to ignore
 *
 * Note: Some tags such as "TIME" and "!#SN" may have multiple values
 * and may be given more than once.
 */
#define sndh_for_each_tag_with_header_size_and_diagnostic(data, size, header_size, diag)\
	for (struct sndh_cursor sndh_cursor__ =				\
	     sndh_first_tag((data), (size), (header_size), (diag));	\
	     sndh_next_tag(&sndh_cursor__), sndh_valid_tag(&sndh_cursor__);)

/**
 * struct sndh_diagnostic - SNDH tag diagnostic message callbacks
 * @warn: diagnostic warning message
 * @error: diagnostic error message
 * @arg: optional callback argument, can be %NULL
 *
 * See also: sndh_for_each_tag_with_diagnostic(),
 * sndh_for_each_tag_with_header_size_and_diagnostic()
 */
struct sndh_diagnostic {
	void (*warn)(void *arg, const char *fmt, ...)
		__attribute__((format(printf, 2, 3)));
	void (*error)(void *arg, const char *fmt, ...)
		__attribute__((format(printf, 2, 3)));
	void *arg;
};

/* Private SNDH structures and functions. */

struct sndh_cursor;

struct sndh_tag {
	const char *name;
	bool (*read)(struct sndh_cursor *cursor);
	size_t length;
};

struct sndh_cursor {
	const struct {
		size_t size;
		const void *data;
	} file;

	struct {
		size_t *size;
	} header;

	const size_t bound;
	size_t offset;

	bool valid;

	const struct sndh_tag *tag;

	int integer;
	const char *value;
	char buffer[64];
	char text[64];

	int subtunes;

	struct {
		bool (*read)(struct sndh_cursor *cursor);
		size_t start;
		size_t bound;
		size_t end;
	} subtag;

	bool hdns;

	const struct sndh_diagnostic diag;
};

struct sndh_cursor sndh_first_tag(const void *data, const size_t size,
	size_t *header_size, const struct sndh_diagnostic *diag);

size_t sndh_header_size(const void *data, const size_t size);

bool sndh_valid_tag(const struct sndh_cursor *cursor);

void sndh_next_tag(struct sndh_cursor *cursor);

struct sndh_file {
	size_t size;
	struct {
		uint32_t init;
		uint32_t exit;
		uint32_t play;
		uint8_t data[];
	} *sndh;
};

static inline uint32_t sndh_timer_to_u32(const struct sndh_timer timer)
{
	return (timer.frequency << 8) | (timer.type & 0xff);
}

static inline struct sndh_timer u32_to_sndh_timer(const uint32_t timer)
{
	return (struct sndh_timer) {
		.type = (enum sndh_timer_type)(timer & 0xff),
		.frequency = (int)(timer >> 8),
	};
}

#endif /* !defined(__cplusplus) */

#endif /* PSGPLAY_SNDH_H */
