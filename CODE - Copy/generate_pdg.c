#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#ifdef _WIN32
#include <windows.h>
#endif

#include "shared.h"
#include "generate_pdg.h"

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

void pdgLine()
{
    printf(CYAN "══════════════════════════════════════════════════════════════════════════\n" RESET);
}

void pdgSmallLine()
{
    printf(BLUE "──────────────────────────────────────────────────────────────────────────\n" RESET);
}

void delayAnimation()
{
    printf(YELLOW "\nINITIALIZING ADVANCED PDG ENGINE ");

    for(int i = 0; i < 15; i++)
    {
        printf(GREEN "█" RESET);
        fflush(stdout);

#ifdef _WIN32
        Sleep(50);
#endif
    }

    printf(GREEN BOLD " DONE!\n" RESET);
}

void titleBox()
{
    printf(CYAN BOLD);

    printf("╔════════════════════════════════════════════════════════════════════════╗\n");
    printf("║                                                                        ║\n");
    printf("║               PROGRAM DEPENDENCE GRAPH VISUALIZER                     ║\n");
    printf("║                                                                        ║\n");
    printf("║                  ADVANCED STATIC CODE ANALYZER                        ║\n");
    printf("║                                                                        ║\n");
    printf("╚════════════════════════════════════════════════════════════════════════╝\n");

    printf(RESET);
}

void sectionTitle(char title[])
{
    printf("\n");

    printf(MAGENTA BOLD);

    printf("╔════════════════════════════════════════════════════════════════════════╗\n");
    printf("║ %-70s ║\n", title);
    printf("╚════════════════════════════════════════════════════════════════════════╝\n");

    printf(RESET);
}

/* =========================================================
                        STRING HELPERS
========================================================= */

int contains(char *line, char *word)
{
    return strstr(line, word) != NULL;
}

/* =========================================================
                    VARIABLE MATCHING
========================================================= */

int containsVar(char *line, char *var)
{
    char p1[64], p2[64], p3[64], p4[64], p5[64];
    char p6[64], p7[64], p8[64];

    sprintf(p1, " %s ", var);
    sprintf(p2, "(%s)", var);
    sprintf(p3, "%s;", var);
    sprintf(p4, "%s,", var);
    sprintf(p5, "&%s", var);
    sprintf(p6, "%s)", var);
    sprintf(p7, "(%s", var);
    sprintf(p8, "=%s", var);

    return strstr(line, p1) ||
           strstr(line, p2) ||
           strstr(line, p3) ||
           strstr(line, p4) ||
           strstr(line, p5) ||
           strstr(line, p6) ||
           strstr(line, p7) ||
           strstr(line, p8);
}

/* =========================================================
                    ESCAPE DOT LABEL
========================================================= */

void escapeDotLabel(const char *src, char *dest)
{
    int j = 0;

    for(int i = 0; src[i] != '\0'; i++)
    {
        if(src[i] == '"' || src[i] == '\\')
            dest[j++] = '\\';

        if(src[i] == '\n')
        {
            dest[j++] = '\\';
            dest[j++] = 'n';
        }
        else
        {
            dest[j++] = src[i];
        }
    }

    dest[j] = '\0';
}

/* =========================================================
                    GRAPH GENERATOR
========================================================= */

