#include <iostream>
#define N 20
using namespace std;

int a[N];
int cnt, n;

bool check(int x, int y){
    for(int i = 0; i < x; i++)
        if(a[i] == y || a[i]- i == y - x || a[i] + i == x + y)
            return false;
    return true;
}
void dfs(int row){
    if(row == n){
        cnt++;
        return;
    }
    for(int i = 0; i < n; i++){
        if(check(row, i)){
            a[row] = i;
            dfs(row + 1);
            a[row] = 0;
        }
    }
}

int main(){
    cin >> n;
    dfs(0);
    cout << cnt << endl;
    return 0;
}