#include <iostream>
#include <cstdlib>
using namespace std;
using Elemtype = char;

typedef struct LNode {
    Elemtype data;
    struct LNode* next;
} LinkNode;

// 计算链表长度（不包括头节点）
int ListLength(LinkNode* L) {
    if (!L) return 0;
    int len = 0;
    LinkNode* p = L->next;  // 跳过头节点
    while (p != nullptr) {
        len++;
        p = p->next;
    }
    return len;
}

// 在第i个位置插入节点（位置从1开始）
bool InsertList(LinkNode* L, int i, Elemtype e) {
    if (!L || i <= 0) return false;
    
    LinkNode* p = L;
    int pos = 0;
    // 找到第i-1个节点
    while (p && pos < i - 1) {
        p = p->next;
        pos++;
    }
    
    if (!p) return false;
    
    LinkNode* newNode = new LinkNode();
    newNode->data = e;
    newNode->next = p->next;
    p->next = newNode;
    return true;
}

// 查找值为x的节点
LinkNode* FindNode(LinkNode* L, Elemtype x) {
    if (!L) return nullptr;
    LinkNode* p = L->next;  // 跳过头节点
    while (p) {
        if (p->data == x) 
            return p;
        p = p->next;
    }
    return nullptr;
}

// 在有序链表中查找值为x的节点（升序）
LinkNode* FindInOrderedList(LinkNode* L, Elemtype x) {
    if (!L) return nullptr;
    LinkNode* p = L->next;  // 跳过头节点
    while (p && p->data < x) {
        p = p->next;
    }
    return (p && p->data == x) ? p : nullptr;
}

// 反转链表（不包括头节点）
void ReverseList(LinkNode* L) {
    if (!L || !L->next) return;
    
    LinkNode* prev = nullptr;
    LinkNode* curr = L->next;
    LinkNode* next = nullptr;
    
    while (curr) {
        next = curr->next;
        curr->next = prev;
        prev = curr;
        curr = next;
    }
    L->next = prev;
}

// 获取链表中间节点的值（快慢指针法）
Elemtype GetMiddleValue(LinkNode* L) {
    if (!L || !L->next) return '\0';
    
    LinkNode* slow = L->next;
    LinkNode* fast = L->next;
    
    while (fast && fast->next) {
        slow = slow->next;
        fast = fast->next->next;
    }
    return slow->data;
}

// 在最大值节点后插入新节点
void InsertAfterMax(LinkNode* L, Elemtype x) {
    if (!L || !L->next) return;
    
    LinkNode* p = L->next;
    LinkNode* maxNode = p;
    Elemtype maxVal = p->data;
    
    // 找到最大值节点
    while (p) {
        if (p->data > maxVal) {
            maxVal = p->data;
            maxNode = p;
        }
        p = p->next;
    }
    
    // 在最大值节点后插入
    LinkNode* newNode = new LinkNode();
    newNode->data = x;
    newNode->next = maxNode->next;
    maxNode->next = newNode;
}

// 创建链表头节点
LinkNode* CreateListHead() {
    LinkNode* head = new LinkNode();
    head->next = nullptr;
    return head;
}

// 打印链表
void PrintList(LinkNode* L) {
    if (!L) return;
    LinkNode* p = L->next;
    while (p) {
        cout << p->data << " ";
        p = p->next;
    }
    cout << endl;
}

int main() {
    // 创建带头节点的链表
    LinkNode* myList = CreateListHead();
    
    // 插入数据
    InsertList(myList, 1, 'A');
    InsertList(myList, 2, 'B');
    InsertList(myList, 3, 'C');
    InsertList(myList, 4, 'D');
    
    cout << "原始链表: ";
    PrintList(myList);
    
    // 测试功能
    cout << "链表长度: " << ListLength(myList) << endl;
    cout << "中间值: " << GetMiddleValue(myList) << endl;
    
    ReverseList(myList);
    cout << "反转后: ";
    PrintList(myList);
    
    InsertAfterMax(myList, 'X');
    cout << "最大值后插入X: ";
    PrintList(myList);
    
    LinkNode* node = FindNode(myList, 'B');
    if (node) 
        cout << "找到节点B" << endl;
    
    return 0;
}