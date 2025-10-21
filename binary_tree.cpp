#include<iostream>
#define MaxSize 10
using namespace std;
using Elemtype = char;

//sequential storage:
typedef Elemtype SqBinTree[MaxSize];

//chained storage:
typedef struct node{
    Elemtype data;
    struct node *lchild;
    struct node *rchild;
}BTNode;

typedef struct{
    BTNode *data[MaxSize];
    int top;
}SqStack;

//create the binary tree:
void CreateBTree(BTNode *&b, char *str){
    BTNode *St[MaxSize], *p;   //St[Maxsize] is the stack, p is the temporary variable
    int top = -1, k, j = 0;    //top is the Zhi_Zhen of St[MaxSize], k use to connect the tree, j is the subscript of str 
    char ch;                   //ch use to traverse str
    b = NULL;
    ch = str[j];
    while(ch != '\0'){
        switch (ch){
        case '(' :
            top++;
            St[top] = p;
            k = 1;
            break;
        case ')' :
            top--;
            break;
        case ',' :
            k = 2;
            break;
        default:
            p = (BTNode *)malloc(sizeof(BTNode));
            p->data = ch;
            p->lchild = p->rchild = NULL;
            if(b == NULL)
                b = p;
            else
                switch (k){
                case 1:
                    St[top]->lchild = p;
                    break;
                case 2 :
                    St[top]->rchild = p;
                    break;
                }
        }
        j++;
        ch = str[j];
    }
}

//destroy the binary tree:
void DestroyBTree(BTNode *&b){
    if(b != NULL){
        DestroyBTree(b->lchild);
        DestroyBTree(b->rchild);
        free(b);
    }
}

//find the member of the binary tree:
BTNode *FindNode(BTNode *b, Elemtype x){
    BTNode *p;
    if(b == NULL)
        return NULL;
    else if(b->data == x)
        return b;
    else{
        p = FindNode(b->lchild, x);
        if(p != NULL)
            return p;
        else
            return FindNode(b->rchild, x);
    }
}

//get the child of binary tree:
BTNode *lchildNode(BTNode *b){
    return b->lchild;
}
BTNode *rchildNode(BTNode *b){
    return b->rchild;
}

//get the height of binary tree:
int BTHeight(BTNode *b){
    int lchilddep, rchilddep;
    if(b == NULL)
        return 0;
    lchilddep = BTHeight(b->lchild);
    rchilddep = BTHeight(b->rchild);
    return (lchilddep > rchilddep ? lchilddep + 1 : rchilddep + 1);
}

//display the binary tree:
void DispBTree(BTNode *b){
    if(b != NULL){
        cout << b->data;
        if(b->lchild != NULL || b->rchild != NULL)
            cout << "(";
        DispBTree(b->lchild);
        if(b->rchild != NULL)
            cout << ",";
        DispBTree(b->rchild);
        cout << ")";
    }
}

void InitStack(SqStack *&s){
	s = (SqStack*)malloc(sizeof(SqStack));
	s->top = -1;
}

void DestoryStack(SqStack *&s){
	free(s);
}

bool StackEmpty(SqStack *&s){
	return (s->top == -1);
}

bool Push(SqStack *&s, BTNode *b){
	if(s->top == MaxSize-1)
		return false;
	s->top++;
	s->data[s->top] = b;
	return true;
}

bool Pop(SqStack *&s, BTNode *&b){
	if(s->top == -1)
		return false;
	b = s->data[s->top];
	s->top--;
	return true;
}

//the three ways of traverse the binary tree:
void PerOrder1(BTNode *b){
    if(b != NULL){
        cout << b->data;
        PerOrder1(b->lchild);
        PerOrder1(b->rchild);
    }
}

void InOrder1(BTNode *b){
    if(b != NULL){
        InOrder1(b->lchild);
        cout << b->data;
        InOrder1(b->rchild);
    }
}

void PostOrder1(BTNode *b){
    if(b != NULL){
        PostOrder1(b->lchild);
        PostOrder1(b->rchild);
        cout << b->data;
    }
}

