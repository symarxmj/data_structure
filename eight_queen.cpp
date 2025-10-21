#include <bits/stdc++.h>
using namespace std;

void put_queen(int x, int y, vector<vector<int>>& attack) {
    static const int dx[] = {-1, 1, 0, 0, -1, -1, 1, 1};
    static const int dy[] = {0, 0, -1, 1, -1, 1, -1, 1};

    int n = attack.size();
    attack[x][y] = 1;

    for (int i = 0; i < 8; ++i) {
        int nx = x + dx[i];
        int ny = y + dy[i];
        while (nx >= 0 && nx < n && ny >= 0 && ny < n) {
            attack[nx][ny] = 1;
            nx += dx[i];
            ny += dy[i];
        }
    }
}

void backtrack(int k, int n, vector<string>& queen, vector<vector<int>>& attack, vector<vector<string>>& solve) {
    if (k == n) {
        solve.push_back(queen);
        return;
    }
    for (int i = 0; i < n; i++) {
        if (attack[k][i] == 0) {
            vector<vector<int>> tmp = attack;
            queen[k][i] = 'Q';
            put_queen(k, i, attack);
            backtrack(k + 1, n, queen, attack, solve);
            attack = tmp;
            queen[k][i] = '.';
        }
    }
}

vector<vector<string>> solveNQueens(int n) {
    vector<vector<string>> solve;
    vector<vector<int>> attack(n, vector<int>(n, 0));
    vector<string> queen(n, string(n, '.'));
    backtrack(0, n, queen, attack, solve);
    return solve;
}

int main() {
    vector<vector<string>> result = solveNQueens(8);
    cout << "8皇后问题一共有" << result.size() << "种解法" << endl;
    for (int i = 0; i < result.size(); i++) {
        cout << "第" << i + 1 << "种解法：" << endl;
        for (int j = 0; j < result[i].size(); j++) {
            cout << result[i][j] << endl;
        }
    }
    return 0;
}