void writePDGGraph()
{
    FILE *fp = fopen("pdg_graph.dot", "w");

    if(!fp)
    {
        printf(RED BOLD "\nERROR : Cannot create pdg_graph.dot\n" RESET);
        return;
    }

    fprintf(fp, "digraph PDG {\n");

    /* =====================================================
                        GRAPH SETTINGS
    ===================================================== */

    fprintf(fp, "rankdir=TB;\n");
    fprintf(fp, "splines=spline;\n");
    fprintf(fp, "compound=true;\n");
    fprintf(fp, "newrank=true;\n");
    fprintf(fp, "concentrate=true;\n");
    fprintf(fp, "overlap=false;\n");

    fprintf(fp, "nodesep=0.6;\n");
    fprintf(fp, "ranksep=1.0 equally;\n");

    fprintf(fp, "bgcolor=\"#0F172A\";\n");

    /* =====================================================
                            TITLE
    ===================================================== */

    fprintf(fp,
        "labelloc=t;\n"
        "fontsize=28;\n"
        "fontcolor=\"white\";\n"
        "fontname=\"Arial\";\n"
        "label=\"PROGRAM DEPENDENCE GRAPH\\nADVANCED VISUAL ANALYSIS\";\n");

    /* =====================================================
                        DEFAULT NODE STYLE
    ===================================================== */

    fprintf(fp,
        "node [\n"
        "style=\"filled,rounded\",\n"
        "fontname=\"Arial\",\n"
        "fontsize=12,\n"
        "fontcolor=\"white\",\n"
        "penwidth=2.5,\n"
        "margin=0.25\n"
        "];\n");

    /* =====================================================
                        DEFAULT EDGE STYLE
    ===================================================== */

    fprintf(fp,
        "edge [\n"
        "fontname=\"Arial\",\n"
        "fontsize=10,\n"
        "fontcolor=\"white\",\n"
        "penwidth=2.0,\n"
        "arrowsize=0.9\n"
        "];\n");

    /* =====================================================
                        CREATE NODES
    ===================================================== */

    for(int i = 0; i < totalLines; i++)
    {
        char safe[1200];

        escapeDotLabel(sourceCode[i], safe);

        if(i == 0)
        {
            fprintf(fp,
                "L%d [\n"
                "label=\"START\\n%s\",\n"
                "shape=ellipse,\n"
                "fillcolor=\"#16A34A\",\n"
                "color=\"#4ADE80\",\n"
                "width=3.0,\n"
                "height=1.0\n"
                "];\n",
                i, safe);
        }

        else if(strstr(sourceCode[i], "if("))
        {
            fprintf(fp,
                "L%d [\n"
                "label=\"%s\",\n"
                "shape=diamond,\n"
                "fillcolor=\"#F59E0B\",\n"
                "color=\"#FCD34D\",\n"
                "width=2.8,\n"
                "height=1.3\n"
                "];\n",
                i, safe);
        }

        else if(strstr(sourceCode[i], "for(") ||
                strstr(sourceCode[i], "while("))
        {
            fprintf(fp,
                "L%d [\n"
                "label=\"%s\",\n"
                "shape=hexagon,\n"
                "fillcolor=\"#2563EB\",\n"
                "color=\"#60A5FA\",\n"
                "width=3.0\n"
                "];\n",
                i, safe);
        }

        else if(strstr(sourceCode[i], "printf") ||
                strstr(sourceCode[i], "scanf"))
        {
            fprintf(fp,
                "L%d [\n"
                "label=\"%s\",\n"
                "shape=parallelogram,\n"
                "fillcolor=\"#9333EA\",\n"
                "color=\"#D8B4FE\",\n"
                "width=3.2\n"
                "];\n",
                i, safe);
        }

        else if(strstr(sourceCode[i], "return"))
        {
            fprintf(fp,
                "L%d [\n"
                "label=\"END\\n%s\",\n"
                "shape=oval,\n"
                "fillcolor=\"#DC2626\",\n"
                "color=\"#FCA5A5\",\n"
                "width=2.8,\n"
                "height=1.0\n"
                "];\n",
                i, safe);
        }

        else
        {
            fprintf(fp,
                "L%d [\n"
                "label=\"%s\",\n"
                "shape=box,\n"
                "fillcolor=\"#334155\",\n"
                "color=\"#CBD5E1\",\n"
                "width=3.0\n"
                "];\n",
                i, safe);
        }
    }

    /* =====================================================
                        CONTROL FLOW
    ===================================================== */

    for(int i = 0; i < totalLines; i++)
    {
        char line[500];

        strcpy(line, sourceCode[i]);

        if(strstr(line, "if("))
        {
            if(i + 1 < totalLines)
            {
                fprintf(fp,
                    "L%d -> L%d [\n"
                    "label=\" TRUE \",\n"
                    "color=\"#22C55E\",\n"
                    "fontcolor=\"#22C55E\",\n"
                    "penwidth=3.0\n"
                    "];\n",
                    i, i + 1);
            }

            if(i + 2 < totalLines)
            {
                fprintf(fp,
                    "L%d -> L%d [\n"
                    "label=\" FALSE \",\n"
                    "style=dashed,\n"
                    "color=\"#EF4444\",\n"
                    "fontcolor=\"#EF4444\",\n"
                    "penwidth=2.5\n"
                    "];\n",
                    i, i + 2);
            }
        }

        else if(strstr(line, "for(") ||
                strstr(line, "while("))
        {
            if(i + 1 < totalLines)
            {
                fprintf(fp,
                    "L%d -> L%d [\n"
                    "label=\" ITERATION \",\n"
                    "color=\"#38BDF8\",\n"
                    "fontcolor=\"#38BDF8\",\n"
                    "penwidth=3.0\n"
                    "];\n",
                    i, i + 1);
            }

            if(i + 1 < totalLines)
            {
                fprintf(fp,
                    "L%d -> L%d [\n"
                    "label=\" LOOP BACK \",\n"
                    "style=dashed,\n"
                    "color=\"#6366F1\",\n"
                    "fontcolor=\"#A5B4FC\",\n"
                    "penwidth=2.5\n"
                    "];\n",
                    i + 1, i);
            }
        }

        else
        {
            if(i + 1 < totalLines)
            {
                fprintf(fp,
                    "L%d -> L%d [\n"
                    "color=\"#94A3B8\"\n"
                    "];\n",
                    i, i + 1);
            }
        }
    }

    /* =====================================================
                        DATA DEPENDENCY
    ===================================================== */

    int lastDef[100];

    for(int i = 0; i < varCount; i++)
        lastDef[i] = -1;

    for(int i = 0; i < totalLines; i++)
    {
        char line[500];

        strcpy(line, sourceCode[i]);

        char left[100];
        char right[300];
        char defVar[50] = "";

        if(sscanf(line, " %[^=]=%[^;];", left, right) == 2)
        {
            sscanf(left, "%s", defVar);

            for(int v = 0; v < varCount; v++)
            {
                if(containsVar(right, variables[v]) &&
                   lastDef[v] != -1)
                {
                    fprintf(fp,
                        "L%d -> L%d [\n"
                        "label=\" DATA : %s \",\n"
                        "style=dotted,\n"
                        "color=\"#10B981\",\n"
                        "fontcolor=\"#6EE7B7\",\n"
                        "penwidth=3.0,\n"
                        "constraint=false\n"
                        "];\n",
                        lastDef[v], i, variables[v]);
                }
            }

            for(int v = 0; v < varCount; v++)
            {
                if(strcmp(defVar, variables[v]) == 0)
                    lastDef[v] = i;
            }
        }
    }

    fprintf(fp, "}\n");

    fclose(fp);

    system("dot -Tsvg pdg_graph.dot -o pdg_graph.svg");

    printf("\n");

    printf(CYAN BOLD);
    printf("╔══════════════════════════════════════════════════════════════════════╗\n");
    printf("║                     PDG GRAPH GENERATED                             ║\n");
    printf("╚══════════════════════════════════════════════════════════════════════╝\n");
    printf(RESET);

    printf("\n");

    printf(GREEN BOLD "BEST QUALITY SVG COMMAND\n\n" RESET);

    printf(WHITE "dot -Tsvg pdg_graph.dot -o pdg_graph.svg\n" RESET);

    printf("\n");

    printf(YELLOW "OUTPUT FILE : pdg_graph.svg\n" RESET);

    printf("\n");

    pdgLine();

    printf(GREEN BOLD BLINK);
    printf("                 PDG ANALYSIS COMPLETED SUCCESSFULLY\n");
    printf(RESET);

    printf("\n");

    pdgLine();
}

