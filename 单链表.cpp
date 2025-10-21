#include<bits/stdc++.h>
using namespace std;
using Elemtype = char;

//声明单链表结构
typedef struct LNode{
	Elemtype data;
	struct LNode *next;
}LinkNode;

//头插法创建单链表
void CreateListF(LinkNode *&L, Elemtype a[], int n){
	LinkNode *s;
	L = (LinkNode *)malloc(sizeof(LinkNode));
	L->next = NULL;
	for (int i = 0; i < n; i++){
		s = (LinkNode *)malloc(sizeof(LinkNode));
		s->data = a[i];
		s->next = L->next;
		L->next = s;
	}
} 

//尾插法创建单链表
void CreateListR(LinkNode *&L, Elemtype a[], int n){
	LinkNode *s, *r;
	L = (LinkNode *)malloc(sizeof(LinkNode));
	r = L;		//初始化尾部
	for (int i = 0; i < n; i++){
		s = (LinkNode *)malloc(sizeof(LinkNode));
		s->data = a[i];
		r->next = s;
		r = s;
	}
	r->next = NULL;
} 

//初始化单链表
void InitList(LinkNode *&L) {
	L = (LinkNode *)malloc(sizeof(LinkNode));
	L->next = NULL;
}

//销毁单链表
void DestoryList(LinkNode *&L){
	LinkNode *pre = L, *p = L->next;
	while(p != NULL){
		free(pre);
		pre = p;
		p = pre->next;		//p = p->next;也是一样的
	}
	free(pre);
}
 
//判断单链表是否为空
bool ListEmpty(LinkNode *&L){
	return (L->next == NULL);
}

//获取单链表长度：
int ListLength(LinkNode *&L){
	int len = 0;
	LinkNode *p = L;
	while(p->next != NULL){
		len++;
		p = p->next;
	}
	return len;
}

//输出单链表
void DispList(LinkNode *&L){
	LinkNode *p = L->next;
	while(p != NULL){
		cout << p->data << " ";
		p = p->next;
	}
	cout << endl;
}

//按序查找元素
bool GetElem(LinkNode *&L, int i, Elemtype &e) {
	int k = 0;
	LinkNode *p = L;
	if(i <= 0) return false;
	while(k < i && p != NULL){
		k++;
		p = p->next;
	}
	if(p == NULL) return false;
	else{
		e = p->data;
		return true;
	}
}

//按值查找元素
int LocateElem(LinkNode *&L, Elemtype e){
	int i = 1;
	LinkNode *p = L->next;
	while(p != NULL && p->data != e){
		p = p->next;
		i++;
	}
	if(p == NULL) return 0;
	else return i;
}

//插入元素
bool InsertList(LinkNode *&L, int i, Elemtype e){
	LinkNode *p = L, *s;
	int k = 0;
	if(i <= 0) return false;
	while(k < i-1 && p != NULL){
		k++;
		p = p->next;
	} 
	if(p == NULL) return false;
	else{
		s = (LinkNode *)malloc(sizeof(LinkNode));
		s->data = e;
		s->next = p->next;
		p->next = s;
		return true;
	}
}

//删除元素
bool ListDelete(LinkNode *&L, int i, Elemtype &e){
	LinkNode *p = L, *s;
	int k = 0;
	if(i <= 0) return false;
	while(k < i-1 && p != NULL){
		k++;
		p = p->next;
	}
	if(p == NULL) return false;
	else{
		s = p->next;
		if (s == NULL) return false;
		e = s->data;
		p->next = s->next;
		free (s);
		return true;
	}
}

int main(){
	LinkNode *h;
	InitList(h);
	char a[5] = {'a', 'b', 'c', 'd', 'e'};
	CreateListR(h, a, 5);
	DispList(h);
	int length = ListLength(h);
	cout << length << endl;
	cout << ListEmpty(h) << endl;
	Elemtype e, e2;
	if(GetElem(h, 3, e)){
		cout << e << endl;
	}
	cout << LocateElem(h, 'a') << endl;
	InsertList(h, 4, 'f');
	DispList(h);
	ListDelete(h, 3, e2);
	DispList(h);
	DestoryList(h);
    return 0;
}