#include<bits/stdc++.h>
using namespace std;

//直接用briany_search()函数就直接是二分查找 (在蓝1.0.5有详细介绍)
	
int BinarySearch(int arr[], int target, int n){
	int lift = 0, right = n - 1;
	while(lift <= right){
		int mid = lift + (right - lift)/2;
		if(arr[mid] == target){
			return mid;
		}
		else if(arr[mid]< target){
			lift = mid + 1;
		}
		else{
			right = mid - 1;
		}
	}
	return -1;
}

int N = 1e5;

int main(){
	ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
	int n, target, arr[N];
	cout << "请输入数组长度：" << endl;
	cin >> n;
	cout << "请输入数组元素：" << endl;
	for(int i = 0; i < n; i++){
		cin >> arr[i];
	} 
	sort(arr, arr+n);
	cout << "请输入目标元素：" << endl;
	cin >> target;
	int result = BinarySearch(arr, target, n);
	if(result != -1){
		cout << "该元素的索引为：" << result << endl; 
	}
	else{
		cout << "该元素不在数组中" << endl; 
	}
    return 0;
}

