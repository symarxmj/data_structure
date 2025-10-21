#include <iostream>
using namespace std;
using InfoType = int;
#define MAXV 100
#define INF 32767

int visited[MAXV];

typedef struct ANode {
    int adjvex;
    struct ANode *nextarc;
    int weight;
} ArcNode;

typedef struct Vnode {
    InfoType data;
    ArcNode *firstarc;
} VNode;

typedef struct {
    VNode adjlist[MAXV];
    int n, e;
} AdjGraph;

void CreateAdj(AdjGraph *&G, int A[MAXV][MAXV], int n, int e) {
    G = new AdjGraph;
    for(int i = 0; i < n; i++)
        G->adjlist[i].firstarc = nullptr;
    
    int actualEdges = 0;
    for(int i = 0; i < n; i++) {
        for(int j = 0; j < n; j++) {
            if(A[i][j] != 0 && A[i][j] != INF) {
                ArcNode *p = new ArcNode;
                p->adjvex = j;
                p->weight = A[i][j];
                p->nextarc = G->adjlist[i].firstarc;
                G->adjlist[i].firstarc = p;
                actualEdges++;
            }
        }
    }
    G->n = n;
    G->e = actualEdges;
}

void DestroyAdj(AdjGraph *&G) {
    for(int i = 0; i < G->n; i++) {
        ArcNode *p = G->adjlist[i].firstarc;
        while(p != nullptr) {
            ArcNode *tmp = p;
            p = p->nextarc;
            delete tmp;
        }
    }
    delete G;
    G = nullptr;
}

void PathAll1(AdjGraph *G, int u, int v, int path[], int d) {
    ArcNode *p;
    int j, w;
    d++;
    path[d] = u;
    visited[u] = 1;
    if (u == v && d > 0) {
        for (j = 0; j <= d; j++)
            cout << " " << path[j];
        cout << endl;
        visited[u] = 0;
        return;
    }
    p = G->adjlist[u].firstarc;
    while (p != NULL) {
        w = p->adjvex;
        if (visited[w] == 0)
            PathAll1(G, w, v, path, d);
        p = p->nextarc;
    }
    visited[u] = 0;
}

void PathAll2(AdjGraph *G, int u, int v, int l, int path[], int d) {
    int w, i;
    ArcNode *p;
    visited[u] = 1;
    d++;
    path[d] = u;
    if (u == v && d == l) {
        for (i = 0; i <= d; i++)
            cout << " " << path[i];
        cout << endl;
        visited[u] = 0;
        return;
    }
    p = G->adjlist[u].firstarc;
    while (p != NULL) {
        w = p->adjvex;
        if (visited[w] == 0)
            PathAll2(G, w, v, l, path, d);
        p = p->nextarc;
    }
    visited[u] = 0;
}

int ShortPath(AdjGraph *G, int u, int v, int path[]) {
    struct {
        int vno;
        int level;
        int parent;
    } qu[MAXV];
    int front = -1, rear = -1, k, lev, i, j;
    ArcNode *p;
    visited[u] = 1;
    rear++;
    qu[rear].vno = u;
    qu[rear].level = 0;
    qu[rear].parent = -1;
    while (front < rear) {
        front++;
        k = qu[front].vno;
        lev = qu[front].level;

        if (k == v) {
            i = 0;
            j = front;
            while (j != -1) {
                path[lev - i] = qu[j].vno;
                j = qu[j].parent;
                i++;
            }
            return lev;
        }
        p = G->adjlist[k].firstarc;

        while (p != NULL) {
            if (visited[p->adjvex] == 0) {
                visited[p->adjvex] = 1;
                rear++;
                qu[rear].vno = p->adjvex;
                qu[rear].level = lev + 1;
                qu[rear].parent = front;
            }
            p = p->nextarc;
        }
    }
    return -1;
}

int main() {
    int i, j;
    int u = 5, v = 2, l = 3;
    int path[MAXV];
    AdjGraph *G = nullptr;
    
    int A[MAXV][MAXV] = {
        {0, 1, 0, 1, 0, 0},
        {0, 0, 1, 0, 0, 0},
        {1, 0, 0, 0, 0, 1},
        {0, 0, 1, 0, 0, 1},
        {0, 0, 0, 1, 0, 0},
        {1, 1, 0, 1, 1, 0}
    };
    int n = 6, e = 10;
    CreateAdj(G, A, n, e);
    
    cout << "从顶点" << u << "到" << v << "的所有路径:" << endl;
    for (i = 0; i < n; i++)
        visited[i] = 0;
    PathAll1(G, u, v, path, -1);

    cout << "从顶点" << u << "到" << v << "的所有长度为" << l << "路径:" << endl;
    PathAll2(G, u, v, l, path, -1);

    cout << "从顶点" << u << "到" << v << "的最短路径:" << endl;
    for (i = 0; i < n; i++)
        visited[i] = 0;
    j = ShortPath(G, u, v, path);
    for (i = 0; i <= j; i++)
        cout << " " << path[i];
    cout << endl;
    
    DestroyAdj(G);
    return 0;
}