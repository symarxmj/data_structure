#include<bits/stdc++.h>
#define MaxSize 10000
using namespace std;

//定义结构体student来存放学生信息： 
typedef struct Student{
	int Class;
	int ID;
	char name[10];
	bool sex;
	char location[20];
	int brith;
	bool mem;
}student;

//用单链表来存储所有学生的信息：
typedef struct LNode{
	student data;
	struct LNode *next; 
}StdLinkNode;

//销毁单链表：
void DestroyList(StdLinkNode *&st) {
    while (st != NULL) {
        StdLinkNode *temp = st;
        st = st->next;
        free(temp);
    }
}

void Print(StdLinkNode *p){
	cout << "班号：" << p->data.Class << endl;
	cout << "学号：" << p->data.ID << endl;
	cout << "姓名：" << p->data.name << endl;
	cout << "性别：" << (p->data.sex ? "男生" : "女生") << endl;
	cout << "籍贯：" << p->data.location << endl;
	cout << "出生年月：" << p->data.brith << endl;
	cout << "是否为党员：" << (p->data.mem ? "是党员" : " 不是党员") << endl;
	cout << "-------------------------------------" << endl;
}

//添加学生信息：
void Add(StdLinkNode *&st){
	student std;
	StdLinkNode *s;
	cout << "请输入班号、学号和姓名" << endl;
	cin >> std.Class >> std.ID >> std.name;
	cout << "请输入性别(0代表女生 1代表男生)、籍贯、出生年月及是否为党员(0表示不是党员 1表示是党员)" << endl; 
	cin >> std.sex >> std.location >> std.brith >> std.mem;
	s = (StdLinkNode *)malloc(sizeof(StdLinkNode));
	s->data = std;
	s->next = NULL;

	if(st == NULL){
		st = s;
	}
	else{
		StdLinkNode *pre = NULL;
		StdLinkNode *p = st;
		while(p != NULL && ((p->data.Class < std.Class) || (p->data.Class == std.Class && p->data.ID < std.ID))){
			pre = p;
			p = p->next;
		}
		if(pre == NULL){
			s->next = st;
			st = s;
		}
		else{
			s->next = p;
			pre->next = s;
		}
	}
	cout << "添加成功" << endl; 
}

//删除某班某学号的学生信息：
void Delete(StdLinkNode *&st){
	int Class, ID;
	cout << "请输入要删除的学生的班号和学号" << endl;
	cin >> Class >> ID;
	if(st == NULL){
		cout << "链表为空" << endl;
		return;
	}

	StdLinkNode *pre = NULL;
	StdLinkNode *p = st;

	while(p != NULL && ((p->data.Class < Class) || (p->data.Class == Class && p->data.ID < ID))){
		pre = p;
		p = p->next;
	}
	if(p == NULL){
		cout << "没有该学生" << endl;
	}
	else if(p->data.Class == Class && p->data.ID == ID){
		if(pre == NULL)
			st = st->next;
		else
			pre->next = p->next;
		free(p);
		cout << "删除成功" << endl;
	}
	else
		cout << "没有该学生" << endl;
}

//查找某班某学号的学生记录:
void Find(StdLinkNode *st){
	int Class, ID;
	cout << "请输入要查找的学生的班号和学号" << endl;
	cin >> Class >> ID;
	if(st == NULL){
		cout << "链表为空" << endl;
		return;
	}
	StdLinkNode *p = st, *pre = NULL;
	while(p != NULL && ((p->data.Class < Class) || (p->data.Class == Class && p->data.ID < ID))){
		pre = p;
		p = p->next;
	}
	if(p == NULL){
		cout << "没有该学生" << endl;
	}
	else if(p->data.Class == Class && p->data.ID == ID){
		Print(p);
	}
	else
		cout << "没有该学生" << endl;
}

//查找某籍贯的所有学生的记录:
void Find_location(StdLinkNode *st){
	string location;
	cout << "请输入要查找的籍贯" << endl;
	cin >> location;
	if(st == NULL){
		cout << "链表为空" << endl;
		return;
	}
	
	StdLinkNode *p = st;
	bool found = false;

	while(p != NULL){
		if(p->data.location == location){
			if(!found){
				cout << "该籍贯的所有学生的信息为：" << endl;
				found = true;
			}
			Print(p);
		}
		p = p->next;
	}
	if(!found)
		cout << "没有该籍贯的学生" << endl;
}

//查找某籍贯且年龄大于18岁的所有学生的记录:
void Find_location_age(StdLinkNode *st){
	string location;
	cout << "请输入要查找的籍贯" << endl;
	cin >> location;
	if(st == NULL){
		cout << "链表为空" << endl;
		return;
	}
	
	StdLinkNode *p = st;
	bool found = false;

	while(p != NULL){
		if(p->data.location == location && p->data.brith <= 200704){
			if(!found){
				cout << "该籍贯且年龄大于18岁的所有学生的信息为:" << endl;
				found = true;
			}
			Print(p);
		}
		p = p->next;
	}
	if(!found)
		cout << "没有该籍贯且年龄大于18岁的学生" << endl;
}

//查找所有党员的男学生的记录:
void Find_man_mem(StdLinkNode *st){
	if(st == NULL){
		cout << "链表为空" << endl;
		return;
	}
	StdLinkNode *p = st;
	bool found = false;
	while(p != NULL){
		if(p->data.sex == 1 && p->data.mem == 1){
			if(!found){
				cout << "所有党员的男学生的信息为：" << endl;
				found = true;
			}
			Print(p);
		}
		p = p->next;
	}
	if(!found)
		cout << "没有所有党员的男学生" << endl;
}

int main(){
	StdLinkNode *st = NULL;
	int n;
	do {
		cout << "请选择你要进行的操作：" << endl
			 << "1.添加学生信息" << endl
			 << "2.删除某班某学号的学生信息：" << endl
			 << "3.查找某班某学号的学生记录:" << endl
			 << "4.查找某籍贯的所有学生的记录:" << endl
			 << "5.查找某籍贯且年龄大于18岁的所有学生的记录:" << endl
			 << "6.查找所有党员的男学生的记录:" << endl
			 << "7.退出程序" << endl;
		cin >> n;
		switch(n){
			case 1:{
				Add(st);
				break;
			}
			case 2:{
				Delete(st);
				break;
			}
			case 3:{
				Find(st);
				break;
			}
			case 4:{
				Find_location(st);
				break;
			}
			case 5:{
				Find_location_age(st);
				break;
			}
			case 6:{
				Find_man_mem(st);
				break;
			}
		} 
	}while(n != 7);
	DestroyList(st);
    return 0;
}