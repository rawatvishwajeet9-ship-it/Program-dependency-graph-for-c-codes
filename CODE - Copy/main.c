#include <stdio.h>
#include <stdlib.h>

#ifdef _WIN32
#include <windows.h>
#else
#include <unistd.h>
#endif

#include "load_file.h"
#include "display_source.h"

#include "detect_data_dependency.h"
#include "detect_control_dependency.h"
#include "extract_variables.h"
#include "generate_pdg.h"

/* ========= COLORS ========= */

#define RESET   "\033[0m"
#define BOLD    "\033[1m"
#define CYAN    "\033[36m"
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"
#define MAGENTA "\033[35m"
#define BLUE    "\033[34m"
#define RED     "\033[31m"
#define WHITE   "\033[37m"

/* ========= HELPERS ========= */

void clearScreen()
{
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void line()
{
    printf(CYAN "====================================================================================================\n" RESET);
}


void delay_ms(int ms)
{
#ifdef _WIN32
    Sleep(ms);
#else
    usleep(ms * 1000);
#endif
}


void loading_effect()
{
    printf(YELLOW "\n\n");
    printf("                                   🔄 Loading");

    for(int i = 0; i < 6; i++)
    {
        printf(".");
        fflush(stdout);
        delay_ms(250);
    }

    printf(" ✅\n" RESET);

    delay_ms(500);
}

void moduleEffect(const char *moduleName)
{
    printf(BLUE "\n\n");
    printf("                         🚀 Opening %s", moduleName);

    for(int i = 0; i < 5; i++)
    {
        printf(".");
        fflush(stdout);
        delay_ms(200);
    }

    printf(" ✅\n" RESET);

    delay_ms(600);
}



void typingEffect(const char *text, int speed)
{
    while(*text)
    {
        printf("%c", *text);
        fflush(stdout);
        delay_ms(speed);
        text++;
    }
}

/* ========= PAUSE ========= */

void pauseScreen()
{
    printf(YELLOW "\n\n👉 Press Enter to continue..." RESET);

    while(getchar() != '\n');

    getchar();
}

/* ========= BIG HEADER ========= */

void bigHeader()
{
    clearScreen();

    printf("\n\n");

    line();

    printf(BOLD GREEN);

    printf("\n");

    printf("                    ███╗   ███╗██╗███╗   ██╗██╗    ██████╗ ██████╗  ██████╗ \n");
    printf("                    ████╗ ████║██║████╗  ██║██║    ██╔══██╗██╔══██╗██╔════╝ \n");
    printf("                    ██╔████╔██║██║██╔██╗ ██║██║    ██████╔╝██║  ██║██║  ███╗\n");
    printf("                    ██║╚██╔╝██║██║██║╚██╗██║██║    ██╔═══╝ ██║  ██║██║   ██║\n");
    printf("                    ██║ ╚═╝ ██║██║██║ ╚████║██║    ██║     ██████╔╝╚██████╔╝\n");
    printf("                    ╚═╝     ╚═╝╚═╝╚═╝  ╚═══╝╚═╝    ╚═╝     ╚═════╝  ╚═════╝ \n");

    printf(RESET);

    printf("\n");

    typingEffect("             📊  P R O G R A M   D E P E N D E N C E   G R A P H   A N A L Y Z E R  🧠\n", 2);

    printf("\n");

    line();
}

/* ========= POST MENU ========= */

int postFunctionMenu()
{
    int option;

    printf("\n");

    line();

    printf(BOLD CYAN);
    printf("\n                         🔙  1. Return to Main Menu\n\n");
    printf("                         🔁  2. Stay in This Module\n");

    printf(RESET);

    line();

    printf(BOLD WHITE "\n👉 Enter choice: " RESET);

    scanf("%d", &option);

    return option;
}

/* ================= MAIN ================= */

int main()
{
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif

    int choice, opt;

    loading_effect();

    while (1)
    {
        bigHeader();

        printf("\n");

        printf(BOLD GREEN  "                               📂  1. Load C Source File\n\n" RESET);

        printf(BOLD CYAN   "                               📄  2. Display Source Code\n\n" RESET);

        printf(BOLD YELLOW "                               🧮  3. Extract Variables\n\n" RESET);

        printf(BOLD MAGENTA"                               🔗  4. Detect Data Dependencies\n\n" RESET);

        printf(BOLD BLUE   "                               🔁  5. Detect Control Dependencies\n\n" RESET);

        printf(BOLD GREEN  "                               📊  6. Generate PDG Report\n\n" RESET);

        printf(BOLD RED    "                               ❌  7. Exit\n\n" RESET);

        line();

        printf(BOLD WHITE "\n👉 Enter your choice: " RESET);

        scanf("%d", &choice);

        switch(choice)
        {
            case 1:

                moduleEffect("Load Source File");

                do
                {
                    loadFile();

                    pauseScreen();

                    opt = postFunctionMenu();

                } while(opt == 2);

                break;

            case 2:

                moduleEffect("Display Source Code");

                do
                {
                    displaySource();

                    pauseScreen();

                    opt = postFunctionMenu();

                } while(opt == 2);

                break;

            case 3:

                moduleEffect("Extract Variables");

                do
                {
                    extractVariables();

                    pauseScreen();

                    opt = postFunctionMenu();

                } while(opt == 2);

                break;

            case 4:

                moduleEffect("Detect Data Dependencies");

                do
                {
                    detectDataDependency();

                    pauseScreen();

                    opt = postFunctionMenu();

                } while(opt == 2);

                break;

            case 5:

                moduleEffect("Detect Control Dependencies");

                do
                {
                    detectControlDependency();

                    pauseScreen();

                    opt = postFunctionMenu();

                } while(opt == 2);

                break;

            case 6:

                moduleEffect("Generate PDG Report");

                do
                {
                    generatePDG();

                    pauseScreen();

                    opt = postFunctionMenu();

                } while(opt == 2);

                break;

            case 7:

                printf(RED "\n\n");

                typingEffect("                               ❌ Exiting Program", 40);

                printf(" 👋\n\n" RESET);

                delay_ms(1000);

                return 0;

            default:

                printf(RED "\n\n❌ Invalid choice! Try again.\n" RESET);

                delay_ms(1000);
        }
    }

    return 0;
}