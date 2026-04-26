/*
 * Copyright (C) 2000, 2001 Björn Englund <d4bjorn@dtek.chalmers.se>,
 *                          Håkan Hjort <d95hjort@dtek.chalmers.se>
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

#ifndef LIBDVDREAD_IFO_TYPES_H
#define LIBDVDREAD_IFO_TYPES_H

/**
 * @file ifo_types.h
 * Type definitions for IFO file structures covering DVD-Video, DVD-Audio, and DVD-VR disc formats.
 */

#include <inttypes.h>

#include <dvdread/dvd_reader.h>

#undef ATTRIBUTE_PACKED

#if defined(__GNUC__)
# if __GNUC__ > 2 || (__GNUC__ == 2 && __GNUC_MINOR__ >= 95)
#  if (__GNUC__ > 3 || (__GNUC__ == 3 && __GNUC_MINOR__ >= 4)) && !defined(__clang__)
#   define ATTRIBUTE_PACKED __attribute__ ((packed,gcc_struct))
#  else
#   define ATTRIBUTE_PACKED __attribute__ ((packed))
#  endif
#  define PRAGMA_PACK 0
# endif
#endif

#if !defined(ATTRIBUTE_PACKED)
/** Compiler-specific packed attribute. */
#define ATTRIBUTE_PACKED
/** Compiler-specific pack pragma. */
#define PRAGMA_PACK 1
#endif

#if PRAGMA_PACK
#pragma pack(1)
#endif


/**
 * @defgroup ifo_common Common IFO Types
 * @{
 *
 * The following structures are used in both the VMGI and VTSI.
 */


/**
 * DVD Time Information.
 */
typedef struct {
  uint8_t hour;   /**< Hours (0–99 for BCD). */
  uint8_t minute; /**< Minutes (0–59 for BCD). */
  uint8_t second; /**< Seconds (0–59 for BCD). */
  uint8_t frame_u; /**< Frame count; high 2 bits encode frame rate. */
} ATTRIBUTE_PACKED dvd_time_t;
/** Packed size of dvd_time_t in bytes. */
#define DVD_TIME_SIZE 4U

/**
 * Type to store per-command data.
 */
typedef struct {
  uint8_t bytes[8]; /**< Raw VM command bytes. */
} ATTRIBUTE_PACKED vm_cmd_t;
/** Packed size of vm_cmd_t in bytes. */
#define COMMAND_DATA_SIZE 8U


/**
 * Video Attributes.
 */
typedef struct {
  unsigned char mpeg_version         : 2; /**< MPEG version (0 = MPEG-1, 1 = MPEG-2). */
  unsigned char video_format         : 2; /**< Video standard (0 = NTSC, 1 = PAL). */
  unsigned char display_aspect_ratio : 2; /**< Display aspect ratio (0 = 4:3, 3 = 16:9). */
  unsigned char permitted_df         : 2; /**< Permitted display format (letterbox/pan-scan). */

  unsigned char line21_cc_1          : 1; /**< Line 21 closed caption field 1 flag. */
  unsigned char line21_cc_2          : 1; /**< Line 21 closed caption field 2 flag. */
  unsigned char unknown1             : 1; /**< @todo Purpose unknown. */
  unsigned char bit_rate             : 1; /**< Video bit rate flag (0 = variable, 1 = constant). */

  unsigned char picture_size         : 2; /**< Picture resolution (0 = 720, 1 = 704, 2 = 352, 3 = 352 half). */
  unsigned char letterboxed          : 1; /**< Letterboxed flag. */
  unsigned char film_mode            : 1; /**< Film mode (0 = camera, 1 = film). */
} ATTRIBUTE_PACKED video_attr_t;
/** Packed size of video_attr_t in bytes. */
#define VIDEO_ATTR_SIZE  2U

/**
 * Audio Attributes.
 */
typedef struct {
  unsigned char audio_format           : 3; /**< Audio coding mode (0 = AC3, 2 = MPEG-1, 3 = MPEG-2ext, 4 = LPCM, 6 = DTS). */
  unsigned char multichannel_extension : 1; /**< Multichannel extension present flag. */
  unsigned char lang_type              : 2; /**< Language type (0 = unspecified, 1 = language). */
  unsigned char application_mode       : 2; /**< Application mode (0 = not specified, 1 = karaoke, 2 = surround). */

  unsigned char quantization           : 2; /**< Quantization / DRC (LPCM: bits per sample). */
  unsigned char sample_frequency       : 2; /**< Sample frequency (0 = 48kHz, 1 = 96kHz). */
  unsigned char unknown1               : 1; /**< @todo Purpose unknown. */
  unsigned char channels               : 3; /**< Number of audio channels minus 1. */
  uint16_t lang_code;
  uint8_t  lang_extension; /**< Language extension code. */
  uint8_t  code_extension; /**< Coding mode extension. */
  uint8_t unknown3; /**< @todo Purpose unknown. */
  union {
    struct ATTRIBUTE_PACKED {
      unsigned char unknown4           : 1; /**< @todo Purpose unknown. */
      unsigned char channel_assignment : 3;
      unsigned char version            : 2;
      unsigned char mc_intro           : 1; /**< Probably 0: true, 1: false. */
      unsigned char mode               : 1; /**< Karaoke mode: 0 = solo, 1 = duet. */
    } karaoke;
    struct ATTRIBUTE_PACKED {
      unsigned char unknown5           : 4; /**< @todo Purpose unknown. */
      unsigned char dolby_encoded      : 1; /**< Suitable for surround decoding. */
      unsigned char unknown6           : 3; /**< @todo Purpose unknown. */
    } surround;
  } ATTRIBUTE_PACKED app_info; /**< Application-specific information. */
} ATTRIBUTE_PACKED audio_attr_t;
/** Packed size of audio_attr_t in bytes. */
#define AUDIO_ATTR_SIZE  8U


/**
 * MultiChannel Extension
 */
typedef struct {
  unsigned char zero1      : 7; /**< Reserved, must be zero. */
  unsigned char ach0_gme   : 1; /**< Channel 0 gain/mute enable. */

  unsigned char zero2      : 7; /**< Reserved, must be zero. */
  unsigned char ach1_gme   : 1; /**< Channel 1 gain/mute enable. */

  unsigned char zero3      : 4; /**< Reserved, must be zero. */
  unsigned char ach2_gv1e  : 1; /**< Channel 2 gain value 1 enable. */
  unsigned char ach2_gv2e  : 1; /**< Channel 2 gain value 2 enable. */
  unsigned char ach2_gm1e  : 1; /**< Channel 2 gain mode 1 enable. */
  unsigned char ach2_gm2e  : 1; /**< Channel 2 gain mode 2 enable. */

  unsigned char zero4      : 4; /**< Reserved, must be zero. */
  unsigned char ach3_gv1e  : 1; /**< Channel 3 gain value 1 enable. */
  unsigned char ach3_gv2e  : 1; /**< Channel 3 gain value 2 enable. */
  unsigned char ach3_gmAe  : 1; /**< Channel 3 gain mode A enable. */
  unsigned char ach3_se2e  : 1; /**< Channel 3 surround encode 2 enable. */

  unsigned char zero5      : 4; /**< Reserved, must be zero. */
  unsigned char ach4_gv1e  : 1; /**< Channel 4 gain value 1 enable. */
  unsigned char ach4_gv2e  : 1; /**< Channel 4 gain value 2 enable. */
  unsigned char ach4_gmBe  : 1; /**< Channel 4 gain mode B enable. */
  unsigned char ach4_seBe  : 1; /**< Channel 4 surround encode B enable. */
  uint8_t zero6[19]; /**< Reserved, must be zero. */
} ATTRIBUTE_PACKED multichannel_ext_t;
/** Packed size of multichannel_ext_t in bytes. */
#define MULTICHANNEL_EXT_SIZE  24U


/**
 * Subpicture Attributes.
 */
typedef struct {
  /*
   * type: 0 not specified
   *       1 language
   *       2 other
   * coding mode: 0 run length
   *              1 extended
   *              2 other
   * language: indicates language if type == 1
   * lang extension: if type == 1 contains the lang extension
   */
  unsigned char code_mode : 3; /**< Subtitle coding mode (0 = run-length, 1 = extended). */
  unsigned char zero1     : 3; /**< Reserved, must be zero. */
  unsigned char type      : 2; /**< Subtitle type. */
  uint8_t  zero2; /**< Reserved, must be zero. */
  uint16_t lang_code;
  uint8_t  lang_extension;
  uint8_t  code_extension;
} ATTRIBUTE_PACKED subp_attr_t;
/** Packed size of subp_attr_t in bytes. */
#define SUBP_ATTR_SIZE  6U



/**
 * PGC Command Table.
 */
typedef struct {
  uint16_t nr_of_pre;   /**< Number of pre-commands. */
  uint16_t nr_of_post;  /**< Number of post-commands. */
  uint16_t nr_of_cell;  /**< Number of cell commands. */
  uint16_t last_byte;
  vm_cmd_t *pre_cmds;   /**< Pointer to pre-command array. */
  vm_cmd_t *post_cmds;  /**< Pointer to post-command array. */
  vm_cmd_t *cell_cmds;  /**< Pointer to cell-command array. */
} ATTRIBUTE_PACKED pgc_command_tbl_t;
/** Packed size of pgc_command_tbl_t in bytes (excludes pointed-to command data). */
#define PGC_COMMAND_TBL_SIZE 8U

/**
 * PGC Program Map
 */
typedef uint8_t pgc_program_map_t;

/**
 * Cell Playback Information.
 */
