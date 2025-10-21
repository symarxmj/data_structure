#include<bits/stdc++.h>
#define MaxSize 50
using namespace std;
using Elemtype = char;

//顺序队：
typedef struct queue1{
	Elemtype data[MaxSize];
	int front, rear;
}SqQueue; 

void InitQueue1(SqQueue *&q){
	q = (SqQueue*)malloc(sizeof(SqQueue));
	q->front = q->rear = -1; 
}

void DestoryQueue1(SqQueue *&q){
	free(q); 
}

bool QueueEmpty1(SqQueue *&q){
	return (q->front == q->rear);
} 

bool enQueue1(SqQueue *&q, Elemtype e){
	if(q->rear == MaxSize)
		return false;
	q->rear++;
	q->data[q->rear] = e;
	return true;
}

bool deQueue1(SqQueue *&q, Elemtype &e){
	if(q->front == q->rear)
		return false;
	q->front++;
	e = q->data[q->front];
	return true;
}

//循环队列：
void InitQueue2(SqQueue *&q){
	q = (SqQueue*)malloc(sizeof(SqQueue));
	q->front = q->rear = 0;
} 

void DestoryQueue2(SqQueue *&q){
	free(q);
}
 
bool QueueEmpty2(SqQueue *&q){
	return (q->front == q->rear);
}

bool enQueue2(SqQueue *&q, Elemtype e){
	if((q->rear+1) % MaxSize == q->front)
		return false;
	q->rear = (q->rear + 1) % MaxSize;
	q->data[q->rear] = e;
	return true;
}

bool deQueue2(SqQueue *&q, Elemtype &e){
	if((q->rear + 1) % MaxSize == q->front)
		return false;
	q->front = (q->front + 1) % MaxSize;
	e = q->data[q->front];
	return true;
} 

//链队：
typedef struct qnode{
	Elemtype data;
	struct qnode *next;
}DataNode;

typedef struct {
	DataNode *front;
	DataNode *rear;
}LinkQuNode;

void InitQueue3(LinkQuNode *&q){
	q = (LinkQuNode *)malloc(sizeof(LinkQuNode));
	q->front = q->rear = NULL;
}

void DestoryQueue3(LinkQuNode *&q){
	DataNode *pre = q->front, *p;
	if(pre != NULL){
		p = pre->next;
		while(p != NULL){
			free(pre);
			pre = p;
			p = p->next;
		}
		free(pre);
	}
	free(q);
}

bool QueueEmpty3(LinkQuNode *&q){
	return (q->rear == NULL);
}

bool enQueue3(LinkQuNode *&q, Elemtype e){
	DataNode *p;
	p = (DataNode *)malloc(sizeof(DataNode));
	p->data = e;
	p->next = NULL;
	if(q->rear == NULL)
		q->front = q->rear = p;
	else{
		q->rear->next = p;
		q->rear = p;
	}
	return true;
}

bool deQueue3(LinkQuNode *&q, Elemtype &e){
	DataNode *t;
	if(q->rear == NULL)
		return false;
	t = q->front;
	if(q->front == q->rear)
		q->front = q->rear = NULL;
	else 
		q->front = q->front->next;
	e = t->data;
	free(t);
	return true;
}


int main(){
	Elemtype a[3] = {'a', 'b', 'c'},b[3] = {'d', 'e', 'f'}, e;
	LinkQuNode *q;
	InitQueue3(q);
	if(QueueEmpty3(q))
		cout << "当前队列空" << endl;
	else 
		cout << "当前队列不空" << endl;
	for(int i = 0; i < 3; i++){
		if(enQueue3(q, a[i]))
			cout << "进队成功" << endl;
		else
			cout << "进队失败" << endl;
	} 
	deQueue3(q, e);
	cout << e << endl;
	for(int i = 0; i < 3; i++){
		if(enQueue3(q, b[i]))
			cout << "进队成功" << endl;
		else
			cout << "进队失败" << endl;
	}
	while(!QueueEmpty3(q)){
		deQueue3(q, e);
		cout << e << " ";
	}
	cout << endl;
	DestoryQueue3(q);
    return 0;
}

