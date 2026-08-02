
#include <stdio.h>
#ifdef _WIN32
#include <windows.h>
#endif
#include "view_analysis.h"

/* Colors */
#define RESET   "\033[0m"
#define CYAN    "\033[36m"
#define GREEN   "\033[32m"
#define RED     "\033[31m"

void viewAnalysis()
{
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif

    FILE *fp;
    char ch;
    int choice;

    do
    {
        fp = fopen("analysis.txt", "r");   // ✅ READ MODE

        printf(CYAN "\n========== 📊 ANALYSIS OUTPUT ==========\n\n" RESET);

        if(fp == NULL)
        {
            printf(RED "No analysis data found!\n" RESET);
        }
        else
        {
            while((ch = fgetc(fp)) != EOF)
            {
                printf("%c", ch);
            }
            fclose(fp);
        }

        printf(CYAN "\n---------------------------------\n" RESET);
        printf("1. Return to Main Menu\n");
        printf("2. Stay Here\n");
        printf("---------------------------------\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

    } while(choice == 2);
}