typedef struct {
  unsigned char block_mode       : 2; /**< Block mode for multi-angle. */
  unsigned char block_type       : 2; /**< Block type. */
  unsigned char seamless_play    : 1; /**< Seamless playback flag. */
  unsigned char interleaved      : 1; /**< Interleaved flag. */
  unsigned char stc_discontinuity: 1; /**< STC discontinuity flag. */
  unsigned char seamless_angle   : 1; /**< Seamless angle change flag. */
  unsigned char zero_1           : 1; /**< Reserved, must be zero. */
  unsigned char playback_mode    : 1;  /**< When set, enter StillMode after each VOBU */
  unsigned char restricted       : 1;  /**< ?? drop out of fastforward? */
  unsigned char cell_type        : 5;  /**< For karaoke; reserved otherwise. */
  uint8_t still_time;                   /**< Still time in seconds; 0 = off, 0xFF = infinite. */
  uint8_t cell_cmd_nr;                  /**< Cell command number (index into command table). */
  dvd_time_t playback_time;             /**< Total playback duration of this cell. */
  uint32_t first_sector;               /**< First sector of the cell. */
  uint32_t first_ilvu_end_sector;      /**< Last sector of the first ILVU. */
  uint32_t last_vobu_start_sector;     /**< Start sector of the last VOBU. */
  uint32_t last_sector;                /**< Last sector of the cell. */
} ATTRIBUTE_PACKED cell_playback_t;
/** Packed size of cell_playback_t in bytes. */
#define CELL_PLAYBACK_SIZE  24U

/** Block type: no angle block. */
#define BLOCK_TYPE_NONE         0x0
/** Block type: angle block. */
#define BLOCK_TYPE_ANGLE_BLOCK  0x1

/** Block mode: cell is not in a block. */
#define BLOCK_MODE_NOT_IN_BLOCK 0x0
/** Block mode: first cell of a block. */
#define BLOCK_MODE_FIRST_CELL   0x1
/** Block mode: cell is inside a block. */
#define BLOCK_MODE_IN_BLOCK     0x2
/** Block mode: last cell of a block. */
#define BLOCK_MODE_LAST_CELL    0x3

/**
 * Cell Position Information.
 */
typedef struct {
  uint16_t vob_id_nr; /**< VOB ID number. */
  uint8_t  zero_1; /**< Reserved, must be zero. */
  uint8_t  cell_nr;   /**< Cell number within the VOB. */
} ATTRIBUTE_PACKED cell_position_t;
/** Packed size of cell_position_t in bytes. */
#define CELL_POSITION_SIZE 4U

/**
 * User Operations.
 */
typedef struct {
  unsigned char zero                           : 7; /**< Reserved, must be zero. Bits 25–31. */
  unsigned char video_pres_mode_change         : 1; /**< Video presentation mode change allowed. */

  unsigned char karaoke_audio_pres_mode_change : 1; /**< Karaoke audio presentation mode change allowed. */
  unsigned char angle_change                   : 1; /**< Angle change allowed. */
  unsigned char subpic_stream_change           : 1; /**< Subpicture stream change allowed. */
  unsigned char audio_stream_change            : 1; /**< Audio stream change allowed. */
  unsigned char pause_on                       : 1; /**< Pause allowed. */
  unsigned char still_off                      : 1; /**< Still-off allowed. */
  unsigned char button_select_or_activate      : 1; /**< Button select or activate allowed. */
  unsigned char resume                         : 1; /**< Resume allowed. */

  unsigned char chapter_menu_call              : 1; /**< Chapter menu call allowed. */
  unsigned char angle_menu_call                : 1; /**< Angle menu call allowed. */
  unsigned char audio_menu_call                : 1; /**< Audio menu call allowed. */
  unsigned char subpic_menu_call               : 1; /**< Subpicture menu call allowed. */
  unsigned char root_menu_call                 : 1; /**< Root menu call allowed. */
  unsigned char title_menu_call                : 1; /**< Title menu call allowed. */
  unsigned char backward_scan                  : 1; /**< Backward scan allowed. */
  unsigned char forward_scan                   : 1; /**< Forward scan allowed. */

  unsigned char next_pg_search                 : 1; /**< Next program search allowed. */
  unsigned char prev_or_top_pg_search          : 1; /**< Previous or top program search allowed. */
  unsigned char time_or_chapter_search         : 1; /**< Time or chapter search allowed. */
  unsigned char go_up                          : 1; /**< Go-up allowed. */
  unsigned char stop                           : 1; /**< Stop allowed. */
  unsigned char title_play                     : 1; /**< Title play allowed. */
  unsigned char chapter_search_or_play         : 1; /**< Chapter search or play allowed. */
  unsigned char title_or_time_play             : 1; /**< Title or time play allowed. */
} ATTRIBUTE_PACKED user_ops_t;
/** Packed size of user_ops_t in bytes. */
#define USER_OPS_SIZE  4U

/**
 * Program Chain Information.
 */
typedef struct {
  uint16_t zero_1; /**< Reserved, must be zero. */
  uint8_t  nr_of_programs;               /**< Number of programs in this PGC. */
  uint8_t  nr_of_cells;          /**< Number of cells. */
  dvd_time_t playback_time;              /**< Total playback duration of this PGC. */
  user_ops_t prohibited_ops;     /**< Prohibited user operations. */
  uint16_t audio_control[8];     /**< Audio stream control (one per stream). */
  uint32_t subp_control[32];     /**< Sub-picture stream control (one per stream). */
  uint16_t next_pgc_nr;          /**< PGC number of the next PGC, or 0 if none. */
  uint16_t prev_pgc_nr;          /**< PGC number of the previous PGC, or 0 if none. */
  uint16_t goup_pgc_nr;          /**< PGC number of the go-up PGC, or 0 if none. */
  uint8_t  pg_playback_mode;     /**< Program playback mode. */
  uint8_t  still_time;           /**< Still time in seconds; 0 = no still, 0xFF = infinite. */
  uint32_t palette[16];           /**< CLUT palette entries (Y/Cr/Cb per entry). */
  uint16_t command_tbl_offset;   /**< Byte offset to the command table within the PGC. */
  uint16_t program_map_offset;   /**< Byte offset to the program map within the PGC. */
  uint16_t cell_playback_offset; /**< Byte offset to the cell playback info table within the PGC. */
  uint16_t cell_position_offset; /**< Byte offset to the cell position info table within the PGC. */
  pgc_command_tbl_t *command_tbl;   /**< Pointer to command table; NULL if none. */
  pgc_program_map_t  *program_map;  /**< Pointer to program map; NULL if none. */
  cell_playback_t *cell_playback;   /**< Pointer to cell playback info array; NULL if none. */
  cell_position_t *cell_position;   /**< Pointer to cell position info array; NULL if none. */
  int      ref_count;               /**< Reference count. */
} ATTRIBUTE_PACKED pgc_t;
/** Packed size of pgc_t in bytes (excludes pointed-to sub-tables). */
#define PGC_SIZE 236U

/**
 * Program Chain Information Search Pointer.
 */
typedef struct {
  uint8_t  entry_id;           /**< Entry identifier for this search pointer. */
  unsigned char block_mode : 2; /**< Block mode for grouped PGCs. */
  unsigned char block_type : 2; /**< Block type for grouped PGCs. */
  unsigned char zero_1   : 4; /**< Reserved, must be zero. */
  uint16_t ptl_id_mask;        /**< Parental ID mask. */
  uint32_t pgc_start_byte;     /**< Byte offset to the PGC within the PGCI table. */
  pgc_t *pgc;                  /**< Pointer to the PGC; NULL if not loaded. */
} ATTRIBUTE_PACKED pgci_srp_t;
/** Packed size of pgci_srp_t in bytes (excludes pointed-to PGC). */
#define PGCI_SRP_SIZE 8U

/**
 * Program Chain Information Table.
 */
typedef struct {
  uint16_t nr_of_pgci_srp;      /**< Number of PGC search pointers. */
  uint16_t zero_1; /**< Reserved, must be zero. */
  uint32_t last_byte;
  pgci_srp_t *pgci_srp;         /**< Pointer to the search pointer array. */
  int      ref_count;
} ATTRIBUTE_PACKED pgcit_t;
/** Packed size of pgcit_t in bytes (excludes pointed-to search pointer array). */
#define PGCIT_SIZE 8U

/**
 * Menu PGCI Language Unit.
 */
typedef struct {
  uint16_t lang_code;
  uint8_t  lang_extension;
  uint8_t  exists;              /**< Language unit exists flag. */
  uint32_t lang_start_byte;     /**< Byte offset to the language-specific PGCIT. */
  pgcit_t *pgcit;               /**< Pointer to the PGCI table for this language. */
} ATTRIBUTE_PACKED pgci_lu_t;
/** Packed size of pgci_lu_t in bytes (excludes pointed-to PGCIT). */
#define PGCI_LU_SIZE 8U

/**
 * Menu PGCI Unit Table.
 */
typedef struct {
  uint16_t nr_of_lus;           /**< Number of language units. */
  uint16_t zero_1; /**< Reserved, must be zero. */
  uint32_t last_byte;
  pgci_lu_t *lu;                /**< Pointer to the language unit array. */
} ATTRIBUTE_PACKED pgci_ut_t;
/** Packed size of pgci_ut_t in bytes (excludes pointed-to language unit array). */
#define PGCI_UT_SIZE 8U

/**
 * Cell Address Information.
 */
typedef struct {
  uint16_t vob_id;              /**< VOB identifier. */
  uint8_t  cell_id;             /**< Cell identifier within the VOB. */
  uint8_t  zero_1; /**< Reserved, must be zero. */
  uint32_t start_sector;
  uint32_t last_sector;
} ATTRIBUTE_PACKED cell_adr_t;
/** Packed size of cell_adr_t in bytes. */
#define CELL_ADDR_SIZE  12U

/**
 * Cell Address Table.
 */
typedef struct {
  uint16_t nr_of_vobs; /**< Number of VOBs in this cell address table. */
  uint16_t zero_1; /**< Reserved, must be zero. */
  uint32_t last_byte;
  cell_adr_t *cell_adr_table;  /**< Pointer to the cell address array. */
} ATTRIBUTE_PACKED c_adt_t;
/** Packed size of c_adt_t in bytes (excludes pointed-to cell address array). */
#define C_ADT_SIZE 8U

