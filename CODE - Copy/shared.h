#ifndef SHARED_H
#define SHARED_H

#define MAX_LINES 500
#define MAX_LENGTH 200
#define MAX_VARS 10000

extern char sourceCode[MAX_LINES][MAX_LENGTH];
extern int totalLines;


extern char variables[MAX_VARS][MAX_LENGTH];
extern int varCount;

#endif