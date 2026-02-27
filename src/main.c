/* main.c */
/* Author: Yarmolik Anastasia, group 11 */

#include <stdio.h>
#include "software.h"

#define INPUT_FILE      "data/input.txt"
#define OUTPUT_FILE     "data/output.txt"

int
main (void)
{
        SOFTWARE        all[MAX_RECORDS];       /* all records */
        SOFTWARE        filtered[MAX_RECORDS];  /* filtered results */
        int             totalCount;             /* records read */
        int             filteredCount;          /* records after filter */

        /* display raw file contents */
        displayFile (INPUT_FILE);

        /* read records from file */
        totalCount = readFromFile (INPUT_FILE, all, MAX_RECORDS);

        if (totalCount <= 0)
        {
                fprintf (stderr, "No valid records found.\n");
                return 1;
        }

        /* print all records */
        printAll (all, totalCount);

        /* filter: price > 200 and support > 3 years */
        filteredCount = filterExpensive (all, totalCount,
                                         filtered, MAX_RECORDS);

        printf ("\n=== Filtered: price > 200 and support > 3 years ===\n");

        if (filteredCount == 0)
        {
                printf ("  No matching records found.\n");
        }
        else
        {
                int i;
                for (i = 0; i < filteredCount; i++)
                        printRecord (&filtered[i]);
        }

        /* write filtered results to output file */
        if (writeToFile (OUTPUT_FILE, filtered, filteredCount) != 0)
        {
                fprintf (stderr, "Error writing output file.\n");
                return 1;
        }

        /* display output file */
        displayFile (OUTPUT_FILE);

        return 0;
}

