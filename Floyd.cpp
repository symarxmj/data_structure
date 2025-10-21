#include <iostream>
using namespace std;
using InfoType = int;
#define MAXV 100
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


void Dispath(MatGraph g, int A[][MAXV], int path[][MAXV]) {
    int i, j, k, s;
    int apath[MAXV], d;
    for (i = 0; i < g.n; i++)
        for (j = 0; j < g.n; j++) {
            if (A[i][j] != INF && i != j) {
                cout << "  从" << i << "到" << j << "的路径为:";
                k = path[i][j];
                d = 0;
                apath[d] = j;
                while (k != -1 && k != i) {
                    d++;
                    apath[d] = k;
                    k = path[i][k];
                }
                d++;
                apath[d] = i;
                cout << apath[d];
                for (s = d - 1; s >= 0; s--)
                    cout << "," << apath[s];
                cout << "     \t路径长度为:" << A[i][j] << endl;
            }
        }
}

void Floyd(MatGraph g) {
    int A[MAXV][MAXV], path[MAXV][MAXV];
    int i, j, k;
    for (i = 0; i < g.n; i++)
        for (j = 0; j < g.n; j++) {
            A[i][j] = g.edges[i][j];
            if (i != j && g.edges[i][j] < INF)
                path[i][j] = i;
            else
                path[i][j] = -1;
        }
    for (k = 0; k < g.n; k++) {
        for (i = 0; i < g.n; i++)
            for (j = 0; j < g.n; j++)
                if (A[i][j] > A[i][k] + A[k][j]) {
                    A[i][j] = A[i][k] + A[k][j];
                    path[i][j] = path[k][j];
                }
    }
    Dispath(g, A, path);
}

int main() {
    MatGraph g;
    int A[MAXV][MAXV] = {
        {0, 5, INF, 7, INF, INF},
        {INF, 0, 4, INF, INF, INF},
        {8, INF, 0, INF, INF, 9},
        {INF, INF, 5, 0, INF, 6},
        {INF, INF, INF, 5, 0, INF},
        {3, INF, INF, INF, 1, 0}
    };
    int n = 6, e = 10;
    CreateMat(g, A, n, e);
    cout << "Floyd算法求解结果:" << endl;
    Floyd(g);
    return 0;
}