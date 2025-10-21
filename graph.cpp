#include <iostream>
using namespace std;
using InfoType = int;
using Elemtype = int;
#define MAXV 100
#define INF 32767
#define MAX 20
#define MaxSize 20

typedef struct queue1{
	Elemtype data[MaxSize];
	int front, rear;
}SqQueue; 

void InitQueue(SqQueue *&q){
	q = (SqQueue*)malloc(sizeof(SqQueue));
	q->front = q->rear = 0;
} 

void DestoryQueue(SqQueue *&q){
	free(q);
}
 
bool QueueEmpty(SqQueue *&q){
	return (q->front == q->rear);
}

bool enQueue(SqQueue *&q, Elemtype e){
	if((q->rear+1) % MaxSize == q->front)
		return false;
	q->rear = (q->rear + 1) % MaxSize;
	q->data[q->rear] = e;
	return true;
}

bool deQueue(SqQueue *&q, Elemtype &e){
	if((q->rear + 1) % MaxSize == q->front)
		return false;
	q->front = (q->front + 1) % MaxSize;
	e = q->data[q->front];
	return true;
}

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
                cout << G.edges[i][j];
            else
                cout << "∞";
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
        cout << "^" << endl;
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

//depth first search(DFS):
int visited[MAX] = {0};
void DFS(AdjGraph *G, int v){
    ArcNode *p;
    visited[v] = 1;
    cout << v;
    p = G->adjlist[v].firstarc;
    while(p != NULL){
        if(visited[p->adjvex] == 0)
            DFS(G, p->adjvex);
        p = p->nextarc;
    }
}

//breadth first search(BFS)
void BFS(AdjGraph *G, int v){
    int w, i;
    ArcNode *p;
    SqQueue *qu;
    InitQueue(qu);
    int visited[MAX];
    for(i = 0; i < G->n; i++)
        visited[i] = 0;
    cout << v;
    visited[v] = 1;
    enQueue(qu, v);
    while(!QueueEmpty(qu)){
        deQueue(qu, w);
        p = G->adjlist[w].firstarc;
        while(p != NULL){
            if(visited[p->adjvex] == 0){
                cout << p->adjvex;
                visited[p->adjvex] = 1;
                enQueue(qu, p->adjvex);
            }
            p = p->nextarc;
        }

    }
    cout << endl;
}

void In1(MatGraph *g){
    for(int i = 0; i < g->n; i++){
        int in = 0;
        for(int j = 0; j < g->n; j++){
            if(g->edges[j][i] > 0)
                in++;
        }
        cout << "第" << i << "个顶点的入度为" << in << endl;
    }
}

void Out1(MatGraph *g){
    for(int i = 0; i < g->n; i++){
        int out = 0;
        for(int j = 0; j < g->n; j++){
            if(g->edges[i][j] > 0)
                out++;
        }
        cout << "第" << i << "个顶点的出度为" << out << endl;
    }
}

void OutZero1(MatGraph *g){
    int zero = 0;
    for(int i = 0; i < g->n; i++){
        int a = 0;
        for(int j = 0; j < g->n; j++){
            if(g->edges[i][j] != 0)
                a++;
        }
        if(a == 0)
            zero++;
    }
    cout << "该图的出度为0的顶点数是" << zero;
}

void In1(AdjGraph *g){
    int *inDegree = (int *)calloc(g->n, sizeof(int));
    for(int i = 0; i < g->n; i++){
        ArcNode *p = g->adjlist[i].firstarc;
        while(p != NULL) {
            inDegree[p->adjvex]++;
            p = p->nextarc;
        }
    }
    for(int i = 0; i < g->n; i++){
        cout << "顶点" << g->adjlist[i].data << "的入度为" << inDegree[i] << endl;
    }
    free(inDegree);
}

void Out1(AdjGraph *g){
    for(int i = 0; i < g->n; i++) {
        int out = 0;
        ArcNode *p = g->adjlist[i].firstarc;
        while(p != NULL) {
            out++;
            p = p->nextarc;
        }
        cout << "顶点" << g->adjlist[i].data << "的出度为" << out << endl;
    }
}

void OutZero1(AdjGraph *g){
    int zeroCount = 0;
    for(int i = 0; i < g->n; i++) {
        ArcNode *p = g->adjlist[i].firstarc;
        bool a = false;
        while(p != NULL) {
            a = true;
            break;
        }
        if(!a) {
            zeroCount++;
        }
    }
    cout << "该图的出度为0的顶点数是" << zeroCount;
}

int main (){
    return 0;
}