#include <vector>
using namespace std;

class Solution {
void dfs(int u, vector<int>& temp, vector<vector<int>>& result,  vector<vector<int>>& alls){
    for (int v: alls[u]){
        temp.push_back(v);
        if (v == alls.size()-1){
            result.push_back(temp);
            temp.pop_back();
            continue;
        }        
        dfs(v, temp, result, alls);
        temp.pop_back();
    }
    return;
}

public:
    vector<vector<int>> allPathsSourceTarget(vector<vector<int>>& graph) {
        vector<vector<int>> result;
        vector<int> temp = {0};
        dfs(0, temp, result, graph);
        return result;
    }
};