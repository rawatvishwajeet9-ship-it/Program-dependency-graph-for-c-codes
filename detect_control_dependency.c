#include <stdio.h>
#include <string.h>
#include "shared.h"
#include "detect_control_dependency.h"

/* ====== Colors ====== */
#define RESET   "\033[0m"
#define CYAN    "\033[36m"
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"
#define RED     "\033[31m"
#define MAGENTA "\033[35m"

/* ====== Print Source Code with Line Numbers ====== */
void printSourceWithLines()
{
    printf(CYAN "\n=========== 📄 SOURCE CODE WITH LINE NUMBERS ===========\n\n" RESET);

    for(int i = 0; i < totalLines; i++)
    {
        printf(YELLOW "Line %-3d : " RESET "%s\n", i+1, sourceCode[i]);
    }

    printf(CYAN "========================================================\n\n" RESET);
}

void detectControlDependency()
{
    int choice;

    if(totalLines == 0)
    {
        printf(RED "\n❌ No source file loaded!\n" RESET);
        return;
    }

    do
    {
        FILE *fp = fopen("analysis.txt","a");

        /* 🔹 First show the code */
        printSourceWithLines();

        printf(CYAN "\n================ 🔁 CONTROL DEPENDENCY ANALYSIS ================\n\n" RESET);
        fprintf(fp,"\n================ CONTROL DEPENDENCY ANALYSIS ================\n\n");

        int found = 0;

        for(int i = 0; i < totalLines; i++)
        {
            if(strstr(sourceCode[i],"if(") || strstr(sourceCode[i],"if ("))
            {
                printf(YELLOW "🔹 Line %d : IF condition detected\n" RESET, i+1);
                printf(GREEN "   ↳ Line %d executes ONLY when condition is TRUE\n\n" RESET, i+2);

                fprintf(fp,"[IF] Line %d -> Line %d\n", i+1, i+2);
                found = 1;
            }

            else if(strstr(sourceCode[i],"for(") || strstr(sourceCode[i],"for ("))
            {
                printf(MAGENTA "🔁 Line %d : FOR loop detected\n" RESET, i+1);
                printf(GREEN "   ↳ Line %d executes repeatedly based on this loop\n\n" RESET, i+2);

                fprintf(fp,"[FOR] Line %d -> Line %d\n", i+1, i+2);
                found = 1;
            }

            else if(strstr(sourceCode[i],"while(") || strstr(sourceCode[i],"while ("))
            {
                printf(MAGENTA "🔁 Line %d : WHILE loop detected\n" RESET, i+1);
                printf(GREEN "   ↳ Line %d executes repeatedly while condition is TRUE\n\n" RESET, i+2);

                fprintf(fp,"[WHILE] Line %d -> Line %d\n", i+1, i+2);
                found = 1;
            }
        }

        if(found == 0)
        {
            printf(RED "❗ No control dependency found in this program.\n" RESET);
            fprintf(fp,"No control dependency found.\n");
        }

        fclose(fp);

        printf(CYAN "-------------------------------------------------\n" RESET);
        printf("1️⃣  Return to Main Menu\n");
        printf("2️⃣  Stay Here\n");
        printf(CYAN "-------------------------------------------------\n" RESET);
        printf("Enter choice: ");
        scanf("%d", &choice);

    } while(choice == 2);
}