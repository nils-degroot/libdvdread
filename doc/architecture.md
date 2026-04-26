# Architecture {#architecture}

libdvdread provides a simple, layered API for accessing and parsing DVD structures. It handles the low-level details of disc I/O, UDF filesystem navigation, and binary structure parsing for several DVD formats.

## Disc Formats

The library supports three primary disc formats, each with its own directory structure and metadata files:

- **DVD-Video**: The standard format for movie discs. It uses the `VIDEO_TS` directory containing `.IFO` (Information), `.VOB` (Video Object), and `.BUP` (Backup) files. Metadata is parsed into types like `vmgi_mat_t` (Video Manager) and `vtsi_mat_t` (Video Title Set).
- **DVD-Audio**: High-fidelity audio discs found in the `AUDIO_TS` directory using `.AOB` files. libdvdread supports DVD-Audio specific structures such as `amgi_mat_t`, `atsi_mat_t`, `samg_mat_t`, and `asvs_mat_t`.
- **DVD-VR**: The Video Recording format typically used by camcorders and standalone recorders. It stores data in the `RTAV` directory with `.VRO` files. Metadata is handled through `rtav_vmgi_t`, `pgci_t`, `pgc_gi_t`, and `ud_pgcit_t`.

## Library Layers

The architecture is organized into four distinct layers, moving from high-level parsing to raw disc I/O:

```
┌─────────────────────────────────────────┐
│  Application (HandBrake, VLC, etc.)     │
├─────────────────────────────────────────┤
│  NAV Parser   │  IFO Parser             │
│  nav_read.h   │  ifo_read.h             │
├─────────────────────────────────────────┤
│  Block Reader / File API                │
│  dvd_reader.h                           │
├─────────────────────────────────────────┤
│  UDF Filesystem                         │
│  dvd_udf.h                              │
├─────────────────────────────────────────┤
│  Disc I/O (libdvdcss or OS)             │
└─────────────────────────────────────────┘
```

### UDF Filesystem
Implemented in `dvd_udf.c` and `dvd_udf.h`, this layer is responsible for locating files within the UDF filesystem. The `UDFFindFile()` function returns the starting block number and file size. It also provides access to the volume identifier.

### Block Reader
The core file API resides in `dvd_reader.c` and `dvd_reader.h`. `DVDOpen()` is used to open a device, image file, or directory. `DVDOpenFile()` opens specific files by domain (e.g., Video Manager or Title Set). Data access is split: `DVDReadBlocks()` reads VOB data (which may be CSS-decrypted via libdvdcss), while `DVDReadBytes()` is typically used for IFO metadata.

### IFO Parser
The IFO parser (`ifo_read.c`, `ifo_read.h`) decodes the complex binary structures of IFO files into C structs defined in `ifo_types.h`. `ifoOpen()` reads an entire IFO file into memory. For more granular control, `ifoOpenVMGI()` or `ifoOpenVTSI()` can be used alongside various `ifoRead_*()` functions. This layer handles all three supported disc formats. Memory management is provided through the `ifoFree_*()` family of functions.

### NAV Parser
The navigation parser (`nav_read.c`, `nav_read.h`) handles PCI and DSI navigation packets embedded within the VOB streams. Functions like `navRead_PCI()` and `navRead_DSI()` decode these binary packets into `nav_pci_t` and `nav_dsi_t` structs, allowing applications to handle user interaction and synchronized playback.

## CSS Decryption and libdvdcss

libdvdread does not implement CSS decryption itself but integrates with libdvdcss if available:

- libdvdcss is loaded at runtime via `dlopen()` through the abstraction in `dvd_input.c`.
- The library provides an internal abstraction for seek, read, and readv operations.
- If libdvdcss is missing or fails to initialize, the library falls back to unencrypted access.
- Applications interact solely with libdvdread and do not need to call libdvdcss directly.

## IFO File Structure

IFO files provide the roadmap for the disc. There are two primary types in DVD-Video:

- **VMGI** (Video Manager Information): Found in `VIDEO_TS.IFO`. It contains disc-level information, title search pointers (`tt_srpt_t`), parental management tables, and the main menu program chains.
- **VTSI** (Video Title Set Information): Found in `VTS_XX_0.IFO`. It contains information specific to a title set, including program chains (`pgcit_t`), time maps, and address tables for cells and VOBUs.

The `ifo_handle_t` union is the central structure that can hold any of these types, including the DVD-Audio and DVD-VR variants.

## Key Type Relationships

The following relationships show how the primary data structures connect:

- `dvd_reader_t` → `ifo_handle_t` (via `ifoOpen()`)
- `ifo_handle_t` → `vmgi_mat_t` or `vtsi_mat_t` (depending on the file opened)
- `vmgi_mat_t` → `tt_srpt_t` → `title_info_t` (used for title searching)
- `vtsi_mat_t` → `pgcit_t` → `pgc_t` (defines program chains)
- `pgc_t` → `cell_playback_t` (contains sector addresses for playback)
- `pgc_t` → `pgc_command_tbl_t` (contains VM commands for navigation)