/**
 * VOBU Address Map.
 */
typedef struct {
  uint32_t last_byte;
  uint32_t *vobu_start_sectors; /**< Pointer to the VOBU start-sector array. */
} ATTRIBUTE_PACKED vobu_admap_t;
/** Packed size of vobu_admap_t in bytes (excludes pointed-to sector array). */
#define VOBU_ADMAP_SIZE 4U

/** @} */ /* ifo_common */


/**
 * @defgroup ifo_vmgi Video Manager Information (VMGI)
 * @{
 *
 * The following structures relate to the Video Manager.
 */

/**
 * Video Manager Information Management Table.
 */
typedef struct {
  char     vmg_identifier[12];  /**< "DVDVIDEO-VMG" identifier string. */
  uint32_t vmg_last_sector;     /**< Last sector of the VMG set. */
  uint8_t  zero_1[12]; /**< Reserved, must be zero. */
  uint32_t vmgi_last_sector;    /**< Last sector of the VMGI (BUP included). */
  uint8_t  zero_2; /**< Reserved, must be zero. */
  uint8_t  specification_version;
  uint32_t vmg_category;        /**< Disc category and mask type. */
  uint16_t vmg_nr_of_volumes;   /**< Number of volumes in the set. */
  uint16_t vmg_this_volume_nr;  /**< Volume number of this disc. */
  uint8_t  disc_side;
  uint8_t  zero_3[19]; /**< Reserved, must be zero. */
  uint16_t vmg_nr_of_title_sets;  /**< Number of VTSs. */
  char     provider_identifier[32]; /**< Provider identifier string. */
  uint64_t vmg_pos_code;            /**< VMG POS code. */
  uint8_t  zero_4[24]; /**< Reserved, must be zero. */
  uint32_t vmgi_last_byte;          /**< Last byte address of the VMGI. */
  uint32_t first_play_pgc;          /**< Sector offset to the first play PGC. */
  uint8_t  zero_5[56]; /**< Reserved, must be zero. */
  uint32_t vmgm_vobs;             /**< Sector address of VMGM_VOBS. */
  uint32_t tt_srpt;               /**< Sector address of TT_SRPT. */
  uint32_t vmgm_pgci_ut;          /**< Sector address of VMGM_PGCI_UT. */
  uint32_t ptl_mait;              /**< Sector address of PTL_MAIT. */
  uint32_t vts_atrt;              /**< Sector address of VTS_ATRT. */
  uint32_t txtdt_mgi;             /**< Sector address of TXTDT_MGI. */
  uint32_t vmgm_c_adt;            /**< Sector address of VMGM_C_ADT. */
  uint32_t vmgm_vobu_admap;       /**< Sector address of VMGM_VOBU_ADMAP. */
  uint8_t  zero_6[32]; /**< Reserved, must be zero. */

  video_attr_t vmgm_video_attr;                        /**< Video attributes for VMGM streams. */
  uint8_t  zero_7; /**< Reserved, must be zero. */
  uint8_t  nr_of_vmgm_audio_streams; /**< Number of audio streams in VMGM; should be 0 or 1. */
  audio_attr_t vmgm_audio_attr;                        /**< Audio attributes for the VMGM audio stream. */
  audio_attr_t zero_8[7]; /**< Reserved, must be zero. */
  uint8_t  zero_9[17]; /**< Reserved, must be zero. */
  uint8_t  nr_of_vmgm_subp_streams; /**< Number of subpicture streams in VMGM; should be 0 or 1. */
  subp_attr_t  vmgm_subp_attr;                         /**< Subpicture attributes for the VMGM subpicture stream. */
  subp_attr_t  zero_10[27];  /**< Reserved, must be zero. @todo Exact padding size uncertain. */
} ATTRIBUTE_PACKED vmgi_mat_t;
/** Packed size of vmgi_mat_t in bytes. */
#define VMGI_MAT_SIZE 510U

/* Downmix coefficients can be used to reduce 5.1 channels to stereo in DVD-Audio Discs */
/** Downmix equations
 * Left_out  = Lf_left  * Lf
 *           + Rf_left  * Rf
 *           + C_left   * C
 *           + LFE_left * LFE
 *           + Ls_left  * Ls
 *           + Rs_left  * Rs;
 * 
 * Right_out = Lf_right  * Lf
 *           + Rf_right  * Rf
 *           + C_right   * C
 *           + LFE_right * LFE
 *           + Ls_right  * Ls
 *           + Rs_right  * Rs;
 * 
 * Where:
 *   - Lf, Rf, C, LFE, Ls, Rs are the 5.1 input channels
 *   - Left_out, Right_out are the stereo output channels
 *   - Each coefficient (e.g. Lf_left, C_right) is an 8-bit gain factor
 */

typedef struct {
  /* it seems each entry is started and ended with padding */
  uint16_t zero_1; /**< Reserved padding before coefficients; must be zero. */
  /* each coefficient corresponds to stereo side for a channel in 5.1 */
  uint8_t Lf_left;   /**< Left-front to left output. */
  uint8_t Lf_right;  /**< Left-front to right output. */
  uint8_t Rf_left;   /**< Right-front to left output. */
  uint8_t Rf_right;  /**< Right-front to right output. */
  uint8_t C_left;    /**< Centre to left output. */
  uint8_t C_right;   /**< Centre to right output. */
  uint8_t LFE_left;  /**< LFE to left output. */
  uint8_t LFE_right; /**< LFE to right output. */
  uint8_t Ls_left;   /**< Left-surround to left output. */
  uint8_t Ls_right;  /**< Left-surround to right output. */
  uint8_t Rs_left;   /**< Right-surround to left output. */
  uint8_t Rs_right;  /**< Right-surround to right output. */

  uint16_t zero_2; /**< Reserved padding after coefficients; must be zero. */
} ATTRIBUTE_PACKED downmix_coeff_t;
/** Packed size of downmix_coeff_t in bytes. */
#define DOWNMIX_COEFF_SIZE 16U

/** @} */ /* ifo_vmgi */


/**
 * @defgroup ifo_samg "Simple Audio Manager (SAMG)"
 * Structures relating to the Simple Audio Manager, exclusive to DVD-Audio discs.
 * @{
 */

/**
 * Chapter entry for simple audio DVD-only players.
 * One of two DVD-A content managers.
 */
typedef struct {
  uint16_t zero_1; /**< Reserved. */
  uint8_t  group_num; /**< Group number. */
  uint8_t  chapter_num; /**< Chapter number within group. */
  uint32_t timestamp_pts; /**< Chapter start time (MPEG PTS, not DVD time). */
  uint32_t chapter_len; /**< Chapter length in PTS ticks. */
  uint32_t zero_2; /**< Reserved. */
  uint8_t  record_code; /**< Audio record coding mode. */
  uint8_t  bit_depth; /**< Bit depth of audio samples. */
  uint8_t  sampling_rate; /**< Audio sampling rate. */
  uint8_t  nr_channels; /**< Number of audio channels. */
  /* some DVD's made with authoring software keep downmix coefficients here */
  /* since I do not have samples of commercial discs that do this, I will not include it */
  uint8_t  zero_3[20]; /**< Reserved. */
  uint32_t start_sector_1; /**< AOB start sector. */
  uint32_t start_sector_2; /**< AOB start sector (repeated). */
  uint32_t end_sector; /**< AOB end sector. */
} ATTRIBUTE_PACKED samg_chapter_t;
/** Packed size of samg_chapter_t in bytes. */
#define SAMG_CHAPTER_SIZE 52U

/** Simple Audio Manager Information Table. */
typedef struct {
  char           samg_identifier[12]; /**< "DVDAUDIOSAMG" disc identifier. */
  uint16_t       nr_chapters; /**< Total number of chapter entries. */
  uint16_t       specification_version; /**< DVD-Audio specification version. */
  samg_chapter_t *samg_chapters; /**< Array of chapter entries. */
} ATTRIBUTE_PACKED samg_mat_t;
/** Packed size of samg_mat_t in bytes. */
#define SAMG_MAT_SIZE 16U

/** @} */ /* ifo_samg */

/**
 * @defgroup ifo_amgi "Audio Manager Information (AMGI)"
 * Structures relating to the Audio Manager, exclusive to DVD-Audio discs.
 * @{
 */

/**
 * Audio Manager Information Management Table.
 */
