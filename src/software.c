/* software.c */
/* Author: Yarmolik Anastasia, group 11 */

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "software.h"

/*
 * printRecord - prints formatted info about one software
 */
void
printRecord (SOFTWARE *s)
{
        printf ("  %-20s %-15s %d  v%-8s %d years  %.2f rub\n",
                s->name, s->company, s->year,
                s->version, s->supportYears, s->price);
}

/*
 * printAll - prints all records with header
 */
void
printAll (SOFTWARE records[], int count)
{
        int     i;

        printf ("\n=== All software records (%d) ===\n", count);

        for (i = 0; i < count; i++)
                printRecord (&records[i]);
}

/*
 * displayFile - prints raw contents of a text file
 */
void
displayFile (const char *filename)
{
        FILE    *f;
        char    line[MAX_LINE];

        f = fopen (filename, "r");
        if (f == NULL)
        {
                fprintf (stderr, "Error: cannot open file '%s'\n",
                         filename);
                return;
        }

        printf ("\n=== Contents of %s ===\n", filename);

        while (fgets (line, MAX_LINE, f) != NULL)
                printf ("%s", line);

        printf ("\n");
        fclose (f);
}

/*
 * readFromFile - reads software records from text file
 *
 * File format (one record per line, semicolon-separated):
 *   name;company;year;version;supportYears;price
 *
 * Returns number of records read, or -1 on error
 */
int
readFromFile (const char *filename, SOFTWARE records[], int maxCount)
{
        FILE    *f;
        char    line[MAX_LINE];
        int     count = 0;
        int     fields;

        f = fopen (filename, "r");
        if (f == NULL)
        {
                fprintf (stderr, "Error: cannot open file '%s'\n",
                         filename);
                return -1;
        }

        while (fgets (line, MAX_LINE, f) != NULL && count < maxCount)
        {
                /* remove trailing newline */
                line[strcspn (line, "\n")] = '\0';

                if (strlen (line) == 0)
                        continue;

                fields = sscanf (line, "%49[^;];%49[^;];%d;%19[^;];%d;%lf",
                                 records[count].name,
                                 records[count].company,
                                 &records[count].year,
                                 records[count].version,
                                 &records[count].supportYears,
                                 &records[count].price);

                if (fields != 6)
                {
                        fprintf (stderr,
                                 "Warning: skipping invalid line: %s\n",
                                 line);
                        continue;
                }

                if (records[count].year < 1970
                    || records[count].year > 2030)
                {
                        fprintf (stderr,
                                 "Warning: invalid year %d, skipping\n",
                                 records[count].year);
                        continue;
                }

                if (records[count].supportYears < 0)
                {
                        fprintf (stderr,
                                 "Warning: negative support period, skipping\n");
                        continue;
                }

                if (records[count].price < 0)
                {
                        fprintf (stderr,
                                 "Warning: negative price, skipping\n");
                        continue;
                }

                count++;
        }

        fclose (f);
        printf ("Read %d records from %s\n", count, filename);

        return count;
}

/*
 * writeToFile - writes software records to text file
 * Returns 0 on success, -1 on error
 */
int
writeToFile (const char *filename, SOFTWARE records[], int count)
{
        FILE    *f;
        int     i;

        f = fopen (filename, "w");
        if (f == NULL)
        {
                fprintf (stderr, "Error: cannot create file '%s'\n",
                         filename);
                return -1;
        }

        for (i = 0; i < count; i++)
        {
                fprintf (f, "%s;%s;%d;%s;%d;%.2f\n",
                         records[i].name,
                         records[i].company,
                         records[i].year,
                         records[i].version,
                         records[i].supportYears,
                         records[i].price);
        }

        fclose (f);
        printf ("Wrote %d records to %s\n", count, filename);

        return 0;
}

/*
 * filterExpensive - selects software with price > 200
 *   and support period > 3 years
 *
 * Returns number of matching records
 */
int
filterExpensive (SOFTWARE src[], int srcCount,
                 SOFTWARE dst[], int maxDst)
{
        int     i;
        int     count = 0;

        for (i = 0; i < srcCount && count < maxDst; i++)
        {
                if (src[i].price > 200.0 && src[i].supportYears > 3)
                {
                        dst[count] = src[i];
                        count++;
                }
        }

        return count;
}

