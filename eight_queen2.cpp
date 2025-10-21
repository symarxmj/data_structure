#include<iostream>
#include<vector>
#define N 20
using namespace std;

int a[N], n, cnt;

bool check(int row, int col){
	for(int i = 0; i < row; i++)
		if(a[i] == col || a[i] + i == row + col || a[i] - i == col - row)
			return false;
	return true;
}

void PutQueen(int row, vector<vector<char>> &q){
	if(row == n){
		cnt++;
		cout << "The " << cnt << " way of placement is:" << endl;
		for(int i = 0; i < n; i++){
			for(int j = 0; j < n; j++){
				cout << q[i][j];
			}
			cout << endl;
		}
		cout << endl;
		return;
	}
	for(int i = 0; i < n; i++){
		if(check(row, i)){
			a[row] = i;
			q[row][i] = 'Q';
			PutQueen(row + 1, q);
			q[row][i] = '.';
		}
	}
}

int main(){
	cout << "Please input the number of queens:" << endl;
	cin >> n;
	vector<vector<char>> q(n, vector<char>(n, '.'));
	PutQueen(0, q);
	cout << "The total solutions:" << cnt << endl;
    return 0;
}