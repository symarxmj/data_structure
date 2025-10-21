#include<bits/stdc++.h>
#define MaxSize 1000;
using namespace std;

int n, a[1000], f[1000];
//get the max length of subsequence:
void solve(int a[], int f[], int n){
    cin >> n;
    for(int i = 0; i < n; i++){
        cin >> a[i];
    }
    for(int i = 0; i < n; i++){
        f[i] = 1;
        for(int j = 0; j < n; j++){
            if(a[i] > a[j])
                f[i] = max(f[i], f[j] + 1);
        }
    }
    int ans = -1;
    for(int i = 0; i < n; i++){
        ans = max(ans, f[i]);
    }
    cout << ans << endl;
}

int main(){
    solve(a, f, n);
    return 0;
}