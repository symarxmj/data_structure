#include<bits/stdc++.h>
using namespace std;
using Elemtype = int;

typedef struct Node{
    Elemtype data;
    struct Node *next;
}QNode;

typedef struct {
    QNode *front;
    QNode *rear;
}LinkQuNode;

void InitQueue(LinkQuNode *&q){
    q = (LinkQuNode *)malloc(sizeof(LinkQuNode));
    q->front = q->rear = NULL;
}

void DestoryQueue(LinkQuNode *&q){
    QNode *pre = q->front, *p;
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

bool QueueEmpty(LinkQuNode *&q){
    return (q->rear == NULL);
}

bool enQueue(LinkQuNode *&q, Elemtype e){
    QNode *p;
    p = (QNode *)malloc(sizeof(QNode));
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

bool deQueue(LinkQuNode *&q, Elemtype &e){
    QNode *t;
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

int QueueLength(LinkQuNode *q) {
    int len = 0;
    QNode *p = q->front;
    while(p != NULL) {
        len++;
        p = p->next;
    }
    return len;
}

void CrossRiver(LinkQuNode *&Car, LinkQuNode *&Suv, int trip) {
    int cnt = 0;        //船上的总车辆数
    int carcnt = 0;     //船上的轿车数
    int a[10];          //模拟船
    
    while(cnt < 10 && (!QueueEmpty(Car) || !QueueEmpty(Suv))) {
        if(!QueueEmpty(Car)) {
            deQueue(Car, a[cnt]);
            cnt++;
            carcnt++;
            if(carcnt == 4 && !QueueEmpty(Suv) && cnt < 10) {
                deQueue(Suv, a[cnt]);
                cnt++;
                carcnt = 0;
            }
        }
        else if(!QueueEmpty(Suv)) {
            deQueue(Suv, a[cnt]);
            cnt++;
            carcnt = (carcnt + 1) % 4;      //用越野车来模拟轿车
            if(carcnt == 0 && !QueueEmpty(Suv) && cnt < 10) {
                deQueue(Suv, a[cnt]);
                cnt++;
            }
        }
    }
    
    cout << "\n第" << trip << "次渡河车辆序列: ";
    for(int i = 0; i < cnt; i++) 
        cout << (a[i] == 0 ? "轿车" : "越野车") << " ";
    cout << "\n剩余车辆:";
    cout << " 轿车: " << QueueLength(Car);
    cout << " | 越野车: " << QueueLength(Suv);
}

int main(){
    LinkQuNode *Car, *Suv;
    InitQueue(Car);
    InitQueue(Suv);
    
    cout << "请输入要过江的车辆类型(以0代表轿车,1代表越野车): ";
    string list;
    cin >> list;

    for(char c : list){
        if(c == '0')
            enQueue(Car, 0);
        else if(c == '1')   
            enQueue(Suv, 1);
    }

    int trip = 1;
    while(!QueueEmpty(Car) || !QueueEmpty(Suv)) {
        CrossRiver(Car, Suv, trip);
        trip++;
    }
    
    DestoryQueue(Car);
    DestoryQueue(Suv);
    return 0;
}