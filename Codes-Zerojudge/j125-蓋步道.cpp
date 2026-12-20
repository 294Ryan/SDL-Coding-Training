#include <iostream>
#include <vector>
#include <queue>
#include <utility>
#include <cstdlib>
using namespace std;

int n;
int DIRES[4][2] = {{0, 1}, {1, 0}, {0, -1}, {-1, 0}};

pair<int, int> bfs(int height, vector<vector<int>>& dists, vector<vector<int>>& map){
    queue<pair<int, int>> que;
    que.emplace(0, 0);
    while (!que.empty()){
        auto[y, x] = que.front();
        que.pop();
        if (y == n-1 && x == n-1) break;
        for (auto [dy, dx]: DIRES){
            int ny = y + dy;
            int nx = x + dx;
            if (0 <= ny && ny < n && 0 <= nx && nx < n){
                if (dists[ny][nx] == -1){
                    if (abs(map[y][x] - map[ny][nx]) <= height){
                        dists[ny][nx] = dists[y][x] + 1;
                        que.emplace(ny, nx);
                    }
                }
            }
        }
    }
    return {height, dists[n-1][n-1]};
}


int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);

    cin >> n;
    vector<vector<int>> map(n, vector<int>(n));
    for (int i = 0; i < n; i++){
        for (int j = 0; j < n; j++){
            cin >> map[i][j];
        }
    }
    
    int bestH = 1000000 - 1;
    int bestCnt = n * n;
    int left = 0;
    int right = 1000000 - 1;
    while (left <= right){
        int mid = left + (right - left) / 2;
        vector<vector<int>> dists(n, vector<int>(n, -1));
        dists[0][0] = 0;
        auto[h, c] = bfs(mid, dists, map);
        if (c != -1){
            right = mid - 1;
            if (h < bestH){
                bestCnt = c;
                bestH = h;
            }
        }else{
            left = mid + 1;
        }
    }
    
    cout << bestH << '\n' << bestCnt << '\n';
    return 0;
}