void PreOrder2(BTNode *b){
    BTNode *p;
    SqStack *st;
    InitStack(st);
    if(b != NULL){
        Push(st, b);
        while(!StackEmpty(st)){
            Pop(st, p);
            cout << p->data;
            if(p->lchild != NULL)
                Push(st, p->lchild);
            if(p->rchild != NULL)
                Push(st, p->rchild);
        }
        cout << endl;
    }
    DestoryStack(st);
}

void InOrder2(BTNode *b){
    BTNode *p;
    SqStack *st;
    InitStack(st);
    p = b;
    while(!StackEmpty(st) || p != NULL){
        while(p != NULL){
            Push(st,p);
            p = p->lchild;
        }
        if(!StackEmpty(st)){
            Pop(st, p);
            cout << p->data;
            p = p->rchild;
        }
    }
    cout << endl;
    DestoryStack(st);
}

//display the all leaves of the binary tree:
void DispLeaf(BTNode *b){
    if(b != NULL){
        if(b->lchild == NULL && b->rchild == NULL)
            cout << b->data;
        DispLeaf(b->lchild);
        DispLeaf(b->rchild);
    }
}

//convert linked storage to sequential storage
void TranSqtree(BTNode *b, Elemtype a[MaxSize], int i = 1){
    if(b == NULL || i >= MaxSize)
        return;
    a[i] = b->data;
    if(b->lchild != NULL)
        TranSqtree(b->lchild, a, i*2);
    else 
        a[i*2] = '#';
    if(b->rchild != NULL)
        TranSqtree(b->rchild, a, i*2 + 1);
    else
        a[i*2 + 1] = '#';
}

//get the number of the SqBinTree's leaves
int Numleaf1(SqBinTree a, int i = 1){
    if(i <= MaxSize && a[i] != '#'){
        if((i*2 > MaxSize || a[i*2] == '#') && (i*2 + 1 > MaxSize || a[i*2 + 1] == '#'))
            return 1;
        else{
            return (Numleaf1(a, i*2) + Numleaf1(a, i*2 + 1));
        }
    }
    else 
        return 0;
}

//get the number of BTNode's node
int OneNode(BTNode *b){
    if(b == NULL)
        return 0;
    if((b->lchild == NULL && b->rchild != NULL) || (b->lchild != NULL && b->rchild == NULL))
        return (OneNode(b->lchild) + OneNode(b->rchild) + 1);
    else
        return (OneNode(b->lchild) + OneNode(b->rchild));
}

//get the minimum node of the brinytree
Elemtype MinNode(BTNode *b, Elemtype &e){
    if(b == NULL)
        return e;
    if(b->data < e)
        e = b->data;
    MinNode(b->lchild, e);
    MinNode(b->rchild, e);
    return e;
}

void PrintMinNode(BTNode *b){
    if(b == NULL)
        cout << "the brinytree is empty";
    else{
        Elemtype e = b->data;
        cout << MinNode(b, e) << endl;
    }
}

//get the number of the leaves in the k layer of the brinytree
int Numleaf2(BTNode *b, int k){
    if(b == NULL || k < 1)
        return -1;
    if(k == 1)
        if(b->lchild == NULL && b->rchild == NULL)
            return 1;
        else
            return 0;
    return (Numleaf2(b->lchild, k-1) + Numleaf2(b->rchild, k-1));
}

int main(){
    char str[] = "A(B(D,E(H(J,K(L,M(,N))))),C(F,G(,I)))"; 
    BTNode *b, *lH, *rH;
    
    //创建二叉树：
    CreateBTree(b, str);

    //输出b：
    DispBTree(b);
    cout << endl;

    //找到H的左右孩子
    lH = lchildNode(FindNode(b, 'H'));
    rH = rchildNode(FindNode(b, 'H'));
    cout << "H的左右孩子分别为：" << lH->data << " " << rH->data << endl;

    //输出b的高度
    cout << "b的高度是" << BTHeight(b) << endl;

    //释放b
    DestroyBTree(b);

    return 0;
}