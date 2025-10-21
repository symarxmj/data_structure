#include <iostream>
using namespace std;
using InfoType = int;
#define MAXV 100
#define MaxSize 100
#define INF 32767

typedef struct {
    int no;
    InfoType info;
} VertexType;

typedef struct {
    int edges[MAXV][MAXV];
    int n, e;
    VertexType vexs[MAXV];
} MatGraph;

void CreateMat(MatGraph &G, int A[MAXV][MAXV], int n, int e) {
    G.n = n;
    G.e = e;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            G.edges[i][j] = A[i][j];
}

typedef struct {
    int u;
    int v;
    int w;
} Edge;

void InsertSort(Edge E[], int n) {
    int i, j;
    Edge temp;
    for (i = 1; i < n; i++) {
        temp = E[i];
        j = i - 1;
        while (j >= 0 && temp.w < E[j].w) {
            E[j + 1] = E[j];
            j--;
        }
        E[j + 1] = temp;
    }
}

void Kruskal(MatGraph g) {
    int i, j, u1, v1, sn1, sn2, k;
    int vset[MAXV];
    Edge E[MaxSize];
    k = 0;
    for (i = 0; i < g.n; i++)
        for (j = 0; j <= i; j++) {
            if (g.edges[i][j] != 0 && g.edges[i][j] != INF) {
                E[k].u = i;
                E[k].v = j;
                E[k].w = g.edges[i][j];
                k++;
            }
        }
    InsertSort(E, g.e);
    for (i = 0; i < g.n; i++)
        vset[i] = i;
    k = 1;
    j = 0;
    while (k < g.n) {
        u1 = E[j].u;
        v1 = E[j].v;
        sn1 = vset[u1];
        sn2 = vset[v1];
        if (sn1 != sn2) {
            cout << "  (" << u1 << "," << v1 << "):" << E[j].w << endl;
            k++;
            for (i = 0; i < g.n; i++)
                if (vset[i] == sn2)
                    vset[i] = sn1;
        }
        j++;
    }
}

int main() {
    MatGraph g;
    int A[MAXV][MAXV] = {
        {0, 5, 8, 7, INF, 3},
        {5, 0, 4, INF, INF, INF},
        {8, 4, 0, 5, INF, 9},
        {7, INF, 5, 0, 5, 6},
        {INF, INF, INF, 5, 0, 1},
        {3, INF, 9, 6, 1, 0}
    };
    int n = 6, e = 10;
    CreateMat(g, A, n, e);
    cout << "从0开始的Kruskal算法求解结果:" << endl;
    Kruskal(g);
    return 0;
}