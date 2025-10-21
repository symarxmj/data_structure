#include<bits/stdc++.h>
using namespace std;
using Elemtype = char;
#define MaxSize 20

		//顺序栈： 
//声明栈 
typedef struct{
	Elemtype data[MaxSize];
	int top;
}SqStack;

//初始化
void InitStack(SqStack *&s){
	s = (SqStack *)malloc(sizeof(SqStack));
	s->top = -1;
} 

//销毁 
void DestoryStack(SqStack *&s){
	free(s);
} 

//判空 
bool StackEmpty(SqStack *s){
	return (s->top == -1);
} 

//进栈 
bool Push(SqStack *&s, Elemtype e){
	if(s->top == MaxSize - 1) return false;
	s->top++;
	s->data[s->top] = e;
	return true;
} 

//出栈 
bool Pop(SqStack *&s, Elemtype &e){
	if(s->top = -1) return false;
	e = s->data[s->top];
	s->top--;
	return true;
} 

//取栈顶 
bool GetTop(SqStack *&s, Elemtype &e){
	if(s->top = -1) return false;
	e = s->data[s->top];
	return true;
} 

			//链栈：
//声明栈  
typedef struct linknode{
	Elemtype data;
	struct linknode *next;
}LinkStNode;

//初始化 
void InitStack(LinkStNode *&s){
	s = (LinkStNode *)malloc(sizeof(LinkStNode));
	s->next = NULL;
}

//销毁 
void DestoryStack(LinkStNode *&s){
	LinkStNode *pre = s, *p = s->next;
	while(p != NULL){
		free(pre);
		pre = p;
		p = pre->next;
	}
	free(p);
}

//判空 

//进栈 

//出栈 

//取栈顶  

int main(){
    return 0;
}
