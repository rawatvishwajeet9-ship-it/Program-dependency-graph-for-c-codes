#include <stdio.h>
#include <string.h>

#ifdef _WIN32
#include <windows.h>
#endif

#include "shared.h"
#include "detect_control_dependency.h"

/* =========================================================
                            COLORS
========================================================= */

#define RESET      "\033[0m"

#define RED        "\033[31m"
#define GREEN      "\033[32m"
#define YELLOW     "\033[33m"
#define BLUE       "\033[34m"
#define CYAN       "\033[36m"
#define MAGENTA    "\033[35m"
#define WHITE      "\033[37m"

#define BOLD       "\033[1m"

/* =========================================================
                        DESIGN HELPERS
========================================================= */

void controlLine()
{
    printf(CYAN "============================================================\n" RESET);
}

void smallControlLine()
{
    printf(BLUE "------------------------------------------------------------\n" RESET);
}

/* =========================================================
                PRINT SOURCE CODE
========================================================= */

void printSourceWithLines()
{
    controlLine();

    printf(MAGENTA BOLD);
    printf("               SOURCE CODE WITH LINE NUMBERS\n");
    printf(RESET);

    controlLine();

    printf("\n");

    for(int i = 0; i < totalLines; i++)
    {
        printf(YELLOW "LINE %-3d : " RESET WHITE "%s\n",
               i + 1,
               sourceCode[i]);
    }

    printf("\n");

    controlLine();
}

/* =========================================================
                CONTROL DEPENDENCY ANALYSIS
========================================================= */

void detectControlDependency()
{
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif

    int choice;

    if(totalLines == 0)
    {
        printf(RED BOLD "\nNO SOURCE FILE LOADED!\n" RESET);
        return;
    }

    do
    {
        FILE *fp = fopen("analysis.txt", "a");

        if(fp == NULL)
        {
            printf(RED "\nCANNOT OPEN analysis.txt FILE\n" RESET);
            return;
        }

        /* =================================================
                    SHOW SOURCE CODE
        ================================================= */

        printSourceWithLines();

        /* =================================================
                    TITLE
        ================================================= */

        printf(CYAN BOLD);
        printf("\n============================================================\n");
        printf("                 CONTROL DEPENDENCY ANALYSIS                \n");
        printf("============================================================\n\n");
        printf(RESET);

        fprintf(fp,
                "\n============================================================\n");
        fprintf(fp,
                "CONTROL DEPENDENCY ANALYSIS\n");
        fprintf(fp,
                "============================================================\n\n");

        int found = 0;

        /* =================================================
                    DETECT DEPENDENCIES
        ================================================= */

        for(int i = 0; i < totalLines; i++)
        {
            /* ================= IF CONDITION ================= */

            if(strstr(sourceCode[i], "if(") ||
               strstr(sourceCode[i], "if ("))
            {
                printf(YELLOW BOLD "IF CONDITION DETECTED\n" RESET);

                printf(WHITE "CONTROL LINE : " CYAN "%d\n" RESET, i + 1);

                if(i + 1 < totalLines)
                {
                    printf(WHITE "DEPENDENT LINE : " GREEN "%d\n" RESET, i + 2);

                    printf(GREEN
                           "EXECUTION DEPENDS ON CONDITION RESULT\n\n"
                           RESET);

                    fprintf(fp,
                            "[IF] LINE %d CONTROLS LINE %d\n",
                            i + 1,
                            i + 2);
                }

                smallControlLine();

                found = 1;
            }

            /* ================= FOR LOOP ================= */

            else if(strstr(sourceCode[i], "for(") ||
                    strstr(sourceCode[i], "for ("))
            {
                printf(MAGENTA BOLD "FOR LOOP DETECTED\n" RESET);

                printf(WHITE "CONTROL LINE : " CYAN "%d\n" RESET, i + 1);

                if(i + 1 < totalLines)
                {
                    printf(WHITE "LOOP BODY LINE : " GREEN "%d\n" RESET, i + 2);

                    printf(BLUE
                           "LINES EXECUTE REPEATEDLY INSIDE LOOP\n\n"
                           RESET);

                    fprintf(fp,
                            "[FOR] LINE %d CONTROLS LINE %d\n",
                            i + 1,
                            i + 2);
                }

                smallControlLine();

                found = 1;
            }

            /* ================= WHILE LOOP ================= */

            else if(strstr(sourceCode[i], "while(") ||
                    strstr(sourceCode[i], "while ("))
            {
                printf(MAGENTA BOLD "WHILE LOOP DETECTED\n" RESET);

                printf(WHITE "CONTROL LINE : " CYAN "%d\n" RESET, i + 1);

                if(i + 1 < totalLines)
                {
                    printf(WHITE "LOOP BODY LINE : " GREEN "%d\n" RESET, i + 2);

                    printf(BLUE
                           "EXECUTION REPEATS WHILE CONDITION IS TRUE\n\n"
                           RESET);

                    fprintf(fp,
                            "[WHILE] LINE %d CONTROLS LINE %d\n",
                            i + 1,
                            i + 2);
                }

                smallControlLine();

                found = 1;
            }
        }

        /* =================================================
                    NO DEPENDENCY FOUND
        ================================================= */

        if(found == 0)
        {
            printf(RED BOLD
                   "NO CONTROL DEPENDENCY FOUND IN THIS PROGRAM\n"
                   RESET);

            fprintf(fp,
                    "NO CONTROL DEPENDENCY FOUND\n");
        }

        fclose(fp);

        /* =================================================
                    FINAL SUMMARY
        ================================================= */

        printf("\n");

        controlLine();

        printf(GREEN BOLD);
        printf("CONTROL DEPENDENCY ANALYSIS COMPLETED\n");
        printf(RESET);

        controlLine();

        /* =================================================
                    MENU
        ================================================= */

        printf("\n");

        printf(YELLOW BOLD "1. RETURN TO MAIN MENU\n" RESET);
        printf(CYAN BOLD   "2. RUN ANALYSIS AGAIN\n" RESET);

        printf("\n");

        printf(WHITE "ENTER CHOICE : " RESET);

        scanf("%d", &choice);

    } while(choice == 2);
}