typedef struct {
  char     amg_identifier[12]; /**< "DVDAUDIOAMG1" disc identifier. */
  uint32_t amg_start_sector; /**< Start sector of Audio Manager. */
  uint8_t  zero_1[12]; /**< Reserved. */
  uint32_t amgi_last_sector; /**< Last sector of AMGI. */
  uint16_t specification_version; /**< DVD-Audio specification version. */
  uint8_t  zero_2[4]; /**< Reserved. */
  uint16_t amg_nr_of_volumes; /**< Total number of volumes in the set. */
  uint16_t amg_this_volume_nr; /**< Volume number of this disc. */
  uint8_t  disc_side; /**< Side of the disc (1 or 2). */
  uint8_t  zero_3[4]; /**< Reserved. */
  uint8_t  autoplay; /**< Autoplay flag. */
  uint32_t audio_sv_ifo_relative_p; /**< Relative pointer to audio SV IFO. */
  uint16_t unknown_1; /**< @todo Undocumented in DVD-Audio specs; some discs have a non-zero value. */
  uint8_t  zero_4[8]; /**< Reserved. */
  uint8_t  vmg_nr_of_title_sets;  /**< Number of video titlesets in audio zone. */
  uint8_t  amg_nr_of_title_sets;  /**< Number of audio titlesets in audio zone. */
  uint8_t  unknown_2[32]; /**< @todo May be set to zeros; purpose unknown. */
  uint8_t  unknown_3[8]; /**< @todo May be set to zeros; purpose unknown. */
  uint8_t  zero_5[24]; /**< Reserved. */
  uint32_t amg_end_byte_address; /**< Byte address of the end of the AMG. */
  uint8_t  unknown_4[4]; /**< @todo May be set to zeros; purpose unknown. */
  uint8_t  zero_6[56]; /**< Reserved. */
  uint16_t menu_prescence_1; /**< Optional menu presence flag; may be zero. */
  uint8_t  unknown_5[4]; /**< @todo Purpose unknown. */
  uint16_t unknown_6; /**< @todo Should be 0x01. */
  uint8_t  zero_7[2]; /**< Reserved. */
  uint16_t amg_nr_of_zones; /**< Number of zones; may be 0x02. */
  uint8_t  zero_8[2]; /**< Reserved. */
  uint16_t menu_prescence_2; /**< Optional menu presence flag; may be 0x03. */
  uint8_t  zero_9[48]; /**< Reserved. */
  uint8_t  last_sector_audio_sys_space; /**< Last sector of audio system space. */
  uint8_t  zero_10[79]; /**< Reserved. */
  uint8_t  menu_prescence_3; /**< Optional menu presence flag; will be 0x01. */
    /* XXX lots of padding after this to complete the sector*/
} ATTRIBUTE_PACKED amgi_mat_t;
/** Packed size of amgi_mat_t in bytes. */
#define AMGI_MAT_SIZE 337U

/* Sector 2 may have video tracks, sector 3 will not. If there are no video tracks the tables will be the same*/

/** Track entry for audio or video title in the AMGI track table. */
typedef struct {
  uint8_t  type_and_rank; /**< High nibble: track type; low nibble: rank (1–9). */
  uint8_t  nr_chapters_in_title; /**< Number of chapters in this title. */
  uint8_t  nr_visible_chapters_in_vts_title; /**< Visible chapter count in VTS title; zeros for audio records. */
  uint8_t  zero_1; /**< Reserved. */
  uint32_t len_audio_zone_pts; /**< Title length in MPEG PTS (not DVD time). */

  uint8_t  group_property; /**< Video: VTS number; audio: group rank. */
  uint8_t  title_property; /**< Video: title number; audio: title rank. */
  uint32_t ts_pointer_relative_sector; /**< Relative sector pointer to ATS or VTS. */
} ATTRIBUTE_PACKED track_info_t;
/** Packed size of track_info_t in bytes. */
#define TRACK_INFO_SIZE 14U

/** Table of track information entries in the AMGI. */
typedef struct {
  uint16_t     nr_of_titles; /**< Number of title entries in this table. */
  uint16_t     last_byte_in_table; /**< Byte offset of the last byte in the table. */
  track_info_t *tracks_info; /**< Array of track information entries. */
} ATTRIBUTE_PACKED tracks_info_table_t;
/** Packed size of tracks_info_table_t in bytes. */
#define TRACKS_INFO_TABLE_SIZE 4U


/** Title playback type flags. */
typedef struct {
  unsigned char zero_1                    : 1; /**< Reserved. */
  unsigned char multi_or_random_pgc_title : 1; /**< 0: one sequential PGC title. */
  unsigned char jlc_exists_in_cell_cmd    : 1; /**< Jump/link/call exists in cell commands. */
  unsigned char jlc_exists_in_prepost_cmd : 1; /**< Jump/link/call exists in pre/post commands. */
  unsigned char jlc_exists_in_button_cmd  : 1; /**< Jump/link/call exists in button commands. */
  unsigned char jlc_exists_in_tt_dom      : 1; /**< Jump/link/call exists in TT domain. */
  unsigned char chapter_search_or_play    : 1; /**< UOP 1: chapter search or play. */
  unsigned char title_or_time_play        : 1; /**< UOP 0: title or time play. */
} ATTRIBUTE_PACKED playback_type_t;
/** Packed size of playback_type_t in bytes. */
#define PLAYBACK_TYPE_SIZE 1U

/** @} */ /* ifo_amgi */

/**
 * @defgroup ifo_vmgi_tables "VMGI Tables"
 * @{
 */

/**
 * Title Information.
 */
typedef struct {
  playback_type_t pb_ty; /**< Playback type flags. */
  uint8_t  nr_of_angles; /**< Number of angles. */
  uint16_t nr_of_ptts; /**< Number of part-of-title (PTT) entries. */
  uint16_t parental_id; /**< Parental management bitmask. */
  uint8_t  title_set_nr; /**< Title set number containing this title. */
  uint8_t  vts_ttn; /**< Title number within the title set. */
  uint32_t title_set_sector; /**< Start sector of the title set. */
} ATTRIBUTE_PACKED title_info_t;
/** Packed size of title_info_t in bytes. */
#define TITLE_INFO_SIZE 12U

/**
 * PartOfTitle Search Pointer Table.
 */
typedef struct {
  uint16_t nr_of_srpts; /**< Number of title search pointer entries. */
  uint16_t zero_1; /**< Reserved. */
  uint32_t last_byte; /**< Byte offset of the last byte in this table. */
  title_info_t *title; /**< Array of title information entries. */
} ATTRIBUTE_PACKED tt_srpt_t;
/** Packed size of tt_srpt_t in bytes. */
#define TT_SRPT_SIZE 8U


/**
 * Parental Management Information Unit Table.
 * Level 1 (US: G), ..., 7 (US: NC-17), 8
 */
#define PTL_MAIT_NUM_LEVEL 8
typedef uint16_t pf_level_t[PTL_MAIT_NUM_LEVEL]; /**< Parental level bitmask array, one per level. */

/**
 * Parental Management Information Unit Table.
 */
typedef struct {
  uint16_t country_code; /**< ISO 3166-1 two-letter country code packed as uint16. */
  uint16_t zero_1; /**< Reserved. */
  uint16_t pf_ptl_mai_start_byte; /**< Start byte of the parental level mask table. */
  uint16_t zero_2; /**< Reserved. */
  pf_level_t *pf_ptl_mai; /**< Parental level mask table; nr_of_vtss+1 entries, video_ts first. */
} ATTRIBUTE_PACKED ptl_mait_country_t;
/** Packed size of ptl_mait_country_t in bytes. */
#define PTL_MAIT_COUNTRY_SIZE 8U

/**
 * Parental Management Information Table.
 */
typedef struct {
  uint16_t nr_of_countries; /**< Number of country entries. */
  uint16_t nr_of_vtss; /**< Number of VTS entries. */
  uint32_t last_byte; /**< Byte offset of the last byte in this table. */
  ptl_mait_country_t *countries; /**< Array of per-country parental information. */
} ATTRIBUTE_PACKED ptl_mait_t;
/** Packed size of ptl_mait_t in bytes. */
#define PTL_MAIT_SIZE 8U

/**
 * Video Title Set Attributes.
 */
typedef struct {
  uint32_t last_byte; /**< Byte offset of the last byte in this record. */
  uint32_t vts_cat; /**< VTS category bitmask. */

  video_attr_t vtsm_vobs_attr; /**< Video attributes of the VTS menu VOBs. */
  uint8_t  zero_1; /**< Reserved. */
  uint8_t  nr_of_vtsm_audio_streams; /**< Number of VTS menu audio streams; should be 0 or 1. */
  audio_attr_t vtsm_audio_attr; /**< Audio attributes of the VTS menu stream. */
  audio_attr_t zero_2[7]; /**< Reserved. */
  uint8_t  zero_3[16]; /**< Reserved. */
  uint8_t  zero_4; /**< Reserved. */
  uint8_t  nr_of_vtsm_subp_streams; /**< Number of VTS menu sub-picture streams; should be 0 or 1. */
  subp_attr_t vtsm_subp_attr; /**< Sub-picture attributes of the VTS menu stream. */
  subp_attr_t zero_5[27]; /**< Reserved. */

  uint8_t  zero_6[2]; /**< Reserved. */

  video_attr_t vtstt_vobs_video_attr; /**< Video attributes of the VTS title VOBs. */
  uint8_t  zero_7; /**< Reserved. */
  uint8_t  nr_of_vtstt_audio_streams; /**< Number of VTS title audio streams. */
  audio_attr_t vtstt_audio_attr[8]; /**< Audio attributes for each VTS title audio stream. */
  uint8_t  zero_8[16]; /**< Reserved. */
  uint8_t  zero_9; /**< Reserved. */
  uint8_t  nr_of_vtstt_subp_streams; /**< Number of VTS title sub-picture streams. */
  subp_attr_t vtstt_subp_attr[32]; /**< Sub-picture attributes for each VTS title stream. */
} ATTRIBUTE_PACKED vts_attributes_t;
/** Packed size of vts_attributes_t in bytes. */
#define VTS_ATTRIBUTES_SIZE 542U
/** Minimum packed size of vts_attributes_t in bytes. */
#define VTS_ATTRIBUTES_MIN_SIZE 356U

/**
 * Video Title Set Attribute Table.
 */
typedef struct {
  uint16_t nr_of_vtss; /**< Number of VTS entries. */
  uint16_t zero_1; /**< Reserved. */
  uint32_t last_byte; /**< Byte offset of the last byte in this table. */
  vts_attributes_t *vts; /**< Array of VTS attribute records. */
  uint32_t *vts_atrt_offsets; /**< Offsets table for each vts_attributes entry. */
} ATTRIBUTE_PACKED vts_atrt_t;
/** Packed size of vts_atrt_t in bytes. */
#define VTS_ATRT_SIZE 8U

/**
 * Text Data. (Incomplete)
 */
