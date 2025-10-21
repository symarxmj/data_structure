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

void Dispath(MatGraph g, int dist[], int path[], int S[], int v) {
    int i, j, k;
    int apath[MAXV], d;
    for (i = 0; i < g.n; i++) {
        if (S[i] == 1 && i != v) {
            cout << "  从顶点" << v << "到顶点" << i << "的路径长度为:" << dist[i] << "\t路径为:";
            d = 0;
            apath[d] = i;
            k = path[i];
            if (k == -1) {
                cout << "无路径" << endl;
            } else {
                while (k != v) {
                    d++;
                    apath[d] = k;
                    k = path[k];
                }
                d++;
                apath[d] = v;
                cout << apath[d];
                for (j = d - 1; j >= 0; j--)
                    cout << "," << apath[j];
                cout << endl;
            }
        }
    }
}

void Dijkstra(MatGraph g, int v) {
    int dist[MAXV], path[MAXV];
    int S[MAXV];
    int Mindis, i, j, u;

    for (i = 0; i < g.n; i++) {
        dist[i] = g.edges[v][i];
        S[i] = 0;
        if (g.edges[v][i] < INF)
            path[i] = v;
        else
            path[i] = -1;
    }
    S[v] = 1;
    path[v] = 0;

    for (i = 0; i < g.n - 1; i++) {
        Mindis = INF;
        for (j = 0; j < g.n; j++)
            if (S[j] == 0 && dist[j] < Mindis) {
                u = j;
                Mindis = dist[j];
            }
        S[u] = 1;
        for (j = 0; j < g.n; j++)
            if (S[j] == 0)
                if (g.edges[u][j] < INF && dist[u] + g.edges[u][j] < dist[j]) {
                    dist[j] = dist[u] + g.edges[u][j];
                    path[j] = u;
                }
    }
    Dispath(g, dist, path, S, v);
}

int main() {
    int v = 0;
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
    cout << "从0开始的Dijkstra算法求解结果:" << endl;
    Dijkstra(g, v);
    return 0;
}