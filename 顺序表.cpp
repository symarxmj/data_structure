#include<iostream>
using namespace std;
using Elemtype = int;
const int MaxSize = 100;

//声明顺序表 
typedef struct {
	Elemtype data[MaxSize];							//声明ElemType类型的数组 
	int length;										//声明数组的长度 
}Sqlist;

//创建顺序表  
void Createlist(Sqlist*&L, Elemtype a[], int n){ 	//由a中的n个元素建立顺序表  
	int i = 0, k = 0; 								//k表示L中元素个数  
	L = (Sqlist *)malloc(sizeof(Sqlist)); 			//分配L的空间  
	while(i < n){ 									//将a中元素传入L中  
		L->data[k] = a[i];
		i++;
		k++;
	}
	L->length = k; 									//令L的长度为k  
}

//初始化顺序表  
void InitList(Sqlist *&L){
	L = (Sqlist *)malloc(sizeof(Sqlist));
	L->length = 0; 									//直接令长度为0即可建立一个空表 
} 

//销毁顺序表 
void DestoryList(Sqlist *&L){
	free(L);
} 

//判断表空 
bool EmptyList(Sqlist *&L){
	return (L->length == 0);
} 

//求表的长度 
int LengthList(Sqlist *&L){
	return (L->length);
} 

//输出顺序表 
void DispList(Sqlist *&L){
	for(int i = 0; i < L->length; i++)
		cout << L->data[i];
	cout << endl;
} 

//按照序号查找元素
bool GetElem(Sqlist *L, int i, Elemtype &e){
	if(i < 1 || i > L->length) 
		return false; 		//如果i<1或者i越界了就返回false  
	e = L->data[i];
	return true; 
} 

//按元素值查找 
int LocateElem(Sqlist *L, Elemtype e){
	int i = 0;
	while(L->data[i] != e) i++;
	if(i > L->length) return 0; 					//未找到返回0  
	else return i+1; 								//找到返回序号  
} 

//插入元素 
bool ListInsert(Sqlist *&L, int i, Elemtype e){
	if(i < 1 || i > L->length || L->length > MaxSize){
		return false;
	}
	i--; 											//将序号改为下标  
	for (int j = L->length; j > i; j--) 			//将i之后的元素向后移动一位  
		L->data[j] = L->data[j-1];
	L->data[i] = e;
	L->length++; 									//长度加一很关键  
	return true;
} 

//删除元素 
bool ListDelete(Sqlist *&L, int i){
	if(i < 1 || i > L->length) 
		return false;
	for (int j = i-1; j < L->length - 1; j++) 
		L->data[j] = L->data[j+1];
	L->length--;
	return true;
} 

//删除顺序表中相同元素的两种方法 
void delnode1(Sqlist *&L, Elemtype x){
	int k = 0, i = 0;
	for (i; i < L->length; i++){
		if(L->data[i] != x){
			L->data[k] = L->data[i];
			k++;
		}
	}
	L->length = k;
} 

void delnode2(Sqlist *&L, Elemtype x){
	int k = 0, i = 0;
	while(i < L->length){
		if(L->data[i] == x) k++;
		else L->data[i - k] = L->data[i];
		i++;
	}
}


int main(){
	ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    return 0;
}