typedef struct {
  uint32_t last_byte;    /**< Byte offset of the last byte; offsets are relative to this. */
  uint16_t offsets[100]; /**< Offset table; nr_of_srpts+1 entries, first is disc title. */
#if 0
  uint16_t unknown; /* 0x48 ?? 0x48 words (16bit) info following */
  uint16_t zero_1;

  uint8_t type_of_info; /* ?? 01 == disc, 02 == Title, 04 == Title part */
  uint8_t unknown1;
  uint8_t unknown2;
  uint8_t unknown3;
  uint8_t unknown4; /* ?? always 0x30 language?, text format? */
  uint8_t unknown5;
  uint16_t offset; /* from first */

  char text[12]; /* ended by 0x09 */
#endif
} ATTRIBUTE_PACKED txtdt_t;
/** Packed size of txtdt_t in bytes. */
#define TXTDT_SIZE 204U

/**
 * Text Data Language Unit. (Incomplete)
 */
typedef struct {
  uint16_t lang_code; /**< ISO 639 language code. */
  uint8_t  zero_1; /**< Reserved. */
  uint8_t char_set;      /**< Character set: 0x00 Unicode, 0x01 ISO 646, 0x10 JIS Roman/Kanji, 0x11 ISO 8859-1, 0x12 Shift-JIS. */
  uint32_t txtdt_start_byte;  /**< Start byte of this language unit, relative to vmg_txtdt_mgi. */
  txtdt_t  *txtdt; /**< Pointer to text data for this language. */
} ATTRIBUTE_PACKED txtdt_lu_t;
/** Packed size of txtdt_lu_t in bytes. */
#define TXTDT_LU_SIZE 8U

/**
 * Text Data Manager Information. (Incomplete)
 */
typedef struct {
  char disc_name[12]; /**< Disc name string. */
  uint16_t unknown1; /**< @todo Purpose unknown. */
  uint16_t nr_of_language_units; /**< Number of language unit entries. */
  uint32_t last_byte; /**< Byte offset of the last byte in this structure. */
  txtdt_lu_t *lu; /**< Array of language unit entries. */
} ATTRIBUTE_PACKED txtdt_mgi_t;
/** Packed size of txtdt_mgi_t in bytes. */
#define TXTDT_MGI_SIZE 20U

/** @} */ /* ifo_vmgi_tables */


/**
 * @defgroup ifo_vts "Video Title Set (VTS)"
 * Structures relating to the Video Title Set (VTS).
 * @{
 */

/**
 * Video Title Set Information Management Table.
 */
typedef struct {
  char vts_identifier[12]; /**< "DVDVIDEO-VTS" disc identifier. */
  uint32_t vts_last_sector; /**< Last sector of the VTS (including BUP). */
  uint8_t  zero_1[12]; /**< Reserved. */
  uint32_t vtsi_last_sector; /**< Last sector of the VTSI. */
  uint8_t  zero_2; /**< Reserved. */
  uint8_t  specification_version; /**< DVD-Video specification version. */
  uint32_t vts_category; /**< VTS category bitmask. */
  uint16_t zero_3; /**< Reserved. */
  uint16_t zero_4; /**< Reserved. */
  uint8_t  zero_5; /**< Reserved. */
  uint8_t  zero_6[19]; /**< Reserved. */
  uint16_t zero_7; /**< Reserved. */
  uint8_t  zero_8[32]; /**< Reserved. */
  uint64_t zero_9; /**< Reserved. */
  uint8_t  zero_10[24]; /**< Reserved. */
  uint32_t vtsi_last_byte; /**< Last byte address of the VTSI. */
  uint32_t zero_11; /**< Reserved. */
  uint8_t  zero_12[56]; /**< Reserved. */
  uint32_t vtsm_vobs;       /**< Start sector of VTS menu VOBs. */
  uint32_t vtstt_vobs;      /**< Start sector of VTS title VOBs. */
  uint32_t vts_ptt_srpt;    /**< Start sector of VTS PTT search pointer table. */
  uint32_t vts_pgcit;       /**< Start sector of VTS PGC information table. */
  uint32_t vtsm_pgci_ut;    /**< Start sector of VTS menu PGC unit table. */
  uint32_t vts_tmapt;       /**< Start sector of VTS time map table. */
  uint32_t vtsm_c_adt;      /**< Start sector of VTS menu cell address table. */
  uint32_t vtsm_vobu_admap; /**< Start sector of VTS menu VOBU address map. */
  uint32_t vts_c_adt;       /**< Start sector of VTS cell address table. */
  uint32_t vts_vobu_admap;  /**< Start sector of VTS VOBU address map. */
  uint8_t  zero_13[24]; /**< Reserved. */

  video_attr_t vtsm_video_attr; /**< Video attributes of the VTS menu. */
  uint8_t  zero_14; /**< Reserved. */
  uint8_t  nr_of_vtsm_audio_streams; /**< Number of VTS menu audio streams; should be 0 or 1. */
  audio_attr_t vtsm_audio_attr; /**< Audio attributes of the VTS menu stream. */
  audio_attr_t zero_15[7]; /**< Reserved. */
  uint8_t  zero_16[17]; /**< Reserved. */
  uint8_t  nr_of_vtsm_subp_streams; /**< Number of VTS menu sub-picture streams; should be 0 or 1. */
  subp_attr_t vtsm_subp_attr; /**< Sub-picture attributes of the VTS menu stream. */
  subp_attr_t zero_17[27]; /**< Reserved. */
  uint8_t  zero_18[2]; /**< Reserved. */

  video_attr_t vts_video_attr; /**< Video attributes of the VTS title. */
  uint8_t  zero_19; /**< Reserved. */
  uint8_t  nr_of_vts_audio_streams; /**< Number of VTS title audio streams. */
  audio_attr_t vts_audio_attr[8]; /**< Audio attributes for each VTS title audio stream. */
  uint8_t  zero_20[17]; /**< Reserved. */
  uint8_t  nr_of_vts_subp_streams; /**< Number of VTS title sub-picture streams. */
  subp_attr_t vts_subp_attr[32]; /**< Sub-picture attributes for each VTS title stream. */
  uint16_t zero_21; /**< Reserved. */
  multichannel_ext_t vts_mu_audio_attr[8]; /**< Multi-channel audio extension attributes. */
  /* XXX: how much 'padding' here, if any? */
} ATTRIBUTE_PACKED vtsi_mat_t;
/** Packed size of vtsi_mat_t in bytes. */
#define VTSI_MAT_SIZE 984U


/** Audio record coding parameters for a single stream. */
typedef struct {
  /* 0x0000 for lpcm or 0x0100 for mlp, DTS seems to be 0x0500 and has different fields*/
  uint8_t encoding; /**< Encoding type: 0x00 LPCM, 0x01 MLP, 0x05 DTS. */
  uint8_t unknown1; /**< @todo Purpose unknown. */
  /* for stereo 0f 16 bit, 1f 20 bit, 2f 24 bit*/
  /* f is a placeholder for the nibbles that is used for channel groups*/
  /* otherwise if its 5.1 channels each nibble represents a channel group (G1, G2),*/
  uint8_t  bitrate; /**< Bit depth nibbles: 0x0f=16-bit, 0x1f=20-bit, 0x2f=24-bit; for 5.1 each nibble is a channel group. */
  /* 8f 44khz, 0f 48khz, 1f 96khz, 2f 192khz*/
  /* otherwise if its 5.1 channels each nibble represents a channel group (G1, G2)*/
  uint8_t  sampling_frequency; /**< Sample rate nibbles: 0x8f=44kHz, 0x0f=48kHz, 0x1f=96kHz, 0x2f=192kHz; for 5.1 each nibble is a channel group. */
  /* 00 1 channel, 01 2 channels, 11 5.1 channels*/
  uint8_t  nr_channels; /**< Channel count: 0x00=mono, 0x01=stereo, 0x11=5.1. */
  uint8_t  unknown2; /**< @todo Purpose unknown. */
  uint8_t zero[10]; /**< Reserved. */
} ATTRIBUTE_PACKED atsi_record_t;
/** Packed size of atsi_record_t in bytes. */
#define ATSI_RECORD_SIZE 16U

/**
 * ATS
 *
 * Structures relating to the Audio Title Set (ATS).
 */

/**
 * Audio Title Set Information Management Table. Exclusive to DVD-Audio discs
 */
/** Maximum number of audio coding records per ATS. */
#define ATSI_RECORD_MAX_SIZE 8
/** Maximum size of downmix coefficient table. */
#define DOWNMIX_COEFF_MAX_SIZE 16

typedef struct {
  char          ats_identifier[12]; /**< "DVDAUDIO-ATS" disc identifier. */
  uint32_t      ats_last_sector; /**< Last sector of ATS_XX_0.BUP. */
  uint8_t       zero_1[12]; /**< Reserved. */
  uint32_t      atsi_last_sector; /**< Last sector of ATS_XX_0.IFO. */
  uint16_t      specification_version; /**< DVD-Audio specification version. */
  uint32_t      unknown_1; /**< @todo Purpose unknown. */
  uint8_t       zero_2[90]; /**< Reserved. */
  uint32_t      atsi_last_byte; /**< Last byte address of the ATSI. */
  uint8_t       zero_3[60]; /**< Reserved. */
  uint32_t      vtsm_vobs;       /**< Start sector of VTS menu VOBs; may be zero. */
  uint32_t      atst_aobs;       /**< Start sector of ATST or VTST audio object stream. */
  uint32_t      vts_ptt_srpt;    /**< Start sector of PTT search pointer table; may be zero. */
  uint32_t      ats_pgci_ut;    /**< Start sector of ATS PGC unit table. */
  uint32_t      vtsm_pgci_ut;    /**< Start sector of VTS menu PGC unit table; may be zero. */
  uint32_t      vts_tmapt;       /**< Start sector of time map table. */
  uint32_t      vtsm_c_adt;      /**< Start sector of VTS menu cell address table. */
  uint32_t      vtsm_vobu_admap; /**< Start sector of VTS menu VOBU address map. */
  uint32_t      vts_c_adt;       /**< Start sector of cell address table. */
  uint32_t      vts_vobu_admap;  /**< Start sector of VOBU address map. */
  uint8_t       zero_4[24]; /**< Reserved. */
  /* the majority, or even all of these entries may be zero*/
  atsi_record_t atsi_record[ATSI_RECORD_MAX_SIZE]; /**< Audio coding records; most or all may be zero. */
  downmix_coeff_t downmix_coefficients[DOWNMIX_COEFF_MAX_SIZE]; /**< Downmix coefficient records. */
} ATTRIBUTE_PACKED atsi_mat_t;
/** Packed size of atsi_mat_t in bytes. */
#define ATSI_MAT_SIZE 640U

