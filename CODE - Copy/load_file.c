#include <stdio.h>
#include <string.h>
#ifdef _WIN32
#include <windows.h>
#endif
#include "shared.h"
#include "load_file.h"

#define RESET "\033[0m"
#define GREEN "\033[32m"
#define RED   "\033[31m"
#define CYAN  "\033[36m"
#define YELLOW "\033[33m"

void loadFile()
{
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif

    char filename[100];
    FILE *fp;
    char buffer[MAX_LENGTH];

    printf(CYAN "\n📂 Enter C file name: " RESET);
    scanf("%s", filename);

    fp = fopen(filename, "r");

    if (fp == NULL)
    {
        printf(RED "\n❌ File not found!\n" RESET);
        return;
    }

    totalLines = 0;

    while (fgets(buffer, sizeof(buffer), fp))
    {
        buffer[strcspn(buffer, "\n")] = '\0';
        if(strlen(buffer) == 0) continue;

        strcpy(sourceCode[totalLines++], buffer);
    }

    fclose(fp);

    printf(GREEN "\n✅ File Loaded Successfully!\n" RESET);
    printf(YELLOW "Total Lines: %d\n" RESET, totalLines);
}