/* Public domain — libdvdread usage example. */

/**
 * @file disc_info.c
 * @brief Basic example of opening a DVD and reading volume/title information.
 *
 * This example demonstrates:
 * 1. Opening a DVD (device, directory, or ISO).
 * 2. Reading UDF volume information.
 * 3. Opening the Video Manager (VMG) IFO file.
 * 4. Iterating through the Title Search Pointer Table (TT_SRPT).
 */

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <dvdread/dvd_reader.h>
#include <dvdread/ifo_read.h>

int main(int argc, char *argv[]) {
    dvd_reader_t *dvd;
    ifo_handle_t *vmgi;
    char volid[33];
    unsigned char volsetid[128];

    if (argc < 2) {
        fprintf(stderr, "Usage: %s <dvd_path>\n", argv[0]);
        return EXIT_FAILURE;
    }

    /* Open the DVD */
    dvd = DVDOpen(argv[1]);
    if (!dvd) {
        fprintf(stderr, "Error: Could not open DVD at %s\n", argv[1]);
        return EXIT_FAILURE;
    }

    /* Read Volume Information */
    if (DVDUDFVolumeInfo(dvd, volid, sizeof(volid), volsetid, sizeof(volsetid)) == 0) {
        printf("Volume ID: %s\n", volid);
    } else {
        printf("Volume ID: [Not found or not UDF]\n");
    }

    /* Open Video Manager Information (VMGI) */
    vmgi = ifoOpen(dvd, 0);
    if (!vmgi) {
        fprintf(stderr, "Error: Could not open VMGI\n");
        DVDClose(dvd);
        return EXIT_FAILURE;
    }

    if (vmgi->vmgi_mat) {
        printf("Number of Title Sets: %d\n", vmgi->vmgi_mat->vmg_nr_of_title_sets);
    }

    /* List Titles from TT_SRPT */
    if (vmgi->tt_srpt) {
        int i;
        printf("\nTitles:\n");
        printf("Title | Title Set | Angles | Chapters\n");
        printf("------|-----------|--------|---------\n");
        for (i = 0; i < vmgi->tt_srpt->nr_of_srpts; i++) {
            title_info_t *title = &vmgi->tt_srpt->title[i];
            printf("%5d | %9d | %6d | %8d\n",
                   i + 1,
                   title->title_set_nr,
                   title->nr_of_angles,
                   title->nr_of_ptts);
        }
    }

    /* Cleanup */
    ifoClose(vmgi);
    DVDClose(dvd);

    return EXIT_SUCCESS;
}