/** Index entry pointing to a title record within the ATSI title table. */
typedef struct {
  uint16_t unknown_1; /**< @todo Appears to be a sequential index; increments by 0x100. */
  uint16_t unkown_2; /**< @todo Either 0x0000 or 0x0100. */
  uint32_t offset_record_table; /**< Byte offset to the corresponding title record table. */
} ATTRIBUTE_PACKED atsi_title_index_t;
/** Packed size of atsi_title_index_t in bytes. */
#define ATSI_TITLE_INDEX_SIZE 8U

/* this will be repeated for each track in each title*/
/** Timestamp entry for one audio track within a title. */
typedef struct {
  uint16_t unknown_1; /**< @todo Will be 0x0000. */
  uint16_t unknown_2; /**< @todo Will be 0x0000. */
  uint8_t  track_number_in_title; /**< Track number within its title. */
  uint8_t  unknown_3; /**< @todo Will be 0x00. */
  uint32_t first_pts_of_track; /**< Start time of track in MPEG PTS (not DVD time). */

  uint32_t length_pts_of_track; /**< Duration of track in MPEG PTS (not DVD time). */

  uint8_t  zero[6]; /**< Reserved. */
} ATTRIBUTE_PACKED atsi_track_timestamp_t;
/** Packed size of atsi_track_timestamp_t in bytes. */
#define ATSI_TRACK_TIMESTAMP_SIZE 20U

/* this will come after all of the track timstamps, a set of 12byte sector pointer records. One for each track*/
/** Sector pointer locating one audio track in the AOB files. */
typedef struct {
  uint32_t unknown_1; /**< @todo Will be 0x01000000. */
  uint32_t start_sector; /**< Start sector of the track, relative to the first AOB file. */
  uint32_t end_sector; /**< End sector of the track, relative to the first AOB file. */
} ATTRIBUTE_PACKED atsi_track_pointer_t;
/** Packed size of atsi_track_pointer_t in bytes. */
#define ATSI_TRACK_POINTER_SIZE 12U

/* the bellow entries are likely related to still frames, they are still largly undocumented
 * likely contain some information on duration of still images */
/** Range entry likely describing a still-image duration range. */
typedef struct {
  uint8_t  unknown_1; /**< @todo Always 0x01. */
  uint8_t  unknown_2; /**< @todo Probably a flag; sometimes 0x00, sometimes 0x04. */
  uint16_t start_value; /**< Start of range; entries form contiguous ranges. */
  uint16_t end_value; /**< End of range. */
} ATTRIBUTE_PACKED atsi_asvs_range_t;
/** Packed size of atsi_asvs_range_t in bytes. */
#define ATSI_ASVS_RANGES_TABLE_SIZE 6U

/* there is one set of these per frame group, resets at 01 when at start of group */
/** Per-frame metadata entry within a still-image frame group. */
typedef struct {
  uint8_t  frame_index; /**< Frame index within the group; resets to 1 at the start of each group. */
  uint8_t  unknown_1; /**< @todo Zero. */
  uint16_t unknown_2; /**< @todo Purpose unknown. */
  uint16_t unknown_3; /**< @todo Purpose unknown. */
  uint16_t unknown_4; /**< @todo Purpose unknown. */
  uint16_t unknown_5; /**< @todo Purpose unknown. */
} ATTRIBUTE_PACKED atsi_asvs_frame_t;
/** Packed size of atsi_asvs_frame_t in bytes. */
#define ATSI_ASVS_FRAME_TABLE_SIZE 10U

/** Complete title record containing track timestamps, sector pointers, and optional ASVS data. */
typedef struct {
  uint16_t unknown_1; /**< @todo Will be 0x0000. */
  uint8_t  nr_tracks; /**< Number of tracks in this title. */
  uint8_t  nr_pointer_records; /**< Number of sector pointer records. */
  uint32_t length_pts; /**< Total title length in MPEG PTS (not DVD time). */

  uint16_t unknown_3; /**< @todo Will be 0x0000. */
  uint16_t unknown_4; /**< @todo Will be 0x0010. */
  uint16_t start_sector_pointers_table; /**< Offset to the sector pointers table, relative to the start of this title record. */
  uint16_t unknown_5; /**< @todo Will be 0x0000. */
  atsi_track_timestamp_t *atsi_track_timestamp_rows; /**< Track timestamp entries; count determined by nr_tracks. */
  atsi_track_pointer_t   *atsi_track_pointer_rows; /**< Track sector pointer entries; one per track. */

  /* these entries only exist when theres an ASVS */
  atsi_asvs_range_t      *atsi_asvs_range_rows; /**< ASVS range entries; only present when an ASVS exists; count determined by nr_tracks. */
  atsi_asvs_frame_t      *atsi_track_still_frame_rows;  /**< ASVS frame entries; only present when an ASVS exists; total count from the ASVS structure. */
} ATTRIBUTE_PACKED atsi_title_record_t;
/** Packed size of atsi_title_record_t in bytes. */
#define ATSI_TITLE_ROW_TABLE_SIZE 16U

/** Top-level title table for the ATS, indexing all title records. */
typedef struct {
  uint16_t               nr_titles; /**< Number of titles in this table. */
  uint16_t               zero_1; /**< Reserved. */
  uint32_t               last_byte_address; /**< Last byte address of the title table. */
  atsi_title_index_t     *atsi_index_rows;   /**< Array of title index entries; count determined by nr_titles. */
  atsi_title_record_t    *atsi_title_row_tables;   /**< Array of title record tables; count determined by nr_titles. */
} ATTRIBUTE_PACKED atsi_title_table_t;
/** Packed size of atsi_title_table_t in bytes. */
#define ATSI_TITLE_TABLE_SIZE 8U

/** @} */ /* ifo_vts */

/**
 * @defgroup ifo_asvs "Audio Still Video Set (ASVS)"
 * Structures relating to the Audio Still Video Set (ASVS).
 * @{
 */

/**
 * ASVS Frame Groupings (unofficial term):
 *
 * Frame groupings are unrelated to DVD-Audio audio groups. When multiple 
 * groupings exist, they represent sets of frames per audio track (typically
 * lyric pages or per-track menus). Each DVD-Audio trackpoint requires an
 * associated still frame.
 *
 * Multiple groupings present:
 *   - Frame records use relative sector offsets from grouping's start_sector
 *   - High bit (0x8000) set in frame_record_t marks grouping boundaries
 *
 * Single grouping only:
 *   - Frame records contain absolute sector addresses (high bit clear)
 *   - Seems to indicates simple still frames without menus/lyrics
 *
 * The unknown2[72] block likely contains encoder metadata (resolution, color)
 * and is likely not required for frame extraction.
 *
 * there seems to be header offset in the vob file of 35 bytes
 */

 /**
 * ASVS Group Entry
 * Describes a contiguous sequence of frames in the MPEG stream,
 */
typedef struct {
  uint8_t  nr_frames; /**< Number of still frames in this group. */
  uint8_t  unknown; /**< @todo Purpose unknown. */
  uint16_t start_frame; /**< Starting frame number. */
  uint16_t zero1; /**< Reserved. */
  uint16_t start_sector; /**< Starting sector on disc. */
} ATTRIBUTE_PACKED asvs_group_t;
/** Packed size of asvs_group_t in bytes. */
#define ASVS_GROUP_SIZE 8U

/** Maximum number of group entries in the ASVS. */
#define ASVS_GROUP_MAX_SIZE 99U

/**
 * offset in sectors relative to the group start_sector
 * total number of frames is the sum of nr_frames for each element in asvs_groups 
 * If high bit set (0x8000): relative offset within group
 * Otherwise: absolute frame position
 */
typedef uint16_t frame_record_t;
/** Packed size of frame_record_t in bytes. */
#define ASVS_FRAME_RECORD_SIZE 2U

/**
 * Audio Still Video Set Management Table. Exclusive to DVD-Audio discs
 */
typedef struct {
  char          asvs_identifier[12]; /**< ASVS identifier string. */
  uint16_t      asvs_nr_groups; /**< Number of audio still video groups. */
  uint16_t      specification_version; /**< Specification version; always 0x0012. */
  uint16_t      zero1; /**< Reserved. */
  uint16_t      unknown1; /**< @todo Always 0x0002; purpose unknown. */
  uint16_t      zero2; /**< Reserved, must be zero. */
  uint16_t      length_sectors; /**< Total length in sectors. */
  uint8_t       unknown2[72]; /**< @todo Encoder metadata; purpose not fully known. */
  asvs_group_t  asvs_groups[ASVS_GROUP_MAX_SIZE]; /**< Array of ASVS group descriptors. */
  frame_record_t *frame_offsets_sectors; /**< Sector offsets for each frame. */
} ATTRIBUTE_PACKED asvs_mat_t;
/** Packed size of asvs_mat_t in bytes. */
#define ASVS_MAT_SIZE 888U

/** @} */ /* ifo_asvs */

/**
 * @defgroup ifo_vts_tables "VTS Tables"
 * @{
 */

/**
 * PartOfTitle Unit Information.
 */
typedef struct {
  uint16_t pgcn; /**< Program chain number. */
  uint16_t pgn; /**< Program number within the program chain. */
} ATTRIBUTE_PACKED ptt_info_t;
/** Packed size of ptt_info_t in bytes. */
#define PTT_INFO_SIZE  4U

