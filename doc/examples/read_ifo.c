/* Public domain — libdvdread usage example. */

/**
 * @file read_ifo.c
 * @brief Example of reading Video Title Set (VTS) information and walking cells.
 *
 * This example demonstrates:
 * 1. Opening a specific Video Title Set (VTS).
 * 2. Reading the Program Chain Information Table (PGCIT).
 * 3. Accessing the first Program Chain (PGC).
 * 4. Walking the Cell Playback Information table.
 */

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <dvdread/dvd_reader.h>
#include <dvdread/ifo_read.h>

int main(int argc, char *argv[]) {
    dvd_reader_t *dvd;
    ifo_handle_t *vts_ifo;
    int title_nr;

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

    /* Open the IFO for the specified title set.
     * Note: Title sets are usually 1-indexed for titles, but ifoOpen 
     * takes the VTS number. */
    vts_ifo = ifoOpen(dvd, title_nr);
    if (!vts_ifo) {
        fprintf(stderr, "Error: Could not open VTS %d IFO\n", title_nr);
        DVDClose(dvd);
        return EXIT_FAILURE;
    }

    /* Access the Program Chain Information Table (PGCIT) */
    if (vts_ifo->vts_pgcit) {
        pgcit_t *pgcit = vts_ifo->vts_pgcit;
        printf("VTS %d has %d Program Chains (PGCs)\n", title_nr, pgcit->nr_of_pgci_srp);

        if (pgcit->nr_of_pgci_srp > 0) {
            /* Look at the first PGC */
            pgc_t *pgc = pgcit->pgci_srp[0].pgc;
            int i;

            printf("First PGC details:\n");
            printf("  Programs: %d\n", pgc->nr_of_programs);
            printf("  Cells:    %d\n", pgc->nr_of_cells);
            printf("  Duration: %02x:%02x:%02x (BCD)\n",
                   pgc->playback_time.hour,
                   pgc->playback_time.minute,
                   pgc->playback_time.second);

            /* Walk the cells */
            printf("\n  Cell | Start Sector | End Sector\n");
            printf("  -----|--------------|-----------\n");
            for (i = 0; i < pgc->nr_of_cells; i++) {
                cell_playback_t *cell = &pgc->cell_playback[i];
                printf("  %4d | %12u | %10u\n",
                       i + 1,
                       cell->first_sector,
                       cell->last_sector);
            }
        }
    }

    ifoClose(vts_ifo);
    DVDClose(dvd);

    return EXIT_SUCCESS;
}
