#include <iostream>
using namespace std;
using Elemtype = char;

// 定义循环链表节点结构
typedef struct loop_LinkNode {
    Elemtype data;
    loop_LinkNode* next;
} lLinkNode;

// 创建链表
void CreateListR(lLinkNode*& L, Elemtype a[], int n) {
    lLinkNode* r = L, *s;
    L = new lLinkNode(); // 使用new替代malloc
    L->next = L;
    for (int i = 0; i < n; i++) {
        s = new lLinkNode(); // 使用new替代malloc
        s->data = a[i];
        r->next = s;
        s->next = L;
        r = s;
    }
}

// 初始化链表
void InitList(lLinkNode*& L) {
    L = new lLinkNode(); // 使用new替代malloc
    L->next = L;
}

// 销毁链表
void DestoryList(lLinkNode*& L) {
    if (L == nullptr) return;
    lLinkNode* pre = L, *p = L->next;
    while (p != L) {
        delete pre; // 使用delete替代free
        pre = p;
        p = pre->next;
    }
    delete pre; // 使用delete替代free
    L = nullptr;
}

// 判断链表是否为空
bool ListEmpty(lLinkNode*& L) {
    return (L->next == L);
}

// 获取链表长度
int ListLength(lLinkNode*& L) {
    int k = 0;
    lLinkNode* p = L;
    while (p->next != L) {
        k++;
        p = p->next;
    }
    return k;
}

// 打印链表
void DispList(lLinkNode*& L) {
    lLinkNode* p = L->next;
    while (p != L) {
        cout << p->data << " ";
        p = p->next;
    }
    cout << endl;
}

// 按序查找
bool GetElem(lLinkNode*& L, int i, Elemtype& e) {
    int k = 0;
    lLinkNode* p = L;
    if (i <= 0 || ListEmpty(L)) return false;
    while (k < i && p->next != L) {
        k++;
        p = p->next;
    }
    if (p == L) return false;
    else {
        e = p->data;
        return true;
    }
}

// 按值查找
int LoacteElem(lLinkNode*& L, Elemtype e) {
    int i = 1;
    lLinkNode* p = L->next;
    while (p != L && p->data != e) {
        p = p->next;
        i++;
    }
    if (p == L) return 0;
    else return i;
}

// 插入元素
bool InsertList(lLinkNode*& L, int i, Elemtype e) { // 修复：为参数添加名称
    lLinkNode* p = L, *s;
    int k = 0;
    if (i <= 0) return false;
    while (k < i - 1 && p->next != L) {
        k++;
        p = p->next;
    }
    if (p->next == L && k < i - 1) return false;
    else {
        s = new lLinkNode(); // 使用new替代malloc
        s->data = e;
        s->next = p->next;
        p->next = s;
        return true;
    }
}

// 删除元素
bool ListDelete(lLinkNode*& L, int i, Elemtype& e) {
    lLinkNode* p = L, *s;
    int k = 0;
    if (i <= 0) return false;
    while (k < i - 1 && p->next != L) {
        k++;
        p = p->next;
    }
    if (p->next == L) return false;
    else {
        s = p->next;
        e = s->data;
        p->next = s->next;
        delete s; // 使用delete替代free
        return true;
    }
}

int main() {
    lLinkNode* h;
    Elemtype a[5] = {'a', 'b', 'c', 'd', 'e'};
    Elemtype x, y;
    CreateListR(h, a, 5);
    DispList(h);
    cout << ListLength(h) << endl;
    if (ListEmpty(h)) cout << "表空" << endl;
    else cout << "表不空" << endl;
    if (GetElem(h, 3, x)) cout << x << endl;
    else cout << "没有第三个元素" << endl;
    cout << LoacteElem(h, 'a') << endl;
    if (InsertList(h, 4, 'f')) cout << "插入成功" << endl;
    else cout << "插入失败" << endl;
    DispList(h);
    if (ListDelete(h, 3, y)) cout << "删除成功" << endl;
    else cout << "删除失败" << endl;
    DispList(h);
    DestoryList(h);
    return 0;
}