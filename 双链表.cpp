#include<bits/stdc++.h>
using namespace std;
using Elemtype = char;

//声明双链表： 
typedef struct DNode{
	Elemtype data;
	struct DNode *prior;
	struct DNode *next;
}DLinkNode; 

//头插法创建双链表：
void CreateListF(DLinkNode *&L, Elemtype a[], int n){
	L = (DLinkNode *)malloc(sizeof(DLinkNode));
	DLinkNode *s;
	L->next = NULL, L->prior = NULL;
	for(int i = 0; i < n; i++){
		s = (DLinkNode *)malloc(sizeof(DLinkNode));
		s->data = a[i];
		s->next = L->next;
		if(L->next != NULL)
			L->next->prior = s;
		L->next = s;
		s->prior = L;
	}
} 

//尾插法创建双链表：
void CreateListR(DLinkNode *&L, Elemtype a[], int n){
	//L = (DLinkNode *)malloc(sizeof(DLinkNode));
	DLinkNode *s, *r = L;
	for(int i = 0; i < n; i++){
		s = (DLinkNode*)malloc(sizeof(DLinkNode));
		s->data = a[i];
		r->next = s;
		s->prior = r;
		r = s;
	} 
	r->next = NULL;
} 

//初始化双链表：
void InitList(DLinkNode *&L){
	L = (DLinkNode*)malloc(sizeof(DLinkNode));
	L->next = NULL;
	L->prior = NULL;
} 

//销毁双链表：
void DestoryList(DLinkNode *&L){
	if(L == NULL) return;
	DLinkNode *pre = L, *p = L->next;
	while(p != NULL){
		free(pre);
		pre = p;
		p = pre->next;
	}
	free(pre);
}

//判空：
bool ListEmpty(DLinkNode *&L){
	return (L->next == NULL);
} 

//求长度：
int ListLength(DLinkNode *&L){
	DLinkNode *p = L;
	int k = 0;
	while(p->next != NULL){
		k++;
		p = p->next;
	}
	return k;
} 

//输出：
void DispList(DLinkNode *&L){
	if(L == NULL || L->next == NULL){
		cout << "List is empty." << endl;
		return;
	}
	DLinkNode *p = L->next;
	while(p != NULL){
		cout << p->data <<" ";
		p = p->next;
	}
	cout << endl;
} 

//按序号查找元素：
bool GetElem(DLinkNode *&L, int n, Elemtype &e){
	int i = 0;
	DLinkNode *p = L;
	if(n <= 0 || L == NULL){
		return false;
	}
	while(i < n && p != NULL){
		i++;
		p = p->next;
	}
	if(p == NULL) return false;
	else{
		e = p->data;
		return true;
	}
} 

//按值查找：
int LoacteElem(DLinkNode *&L, Elemtype e){
	if(L == NULL || L->next == NULL) 
		return -1;
	DLinkNode *p = L->next;
	int i = 1;
	while(p != NULL){
		if(p->data == e)
			return i;
		i++;
		p = p->next;
	}
	return -1;
} 

//插入元素：
bool InsertList(DLinkNode *&L, int i, Elemtype e){
	DLinkNode *p = L, *s;
	int k = 0;
	if(i <= 0)
		return false;
	while(k < i-1 && p != NULL){
		p = p->next;
		k++;
	}
	if(p == NULL)
		return false;
	else{
		s = (DLinkNode*)malloc(sizeof(DLinkNode));
		s->data = e;
		s->next = p->next;
		if(p->next != NULL)
			p->next->prior = s;
		s->prior = p;
		p->next = s;
		return true;
	}
} 

//删除元素：
bool ListDelete (DLinkNode *&L, int i, Elemtype &e){
	DLinkNode *p = L, *s;
	int k = 0;
	if(i <= 0) return false;
	while(k < i-1 && p != NULL){
		k++;
		p = p->next;
	}
	if(p == NULL) return false;
	else{
		s = p->next;
		if(s == NULL) return false;
		e = s->data;
		p->next = s->next;
		if(s->next != NULL)
			s->next->prior = p;
		free(s);
		return true;
	}
}


int main(){
	Elemtype x, y;
	DLinkNode *h;
	InitList(h);
	char a[5] = {'a','b','c','d','e'};
	CreateListR(h, a, 5);
	DispList(h);
	cout << ListLength(h) << endl;
	cout << ListEmpty(h) << endl;
	if(GetElem(h, 5, x)){
		cout << x << endl;
	}
	cout << LoacteElem(h, 'a') << endl;
	if(InsertList(h, 4, 'f')) cout << "succeed" << endl;
	DispList(h);
	if(ListDelete(h, 3, y)) cout << "succeed" << endl;
	DispList(h);
	DestoryList(h);
	return 0;
}
