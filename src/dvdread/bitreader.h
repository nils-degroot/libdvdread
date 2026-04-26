/*
 * Copyright (C) 2000, 2001, 2002 Håkan Hjort <d95hjort@dtek.chalmers.se>.
 *
 * This file is part of libdvdread.
 *
 * libdvdread is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 *
 * libdvdread is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License along
 * with libdvdread; if not, write to the Free Software Foundation, Inc.,
 * 51 Franklin Street, Fifth Floor, Boston, MA 02110-1301 USA.
 */

#ifndef LIBDVDREAD_BITREADER_H
#define LIBDVDREAD_BITREADER_H

/**
 * @file bitreader.h
 * Sequential bit-level reading from a byte buffer.
 */

#ifdef __cplusplus
extern "C" {
#endif

#include <dvdread/attributes.h>

/**
 * Holds the state for sequential bit-level reading from a byte buffer.
 *
 * Initialise with dvdread_getbits_init() before use, then advance through
 * the buffer by calling dvdread_getbits().
 *
 * @see dvdread_getbits_init
 * @see dvdread_getbits
 */
typedef struct {
  const uint8_t *start;         /**< Pointer to the beginning of the buffer. */
  uint32_t byte_position;       /**< Current byte offset within the buffer. */
  uint32_t bit_position;        /**< Current bit offset within the current byte (0–7). */
} getbits_state_t;

/**
 * Initialises a bit reader state to read from the given buffer.
 *
 * @param state Pointer to the state structure to initialise.
 * @param start Pointer to the beginning of the byte buffer to read from.
 * @return 0 on success, 1 on error (NULL pointer).
 */
DVDREAD_API int dvdread_getbits_init(getbits_state_t *state, const uint8_t *start);

/**
 * Reads the specified number of bits from the buffer and advances the position.
 *
 * @param state          Pointer to an initialised bit reader state.
 * @param number_of_bits Number of bits to read.
 * @return The bits read, packed into the low bits of a uint32_t.
 */
DVDREAD_API uint32_t dvdread_getbits(getbits_state_t *state, uint32_t number_of_bits);

#ifdef __cplusplus
};
#endif
#endif /* LIBDVDREAD_BITREADER_H */
