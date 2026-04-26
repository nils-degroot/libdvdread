/*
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

#ifndef LIBDVDREAD_IFO_PRINT_H
#define LIBDVDREAD_IFO_PRINT_H

/**
 * @file ifo_print.h
 * Functions for printing IFO structure contents to stdout, covering both
 * DVD-Video and DVD-Audio disc formats.
 */

#include <inttypes.h>

#include <dvdread/attributes.h>
#include <dvdread/ifo_types.h>

/**
 * Prints all IFO information for a given title to stdout.
 *
 * If @p title is 0, prints Video Manager (VMG) information; otherwise prints
 * Video Title Set (VTS) information for that title number.
 *
 * @param dvd   Handle to the open DVD reader.
 * @param title Title number to print, or 0 for the Video Manager.
 */
DVDREAD_API void ifo_print(dvd_reader_t *dvd, int title);

/**
 * Prints a DVD timestamp in human-readable format to stdout.
 *
 * The timestamp is printed as HH:MM:SS.FF (hours, minutes, seconds,
 * frames).
 *
 * @param dtime Pointer to the DVD time structure to print.
 */
DVDREAD_API void dvdread_print_time(dvd_time_t *dtime);

/* DVD-Audio ifo prints */

/**
 * Prints the Audio Manager Information management table to stdout.
 *
 * DVD-Audio only.
 *
 * @param amgi_mat Pointer to the AMGI management table to print.
 */
DVDREAD_API void ifoPrint_AMGI_MAT(amgi_mat_t *amgi_mat);

/**
 * Prints a track information table to stdout.
 *
 * DVD-Audio only.
 *
 * @param tracks_info_table Pointer to the track information table to print.
 */
DVDREAD_API void ifoPrint_TIF(tracks_info_table_t *tracks_info_table);

/**
 * Prints the Audio Title Set Information management table to stdout.
 *
 * DVD-Audio only.
 *
 * @param atsi_mat Pointer to the ATSI management table to print.
 */
DVDREAD_API void ifoPrint_ATSI_MAT(atsi_mat_t *atsi_mat);

/**
 * Prints the Audio Title Set title table to stdout.
 *
 * DVD-Audio only.
 *
 * @param atsi_title_table Pointer to the ATSI title table to print.
 */
DVDREAD_API void ifoPrint_TT(atsi_title_table_t *atsi_title_table);

#endif /* LIBDVDREAD_IFO_PRINT_H */
