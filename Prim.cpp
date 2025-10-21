#include <iostream>
using namespace std;
using InfoType = int;
#define MAXV 100
#define INF 32767

typedef struct{
    int no;
    InfoType info;
}VertexType;

typedef struct{
    int edges[MAXV][MAXV];
    int n, e;
    VertexType vexs[MAXV];
}MatGraph;

void CreateMat(MatGraph &G, int A[MAXV][MAXV], int n, int e) {
    G.n = n;
    G.e = e;
    for(int i = 0; i < n; i++)
        for(int j = 0; j < n; j++)
            G.edges[i][j] = A[i][j];
}


void Prim(MatGraph g, int v) {
    int lowcost[MAXV], min, n = g.n;
    int closest[MAXV], i, j, k;
    for (i = 0; i < n; i++) {
        lowcost[i] = g.edges[v][i];
        closest[i] = v;
    }
    for (i = 1; i < n; i++) {
        min = INF;
        for (j = 0; j < n; j++)
            if (lowcost[j] != 0 && lowcost[j] < min) {
                min = lowcost[j];
                k = j;
            }
        cout << "  边(" << closest[k] << "," << k << ")权为:" << min << endl;
        lowcost[k] = 0;
        for (j = 0; j < n; j++)
            if (g.edges[k][j] != 0 && g.edges[k][j] < lowcost[j]) {
                lowcost[j] = g.edges[k][j];
                closest[j] = k;
            }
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
    cout << "从0开始的Prim算法求解结果:" << endl;
    Prim(g, 0);
    return 0;
}