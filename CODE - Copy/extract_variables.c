#include <stdio.h>
#include <string.h>

#ifdef _WIN32
#include <windows.h>
#endif

#include "shared.h"
#include "extract_variables.h"

/* =========================================================
                            COLORS
========================================================= */

#define RESET   "\033[0m"

#define RED     "\033[31m"
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"
#define CYAN    "\033[36m"
#define WHITE   "\033[37m"

#define BOLD    "\033[1m"

/* =========================================================
                    SIMPLE CHARACTER CHECK
========================================================= */

int isLetter(char ch)
{
    return (ch >= 'a' && ch <= 'z') ||
           (ch >= 'A' && ch <= 'Z');
}

int isDigitChar(char ch)
{
    return (ch >= '0' && ch <= '9');
}

int isSpaceChar(char ch)
{
    return ch == ' ' || ch == '\t' || ch == '\n';
}

/* =========================================================
                    VALID VARIABLE NAME
========================================================= */

int isValidName(char *str)
{
    if(strlen(str) == 0)
        return 0;

    if(!isLetter(str[0]) && str[0] != '_')
        return 0;

    for(int i = 1; str[i] != '\0'; i++)
    {
        if(!isLetter(str[i]) &&
           !isDigitChar(str[i]) &&
           str[i] != '_')
        {
            return 0;
        }
    }

    return 1;
}

/* =========================================================
                    CHECK DUPLICATE
========================================================= */

int alreadyExists(char *name)
{
    for(int i = 0; i < varCount; i++)
    {
        if(strcmp(variables[i], name) == 0)
            return 1;
    }

    return 0;
}

/* =========================================================
                        STRING TRIM
========================================================= */

void trim(char *str)
{
    int start = 0;
    int end = strlen(str) - 1;

    while(isSpaceChar(str[start]))
        start++;

    while(end > start && isSpaceChar(str[end]))
        end--;

    memmove(str, str + start, end - start + 1);

    str[end - start + 1] = '\0';
}

/* =========================================================
                    SIMPLE TITLE DESIGN
========================================================= */

void variableTitle()
{
    printf(CYAN BOLD);

    printf("\n============================================================\n");
    printf("                  VARIABLE EXTRACTION SYSTEM                \n");
    printf("============================================================\n");

    printf(RESET);
}

/* =========================================================
                    EXTRACT VARIABLES
========================================================= */

void extractVariables()
{
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif

    if(totalLines == 0)
    {
        printf(RED "\nNO SOURCE FILE LOADED!\n" RESET);
        return;
    }

    varCount = 0;

    variableTitle();

    printf(YELLOW "\nSCANNING SOURCE CODE...\n\n" RESET);

    for(int i = 0; i < totalLines; i++)
    {
        char line[300];

        strcpy(line, sourceCode[i]);

        char *start = line;

        while(isSpaceChar(*start))
            start++;

        /* =================================================
                    CHECK VARIABLE DECLARATION
        ================================================= */

        if(strncmp(start, "int ", 4) == 0 ||
           strncmp(start, "float ", 6) == 0 ||
           strncmp(start, "char ", 5) == 0 ||
           strncmp(start, "double ", 7) == 0)
        {
            if(strncmp(start, "int ", 4) == 0)
                start += 4;

            else if(strncmp(start, "float ", 6) == 0)
                start += 6;

            else if(strncmp(start, "double ", 7) == 0)
                start += 7;

            else
                start += 5;

            char temp[300];

            strcpy(temp, start);

            char *token = strtok(temp, ",;");

            while(token != NULL)
            {
                trim(token);

                /* REMOVE INITIALIZATION */

                char *eq = strchr(token, '=');

                if(eq != NULL)
                    *eq = '\0';

                trim(token);

                if(isValidName(token) &&
                   !alreadyExists(token))
                {
                    strcpy(variables[varCount], token);

                    printf(GREEN "[FOUND] " RESET
                           WHITE "%s "
                           CYAN "(LINE %d)\n" RESET,
                           token,
                           i + 1);

                    varCount++;
                }

                token = strtok(NULL, ",;");
            }
        }
    }

    printf(CYAN "\n------------------------------------------------------------\n" RESET);

    if(varCount == 0)
    {
        printf(RED "NO VARIABLES DETECTED!\n" RESET);
    }
    else
    {
        printf(GREEN BOLD "TOTAL VARIABLES FOUND : %d\n" RESET, varCount);
    }

    printf(CYAN "------------------------------------------------------------\n\n" RESET);
}