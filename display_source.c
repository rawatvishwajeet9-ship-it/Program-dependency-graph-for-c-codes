#include <stdio.h>
#ifdef _WIN32
#include <windows.h>
#endif
#include "shared.h"
#include "display_source.h"

/* Color Macros */
#define RESET   "\033[0m"
#define RED     "\033[31m"
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"
#define BLUE    "\033[34m"
#define CYAN    "\033[36m"
#define MAGENTA "\033[35m"

void displaySource()
{
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif

    if(totalLines == 0)
    {
        printf(RED "\n⚠ No file loaded!\n" RESET);
        return;
    }

    printf(CYAN "\n====================================\n" RESET);
    printf(MAGENTA "📄 ===== SOURCE CODE ===== 📄\n" RESET);
    printf(CYAN "====================================\n\n" RESET);

    for(int i = 0; i < totalLines; i++)
    {
        printf(YELLOW "Line %d : " RESET GREEN "%s\n", i+1, sourceCode[i]);
    }

    printf(CYAN "\n====================================\n" RESET);
}