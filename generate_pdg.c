#include <stdio.h>
#include <string.h>
#include "shared.h"
#include "generate_pdg.h"

/* ================= COLORS ================= */
#define RESET   "\033[0m"
#define CYAN    "\033[36m"
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"
#define MAGENTA "\033[35m"
#define BOLD    "\033[1m"

/* ---------- Helpers ---------- */
int contains(char *line, char *word)
{
    return strstr(line, word) != NULL;
}

/* Correct variable match */
int containsVar(char *line, char *var)
{
    char pattern[64];
    sprintf(pattern, " %s ", var);
    return strstr(line, pattern) != NULL;
}

/* Escape special chars for DOT labels */
void escapeDotLabel(const char *src, char *dest)
{
    int j = 0;
    for(int i = 0; src[i] != '\0'; i++)
    {
        if(src[i] == '\"' || src[i] == '\\')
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

/* ================= GRAPHVIZ DOT WRITER ================= */
void writePDGGraph()
{
    FILE *fp = fopen("pdg_graph.dot", "w");
    if(!fp){
        printf("Error creating pdg_graph.dot\n");
        return;
    }

    fprintf(fp, "digraph PDG {\n");
    fprintf(fp, "rankdir=TB;\n");
    fprintf(fp, "splines=polyline;\n");
    fprintf(fp, "nodesep=0.6;\n");
    fprintf(fp, "ranksep=0.7 equally;\n");
    fprintf(fp, "fontname=\"Helvetica\";\n");

    fprintf(fp,
        "node [shape=box, style=\"rounded,filled\", "
        "fillcolor=\"#EAF4FF\", color=\"#1F78B4\", "
        "fontname=\"Helvetica\", fontsize=10, width=3];\n");

    fprintf(fp,
        "edge [fontname=\"Helvetica\", fontsize=9, arrowsize=0.7];\n");

    /* ===== CREATE NODES ===== */
    for(int i=0;i<totalLines;i++)
    {
        char safe[800];
        escapeDotLabel(sourceCode[i], safe);
        fprintf(fp, "L%d [label=\"Line %d:\\n%s\"];\n", i, i+1, safe);
    }

    int lastDef[100];
    for(int i=0;i<varCount;i++) lastDef[i] = -1;

    int braceDepth = 0;

    /* ===== STACK FOR BRANCH FLOW ===== */
    int blockStart[100];
    int blockDepth[100];
    int btop = -1;

    for(int i=0;i<totalLines;i++)
    {
        char line[400];
        strcpy(line, sourceCode[i]);

        /* ===== FLOW WITH BRANCHES ===== */

        if(strstr(line,"if(") ||
           strstr(line,"else") ||
           strstr(line,"for(") ||
           strstr(line,"while("))
        {
            blockStart[++btop] = i;
            blockDepth[btop] = braceDepth;

            if(i+1 < totalLines)
            {
                fprintf(fp,
                    "L%d -> L%d [color=\"#888888\", penwidth=1.5, label=\"T\"];\n",
                    i, i+1);
            }
        }

        if(btop >= 0 && braceDepth > blockDepth[btop])
        {
            fprintf(fp,
                "L%d -> L%d [color=\"#888888\", penwidth=1.2];\n",
                blockStart[btop], i);
        }

        if(strchr(line,'{')) braceDepth++;

        if(strchr(line,'}'))
        {
            braceDepth--;

            if(btop >= 0 && braceDepth <= blockDepth[btop])
            {
                int ctrl = blockStart[btop--];

                if(i+1 < totalLines)
                {
                    fprintf(fp,
                        "L%d -> L%d [color=\"#888888\", penwidth=1.5, label=\"F\"];\n",
                        ctrl, i+1);
                }
            }
        }

        /* ===== DATA DEPENDENCY ===== */

        char left[100], right[300], defVar[50] = "";

        if(sscanf(line, " %[^=]=%[^;];", left, right)==2)
        {
            sscanf(left,"%s",defVar);

            for(int v=0; v<varCount; v++)
            {
                if(containsVar(right, variables[v]) && lastDef[v] != -1)
                {
                    fprintf(fp,
                        "L%d -> L%d [color=\"#2ECC71\", penwidth=2.2, "
                        "label=\"data: %s\"];\n",
                        lastDef[v], i, variables[v]);
                }
            }

            for(int v=0; v<varCount; v++)
                if(strcmp(defVar, variables[v])==0)
                    lastDef[v] = i;
        }

        if(strstr(line,"if(") || strstr(line,"while(") || strstr(line,"for("))
        {
            for(int v=0; v<varCount; v++)
            {
                if(containsVar(line, variables[v]) && lastDef[v] != -1)
                {
                    fprintf(fp,
                        "L%d -> L%d [color=\"#2ECC71\", penwidth=2.2, "
                        "label=\"data: %s\"];\n",
                        lastDef[v], i, variables[v]);
                }
            }
        }

        if(strstr(line,"printf") || strstr(line,"scanf"))
        {
            for(int v=0; v<varCount; v++)
            {
                if(containsVar(line, variables[v]) && lastDef[v] != -1)
                {
                    fprintf(fp,
                        "L%d -> L%d [color=\"#2ECC71\", penwidth=2.2, "
                        "label=\"data: %s\"];\n",
                        lastDef[v], i, variables[v]);
                }
            }
        }

        /* ===== CONTROL DEPENDENCY ===== */

        static int controlStack[100];
        static int controlDepth[100];
        static int top = -1;

        if(strstr(line,"if(") ||
           strstr(line,"for(") ||
           strstr(line,"while(") ||
           strstr(line,"else"))
        {
            controlStack[++top] = i;
            controlDepth[top] = braceDepth;
        }

        if(top >= 0 && braceDepth > controlDepth[top])
        {
            for(int c=0; c<=top; c++)
            {
                fprintf(fp,
                    "L%d -> L%d [color=\"#E74C3C\", penwidth=2.5, "
                    "label=\"control\"];\n",
                    controlStack[c], i);
            }
        }

        if(strchr(line,'}'))
        {
            if(top >= 0 && braceDepth <= controlDepth[top])
                top--;
        }
    }

    fprintf(fp, "}\n");
    fclose(fp);

    printf("Proper Branched PDG created: pdg_graph.dot\n");
}
/* ================= PDG REPORT (UNCHANGED STYLE) ================= */
void generatePDG()
{
    char left[100], right[300];
    int loopCount = 0;

    printf(GREEN BOLD);
    printf("\n================ 🧠 PROGRAM DEPENDENCE GRAPH REPORT ================\n" RESET);

    for(int i=0;i<totalLines;i++)
    {
        if(contains(sourceCode[i],"for(") ||
           contains(sourceCode[i],"while("))
            loopCount++;
    }

    printf(YELLOW BOLD "\n📊 PROGRAM STATISTICS\n\n" RESET);
    printf("   🔢 Total Lines     : %d\n", totalLines);
    printf("   🧮 Total Variables : %d\n", varCount);
    printf("   🔁 Total Loops     : %d\n\n", loopCount);

    printf(YELLOW BOLD "🔹 VARIABLES DETECTED\n\n" RESET);
    for(int i=0;i<varCount;i++)
        printf("   🧮 %s\n", variables[i]);

    printf(CYAN BOLD "\n\n📄 SOURCE CODE WITH LINE NUMBERS\n\n" RESET);
    for(int i=0;i<totalLines;i++)
        printf("   Line %-3d : %s\n", i+1, sourceCode[i]);

    printf(GREEN BOLD "\n\n🔷 CODE FLOW & DEPENDENCY GRAPH\n\n" RESET);

    int lastDef[100];
    for(int i=0;i<varCount;i++) lastDef[i] = -1;

    for(int i=0;i<totalLines;i++)
    {
        char line[400];
        strcpy(line, sourceCode[i]);
        printf(CYAN "👉 %s\n" RESET, line);

        char defVar[50] = "";

        if(sscanf(line, " %[^=]=%[^;];", left, right)==2)
        {
            sscanf(left,"%s",defVar);

            for(int v=0; v<varCount; v++)
            {
                if(containsVar(right, variables[v]) && lastDef[v] != -1)
                {
                    printf(GREEN
                           "      uses '%s' value from:\n"
                           "         \"%s\"\n" RESET,
                           variables[v], sourceCode[lastDef[v]]);
                }
            }

            for(int v=0; v<varCount; v++)
            {
                if(strcmp(defVar, variables[v])==0)
                    lastDef[v] = i;
            }
        }

        if(contains(line,"scanf"))
            printf(MAGENTA "      Takes input from user\n" RESET);

        if(contains(line,"printf"))
            printf(MAGENTA "      Prints output based on variables\n" RESET);

        printf("\n");
    }

    printf(CYAN BOLD "🧾 PDG EXPLANATION\n\n" RESET);
    printf("  • Each line shows data and control dependency.\n");

    writePDGGraph();

    printf(CYAN BOLD "\n====================================================================\n\n" RESET);
}