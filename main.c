#include <stdio.h>
#ifdef _WIN32
#include <windows.h>
#endif

#include "load_file.h"
#include "display_source.h"
#include "view_analysis.h"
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

/* FIX: proper pause (clears buffer correctly) */
void pauseScreen()
{
    printf("\nPress Enter to continue...");
    while (getchar() != '\n');  // clear leftover input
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
    printf("             📊  P R O G R A M   D E P E N D E N C E   G R A P H   A N A L Y Z E R  🧠\n\n");
    line();
}

/* ========= POST MENU ========= */
int postFunctionMenu()
{
    int option;
    printf("\n");
    line();
    printf("                         🔙  1. Return to Main Menu\n");
    printf("                         🔁  2. Stay in This Module\n");
    line();
    printf("\nEnter choice: ");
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

    while (1)
    {
        bigHeader();

        printf("\n\n");
        printf(BOLD "                               📂  1. Load C Source File\n\n");
        printf("                               📄  2. Display Source Code\n\n");
        printf("                               🧮  3. Extract Variables\n\n");
        printf("                               🔗  4. Detect Data Dependencies\n\n");
        printf("                               🔁  5. Detect Control Dependencies\n\n");
        printf("                               📊  6. Generate PDG Report\n\n");
        printf("                               🗂️  7. View Previous Analysis\n\n");
        printf("                               ❌  8. Exit\n\n");

        line();
        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                do { loadFile(); pauseScreen(); opt = postFunctionMenu(); } while (opt == 2);
                break;

            case 2:
                do { displaySource(); pauseScreen(); opt = postFunctionMenu(); } while (opt == 2);
                break;

            case 3:
                do { extractVariables(); pauseScreen(); opt = postFunctionMenu(); } while (opt == 2);
                break;

            case 4:
                do { detectDataDependency(); pauseScreen(); opt = postFunctionMenu(); } while (opt == 2);
                break;

            case 5:
                do { detectControlDependency(); pauseScreen(); opt = postFunctionMenu(); } while (opt == 2);
                break;

            case 6:
                do { generatePDG(); pauseScreen(); opt = postFunctionMenu(); } while (opt == 2);
                break;

            case 7:
                do { viewAnalysis(); pauseScreen(); opt = postFunctionMenu(); } while (opt == 2);
                break;

            case 8:
                printf(RED "\n\nExiting Program... Goodbye 👋\n\n" RESET);
                return 0;

            default:
                printf(RED "\nInvalid choice! Try again.\n" RESET);
        }
    }
}