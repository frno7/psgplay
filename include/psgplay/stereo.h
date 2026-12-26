// SPDX-License-Identifier: GPL-2.0
/*
 * Copyright (C) 2022 Fredrik Noring
 */

#ifndef PSGPLAY_STEREO_H
#define PSGPLAY_STEREO_H

#include <stddef.h>
#include <stdint.h>
#include <sys/types.h>

struct psgplay;		/* PSG play object */
struct psgplay_digital;	/* PSG play digital sample */

/**
 * struct psgplay_stereo - PSG play stereo sample
 * @left: 16-bit left sample
 * @right: 16-bit right sample
 */
struct psgplay_stereo {
	int16_t left;
	int16_t right;
};

/**
 * psgplay_read_stereo - read PSG play stereo samples
 * @pp: PSG play object
 * @buffer: buffer to read into, can be %NULL to ignore
 * @count: number of stereo (left and right) sample pairs to read
 *
 * Return: Number of read samples, at most @count. Zero indicates PSG play
 * has been stopped. Negative indicates failure.
 */
ssize_t psgplay_read_stereo(struct psgplay *pp,
	struct psgplay_stereo *buffer, size_t count);

/**
 * DOC: Advanced stereo processing
 *
 * The following optional functions can be used to replace built-in stereo
 * processing parts.
 */

/**
 * typedef psgplay_digital_to_stereo_cb - callback type to transform digital samples into stereo samples
 * @pp: PSG play object
 * @stereo: stereo samples
 * @digital: digital samples
 * @count: number of stereo samples to transform into digital samples
 * @arg: argument supplied to psgplay_digital_to_stereo_callback()
 *
 * Use to replace digital to stereo samples processing within PSG play.
 *
 * See also: psgplay_digital_to_stereo_callback()
 */
typedef void (*psgplay_digital_to_stereo_cb)(struct psgplay *pp,
	struct psgplay_stereo *stereo, const struct psgplay_digital *digital,
	size_t count, void *arg);

/**
 * psgplay_digital_to_stereo_empiric - empiric stereo mix of digital samples
 * @pp: PSG play object
 * @stereo: stereo samples
 * @digital: digital samples
 * @count: number of stereo samples to transform into digital samples
 * @arg: ignored, can be %NULL
 *
 * YM2149 PSG channel mix, as measured on Atari ST hardware.
 *
 * Use psgplay_digital_to_stereo_empiric() as argument to
 * psgplay_digital_to_stereo_callback().
 */
void psgplay_digital_to_stereo_empiric(struct psgplay *pp,
	struct psgplay_stereo *stereo, const struct psgplay_digital *digital,
	size_t count, void *arg);

/**
 * psgplay_digital_to_stereo_linear - linear stereo mix of digital samples
 * @pp: PSG play object
 * @stereo: stereo samples
 * @digital: digital samples
 * @count: number of stereo samples to transform into digital samples
 * @arg: ignored, can be %NULL
 *
 * Use psgplay_digital_to_stereo_linear() as argument to
 * psgplay_digital_to_stereo_callback().
 */
void psgplay_digital_to_stereo_linear(struct psgplay *pp,
	struct psgplay_stereo *stereo, const struct psgplay_digital *digital,
	size_t count, void *arg);

/**
 * struct psgplay_psg_stereo_balance - PSG play stereo channel balance
 * @a: channel A balance, range -1 (left) .. 0 (mono) .. +1 (right)
 * @b: channel B balance, range -1 (left) .. 0 (mono) .. +1 (right)
 * @c: channel C balance, range -1 (left) .. 0 (mono) .. +1 (right)
 */
struct psgplay_psg_stereo_balance {
	float a;
	float b;
	float c;
};

/**
 * psgplay_digital_to_stereo_balance - balance stereo mix of digital samples
 * @pp: PSG play object
 * @stereo: stereo samples
 * @digital: digital samples
 * @count: number of stereo samples to transform into digital samples
 * @arg: pointer to struct psgplay_psg_stereo_balance
 *
 * Use psgplay_digital_to_stereo_balance() as argument to
 * psgplay_digital_to_stereo_callback().
 */
void psgplay_digital_to_stereo_balance(struct psgplay *pp,
	struct psgplay_stereo *stereo, const struct psgplay_digital *digital,
	size_t count, void *arg);

/**
 * struct psgplay_psg_stereo_volume - PSG play stereo channel volume
 * @a: channel A volume, range 0 (off) .. +1 (max)
 * @b: channel B volume, range 0 (off) .. +1 (max)
 * @c: channel C volume, range 0 (off) .. +1 (max)
 */
struct psgplay_psg_stereo_volume {
	float a;
	float b;
	float c;
};

/**
 * psgplay_digital_to_stereo_volume - volume stereo mix of digital samples
 * @pp: PSG play object
 * @stereo: stereo samples
 * @digital: digital samples
 * @count: number of stereo samples to transform into digital samples
 * @arg: pointer to struct psgplay_psg_stereo_volume
 *
 * Use psgplay_digital_to_stereo_volume() as argument to
 * psgplay_digital_to_stereo_callback().
 */
void psgplay_digital_to_stereo_volume(struct psgplay *pp,
	struct psgplay_stereo *stereo, const struct psgplay_digital *digital,
	size_t count, void *arg);

/**
 * psgplay_digital_to_stereo_callback - install callback to transform digital samples into stereo samples
 * @pp: PSG play object
 * @cb: callback
 * @arg: optional argument supplied to @cb, can be %NULL
 *
 * Use to replace digital to stereo samples processing within PSG play.
 *
 * See also: psgplay_digital_to_stereo_empiric(),
 * psgplay_digital_to_stereo_linear(), psgplay_digital_to_stereo_balance(),
 * psgplay_digital_to_stereo_volume()
 */
void psgplay_digital_to_stereo_callback(struct psgplay *pp,
	const psgplay_digital_to_stereo_cb cb, void *arg);

/**
 * DOC: Advanced downsampling
 *
 * The following optional function can be used to replace built-in stereo
 * downsampling part.
 */

/**
 * typedef psgplay_stereo_downsample_cb - callback type to downsample stereo samples
 * @resample: downsampled stereo samples
 * @stereo: 250.332 kHz stereo samples
 * @count: number of stereo samples to downsample
 * @arg: argument supplied to psgplay_stereo_downsample_callback()
 *
 * Use to replace stereo downsample processing within PSG play.
 *
 * Return: Number of resamples, must be equal or less than @count.
 *
 * See also: psgplay_stereo_downsample_callback()
 */
typedef size_t (*psgplay_stereo_downsample_cb)(
	struct psgplay_stereo *resample, const struct psgplay_stereo *stereo,
	size_t count, void *arg);

/**
 * psgplay_stereo_downsample_callback - install callback to downsample stereo samples
 * @pp: PSG play object
 * @cb: callback
 * @arg: optional argument supplied to @cb, can be %NULL
 *
 * Use to replace stereo downsample processing within PSG play.
 */
void psgplay_stereo_downsample_callback(struct psgplay *pp,
	const psgplay_stereo_downsample_cb cb, void *arg);

#endif /* PSGPLAY_STEREO_H */
