#include <iostream>
using namespace std;
using InfoType = int;
using Elemtype = int;
#define MAXV 100
#define INF 32767
#define MAX 20
#define MaxSize 20

//adjacency list:
typedef struct ANode{
    int adjvex;
    struct ANode *nextarc;
    int weight;
}ArcNode;

typedef struct Vnode{
    InfoType data;
    ArcNode *firstarc;
}VNode;

typedef struct{
    VNode adjlist[MAXV];
    int n, e;
}AdjGraph;

//create the graph
void CreateAdj(AdjGraph *&G, int A[MAXV][MAXV], int n, int e){
    int i, j;
    ArcNode *p;
    G = (AdjGraph *)malloc(sizeof(AdjGraph));
    for(i = 0; i < n; i++)
        G->adjlist[i].firstarc = NULL;
    for(i = 0; i < n; i++)
        for(j = n - 1; j >= 0; j--)
            if(A[i][j] != 0 && A[i][j] != INF){
                p = (ArcNode *)malloc(sizeof(ArcNode));
                p->adjvex = j;
                p->weight = A[i][j];
                p->nextarc = G->adjlist[i].firstarc;
                G->adjlist[i].firstarc = p;
            }
    G->n = n;
    G->e = e;
}

//destroy the gragh 
void DestroyAdj(AdjGraph *&G){
    int i;
    ArcNode *pre, *p;
    for(i = 0; i < G->n; i++){
        pre = G->adjlist[i].firstarc;
        if(pre != NULL){
            p = pre->nextarc;
            while(p != NULL){
                free(pre);
                pre = p;
                p = p->nextarc;
            }
            free(pre);
        }
    }
    free(G);
}

int visited[MAXV] = {0};
void DFSTree(AdjGraph *G, int v) {
	ArcNode *p;
	visited[v] = 1;
	p = G->adjlist[v].firstarc;
	while (p != NULL) {
		if (visited[p->adjvex] == 0) {
            cout << "(" << v << "," << p->adjvex << ")";
			DFSTree(G, p->adjvex);
		}
		p = p->nextarc;
	}
}
void BFSTree(AdjGraph *G, int v) {
	int w, i;
	int qu[MAXV];
	int front = 0, rear = 0;
	ArcNode *p;
	int visited[MAXV];
	for (i = 0; i < G->n; i++)
		visited[i] = 0;
	visited[v] = 1;
	rear++;
	qu[rear] = v;
	while (front != rear) {
		front = (front + 1) % MAXV;
		w = qu[front];
		p = G->adjlist[w].firstarc;
		while (p != NULL) {
			if (visited[p->adjvex] == 0) {
                cout << "(" << w << "," << p->adjvex << ")";
				visited[p->adjvex] = 1;
				rear = (rear + 1) % MAXV;
				qu[rear] = p->adjvex;
			}
			p = p->nextarc;
		}
	}
	cout << endl;
}

int main() {
	AdjGraph *G;
	int A[MAXV][MAXV];
	int n = 11, e = 13;
	for (int i = 0; i < n; i++)
		for (int j = 0; j < n; j++)
			A[i][j] = 0;
	A[0][1] = A[0][2] = A[0][3] = A[1][0] = A[1][4] = A[1][5] = A[2][0] = A[2][3] = A[2][5] 
    = A[2][6] = A[3][0] = A[3][2] = A[3][7] = A[4][1] = A[5][1] = A[5][2] = A[6][2] = A[6][7] 
    = A[6][8] = A[6][9] = A[7][3] = A[7][6] = A[7][10] = A[8][6] =A[9][6] = A[10][7] = 1;
	CreateAdj(G, A, n, e);

	cout << "深度优先生成树:" << endl;
	DFSTree(G, 3);
	cout << endl;

	cout << "广度优先生成树:" << endl;
	BFSTree(G, 3);

	DestroyAdj(G);
	return 0;
}