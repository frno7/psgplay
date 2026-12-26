// SPDX-License-Identifier: GPL-2.0
/*
 * Copyright (C) 2019 Fredrik Noring
 */

#ifndef PSGPLAY_H
#define PSGPLAY_H

#include <stddef.h>
#include <stdint.h>

/**
 * DOC:
 *
 * Example: Write 44.1 kHz 16-bit stereo samples from track 1 on
 * standard output:
 *  struct psgplay *pp = psgplay_init(sndh_data, sndh_size, 1, 44100);
 *  if (!pp)
 *          goto error;
 *  
 *  for (;;) {
 *          struct psgplay_stereo buffer[4096];
 *  
 *          const ssize_t r = psgplay_read_stereo(pp,
 *                  buffer, ARRAY_SIZE(buffer));
 *  
 *          if (r <= 0)
 *                  break;
 *  
 *          const ssize_t s = sizeof(struct psgplay_stereo[r]);
 *          const ssize_t w = write(STDOUT_FILENO, buffer, s);
 *  
 *          if (w != s)
 *                  break;
 *  }
 *  
 *  psgplay_free(pp);
 */

/**
 * psgplay_init - initialise PSG play
 * @data: SNDH data, must not be in compressed form
 * @size: SNDH size in octets
 * @track: subtune to play, from 1
 * @frequency: stereo sample frequency in Hz, or zero for digital reading
 *
 * Use sndh_tag_subtune_count() to determine the number of subtunes, and
 * sndh_tag_default_subtune() for the default subtune.
 *
 * Use psgplay_read_stereo() if @frequency is nonzero, otherwise use
 * psgplay_read_digital().
 *
 * Return: PSG play object, which must be freed with psgplay_free(),
 * 	or %NULL on failure.
 */
struct psgplay *psgplay_init(const void *data, size_t size,
	int track, int frequency);

/**
 * psgplay_free - free a PSG play object previously initialised
 * @pp: PSG play object to free
 *
 * Note: If @pp is %NULL, no operation is performed.
 */
void psgplay_free(struct psgplay *pp);

/**
 * DOC: Advanced stop and unstop
 *
 * The following optional functions can be used to stop and unstop playing.
 */

/**
 * psgplay_stop - stop a PSG play object previously initialised
 * @pp: PSG play object to stop
 *
 * Calling psgplay_stop() is optional, but it will allow PSG play to fade out
 * stereo samples, which prevents a sharp and often audible cut-off noise.
 *
 * The cut-off noise is due to the YM2149 PSG unipolar signal being
 * transformed into a bipolar signal for stereo sample mixing. PSG play
 * automatically fade in stereo samples for the first 10 ms.
 *
 * psgplay_stop() is mostly intended for interactive use, when the stop
 * condition is not known in advance.
 *
 * Note: psgplay_read_stereo() will continue to read samples for about 10 ms,
 * after which it will permanently return zero to indicate that it has finished
 * fading out and there are no more samples to be read.
 *
 * See also: psgplay_stop_at_time(), psgplay_stop_digital_at_sample(),
 * psgplay_unstop()
 */
void psgplay_stop(struct psgplay *pp);

/**
 * psgplay_unstop - cancel any previous stop to PSG play
 * @pp: PSG play object to unstop
 *
 * psgplay_unstop() cancels any previous calls to psgplay_stop(),
 * psgplay_stop_at_time() or psgplay_stop_digital_at_sample().
 *
 * psgplay_unstop() is mostly intended for interactive use, where one might
 * change one's mind on stopping.
 */
void psgplay_unstop(struct psgplay *pp);

/**
 * psgplay_stop_at_time - stop PSG play at a given time
 * @pp: PSG play object to stop
 * @time: time to stop at, in seconds, from the start of the SNDH tune
 *
 * Calling psgplay_stop_at_time() is optional, but it will allow PSG play
 * to prefade out stereo samples, which prevents a sharp and often audible
 * cut-off noise.
 *
 * The cut-off noise is due to the YM2149 PSG unipolar signal being
 * transformed into a bipolar signal for stereo sample mixing. PSG play
 * automatically fade in stereo samples for the first 10 ms.
 *
 * Note: psgplay_read_stereo() will permanently return zero to indicate that
 * it has finished fading out and there are no more samples to be read.
 *
 * See also: psgplay_stop(), psgplay_unstop(), psgplay_stop_digital_at_sample()
 */
void psgplay_stop_at_time(struct psgplay *pp, float time);

#endif /* PSGPLAY_H */
