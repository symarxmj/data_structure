#include<bits/stdc++.h>
#define MaxSize 10
using namespace std;

typedef struct Node{
    int data;
    struct Node *next;
}Queue;

void InsertQueue(Queue *front[], Queue *rear[], int x){
    Queue *q = (Queue *)malloc(sizeof(Queue));
    q->data = x;
    q->next = NULL;
    if(front[x] == NULL)
        front[x] = rear[x] = q;
    else{
        rear[x]->next = q;
        rear[x] = q;
    }
}

void CreateQueue(Queue *front[], Queue *rear[]){
    int n, x;
    cout << "请输入n的值:" << endl;
    cin >> n;
    for(int i = 0; i < n; i++){
        cout << "请输入第" << i + 1 << "个元素的值:" << endl;
        cin >> x;
        if(x >= 0 && x <= 9)
            InsertQueue(front, rear, x);
    }
}

void DestroyQueue(Queue *&head){
    if(head == NULL)
        return;
    Queue *p = head, *pre = head->next;
    while(pre != NULL){
        free(p);
        p = pre;
        pre = pre->next;
    }
    free(p);
}

void DispQueue(Queue *q){
    while(q != NULL){
        cout << q->data << " ";
        q = q->next;
    }
    cout << endl;
}

Queue *Link(Queue *QH[], Queue *QT[]) {	
	Queue *head = NULL, *tail;
	int i;
	for (i = 0; i < MaxSize; i++)
		if (QH[i] != NULL) {
			if (head == NULL) {
				head = QH[i];
				tail = QT[i];
			} else {
				tail->next = QH[i];
				tail = QT[i];
			}
		}
	if(head != NULL)
        tail->next = NULL;
	return head;
}

int main(){
    Queue *head = NULL;
    Queue *front[MaxSize], *rear[MaxSize];
    for(int i = 0; i < MaxSize; i++)
        front[i] = rear[i] = NULL;
    CreateQueue(front, rear);
    head = Link(front, rear);
    DispQueue(head);
    DestroyQueue(head);
    return 0;
}