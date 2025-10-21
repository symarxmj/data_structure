#include <bits/stdc++.h>
#define MaxSize 100
using namespace std;
using Elemtype = char;

///顺序栈： 
typedef struct stack{
	Elemtype data[MaxSize];
	int top;
}SqStack;

void InitStack1(SqStack *&s){
	s = (SqStack*)malloc(sizeof(SqStack));
	s->top = -1;
}

void DestoryStack1(SqStack *&s){
	free(s);
}

bool StackEmpty1(SqStack *&s){
	return (s->top == -1);
}

bool Push1(SqStack *&s, Elemtype e){
	if(s->top == MaxSize-1)
		return false;
	s->top++;
	s->data[s->top] = e;
	return true;
}

bool Pop1(SqStack *&s, Elemtype &e){
	if(s->top == -1)
		return false;
	e = s->data[s->top];
	s->top--;
	return true;
}

bool GetTop1(SqStack *&s, Elemtype &e){
	if(s->top == -1)
		return false;
	e = s->data[s->top];
	return true;
}

//链栈：
typedef struct linknode{
	Elemtype data;
	struct linknode *next;
}LinkStNode;

void InitStack2(LinkStNode *&s){
	s = (LinkStNode*)malloc(sizeof(LinkStNode));
	s->next = NULL;
}

void DestoryStack2(LinkStNode *&s){
	LinkStNode *pre = s, *p = s->next;
	while(p != NULL){
		free(pre);
		pre = p;
		p = pre->next;
	}
	free(pre);
}

bool StackEmpty2(LinkStNode *&s){
	return (s->next == NULL);
}

bool Push2(LinkStNode *&s, Elemtype e){
	LinkStNode *p;
	p = (LinkStNode*)malloc(sizeof(LinkStNode));
	p->data = e;
	p->next = s->next;
	s->next = p;
	return true;
}

bool Pop2(LinkStNode *&s, Elemtype &e){
	LinkStNode *p;
	if(s->next == NULL)
		return false;
	p = s->next;
	e = p->data;
	s->next = p->next;
	free(p);
	return true;
}

bool GetTop2(LinkStNode *&s, Elemtype &e){
	if(s->next == NULL)
		return false;
	e = s->next->data;
	return true;
}

int main(){
	Elemtype a[5] = {'a', 'b', 'c', 'd', 'e'}, e;
	LinkStNode *s;
	InitStack2(s);
	if(StackEmpty2(s))
		cout << "当前栈空" << endl;
	else 
		cout << "当前栈不空" << endl;
	for(int i = 0; i < 5; i++){
		if(Push2(s, a[i]))
			cout << "入栈成功" << endl;
		else
			cout << "入栈失败" << endl;
	}
	if(StackEmpty2(s))
		cout << "当前栈空" << endl;
	while(!StackEmpty2(s)){
		Pop2(s, e);
		cout << e << " ";
	}
	cout << endl;
	if(StackEmpty2(s))
		cout << "当前栈空" << endl;
	else 
		cout << "当前栈不空" << endl;
	DestoryStack2(s);
	return 0;
}

