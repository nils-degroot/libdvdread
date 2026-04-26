# Usage Examples {#examples}

This page provides practical C examples for using libdvdread to access and navigate DVD content.

## Opening a Disc and Reading Volume Information

The following example demonstrates how to open a DVD disc from a device or directory path, read the UDF volume identifier, and list the titles available on the disc.

@include disc_info.c

## Walking IFO Program Chains

This example shows how to open a specific Video Title Set (VTS), read its Program Chain Information Table (PGCIT), and iterate through the cells of the first program chain to find their physical sector locations.

@include read_ifo.c

## Reading NAV Packets

DVD-Video content is organized into Video Object Units (VOBUs), each starting with a Navigation (NAV) pack. This example demonstrates how to read a NAV pack from a VOB file and parse its Presentation Control Information (PCI) and Data Search Information (DSI).

@include read_nav.c
