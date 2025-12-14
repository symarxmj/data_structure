#include <bits/stdc++.h>
using namespace std;

int main(){
    int n, k;
    cin >> n >> k;
    vector<int> color(n), ans;
    for(int i = 0; i < n; ++i){
        cin >> color[i];
    }
    int maxlen = 0;
    for(int i = 0; i < n; ++i){
        if(color[i] == 1){
            ans.push_back(color[i]);
        }
        else{
            int an = ans.size();
            maxlen = max(maxlen, an);
            ans.erase(ans.begin(), ans.end());
        }
    }
    cout << maxlen;
    return 0;
}