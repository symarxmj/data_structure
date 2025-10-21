#include <iostream>
#include <cstring>
#define MaxSize 50
using namespace std;
using ElemType = char;

typedef struct node{
    ElemType data;
    struct node *lchild;
    struct node *rchild;
}BTNode;

void DestroyBTree(BTNode *&b){
    if(b != NULL){
        DestroyBTree(b->lchild);
        DestroyBTree(b->rchild);
        free(b);
    }
}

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

BTNode *CreateTree(char s[], int i, int j) {
	BTNode *p;
	int k, plus = 0, posi;
	if (i == j) {
		p = (BTNode *)malloc(sizeof(BTNode));
		p->data = s[i];
		p->lchild = NULL;
		p->rchild = NULL;
		return p;
	}
	for (k = i; k <= j; k++)
		if (s[k] == '+' || s[k] == '-') {
			plus++;
			posi = k;
		}
	if (plus == 0)
		for (k = i; k <= j; k++)
			if (s[k] == '*' || s[k] == '/') {
				plus++;			
				posi = k;			
			}
	if (plus != 0) {
		p = (BTNode *)malloc(sizeof(BTNode));
		p->data = s[posi];
		p->lchild = CreateTree(s, i, posi - 1);	
		p->rchild = CreateTree(s, posi + 1, j);	
		return p;
	} else
		return NULL;
}

double Comp(BTNode *b) {	
	double v1, v2;
	if (b == NULL)
		return 0;
	if (b->lchild == NULL && b->rchild == NULL)
		return b->data - '0';
	v1 = Comp(b->lchild);
	v2 = Comp(b->rchild);
	switch (b->data) {
		case '+':
			return v1 + v2;
		case '-':
			return v1 - v2;
		case '*':
			return v1 * v2;
		case '/':
			if (v2 != 0)
				return v1 / v2;
			else
				abort();

	}
}

int main() {
	BTNode *b;
	char s[MaxSize];
	cout << "请输入算数表达式：" << endl;
    cin >> s;
	b = CreateTree(s, 0, strlen(s) - 1);
	cout << "对应二叉树:" << endl;
	DispBTree(b);
	cout << endl << "算术表达式的值是：" << Comp(b) << endl;
	DestroyBTree(b);
	return 0;
}