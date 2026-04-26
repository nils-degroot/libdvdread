/* Public domain — libdvdread usage example. */

/**
 * @file read_nav.c
 * @brief Example of reading Navigation (NAV) packets from a VOB file.
 *
 * This example demonstrates:
 * 1. Opening a Title VOB file.
 * 2. Reading a sector (Logical Block) from the VOB.
 * 3. Parsing PCI and DSI data from the NAV packet at the start of a VOBU.
 */

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <dvdread/dvd_reader.h>
#include <dvdread/nav_read.h>
#include <dvdread/nav_types.h>

int main(int argc, char *argv[]) {
    dvd_reader_t *dvd;
    dvd_file_t *vob;
    int title_nr;
    unsigned char buffer[DVD_VIDEO_LB_LEN];
    pci_t pci;
    dsi_t dsi;

    if (argc < 3) {
        fprintf(stderr, "Usage: %s <dvd_path> <title_number>\n", argv[0]);
        return EXIT_FAILURE;
    }

    title_nr = atoi(argv[2]);

    dvd = DVDOpen(argv[1]);
    if (!dvd) {
        fprintf(stderr, "Error: Could not open DVD at %s\n", argv[1]);
        return EXIT_FAILURE;
    }

    /* Open the Title VOBs for the specified title set */
    vob = DVDOpenFile(dvd, title_nr, DVD_READ_TITLE_VOBS);
    if (!vob) {
        fprintf(stderr, "Error: Could not open VTS_%02d_1.VOB\n", title_nr);
        DVDClose(dvd);
        return EXIT_FAILURE;
    }

    /* Read the first block (sector 0) of the VOB. 
     * In a standard DVD-Video VOB, this should be a NAV pack. */
    if (DVDReadBlocks(vob, 0, 1, buffer) != 1) {
        fprintf(stderr, "Error: Could not read first block of VOB\n");
        DVDCloseFile(vob);
        DVDClose(dvd);
        return EXIT_FAILURE;
    }

    /* Parse PCI and DSI data from the buffer.
     * PCI starts at offset 0x2D in the NAV pack.
     * DSI starts at offset 0x407 (DSI_START_BYTE) in the NAV pack. */
    navRead_PCI(&pci, &buffer[0x2D]);
    navRead_DSI(&dsi, &buffer[DSI_START_BYTE]);

    /* Print some info from the NAV packet */
    printf("NAV Packet Information (Sector 0):\n");
    printf("  VOBU Start (LBN): %u\n", dsi.dsi_gi.nv_pck_lbn);
    printf("  VOBU End (LBN):   %u\n", dsi.dsi_gi.vobu_ea);
    printf("  VOB ID:           %u\n", dsi.dsi_gi.vobu_vob_idn);
    printf("  Cell ID:          %u\n", dsi.dsi_gi.vobu_c_idn);
    
    printf("\n  Presentation Time:\n");
    printf("    Start:          %u\n", pci.pci_gi.vobu_s_ptm);
    printf("    End:            %u\n", pci.pci_gi.vobu_e_ptm);

    DVDCloseFile(vob);
    DVDClose(dvd);

    return EXIT_SUCCESS;
}
