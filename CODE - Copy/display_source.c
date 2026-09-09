#include <stdio.h>

#ifdef _WIN32
#include <windows.h>
#endif

#include "shared.h"
#include "display_source.h"

/* =========================================================
                            COLORS
========================================================= */

#define RESET      "\033[0m"

#define RED        "\033[31m"
#define GREEN      "\033[32m"
#define YELLOW     "\033[33m"
#define BLUE       "\033[34m"
#define MAGENTA    "\033[35m"
#define CYAN       "\033[36m"
#define WHITE      "\033[37m"

#define BOLD       "\033[1m"
#define BLINK      "\033[5m"

/* =========================================================
                        UI HELPERS
========================================================= */

void sourceLine()
{
    printf(CYAN "══════════════════════════════════════════════════════════════════════════\n" RESET);
}

void sourceSmallLine()
{
    printf(BLUE "──────────────────────────────────────────────────────────────────────────\n" RESET);
}

void sourceTitle()
{
    printf(CYAN BOLD);

    printf("╔════════════════════════════════════════════════════════════════════════╗\n");
    printf("║                                                                        ║\n");
    printf("║                        SOURCE CODE VIEWER                              ║\n");
    printf("║                                                                        ║\n");
    printf("║                   COMPLETE PROGRAM DISPLAY                             ║\n");
    printf("║                                                                        ║\n");
    printf("╚════════════════════════════════════════════════════════════════════════╝\n");

    printf(RESET);
}

void sourceLoading()
{
    printf(YELLOW BOLD "\nLOADING SOURCE CODE ");

    for(int i = 0; i < 15; i++)
    {
        printf(GREEN "█" RESET);
        fflush(stdout);

#ifdef _WIN32
        Sleep(35);
#endif
    }

    printf(GREEN BOLD " DONE!\n" RESET);
}

/* =========================================================
                    DISPLAY SOURCE CODE
========================================================= */

void displaySource()
{
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif

    /* =====================================================
                        CHECK FILE
    ===================================================== */

    if(totalLines == 0)
    {
        printf("\n");

        printf(RED BOLD);
        printf("╔══════════════════════════════════════════════════════════════════════╗\n");
        printf("║                         NO FILE LOADED                              ║\n");
        printf("╚══════════════════════════════════════════════════════════════════════╝\n");
        printf(RESET);

        printf("\n");

        printf(YELLOW "LOAD A SOURCE FILE FIRST\n" RESET);

        printf("\n");

        sourceLine();

        return;
    }

    /* =====================================================
                        TITLE
    ===================================================== */

    sourceTitle();

    sourceLoading();

    printf("\n");

    /* =====================================================
                        FILE STATS
    ===================================================== */

    printf(MAGENTA BOLD "SOURCE FILE INFORMATION\n" RESET);

    sourceSmallLine();

    printf(CYAN  "TOTAL SOURCE LINES : " WHITE "%d\n" RESET, totalLines);

    printf("\n");

    /* =====================================================
                        SOURCE CODE
    ===================================================== */

    printf(GREEN BOLD "PROGRAM SOURCE CODE\n" RESET);

    sourceLine();

    for(int i = 0; i < totalLines; i++)
    {
        /* ================= LINE NUMBER ================= */

        printf(YELLOW BOLD "[LINE %-3d] " RESET, i + 1);

        /* ================= CODE DISPLAY ================= */

        if(strstr(sourceCode[i], "if(") ||
           strstr(sourceCode[i], "else"))
        {
            printf(MAGENTA "%s\n" RESET, sourceCode[i]);
        }

        else if(strstr(sourceCode[i], "for(") ||
                strstr(sourceCode[i], "while("))
        {
            printf(BLUE "%s\n" RESET, sourceCode[i]);
        }

        else if(strstr(sourceCode[i], "printf") ||
                strstr(sourceCode[i], "scanf"))
        {
            printf(CYAN "%s\n" RESET, sourceCode[i]);
        }

        else if(strstr(sourceCode[i], "return"))
        {
            printf(RED "%s\n" RESET, sourceCode[i]);
        }

        else
        {
            printf(WHITE "%s\n" RESET, sourceCode[i]);
        }
    }

    sourceLine();

    /* =====================================================
                        SUMMARY
    ===================================================== */

    printf("\n");

    printf(CYAN BOLD);
    printf("╔══════════════════════════════════════════════════════════════════════╗\n");
    printf("║                   SOURCE CODE DISPLAY COMPLETED                     ║\n");
    printf("╚══════════════════════════════════════════════════════════════════════╝\n");
    printf(RESET);

    printf("\n");

    printf(GREEN BOLD BLINK);
    printf("                    READY FOR PDG ANALYSIS\n");
    printf(RESET);

    printf("\n");

    sourceLine();
}