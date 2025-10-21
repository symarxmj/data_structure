#include<bits/stdc++.h>
using namespace std;
using Elemtype = char;

//声明循环双链表：  
typedef struct lDNode{
	Elemtype data;
	struct lDNode *prior;
	struct lDNode *next;
}lDLinkNode; 

//头插法创建循环双链表：
void CreateListF(lDLinkNode *&L, Elemtype a[], int n){
	L = (lDLinkNode *)malloc(sizeof(lDLinkNode));
	lDLinkNode *s;
	L->next = L, L->prior = L;
	for(int i = 0; i < n; i++){
		s = (lDLinkNode *)malloc(sizeof(lDLinkNode));
		s->data = a[i];
		s->next = L->next;
		if(L->next != L)
			L->next->prior = s;
		L->next = s;
		L->prior = s;
		s->prior = L;
	}
} 

//尾插法创建循环双链表：
void CreateListR(lDLinkNode *&L, Elemtype a[], int n){
	//L = (lDLinkNode *)malloc(sizeof(lDLinkNode));
	lDLinkNode *s, *r = L;
	for(int i = 0; i < n; i++){
		s = (lDLinkNode*)malloc(sizeof(lDLinkNode));
		s->data = a[i];
		r->next = s;
		s->prior = r;
		r = s;
	} 
	r->next = L;
	L->prior = r;
} 

//初始化：
void InitList(lDLinkNode *&L){
	L = (lDLinkNode*)malloc(sizeof(lDLinkNode));
	L->next = L;
	L->prior = L;
} 

//销毁循环双链表： 
void DestoryList(lDLinkNode *&L){
	lDLinkNode *pre = L, *p = L->next;
	while(p != L){
		free(pre);
		pre = p;
		p = pre->next;
	}
	free(pre);
}

//判空：
bool ListEmpty(lDLinkNode *&L){
	return (L->next == L);
} 

//求长度：
int ListLength(lDLinkNode *&L){
	lDLinkNode *p = L;
	int k = 0;
	while(p->next != L){
		k++;
		p = p->next;
	}
	return k;
} 

//输出：
void DispList(lDLinkNode *&L){
	if(L->next == L){
		cout << "List is empty." << endl;
		return;
	}
	lDLinkNode *p = L->next;
	while(p != L){
		cout << p->data <<" ";
		p = p->next;
	}
	cout << endl;
} 

//按序号查找元素：
bool GetElem(lDLinkNode *&L, int n, Elemtype &e){
	int i = 0;
	lDLinkNode *p = L;
	if(n <= 0){
		return false;
	}
	while(i < n && p->next != L){
		i++;
		p = p->next;
	}
	if(p == L) return false;
	else{
		e = p->data;
		return true;
	}
} 

//按值查找：
int LoacteElem(lDLinkNode *&L, Elemtype e){
	if(L->next == L) 
		return -1;
	lDLinkNode *p = L->next;
	int i = 1;
	while(p != L){
		if(p->data == e)
			return i;
		i++;
		p = p->next;
	}
	return -1;
} 

//插入元素：
bool InsertList(lDLinkNode *&L, int i, Elemtype e){
	lDLinkNode *p = L, *s;
	int k = 0;
	if(i <= 0)
		return false;
	while(k < i-1 && p != L){
		p = p->next;
		k++;
	}
	if(p == L)
		return false;
	s = (lDLinkNode*)malloc(sizeof(lDLinkNode));
	s->data = e;
	s->next = p->next;
	if(p->next != L)
		p->next->prior = s;
	s->prior = p;
	p->next = s;
	return true;
} 

//删除元素：
bool ListDelete (lDLinkNode *&L, int i, Elemtype &e){
	lDLinkNode *p = L, *s;
	int k = 0;
	if(i <= 0) return false;
	while(k < i-1 && p->next != L){
		k++;
		p = p->next;
	}
	if(p->next == L) return false;
	else{
		s = p->next;
		if(s == L) return false;
		e = s->data;
		p->next = s->next;
		if(s->next != L)
			s->next->prior = p;
		free(s);
		return true;
	}
}


int main(){
	Elemtype x, y;
	lDLinkNode *h;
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