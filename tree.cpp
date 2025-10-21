#include<iostream>
#define MaxSize 10
#define MaxSons 3
using namespace std;
using Elemtype = int;

//parent storang structure:
typedef struct{
    Elemtype data;
    int parent;
}PTree[MaxSize];

//child chain storang structure:
typedef struct node{
    Elemtype data;
    struct node *sons[MaxSons];
}TSonNode;

//child brother chain storang structure:
typedef struct tnode{
    Elemtype data;
    struct tnode *hp;       //brother node
    struct tnode *vp;       //child node
}TSBNode;

//get the height of child chain storang structrue:
int TreeHeight1(TSonNode *t){
    TSonNode *p;
    int h, maxh = 0;
    if(t == NULL)
        return 0;
    for(int i = 0; i < MaxSons; i++){
        p = t->sons[i];
        if(p != NULL){
            h = TreeHeight1(p);
            if(maxh < h)
                maxh = h;
        }
        return (maxh + 1);
    }
}

//get the height of child brother chain storang structure:
int TreeHeight2(TSBNode *t){
    TSBNode *p;
    int h, maxh;
    if(t == 0)
        return 0;
    p = t->vp;      //p to child node
    while(p != NULL){
        h = TreeHeight2(p);
        if(maxh < h)
            maxh = h;
        p = p->hp;      //get the height of the brother tree
    }
    return (maxh + 1);
}



int main(){
    return 0;
}