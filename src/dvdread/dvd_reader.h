/*
 * Copyright (C) 2001, 2002 Billy Biggs <vektor@dumbterm.net>,
 *                          Håkan Hjort <d95hjort@dtek.chalmers.se>,
 *                          Björn Englund <d4bjorn@dtek.chalmers.se>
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

#ifndef LIBDVDREAD_DVD_READER_H
#define LIBDVDREAD_DVD_READER_H

/**
 * @file dvd_reader.h
 * Core DVD reader API for opening discs and reading files.
 */

#ifdef _MSC_VER
#include <config.h>

#include <stdio.h>
#include <stdlib.h>
#endif

#include <sys/types.h>
#include <inttypes.h>
#include <stdarg.h>

#ifdef _MSC_VER
typedef ptrdiff_t ssize_t;
#endif

#include <dvdread/attributes.h>

/**
 * The DVD access interface.
 *
 * This file contains the functions that form the interface for
 * reading files located on a DVD.
 */

/**
 * The current version.
 */
#include <dvdread/version.h>

/**
 * The length of one Logical Block of a DVD.
 */
#define DVD_VIDEO_LB_LEN 2048

/**
 * Maximum length of filenames allowed in UDF.
 */
#define MAX_UDF_FILE_NAME_LEN 2048

#ifdef __cplusplus
extern "C" {
#endif

/**
 * Opaque type that is used as a handle for one instance of an opened DVD.
 */
typedef struct dvd_reader_s dvd_reader_t;

/**
 * Opaque type representing a DVD device handle.
 */
typedef struct dvd_reader_device_s dvd_reader_device_t;

/**
 * Opaque type for a file read handle, much like a normal fd or FILE *.
 */
typedef struct dvd_file_s dvd_file_t;

/**
 * Callback interface for custom I/O stream access to DVD data.
 *
 * Provide an implementation of these callbacks to DVDOpenStream() or
 * DVDOpenStream2() when DVD data comes from a non-filesystem source
 * (e.g. a network stream or custom block device).
 */
struct dvd_reader_stream_cb
{
    int ( *pf_seek )  ( void *p_stream,  uint64_t i_pos);   /**< Seek to byte position @p i_pos. Return 0 on success. */
    int ( *pf_read )  ( void *p_stream, void* buffer, int i_read); /**< Read @p i_read bytes into @p buffer. Return bytes read. */
    int ( *pf_readv ) ( void *p_stream, void *p_iovec, int i_blocks); /**< Scatter-gather read of @p i_blocks blocks. Return blocks read. */
};
/** Typedef alias for struct dvd_reader_stream_cb. */
typedef struct dvd_reader_stream_cb dvd_reader_stream_cb;

/**
 * Log severity levels for the dvd_logger_cb callback.
 */
typedef enum
{
    DVD_LOGGER_LEVEL_INFO,   /**< Informational messages. */
    DVD_LOGGER_LEVEL_ERROR,  /**< Error conditions. */
    DVD_LOGGER_LEVEL_WARN,   /**< Warning conditions. */
    DVD_LOGGER_LEVEL_DEBUG,  /**< Debug-level messages. */
} dvd_logger_level_t;

/**
 * Custom logging callback for DVDOpen2() and DVDOpenStream2().
 *
 * Set the @c pf_log member to receive log messages from the library.
 */
typedef struct
{
  /** Logging callback. Called with the private handle, severity level,
   *  a printf-style format string, and a va_list. */
  void ( *pf_log )  ( void *, dvd_logger_level_t, const char *, va_list );
} dvd_logger_cb;

/**
 * Public type that is used to provide statistics on a handle.
 */
typedef struct {
  off_t size;          /**< Total size of file in bytes */
  int nr_parts;        /**< Number of file parts */
  off_t parts_size[9]; /**< Size of each part in bytes */
} dvd_stat_t;

/**
 * Opens a block device of a DVD-ROM file, or an image file, or a directory
 * name for a mounted DVD or HD copy of a DVD.
 *
 * If the given file is a block device, or is the mountpoint for a block
 * device, then that device is used for CSS authentication using libdvdcss.
 * If no device is available, then no CSS authentication is performed,
 * and we hope that the image is decrypted.
 *
 * If the path given is a directory, then the files in that directory may be
 * in any one of these formats:
 *
 *   path/VIDEO_TS/VTS_01_1.VOB
 *   path/video_ts/vts_01_1.vob
 *   path/VTS_01_1.VOB
 *   path/vts_01_1.vob
 *
 * @param path Specifies the device, file or directory to be used.
 * @return If successful a read handle is returned. Otherwise 0 is returned.
 *
 * dvd = DVDOpen(path);
 */
DVDREAD_API dvd_reader_t *DVDOpen( const char *path );

/**
 * Opens a DVD from a custom I/O stream.
 *
 * Use this instead of DVDOpen() when DVD data comes from a non-filesystem
 * source.  Provide callbacks via dvd_reader_stream_cb to handle seek and
 * read operations.
 *
 * @param p_stream Private handle passed to the stream callbacks.
 * @param stream_cb Struct containing seek and read functions.
 * @return If successful a read handle is returned. Otherwise 0 is returned.
 *
 * dvd = DVDOpenStream(stream, &stream_cb);
 */
DVDREAD_API dvd_reader_t *DVDOpenStream( void *p_stream, dvd_reader_stream_cb *stream_cb );

/**
 * Same as DVDOpen, but with private handle to be passed back on callbacks.
 *
 * @param priv Private handle passed back on callbacks.
 * @param logcb Custom logger callback struct, or NULL if none needed.
 * @param path Specifies the device, file or directory to be used.
 * @return If successful a read handle is returned. Otherwise 0 is returned.
 *
 * dvd = DVDOpen2(priv, logcb, path);
 */
DVDREAD_API dvd_reader_t *DVDOpen2( void *priv, const dvd_logger_cb *logcb, const char *path );

/**
 * Same as DVDOpenStream, but with private handle and logger callback.
 *
 * @param priv Private handle passed back on callbacks.
 * @param logcb Custom logger callback struct, or NULL if none needed.
 * @param stream_cb Struct containing seek and read functions.
 * @return If successful a read handle is returned. Otherwise 0 is returned.
 *
 * dvd = DVDOpenStream2(priv, logcb, &stream_cb);
 */
DVDREAD_API dvd_reader_t *DVDOpenStream2( void *priv, const dvd_logger_cb *logcb, dvd_reader_stream_cb *stream_cb );

/* in the case the the type was autodetected, can check with dvd->dvd_type */
/**
 * Opens a disc explicitly as DVD-Audio.
 *
 * Use this instead of DVDOpen2() when the disc type cannot be
 * auto-detected or you want to force DVD-Audio mode.
 *
 * @param priv Private handle passed back on callbacks.
 * @param logcb Custom logger callback, or NULL.
 * @param path Device, file, or directory path.
 * @return A read handle on success, or NULL on failure.
 */
DVDREAD_API dvd_reader_t *DVDOpenAudio( void *priv, const dvd_logger_cb *logcb, const char *path );

/**
 * Opens a stream explicitly as DVD-Audio.
 *
 * Use this instead of DVDOpenStream2() when the disc type cannot be
 * auto-detected or you want to force DVD-Audio mode.
 *
 * @param priv Private handle passed back on callbacks.
 * @param logcb Custom logger callback, or NULL.
 * @param stream_cb Callbacks providing seek and read access to the stream.
 * @return A read handle on success, or NULL on failure.
 */
DVDREAD_API dvd_reader_t *DVDOpenStreamAudio( void *priv, const dvd_logger_cb *logcb, dvd_reader_stream_cb *stream_cb );

/**
 * Opens a disc explicitly as DVD-VR (Video Recording).
 *
 * Use this instead of DVDOpen2() when the disc type cannot be
 * auto-detected or you want to force DVD-VR mode.
 *
 * @param priv Private handle passed back on callbacks.
 * @param logcb Custom logger callback, or NULL.
 * @param path Device, file, or directory path.
 * @return A read handle on success, or NULL on failure.
 */
DVDREAD_API dvd_reader_t *DVDOpenVideoRecording( void *priv, const dvd_logger_cb *logcb, const char *path );

/**
 * Opens a stream explicitly as DVD-VR (Video Recording).
 *
 * Use this instead of DVDOpenStream2() when the disc type cannot be
 * auto-detected or you want to force DVD-VR mode.
 *
 * @param priv Private handle passed back on callbacks.
 * @param logcb Custom logger callback, or NULL.
 * @param stream_cb Callbacks providing seek and read access to the stream.
 * @return A read handle on success, or NULL on failure.
 */
DVDREAD_API dvd_reader_t *DVDOpenStreamVideoRecording( void *priv, const dvd_logger_cb *logcb, dvd_reader_stream_cb *stream_cb );

/**
 * Closes and cleans up the DVD reader object.
 *
 * You must close all open files before calling this function.
 *
 * @param dvd A read handle that should be closed.
 *
 * DVDClose(dvd);
 */
DVDREAD_API void DVDClose( dvd_reader_t *dvd );

/**
 * Domain (file type) for DVDOpenFile() and DVDFileStat().
 */
typedef enum {
  DVD_READ_INFO_FILE,        /**< VIDEO_TS.IFO  or VTS_XX_0.IFO (title) */
  DVD_READ_INFO_BACKUP_FILE, /**< VIDEO_TS.BUP  or VTS_XX_0.BUP (title) */
  DVD_READ_MENU_VOBS,        /**< VIDEO_TS.VOB  or VTS_XX_0.VOB (title) */
  DVD_READ_TITLE_VOBS,        /**< VTS_XX_[1-9].VOB (title).  All files in
                                  the title set are opened and read as a
                                  single file. */
  DVD_READ_SAMG_INFO,        /**< AUDIO_PP.IFO (Simple Audio Manager). */
  DVD_READ_ASVS_INFO,        /**< AUDIO_SV.IFO (Audio Still Video Set). */
  DVD_READ_ASVS_INFO_BACKUP, /**< AUDIO_SV.BUP (Audio Still Video Set backup). */
} dvd_read_domain_t;

/**
 * Stats a file on the DVD given the title number and domain.
 * The information about the file is stored in a dvd_stat_t
 * which contains information about the size of the file and
 * the number of parts in case of a multipart file and the respective
 * sizes of the parts.
 * A multipart file is for instance VTS_02_1.VOB, VTS_02_2.VOB, VTS_02_3.VOB
 * The size of VTS_02_1.VOB will be stored in stat->parts_size[0],
 * VTS_02_2.VOB in stat->parts_size[1], ...
 * The total size (sum of all parts) is stored in stat->size and
 * stat->nr_parts will hold the number of parts.
 * Only DVD_READ_TITLE_VOBS (VTS_??_[1-9].VOB) can be multipart files.
 *
 * This function is only of use if you want to get the size of each file
 * in the filesystem. These sizes are not needed to use any other
 * functions in libdvdread.
 *
 * @param dvd  A dvd read handle.
 * @param titlenum Which Video Title Set should be used, VIDEO_TS is 0.
 * @param domain Which domain.
 * @param stat Pointer to where the result is stored.
 * @return If successful 0, otherwise -1.
 *
 * int DVDFileStat(dvd, titlenum, domain, stat);
 */
DVDREAD_API int DVDFileStat(dvd_reader_t *dvd, int titlenum, dvd_read_domain_t domain, dvd_stat_t *stat);

/**
 * Opens a file on the DVD given the title number and domain.
 *
 * If the title number is 0, the video manager information is opened
 * (VIDEO_TS.[IFO,BUP,VOB]).  Returns a file structure which may be
 * used for reads, or 0 if the file was not found.
 *
 * @param dvd  A dvd read handle.
 * @param titlenum Which Video Title Set should be used, VIDEO_TS is 0.
 * @param domain Which domain.
 * @return If successful a a file read handle is returned, otherwise 0.
 *
 * dvd_file = DVDOpenFile(dvd, titlenum, domain); */
DVDREAD_API dvd_file_t *DVDOpenFile( dvd_reader_t *dvd, int titlenum, dvd_read_domain_t domain );

/**
 * Closes a file and frees the associated structure.
 *
 * @param dvd_file  The file read handle to be closed.
 *
 * DVDCloseFile(dvd_file);
 */
DVDREAD_API void DVDCloseFile( dvd_file_t *dvd_file );

/**
 * Reads block_count number of blocks from the file at the given block offset.
 * Returns number of blocks read on success, -1 on error.  This call is only
 * for reading VOB data, and should not be used when reading the IFO files.
 * When reading from an encrypted drive, blocks are decrypted using libdvdcss
 * where required.
 *
 * @param dvd_file  A file read handle.
 * @param offset Block offset from the start of the file to start reading at.
 * @param block_count Number of block to read.
 * @param data Pointer to a buffer to write the data into.
 * @return Returns number of blocks read on success, -1 on error.
 *
 * blocks_read = DVDReadBlocks(dvd_file, offset, block_count, data);
 */
DVDREAD_API ssize_t DVDReadBlocks( dvd_file_t *dvd_file, int offset, size_t block_count, unsigned char *data );

/**
 * Seek to the given position in the file.  Returns the resulting position in
 * bytes from the beginning of the file.  The seek position is only used for
 * byte reads from the file, the block read call always reads from the given
 * offset.
 *
 * @param dvd_file  A file read handle.
 * @param seek_offset Byte offset from the start of the file to seek to.
 * @return The resulting position in bytes from the beginning of the file.
 *
 * offset_set = DVDFileSeek(dvd_file, seek_offset);
 */
DVDREAD_API int32_t DVDFileSeek( dvd_file_t *dvd_file, int32_t seek_offset );

/**
 * Reads the given number of bytes from the file.  This call can only be used
 * on the information files, and may not be used for reading from a VOB.  This
 * reads from and increments the current seek position for the file.
 *
 * @param dvd_file  A file read handle.
 * @param data Pointer to a buffer to write the data into.
 * @param bytes Number of bytes to read.
 * @return Returns number of bytes read on success, -1 on error.
 *
 * bytes_read = DVDReadBytes(dvd_file, data, bytes);
 */
DVDREAD_API ssize_t DVDReadBytes( dvd_file_t *dvd_file, void *data, size_t bytes );

/**
 * Returns the file size in blocks.
 *
 * @param dvd_file  A file read handle.
 * @return The size of the file in blocks, -1 on error.
 *
 * blocks = DVDFileSize(dvd_file);
 */
DVDREAD_API ssize_t DVDFileSize( dvd_file_t *dvd_file );

/**
 * Get a unique 128 bit disc ID.
 * This is the MD5 sum of VIDEO_TS.IFO and the VTS_0?_0.IFO files
 * in title order (those that exist).
 * If you need a 'text' representation of the id, print it as a
 * hexadecimal number, using lowercase letters, discid[0] first.
 * I.e. the same format as the command-line 'md5sum' program uses.
 *
 * @param dvd A read handle to get the disc ID from
 * @param discid The buffer to put the disc ID into. The buffer must
 *               have room for 128 bits (16 chars).
 * @return 0 on success, -1 on error.
 */
DVDREAD_API int DVDDiscID( dvd_reader_t *dvd, unsigned char *discid );

/**
 * Get the UDF VolumeIdentifier and VolumeSetIdentifier
 * from the PrimaryVolumeDescriptor.
 *
 * @param dvd A read handle to get the disc ID from
 * @param volid The buffer to put the VolumeIdentifier into.
 *              The VolumeIdentifier is latin-1 encoded (8bit unicode)
 *              null terminated and max 32 bytes (including '\0')
 * @param volid_size No more than volid_size bytes will be copied to volid.
 *                   If the VolumeIdentifier is truncated because of this
 *                   it will still be null terminated.
 * @param volsetid The buffer to put the VolumeSetIdentifier into.
 *                 The VolumeIdentifier is 128 bytes as
 *                 stored in the UDF PrimaryVolumeDescriptor.
 *                 Note that this is not a null terminated string.
 * @param volsetid_size At most volsetid_size bytes will be copied to volsetid.
 * @return 0 on success, -1 on error.
 */
DVDREAD_API int DVDUDFVolumeInfo( dvd_reader_t *dvd, char *volid, unsigned int volid_size,
                      unsigned char *volsetid, unsigned int volsetid_size );

/**
 * Seeks to a position in the file, optionally overriding the file size.
 *
 * When @p force_size is greater than zero, the internal file size is set
 * to @p force_size sectors before seeking.  This is useful when the IFO
 * file reports a larger size than the actual file on disc.
 *
 * @param dvd_file A file read handle.
 * @param offset Byte offset from the start of the file to seek to.
 * @param force_size If > 0, override internal file size (in sectors).
 * @return The resulting position in bytes, or -1 on error.
 */
DVDREAD_API int DVDFileSeekForce( dvd_file_t *dvd_file, int offset, int force_size);

/**
 * Get the ISO9660 VolumeIdentifier and VolumeSetIdentifier
 *
 * * Only use this function as fallback if DVDUDFVolumeInfo returns -1  *
 * * this will happen on a disc mastered only with a iso9660 filesystem *
 * * All video DVD discs have UDF filesystem                            *
 *
 * @param dvd A read handle to get the disc ID from
 * @param volid The buffer to put the VolumeIdentifier into.
 *              The VolumeIdentifier is coded with '0-9','A-Z','_'
 *              null terminated and max 33 bytes (including '\0')
 * @param volid_size No more than volid_size bytes will be copied to volid.
 *                   If the VolumeIdentifier is truncated because of this
 *                   it will still be null terminated.
 * @param volsetid The buffer to put the VolumeSetIdentifier into.
 *                 The VolumeIdentifier is 128 bytes as
 *                 stored in the ISO9660 PrimaryVolumeDescriptor.
 *                 Note that this is not a null terminated string.
 * @param volsetid_size At most volsetid_size bytes will be copied to volsetid.
 * @return 0 on success, -1 on error.
 */
DVDREAD_API int DVDISOVolumeInfo( dvd_reader_t *dvd, char *volid, unsigned int volid_size,
                      unsigned char *volsetid, unsigned int volsetid_size );

/**
 * Sets the level of caching that is done when reading from a device
 *
 * @param dvd A read handle to get the disc ID from
 * @param level The level of caching wanted.
 *             -1 - returns the current setting.
 *              0 - UDF Cache turned off.
 *              1 - (default level) Pointers to IFO files and some data from
 *                  PrimaryVolumeDescriptor are cached.
 *
 * @return The level of caching.
 */
DVDREAD_API int DVDUDFCacheLevel( dvd_reader_t *dvd, int level );

#ifdef __cplusplus
};
#endif
#endif /* LIBDVDREAD_DVD_READER_H */
