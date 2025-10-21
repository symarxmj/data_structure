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

int main(){
    AdjGraph *G;
	int A[MAXV][MAXV] = {
		{0, 5, INF, 7, INF, INF},
		{INF, 0, 4, INF, INF, INF},
		{8, INF, 0, INF, INF, 9},
		{INF, INF, 5, 0, INF, 6},
		{INF, INF, INF, 5, 0, INF},
		{3, INF, INF, INF, 1, 0}
	};
	int n = 6, e = 10;
    CreateAdj(G, A, n, e);
    cout << "深度优先搜索结果为：" << endl;
    DFS(G, 0);
    cout << "\n广度优先搜索结果为：" << endl;
    BFS(G,0);
    DestroyAdj(G);
    return 0;
}