/**
 * PartOfTitle Information.
 */
typedef struct {
  uint16_t nr_of_ptts; /**< Number of PTT entries in this title. */
  ptt_info_t *ptt; /**< Array of PTT entries. */
} ATTRIBUTE_PACKED ttu_t;
/** Packed size of ttu_t in bytes. */
#define TTU_SIZE 2U

/**
 * PartOfTitle Search Pointer Table.
 */
typedef struct {
  uint16_t nr_of_srpts; /**< Number of title search pointer entries. */
  uint16_t zero_1; /**< Reserved. */
  uint32_t last_byte; /**< Byte offset of the last byte in this table. */
  ttu_t  *title; /**< Array of title PTT information. */
  uint32_t *ttu_offset; /**< Offset table for each ttu entry. */
} ATTRIBUTE_PACKED vts_ptt_srpt_t;
/** Packed size of vts_ptt_srpt_t in bytes. */
#define VTS_PTT_SRPT_SIZE 8U


/**
 * Time Map Entry.
 */
/* Should this be bit field at all or just the uint32_t? */
typedef uint32_t map_ent_t;

/**
 * Time Map.
 */
typedef struct {
  uint8_t  tmu;   /**< Time unit in seconds. */
  uint8_t  zero_1; /**< Reserved. */
  uint16_t nr_of_entries; /**< Number of time map entries. */
  map_ent_t *map_ent; /**< Array of time map entries. */
} ATTRIBUTE_PACKED vts_tmap_t;
/** Packed size of vts_tmap_t in bytes. */
#define VTS_TMAP_SIZE 4U

/**
 * Time Map Table.
 */
typedef struct {
  uint16_t nr_of_tmaps; /**< Number of time map entries. */
  uint16_t zero_1; /**< Reserved. */
  uint32_t last_byte; /**< Byte offset of the last byte in this table. */
  vts_tmap_t *tmap; /**< Array of time maps. */
  uint32_t *tmap_offset; /**< Offset table for each tmap entry. */
} ATTRIBUTE_PACKED vts_tmapt_t;
/** Packed size of vts_tmapt_t in bytes. */
#define VTS_TMAPT_SIZE 8U

/** @} */ /* ifo_vts_tables */

/**
 * @defgroup ifo_dvdvr "DVD-VR Structures"
 *
 * Structures in the DVD-VR format (DVD-R, DVD-RW, DVD+RW, DVD-RAM)
 * produced by a DVD-VR recorder (camcorder or standalone DVD recorder).
 * @{
 */

/**
 * CPRM (Content Protection for Recordable Media) information.
 */
typedef struct {
    uint8_t supported;    /**< Encrypted Title Key Status. */
    uint8_t title_key[8]; /**< Title key; must be decrypted using the media key. */
} ATTRIBUTE_PACKED cprm_info_t;
/** Packed size of cprm_info_t in bytes. */
#define CPRM_INFO_SIZE 9U

/**
 * Real-Time AV Video Manager Information (RTAV_VMGI).
 *
 * Header of the IFO equivalent on a DVD-VR disc.
 * Field suffix numbers are decimal byte offsets from the start of the structure.
 */
typedef struct {
  /* Suffix numbers are decimal offsets */
  /* 0 */
  char     id[12];          /**< Disc identifier string. */
  uint32_t vmg_ea;          /**< End address of the VMG. */
  uint8_t  zero_16[12];     /**< Reserved. */
  uint32_t vmgi_ea;         /**< End address of the VMGI, including playlist info after this structure. */
  uint16_t version;         /**< Specification version. */
  /* 34 */                  /* Different from DVD-Video from here */
  uint8_t  zero_34[30];     /**< Reserved. */
  uint8_t  tm_zone;         /**< Time zone. */
  uint16_t still_tm;        /**< Still time for still pictures. */
  uint8_t  txt_encoding;    /**< Text encoding, as per VideoTextDataUsage.pdf. */
  uint8_t  data_68[30];     /**< @todo Purpose undocumented. */
  /* 98 */
  char     disc_info1[64];  /**< Format name, or copy of disc_info2. */
  char     disc_info2[64];  /**< Format name, recording time, or user label. */
  uint8_t  zero_226[30];    /**< Reserved. */
  /* 256 */
  uint32_t org_pgci_sa;     /**< Start address of the original program chain information. */
  uint32_t org_pgci_ea;     /**< End address of the original program chain information. */
  uint8_t  unknown_264[7];  /**< @todo Purpose unknown. */
  cprm_info_t cprm_info;    /**< CPRM content protection data. */
  uint8_t  zero_280[24];    /**< Reserved. */
  /* 304 */
  uint32_t ud_pgcit_sa;     /**< Start address of the user-defined program chain information table. */
  uint32_t info_308_sa;     /**< @todo Purpose unknown. Start address. */
  uint32_t info_312_sa;     /**< @todo Purpose unknown. */
  uint32_t info_316_sa;     /**< @todo Purpose unknown. Start address. */
  uint8_t  zero_320[32];    /**< Reserved. */
  uint32_t txtdt_mg_sa;     /**< Start address of extra program attributes (channel IDs, etc.). */
  uint32_t mnfit_sa;        /**< Start address of the manufacturer information table. */
  uint8_t  zero_360[152];   /**< Reserved. */
} ATTRIBUTE_PACKED rtav_vmgi_t;
/** Packed size of rtav_vmgi_t in bytes. */
#define RTAV_VMGI_SIZE 512U

/**
 * Audio attribute block used in DVD-VR format.
 */
typedef struct {
  uint8_t audio_attr[3]; /**< Packed audio attributes. */
} ATTRIBUTE_PACKED audio_attr_vr_t;

/**
 * Program timestamp (PGTM) as a 5-byte packed value.
 */
typedef struct {
  uint8_t pgtm[5]; /**< Packed program timestamp bytes. */
} ATTRIBUTE_PACKED pgtm_t;

/**
 * Presentation timestamp (PTM) used throughout for timing.
 */
/* used throughout the program for timestamps */
typedef struct {
  uint32_t ptm;       /**< Presentation timestamp. */
  uint16_t ptm_extra; /**< Extra timestamp data supplementing DSI packets. */
} ATTRIBUTE_PACKED ptm_t;

/**
 * Adjacent VOB information block.
 */
typedef struct {
  uint8_t  data[12]; /**< @todo Purpose unknown. Raw adjacent VOB data. */
} ATTRIBUTE_PACKED adj_vob_t;
/** Packed size of adj_vob_t in bytes. */
#define ADJ_VOB_SIZE 12U

/**
 * Time index entry mapping a timestamp to a VOBU address.
 */
typedef struct {
  uint16_t  vobu_entn; /**< Entry VOBU number. */
  uint8_t   tm_diff;   /**< Time difference from previous entry. */
  uint32_t  vobu_adr;  /**< VOBU sector address. */
} ATTRIBUTE_PACKED time_info_t;
/** Packed size of time_info_t in bytes. */
#define TIME_INFO_SIZE 7U

/**
 * VOBU (Video Object Unit) size descriptor.
 */
typedef struct {
  uint8_t  data1;     /**< @todo Purpose unknown. */
  /* only 14 bits are used for size,
   * but use full 16 for easy access.  */
  uint16_t vobu_size; /**< Size of the VOBU; only the lower 14 bits are significant. */
} ATTRIBUTE_PACKED vobu_info_t;
/** Packed size of vobu_info_t in bytes. */
#define VOBU_INFO_SIZE 3U

/**
 * Virtual VOB header describing a single recorded video object.
 */
typedef struct {
  uint16_t vob_attr;      /**< VOB attribute flags. */
  pgtm_t   vob_timestamp; /**< Recording timestamp for this VOB. */
  uint8_t  data1;         /**< @todo Purpose unknown. */
  uint8_t  vob_format_id; /**< Index into the vob_format table for this VOB. */
  ptm_t    vob_v_s_ptm;   /**< Video start presentation timestamp. */
  ptm_t    vob_v_e_ptm;   /**< Video end presentation timestamp. */
} ATTRIBUTE_PACKED vvob_t; /* Virtual VOB */
/** Packed size of vvob_t in bytes. */
#define VVOB_SIZE 21U

/**
 * VOBU map linking time index entries to VOBU size descriptors for a VOB.
 */
typedef struct {
  uint16_t nr_of_time_info; /**< Number of time_info entries. */
  uint16_t nr_of_vobu_info; /**< Number of vobu_info entries. */
  uint16_t time_offset;     /**< Byte offset to the time_info array within the VOB. */
  uint32_t vob_offset;      /**< Sector offset of the VOB on disc. */

  time_info_t* time_infos;  /**< Array of time index entries. */
  vobu_info_t* vobu_infos;  /**< Array of VOBU size descriptors. */
} ATTRIBUTE_PACKED vobu_map_t;
/** Packed size of vobu_map_t in bytes. */
#define VOBU_MAP_SIZE 10U

/**
 * Program Group Information entry describing one recorded VOB with its VOBU map.
 *
 * This struct cannot be packed because adj_info may be skipped on disc.
 */
/* This struct can not be packed, since adj_info may be skipped */
typedef struct {
  vvob_t      header;   /**< The 21-byte virtual VOB header. */

  /* Always allocated. Contains valid data ONLY if (header.vob_attr & 0x80) */
  /* optional */
  adj_vob_t   adj_info; /**< Optional adjacent VOB block; valid only when (header.vob_attr & 0x80). */
  /* optional */

  vobu_map_t  map;      /**< The VOBU time map for this VOB. */
} pgi_t;

/**
 * VOB format descriptor specifying the codec parameters for a recorded VOB.
 */
