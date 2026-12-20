#include <iostream>
#include <vector>
#include <queue>
#include <utility>
#include <cstdlib>
using namespace std;

vector<vector<int>> DIRES = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}}; // 上 下 左 右

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int N, lastY, lastX;
    cin >> N >> lastY >> lastX;
    vector<vector<int>> map(N, vector<int>(N));
    for (int i = 0; i < N; i++){
        for (int j = 0 ; j < N; j++){
            cin >> map[i][j];
        }
    }
    vector<vector<bool>> visited(N, vector<bool>(N, false));
    queue<pair<int, int>> _que;
    _que.emplace(lastY, lastX);
    visited[lastY][lastX] = true;

    int count = 1;
    while(!_que.empty()){
        pair<int, int> nowPos = _que.front();
        auto [y, x] = nowPos;
        _que.pop();
        int nowHeight = map[y][x];
        for (vector<int> dPos: DIRES){
            int dy = dPos[0];
            int dx = dPos[1];
            int ny = y + dy;
            int nx = x + dx;
            if (0 <= ny && ny < N && 0 <= nx  && nx < N){
                if (!visited[ny][nx]){
                    int newHeight = map[ny][nx];
                    int heightDiff = abs(newHeight - nowHeight);
                    if (heightDiff <= 2){
                        count++;
                        visited[ny][nx] = true;
                        _que.emplace(ny, nx);
                    }
                }
            }
        }
    }
    cout << count;
    return 0;
}