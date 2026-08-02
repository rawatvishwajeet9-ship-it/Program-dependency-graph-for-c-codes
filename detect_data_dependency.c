#include <stdio.h>
#include <string.h>
#include <ctype.h>

#include "shared.h"
#include "detect_data_dependency.h"
#include "extract_variables.h"

/* ========= COLORS ========= */
#define RESET   "\033[0m"
#define GREEN   "\033[32m"
#define CYAN    "\033[36m"
#define YELLOW  "\033[33m"
#define RED     "\033[31m"

/* Check if line should be ignored */
int isIgnoreLine(char *line)
{
    if(strstr(line, "printf") ||
       strstr(line, "scanf")  ||
       strstr(line, "return") ||
       strstr(line, "#include"))
        return 1;

    return 0;
}

/* Extract last word from left side (actual variable) */
void getLeftVariable(char *left, char *var)
{
    char temp[100];
    strcpy(temp, left);

    char *token = strtok(temp, " ");
    char *last = token;

    while(token != NULL)
    {
        last = token;
        token = strtok(NULL, " ");
    }

    if(last)
        strcpy(var, last);
}

/* ================= MAIN FUNCTION ================= */

void detectDataDependency()
{
    int choice;

    if(totalLines == 0)
    {
        printf(RED "\nNo source file loaded!\n" RESET);
        return;
    }

    /* AUTO FIX: extract variables if not done */
    if(varCount == 0)
    {
        printf(YELLOW "\n⚠ Variables not extracted! Extracting automatically...\n\n" RESET);
        extractVariables();
    }

    do
    {
        printf(CYAN "\n================ DATA DEPENDENCY =================\n\n" RESET);

        for(int i = 0; i < totalLines; i++)
        {
            char left[100] = "", right[200] = "";

            if(isIgnoreLine(sourceCode[i]))
                continue;

            if(sscanf(sourceCode[i], " %[^=]=%[^;];", left, right) == 2)
            {
                char var[50] = "";
                getLeftVariable(left, var);

                printf(GREEN "🧮 %-10s " RESET "← ", var);

                int found = 0;

                for(int v = 0; v < varCount; v++)
                {
                    if(strstr(right, variables[v]) &&
                       strcmp(variables[v], var) != 0)
                    {
                        if(found) printf(", ");
                        printf(YELLOW "%s" RESET, variables[v]);
                        found = 1;
                    }
                }

                if(!found)
                {
                    printf(CYAN "constant" RESET);
                }

                printf("\n");
            }
        }

        printf(CYAN "\n-------------------------------------------------\n" RESET);
        printf("1. Return to Main Menu\n");
        printf("2. Stay Here\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

    } while(choice == 2);
}