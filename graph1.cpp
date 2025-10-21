#include <iostream>
using namespace std;
using InfoType = int;
#define MAXV 100
#define INF 32767

//adjacency matrix:
typedef struct{
    int no;         //顶点的编号
    InfoType info;  //顶点的其他信息
}VertexType;        //顶点的类型

typedef struct{
    int edges[MAXV][MAXV];  //邻接矩阵数组
    int n, e;               //顶点数、边数
    VertexType vexs[MAXV];  //存放顶点信息
}MatGraph;                  //完整的图邻接矩阵类型

void CreateMat(MatGraph &G, int A[MAXV][MAXV], int n, int e){
    G.n = n, G.e = e;
    for(int i = 0; i < n; i++)
        for(int j = 0; j < n; j++)
            G.edges[i][j] = A[i][j];
}

void DispMat(MatGraph G){
    for(int i = 0; i < G.n; i++){
        for(int j = 0; j < G.n; j++)
            if(G.edges[i][j] != INF)
                cout << G.edges[i][j] << " ";
            else
                cout << "∞" << " ";
        cout << endl;
    }
}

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

//disply the gragh
void DispAdj(AdjGraph *G){
    int i;
    ArcNode *p;
    for(i = 0; i < G->n; i++){
        p = G->adjlist[i].firstarc;
        cout << i;
        while(p != NULL){
            cout << p->adjvex << p->weight;
            p = p->nextarc;
        }
        cout << "∧" << endl;
    }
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

int main (){
    MatGraph G1;
	AdjGraph *G2;

	int A[MAXV][MAXV] = {
		{0, 5, INF, 7, INF, INF},
		{INF, 0, 4, INF, INF, INF},
		{8, INF, 0, INF, INF, 9},
		{INF, INF, 5, 0, INF, 6},
		{INF, INF, INF, 5, 0, INF},
		{3, INF, INF, INF, 1, 0}
	};
	int n = 6, e = 10;

	CreateMat(G1, A, n, e);
	cout << "邻接矩阵为:" << endl;
	DispMat(G1);

	CreateAdj(G2, A, n, e);
	cout << "邻接表为:" << endl;
	DispAdj(G2);

	cout << "销毁邻接表" << endl;
	DestroyAdj(G2);
    return 0;
}