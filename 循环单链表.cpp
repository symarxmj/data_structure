#include<bits/stdc++.h>
using namespace std;
using Elemtype = char;

//sheng_ming:
typedef struct loop_LinkNode
{
    Elemtype data;
    loop_LinkNode *next;
}lLinkNode;

//create list:
void CreateListR(lLinkNode *&L, Elemtype a[], int n){
    lLinkNode *r = L, *s;
    //L = (lLinkNode*)malloc(sizeof(lLinkNode));
    L->next = L;
    for(int i = 0; i < n; i++){
        s = (lLinkNode*)malloc(sizeof(lLinkNode));
        s->data = a[i];
        r->next = s;
        s->next = L;
        r = s;
    }
}
//chu_shi_hua:
void InitList(lLinkNode*&L){
    L = (lLinkNode*)malloc(sizeof(lLinkNode));
    L->next = L;
}

//xiao_hui:
void DestoryList(lLinkNode*&L){
    if(L == NULL) return;
    lLinkNode *pre = L, *p = L->next;
    while(p != L){
        free(pre);
        pre = p;
        p = pre->next;
    }
    free(pre);
    L = NULL;
}

//empty:
bool ListEmpty(lLinkNode*&L){
    return (L->next == L);
}

//get length:
int ListLength(lLinkNode*&L){
    int k = 0;
    lLinkNode *p = L;
    while(p->next != L){
        k++;
        p = p->next;
    }
    return k;
}

//print:
void DispList(lLinkNode*&L){
    lLinkNode *p = L->next;
    while(p != L){
        cout << p->data << " ";
        p = p->next;
    }
    cout << endl;
}

//an_xu_find:
bool GetElem(lLinkNode*&L, int i, Elemtype &e){
    int k = 0;
    lLinkNode *p = L;
    if(i <= 0 || ListEmpty(L)) return false;
    while(k < i && p->next != L){
        k++;
        p = p->next;
    }
    if(p == L) return false;
    else{
        e = p->data;
        return true;
    }
}

//an_zhi_find:
int LoacteElem(lLinkNode*&L, Elemtype e){
    int i = 1;
    lLinkNode *p = L->next;
    while(p != L && p->data != e){
        p = p->next;
        i++;
    }
    if(p == L) return 0;
    else return i;
}

//cha_ru_insert:
bool InsertList(lLinkNode*&L, int i, Elemtype e){
    lLinkNode *p = L, *s;
    int k = 0;
    if(i <= 0) return false;
    while(k < i-1 && p->next != L){
        k++;
        p = p->next;
    }
    if(p->next == L && k < i-1) return false;
    else{
        s = (lLinkNode*)malloc(sizeof(lLinkNode));
        s->data = e;
        s->next = p->next;
        p->next = s;
        return true;
    }
}

//shan_chu_delete:
bool ListDelete(lLinkNode *&L, int i, Elemtype &e){
    lLinkNode *p = L, *s;
    int k = 0;
    if(i <= 0) return false;
    while(k < i-1 && p->next != L){
        k++;
        p = p->next;
    }
    if(p->next == L) return false;
    else{
        s = p->next;
        e = s->data;
        p->next = s->next;
        free(s);
        return true;
    }
}

int main(){
    lLinkNode *h;
    Elemtype a[5] = {'a','b','c','d','e'};
    Elemtype x, y;
    CreateListR(h, a, 5);
    DispList(h);
    cout << ListLength(h) << endl;
    if(ListEmpty(h)) cout << "empty" << endl;
    else cout << "not empty" << endl;
    if(GetElem(h, 3, x)) cout << x <<endl;
    else cout << "Didn't have it" << endl;
    cout << LoacteElem(h, 'a') << endl;
    if(InsertList(h, 4, 'f')) cout << "succeed insert" << endl;
    else cout << "failure insert" << endl;
    DispList(h);
    if(ListDelete(h, 3, y)) cout << "succeed delete" << endl;
    else cout << "failure delete" << endl;
    DispList(h);
    DestoryList(h);
    return 0;
}
