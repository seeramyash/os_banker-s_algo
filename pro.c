#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAXP 50
#define MAXR 20

int n, m;
int Total[MAXR], Avail[MAXR];
int Alloc[MAXP][MAXR], Max[MAXP][MAXR], Need[MAXP][MAXR];

// Initialize Need and Available arrays
void init_state() {
    memset(Need, 0, sizeof(Need));
    for (int j = 0; j < m; ++j) {
        int sumAlloc = 0;
        for (int i = 0; i < n; ++i) {
            Need[i][j] = Max[i][j] - Alloc[i][j];
            sumAlloc += Alloc[i][j];
        }
        Avail[j] = Total[j] - sumAlloc;
    }
}

// Safety check
bool is_safe() {
    int Work[MAXR]; bool Finish[MAXP] = {false};
    memcpy(Work, Avail, sizeof(int) * m);

    int done = 0;
    while (done < n) {
        bool progress = false;
        for (int i = 0; i < n; ++i)
            if (!Finish[i]) {
                int j;
                for (j = 0; j < m && Need[i][j] <= Work[j]; ++j);
                if (j == m) {
                    for (j = 0; j < m; ++j) Work[j] += Alloc[i][j];
                    Finish[i] = true;
                    progress = true;
                    done++;
                }
            }
        if (!progress) break;
    }
    return done == n;
}

// Generate Graphviz DOT
void generate_dot(const char *file) {
    FILE *f = fopen(file, "w");
    if (!f) { perror("dot file"); return; }

    fprintf(f, "digraph Bankers {\nrankdir=LR;\nnode [style=filled,fontname=\"Arial\"];\n");

    for (int j = 0; j < m; ++j)
        fprintf(f, "R%d [shape=ellipse,fillcolor=lightblue,label=\"R%d\\nTotal=%d\\nAvail=%d\"];\n",
                j, j, Total[j], Avail[j]);

    for (int i = 0; i < n; ++i) {
        int allocSum = 0, needSum = 0;
        for (int j = 0; j < m; ++j) { allocSum += Alloc[i][j]; needSum += Need[i][j]; }
        fprintf(f, "P%d [shape=box,fillcolor=lightyellow,label=\"P%d\\nAlloc=%d\\nNeed=%d\"];\n",
                i, i, allocSum, needSum);
    }

    for (int i = 0; i < n; ++i)
        for (int j = 0; j < m; ++j) {
            if (Alloc[i][j] > 0) fprintf(f, "R%d -> P%d [label=\"%d\"];\n", j, i, Alloc[i][j]);
            if (Need[i][j] > 0) fprintf(f, "P%d -> R%d [style=dashed,label=\"need:%d\"];\n", i, j, Need[i][j]);
        }

    fprintf(f, "}\n");
    fclose(f);
    printf("\nDOT file saved as '%s'\n", file);
    // system("dot -Tpng bank_state.dot -o bank_state.png && start bank_state.png");
}

int main() {
    printf("Banker's Algorithm Visual Simulator (Final Optimized Version)\n");
    printf("--------------------------------------------------------------\n");

    printf("Enter number of processes and resource types: ");
    scanf("%d %d", &n, &m);

    printf("Enter total resources (R0..R%d): ", m - 1);
    for (int j = 0; j < m; ++j) scanf("%d", &Total[j]);

    printf("Enter Allocation matrix (%d x %d):\n", n, m);
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < m; ++j)
            scanf("%d", &Alloc[i][j]);

    printf("Enter Max matrix (%d x %d):\n", n, m);
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < m; ++j)
            scanf("%d", &Max[i][j]);

    init_state();
    printf("\nAvailable: ");
    for (int j = 0; j < m; ++j) printf("%d ", Avail[j]);
    printf("\n");

    if (is_safe()) printf("\n The system is in a SAFE state.\n");
    else printf("\n The system is in an UNSAFE state!\n");

    generate_dot("bank_state.dot");
    printf("Render: dot -Tpng bank_state.dot -o bank_state.png\n");

    return 0;
}
