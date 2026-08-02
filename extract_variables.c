#include <stdio.h>
#include <string.h>
#include <ctype.h>
#ifdef _WIN32
#include <windows.h>
#endif

#include "shared.h"
#include "extract_variables.h"

/* Colors */
#define RESET   "\033[0m"
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"
#define CYAN    "\033[36m"
#define RED     "\033[31m"

int isValidName(char *str)
{
    if(strlen(str) == 0) return 0;

    if(!isalpha(str[0]) && str[0] != '_')
        return 0;

    for(int i = 1; str[i]; i++)
        if(!isalnum(str[i]) && str[i] != '_')
            return 0;

    return 1;
}

int alreadyExists(char *name)
{
    for(int i = 0; i < varCount; i++)
        if(strcmp(variables[i], name) == 0)
            return 1;
    return 0;
}

/* Proper token cleaning */
void trim(char *str)
{
    int start = 0, end = strlen(str) - 1;

    while(isspace(str[start])) start++;
    while(end > start && isspace(str[end])) end--;

    memmove(str, str + start, end - start + 1);
    str[end - start + 1] = '\0';
}

void extractVariables()
{
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif

    if(totalLines == 0)
    {
        printf(RED "\nNo source file loaded!\n" RESET);
        return;
    }

    varCount = 0;

    printf(CYAN "\n========== VARIABLES FOUND ==========\n" RESET);

    for(int i = 0; i < totalLines; i++)
    {
        char line[300];
        strcpy(line, sourceCode[i]);

        char *start = line;
        while(isspace(*start)) start++;

        /* Check declaration lines */
        if(strncmp(start, "int ", 4) == 0 ||
           strncmp(start, "float ", 6) == 0 ||
           strncmp(start, "char ", 5) == 0)
        {
            if(strncmp(start, "int ", 4) == 0) start += 4;
            else if(strncmp(start, "float ", 6) == 0) start += 6;
            else start += 5;

            char temp[200];
            strcpy(temp, start);

            char *token = strtok(temp, ",;");

            while(token != NULL)
            {
                trim(token);

                /* remove initialization */
                char *eq = strchr(token, '=');
                if(eq) *eq = '\0';

                trim(token);

                if(isValidName(token) && !alreadyExists(token))
                {
                    strcpy(variables[varCount++], token);
                    printf(GREEN "✔ Variable: " YELLOW "%s " CYAN "(Line %d)\n" RESET, token, i+1);
                }

                token = strtok(NULL, ",;");
            }
        }
    }

    if(varCount == 0)
        printf(RED "No variables detected!\n" RESET);
}