typedef struct {
  uint16_t video_attr;          /**< Video attribute flags. */
  uint8_t  nr_of_audio_streams; /**< Number of audio streams present. */
  uint8_t  data1;               /**< @todo Purpose unknown. */
  audio_attr_vr_t  audio_attr0; /**< Attributes for audio stream 0. */
  audio_attr_vr_t  audio_attr1; /**< Attributes for audio stream 1. */
  uint8_t  data2[50];           /**< @todo Purpose unknown. */
} ATTRIBUTE_PACKED vob_format_t;
/** Packed size of vob_format_t in bytes. */
#define VOB_FORMAT_SIZE 60U

/**
 * Program Cell Information Table (PGCI) for DVD-VR.
 *
 * Describes the VOB format and the list of program group entries that
 * together describe the VRO file contents.
 */
/* codec settings, done automatically by demuxer */
typedef struct {
  uint16_t zero1;             /**< Reserved. */
  uint8_t  nr_of_pgi;         /**< Number of program group information (PGI) entries. */
  uint8_t  nr_of_vob_formats; /**< Number of VOB format descriptors. */
  uint32_t len_org_pgci;      /**< Byte length of the PGCI combined with the PGC_GI. */

  vob_format_t* vob_formats;  /**< Array of VOB format descriptors. */
} ATTRIBUTE_PACKED pgci_t; /* Program Info Table */
/** Packed size of pgci_t in bytes. */
#define PGCI_SIZE 8U

/**
 * Program Cell General Information (PGC_GI) listing individual video recordings.
 */
/* this defines individual video recordings (clips, programs) */
typedef struct {
  uint16_t  nr_of_programs;  /**< Number of programs (clips) in this recording. */
  uint32_t* program_offsets; /**< Array of VOBU start sector addresses for each program. */
  pgi_t*    pgi;             /**< Array of program group information entries. */
} ATTRIBUTE_PACKED pgc_gi_t; /* program locations table */
/** Packed size of pgc_gi_t in bytes. */
#define PGC_GI_SIZE 2U

/**
 * User-Defined Program Cell Information entry describing a title (program set).
 */
typedef struct  {
  uint8_t  data1;          /**< @todo Purpose unknown. */
  uint8_t  data2;          /**< @todo Purpose unknown. */
  uint16_t nr_of_programs; /**< Number of programs in this program set. */
  char     label[64];      /**< ASCII label; may not be NUL-terminated. */
  char     title[64];      /**< Title string; may equal label, be NUL, or use another charset. */
  uint16_t prog_set_id;    /**< Program set ID (LG V1.1 discs). */
  uint16_t first_prog_id;  /**< ID of the first program in this program set. */
  char     data3[6];       /**< @todo Purpose unknown. */
} ATTRIBUTE_PACKED ud_pgci_t;
/** Packed size of ud_pgci_t in bytes. */
#define UD_PGCI_SIZE 142U

/**
 * Movie cell entry point, marking a seekable chapter within a cell.
 */
typedef struct  {
  uint8_t    ep_ty;   /**< Entry point type. */
  ptm_t      ep_ptm; /**< Entry point presentation timestamp. */
} ATTRIBUTE_PACKED m_c_epi_t;
/** Packed size of m_c_epi_t in bytes. */
#define M_C_EPI_SIZE 7U

/**
 * Movie cell general information describing a single cell (clip or still image).
 */
typedef struct  {
  uint8_t    type;          /**< Cell type: @c MOVIE_CELL_TYPE or @c STILL_CELL_TYPE. */
  uint8_t    reserved;      /**< Reserved. */
  union {
    struct {
      uint8_t group_id;     /**< Still image group identifier. */
      uint8_t start_image;  /**< Index of the first image in this still group. */
    } still_id;             /**< Used when type is @c STILL_CELL_TYPE. */
    uint16_t m_vobi_srpn;   /**< Movie VOBI sequential reference number; used when type is @c MOVIE_CELL_TYPE. */
  };
  uint8_t    end_image;     /**< Index of the last image; zero for movie cells. */
  uint8_t    c_epi_n;       /**< Number of entry points; used to allocate m_c_epi. */
  ptm_t      c_v_s_ptm;    /**< Cell video start presentation timestamp. */
  ptm_t      c_v_e_ptm;    /**< Cell video end presentation timestamp. */
  m_c_epi_t* m_c_epi;      /**< Array of movie cell entry points (seekable chapters). */
} ATTRIBUTE_PACKED m_c_gi_t;
/** Packed size of m_c_gi_t in bytes. */
#define M_C_GI_SIZE 18U

/** Cell type: movie (motion video). */
#define MOVIE_CELL_TYPE 0
/** Cell type: still image. */
#define STILL_CELL_TYPE 2

/**
 * User-Defined Program Chain Information Table (UD_PGCIT).
 *
 * Acts as a playlist menu, grouping recordings into titled program sets.
 */
/* this is like a playlist menu, it defines titles (groups of clips) */
typedef struct  {
  uint8_t    data1;                /**< @todo Purpose unknown. */
  uint8_t    nr_of_pgci;           /**< Number of user-defined program chain entries. */
  uint16_t   total_nr_of_programs; /**< Total number of programs on the disc. */
  ud_pgci_t* ud_pgci_items;        /**< Array of user-defined program chain entries. */
  uint32_t*  ci_offsets;           /**< Array of byte offsets to each cell information block. */
  m_c_gi_t*  m_c_gi;               /**< Array of movie cell general information entries. */
} ATTRIBUTE_PACKED ud_pgcit_t; /* global info for Program Set*/
/** Packed size of ud_pgcit_t in bytes. */
#define UD_PGCIT_SIZE 4U

/** Size of a cell information offset entry in bytes. */
#define CI_OFFSET_SIZE 4U

/** @} */ /* ifo_dvdvr */

#if PRAGMA_PACK
#pragma pack()
#endif


/**
 * @defgroup ifo_handle "IFO Handle"
 *
 * Handle to a parsed IFO file, covering all three DVD format variants.
 * @{
 */

/** Identifies which DVD format variant an IFO file belongs to. */
typedef enum{
    IFO_UNKNOWN,         /**< Format not yet determined or not recognised. */
    IFO_VIDEO,           /**< DVD-Video (VIDEO_TS / VTS_XX_0 IFO). */
    IFO_AUDIO,           /**< DVD-Audio (AUDIO_TS / ATS_XX_0 IFO). */
    IFO_VIDEO_RECORDING  /**< DVD-VR recorded disc (DVD-R, DVD-RW, DVD-RAM). */
} ifo_format_t;

/**
 * Handle to a parsed IFO file.
 *
 * The structure is divided into two parts: the VMGI (Video Manager Information)
 * read from VIDEO_TS.[IFO,BUP], and the VTSI (Video Title Set Information)
 * read from VTS_XX_0.[IFO,BUP].  For DVD-Audio and DVD-VR discs the
 * corresponding format-specific tables occupy the same union slots.
 *
 * The ifo_format field selects which anonymous struct within the union
 * holds valid pointers, reducing the amount of format-specific branching
 * in the rest of the library.
 */
/* format type will be used in order to reduce ammount of code refactoring, hopefully add some 
 * detection mechanism later as well.
 * */
typedef struct {
  
  
  union{
    struct{
      /* VMGI */
      vmgi_mat_t     *vmgi_mat;       /**< Video Manager Information table. */
      tt_srpt_t      *tt_srpt;        /**< Title search pointer table. */
      pgc_t          *first_play_pgc; /**< First-play program chain. */
      ptl_mait_t     *ptl_mait;       /**< Parental management information table. */
      vts_atrt_t     *vts_atrt;       /**< Video Title Set attribute table. */
      txtdt_mgi_t    *txtdt_mgi;      /**< Text data manager. */

      /* Common */
      pgci_ut_t      *pgci_ut;         /**< Menu program chain unit table. */
      c_adt_t        *menu_c_adt;      /**< Menu cell address table. */
      vobu_admap_t   *menu_vobu_admap; /**< Menu VOBU address map. */

      /* VTSI */
      vtsi_mat_t     *vtsi_mat;        /**< Video Title Set Information table. */
      vts_ptt_srpt_t *vts_ptt_srpt;    /**< VTS Part-of-Title search pointer table. */
      pgcit_t        *vts_pgcit;       /**< VTS program chain information table. */
      vts_tmapt_t    *vts_tmapt;       /**< VTS time map table. */
      c_adt_t        *vts_c_adt;       /**< VTS cell address table. */
      vobu_admap_t   *vts_vobu_admap;  /**< VTS VOBU address map. */
    };

    struct{
      /* SAMG */
      samg_mat_t             *samg_mat;                 /**< Still Audio Manager table. */

      /* AMGI */
      amgi_mat_t             *amgi_mat;                 /**< Audio Manager Information table. */
      tracks_info_table_t    *info_table_first_sector;  /**< First-sector track information table. */
      tracks_info_table_t    *info_table_second_sector; /**< Second-sector track information table. */

      /* ATSI */
      atsi_mat_t             *atsi_mat;                 /**< Audio Title Set Information table. */
      atsi_title_table_t     *atsi_title_table;         /**< Audio title table. */

      /* ASVS */
      asvs_mat_t             *asvs_mat;                 /**< Audio Still Video Set Management table. */
    };

    struct{
      /* VMGI_MAT for DVD-VR */
      rtav_vmgi_t            *rtav_vmgi; /**< DVD-VR Video Manager Information. */

      /* these two together make up the org_pgci, describe the VRO file's contents */
      pgci_t                 *pgci;      /**< Program cell information table describing the VRO file. */
      pgc_gi_t               *pgc_gi;    /**< Program cell general information table. */

      /* the user defined pgci */
      ud_pgcit_t             *ud_pgcit;  /**< User-defined program chain information table (titles and labels). */

    };

  };

  ifo_format_t ifo_format; /**< Disc format variant; determines which union member is active. */

} ifo_handle_t;

/** @} */ /* ifo_handle */

#endif /* LIBDVDREAD_IFO_TYPES_H */
