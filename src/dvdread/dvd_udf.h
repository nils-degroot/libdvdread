/*
 * This code is based on dvdudf by:
 *   Christian Wolff <scarabaeus@convergence.de>.
 *
 * Modifications by:
 *   Billy Biggs <vektor@dumbterm.net>.
 *   Björn Englund <d4bjorn@dtek.chalmers.se>.
 *
 * dvdudf: parse and read the UDF volume information of a DVD Video
 * Copyright (C) 1999 Christian Wolff for convergence integrated media
 * GmbH The author can be reached at scarabaeus@convergence.de, the
 * project's page is at http://linuxtv.org/dvd/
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

#ifndef LIBDVDREAD_DVD_UDF_H
#define LIBDVDREAD_DVD_UDF_H

/**
 * @file dvd_udf.h
 * UDF filesystem access functions for locating files and reading volume
 * identifiers from a DVD.
 */

#include <inttypes.h>

#include <dvdread/attributes.h>
#include <dvdread/dvd_reader.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * Looks for a file on the UDF disc/imagefile and returns the block number
 * where it begins, or 0 if it is not found.  The filename should be an
 * absolute pathname on the UDF filesystem, starting with '/'.  For example,
 * '/VIDEO_TS/VTS_01_1.IFO'.  On success, filesize will be set to the size of
 * the file in bytes.
 */
DVDREAD_API uint32_t UDFFindFile( dvd_reader_t *, const char *filename, uint32_t *size );

/**
 * Retrieves the UDF Volume Identifier string from the disc.
 *
 * The identifier is latin-1 encoded, null-terminated, and at most 32 bytes
 * long.
 *
 * @param dvd        Handle to the open DVD reader.
 * @param volid      Buffer to receive the null-terminated volume identifier.
 * @param volid_size Size of the @p volid buffer in bytes.
 * @return 0 on success, -1 on error.
 */
DVDREAD_API int UDFGetVolumeIdentifier(dvd_reader_t *dvd,
                           char *volid, unsigned int volid_size);

/**
 * Retrieves the 128-byte UDF Volume Set Identifier from the disc.
 *
 * Note that this identifier is NOT null-terminated.
 *
 * @param dvd          Handle to the open DVD reader.
 * @param volsetid     Buffer to receive the volume set identifier.
 * @param volsetid_size Size of the @p volsetid buffer in bytes.
 * @return 0 on success, -1 on error.
 */
DVDREAD_API int UDFGetVolumeSetIdentifier(dvd_reader_t *dvd,
                              uint8_t *volsetid, unsigned int volsetid_size);

#ifdef __cplusplus
};
#endif
#endif /* LIBDVDREAD_DVD_UDF_H */
