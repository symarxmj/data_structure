#include<bits/stdc++.h>
using namespace std;

void Swap(int &a, int &b){ //这里一定有&  
	int temp = a;
	a = b;
	b = temp;
}

void Sort(vector<int> &v){ //这里一定有&
	int n = v.size();
	for (int i = 0; i < n - 1; i++){
		int min = i;
		for(int j = i + 1; j < n; j++){
			if(v[min] > v[j]){
				min = j;
			}
		}
		if(min != i){
			Swap(v[i], v[min]);
		}
	}
}

int main(){
	ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
	vector<int> v;
	int N; cin >> N;
	v.resize(N);
	for(int i = 0; i < N; i++){
		cin >> v[i];
	} 
	Sort(v);//直接用sort(v.begin(), v.end());也行 
	for(int i = 0; i < N; i++){
		cout << v[i] << " ";
	}
    return 0;
}

