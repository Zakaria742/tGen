#ifndef _GEN_H
#define _GEN_H

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <errno.h>
#include <error.h>
#include <string.h>
#include <ctype.h>

void printError(const char *, int);
void freeArray(char **, int );
char ** seperate(char *, int, const char*);
void writeToFile(FILE *, char **, int);
char *itos(int );
int getLen(int);
char getRandomLine(FILE *);
char *tolow(char *str);
char **createMatrix(int , int );
#endif
