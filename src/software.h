/* software.h */
/* Author: Yarmolik Anastasia, group 11 */

#ifndef SOFTWARE_H
#define SOFTWARE_H

#include <stdio.h>

#define MAX_RECORDS     100
#define MAX_NAME        50
#define MAX_COMPANY     50
#define MAX_VERSION     20
#define MAX_LINE        256

/*
 * SOFTWARE - stores information about a software product
 */
typedef struct
{
        char    name[MAX_NAME];         /* software name */
        char    company[MAX_COMPANY];   /* manufacturer */
        int     year;                   /* release year */
        char    version[MAX_VERSION];   /* version string */
        int     supportYears;           /* support period in years */
        double  price;                  /* price in rubles */
} SOFTWARE;

/*
 * readFromFile    - reads records from text file
 * writeToFile     - writes records to text file
 * printRecord     - prints one record to stdout
 * printAll        - prints all records
 * filterExpensive - filters by price>200 and support>3
 * displayFile     - prints raw file contents
 */
int     readFromFile (const char *filename, SOFTWARE records[],
                      int maxCount);
int     writeToFile (const char *filename, SOFTWARE records[],
                     int count);
void    printRecord (SOFTWARE *s);
void    printAll (SOFTWARE records[], int count);
int     filterExpensive (SOFTWARE src[], int srcCount,
                         SOFTWARE dst[], int maxDst);
void    displayFile (const char *filename);

#endif

