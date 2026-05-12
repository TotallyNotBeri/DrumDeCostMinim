#include <stdio.h>
#include <stdbool.h>

#define INF 9999
#define V 16 // 15 noduri + indexul 0

void afiseazaDrum(int parinte[], int j) {
    if (parinte[j] == -1) return;
    afiseazaDrum(parinte, parinte[j]);
    printf(" -> %d", j);
}

// 1. ALGORITMUL DIJKSTRA
void dijkstra(int graf[V][V], int sursa, int destinatie) {
    int cost[V], parinte[V];
    bool vizitat[V];
    int i, v, u, pas, min;

    // Initializare [cite: 43, 44, 45]
    for (i = 1; i < V; i++) {
        cost[i] = INF;
        vizitat[i] = false;
        parinte[i] = -1;
    }
    cost[sursa] = 0;

    for (pas = 1; pas < V - 1; pas++) {
        min = INF;
        u = -1;

        // Alegem nodul cu costul minim din MN
        for (v = 1; v < V; v++) {
            if (!vizitat[v] && cost[v] < min) {
                min = cost[v];
                u = v;
            }
        }

        if (u == -1) break;
        vizitat[u] = true; // Mutam in ME

        // Evaluam vecinii
        for (v = 1; v < V; v++) {
            if (!vizitat[v] && graf[u][v] != 0 && cost[u] != INF) {
                if (cost[u] + graf[u][v] < cost[v]) {
                    cost[v] = cost[u] + graf[u][v]; // Actualizam cost
                    parinte[v] = u;
                }
            }
        }
    }

    printf("\n--- DIJKSTRA ---\nCost: %d\nDrum: %d", cost[destinatie], sursa);
    afiseazaDrum(parinte, destinatie);
    printf("\n");
}

// 2. ALGORITMUL BELLMAN-FORD
void bellmanFord(int graf[V][V], int sursa, int destinatie) {
    int cost[V], parinte[V];
    int i, u, v, iter;


    for (i = 1; i < V; i++) {
        cost[i] = INF;
        parinte[i] = -1;
    }
    cost[sursa] = 0;

    // Executam de N-1 ori
    for (iter = 1; iter < V - 1; iter++) {

        for (u = 1; u < V; u++) {
            for (v = 1; v < V; v++) {
                if (graf[u][v] != 0 && cost[u] != INF) {
                    if (cost[u] + graf[u][v] < cost[v]) {
                        cost[v] = cost[u] + graf[u][v];
                        parinte[v] = u;
                    }
                }
            }
        }
    }

    printf("\n--- BELLMAN-FORD ---\nCost: %d\nDrum: %d", cost[destinatie], sursa);
    afiseazaDrum(parinte, destinatie);
    printf("\n");
}

int main() {
    int graf[V][V];
    int i, j;


    for (i = 0; i < V; i++)
        for (j = 0; j < V; j++)
            graf[i][j] = 0;

    // Muchii
    graf[1][2] = 4;  graf[1][3] = 2;  graf[2][4] = 5;
    graf[3][4] = 8;  graf[3][5] = 10; graf[4][6] = -2;
    graf[5][7] = 3;  graf[6][8] = 6;  graf[7][9] = 4;
    graf[8][10] = 7; graf[9][11] = 2; graf[10][12] = 5;
    graf[11][13] = 3; graf[12][14] = 4; graf[13][15] = 6;
    graf[14][15] = 2;

    dijkstra(graf, 1, 6);
    bellmanFord(graf, 1, 6);

    return 0;
}