/* =========================================================
                    MAIN PDG ANALYSIS
========================================================= */

void generatePDG()
{
    int loopCount = 0;
    int ifCount = 0;
    int printCount = 0;
    int inputCount = 0;

#ifdef _WIN32
    system("cls");
#endif

    titleBox();

    delayAnimation();

    for(int i = 0; i < totalLines; i++)
    {
        if(contains(sourceCode[i], "for(") ||
           contains(sourceCode[i], "while("))
        {
            loopCount++;
        }

        if(contains(sourceCode[i], "if("))
            ifCount++;

        if(contains(sourceCode[i], "printf"))
            printCount++;

        if(contains(sourceCode[i], "scanf"))
            inputCount++;
    }

    sectionTitle("PROGRAM STATISTICS");

    printf(GREEN   "TOTAL LINES              : %d\n", totalLines);
    printf(CYAN    "TOTAL VARIABLES          : %d\n", varCount);
    printf(BLUE    "TOTAL LOOPS              : %d\n", loopCount);
    printf(MAGENTA "TOTAL CONDITIONS         : %d\n", ifCount);
    printf(YELLOW  "TOTAL INPUT STATEMENTS   : %d\n", inputCount);
    printf(RED     "TOTAL OUTPUT STATEMENTS  : %d\n", printCount);

    sectionTitle("VARIABLE LIST");

    if(varCount == 0)
    {
        printf(RED "NO VARIABLES DETECTED\n" RESET);
    }
    else
    {
        for(int i = 0; i < varCount; i++)
        {
            printf(GREEN "   >> " WHITE "%s\n" RESET, variables[i]);
        }
    }

    sectionTitle("SOURCE CODE VIEW");

    for(int i = 0; i < totalLines; i++)
    {
        printf(YELLOW "[LINE %-3d] " RESET WHITE "%s\n",
               i + 1,
               sourceCode[i]);
    }

    sectionTitle("ADVANCED DEPENDENCY ANALYSIS");

    int lastDef[100];

    for(int i = 0; i < varCount; i++)
        lastDef[i] = -1;

    for(int i = 0; i < totalLines; i++)
    {
        char line[500];

        strcpy(line, sourceCode[i]);

        pdgSmallLine();

        printf(BOLD WHITE "LINE %-3d : " RESET GREEN "%s\n\n",
               i + 1,
               line);

        char left[100];
        char right[300];
        char defVar[50] = "";

        if(sscanf(line, " %[^=]=%[^;];", left, right) == 2)
        {
            sscanf(left, "%s", defVar);

            printf(CYAN "VARIABLE DEFINED : %s\n" RESET, defVar);

            for(int v = 0; v < varCount; v++)
            {
                if(containsVar(right, variables[v]) &&
                   lastDef[v] != -1)
                {
                    printf(GREEN
                           "DATA DEPENDENCY  : '%s' FROM LINE %d\n"
                           RESET,
                           variables[v],
                           lastDef[v] + 1);
                }
            }

            for(int v = 0; v < varCount; v++)
            {
                if(strcmp(defVar, variables[v]) == 0)
                    lastDef[v] = i;
            }
        }

        if(contains(line, "if("))
        {
            printf(MAGENTA
                   "CONTROL DEPENDENCY : CONDITIONAL BRANCH DETECTED\n"
                   RESET);
        }

        if(contains(line, "for(") ||
           contains(line, "while("))
        {
            printf(BLUE
                   "LOOP DEPENDENCY    : ITERATIVE CONTROL FLOW\n"
                   RESET);
        }

        if(contains(line, "scanf"))
        {
            printf(YELLOW
                   "INPUT DEPENDENCY   : USER INPUT DETECTED\n"
                   RESET);
        }

        if(contains(line, "printf"))
        {
            printf(CYAN
                   "OUTPUT DEPENDENCY  : OUTPUT STATEMENT\n"
                   RESET);
        }

        if(contains(line, "return"))
        {
            printf(RED
                   "TERMINATION NODE   : PROGRAM EXIT POINT\n"
                   RESET);
        }

        printf("\n");
    }

    writePDGGraph();
}