#include <vector>
using namespace std;

class Solution {
private:
    bool dfs(int u, vector<vector<int>>& _map, vector<int>& visit){
        if (visit[u] == 1) return false;   // 訪問中(1) 遇到環
        if (visit[u] == 2) return true;    // 已經完全檢查過(2)
        
        visit[u] = 1;    // 訪問中
        
        // 走訪所有
        for (int v : _map[u]){
            if (!dfs(v, _map, visit)){
                return false;
            }
        }
        
        // 訪問完畢 通過
        visit[u] = 2;
        return true;
    }

public:
    bool canFinish(int numCourses, vector<vector<int>>& prerequisites){
        vector<vector<int>> _map(numCourses);
        for (vector<int>& arr : prerequisites){
            int f = arr[0];  int c = arr[1];
            _map[f].push_back(c);
        }
        
        // 0: 未訪問, 1: 訪問中, 2: 已訪問
        vector<int> visit(numCourses, 0);
        
        // 對每一節點。DFS
        for (int i = 0; i < numCourses; i++){
            if (!dfs(i, _map, visit)){
                return false; // 有環
            }
        }
        return true; // 無環
    }
};