# 115/11/26-第一節 LeetCode 797 - All Paths From Source to Target

## 本節概述
- **題目**: [LeetCode 797 - All Paths From Source to Target](https://leetcode.com/problems/all-paths-from-source-to-target/)
- **考點**: 有向無環圖(DAG)﹑DFS 回溯﹑路徑列舉

---

## 學習心得

本次練習了在有向無環圖(DAG)中列舉從起點 `0` 到終點 `n - 1` 的所有路徑，以**DFS回溯**進行解題: 在進入相鄰節點前將其推入 `temp`，到達終點時將完整路徑存入 `result`，離開分支前再 `pop_back()` 還原狀態。  
這次解題最大的收穫為**列舉所有路徑不能用 `visited` 永久封鎖節點**，因為不同路徑可能共用中間節點，必須靠回溯還原 `temp`，才能在分支結束後嘗試其他路線。

---

## 解題思路
1. **選定演算法**: 題目要求輸出所有可行路徑而非單純判定存在性，因此使用 DFS 窮舉搭配陣列 `temp` 維護當前路徑。
2. **走訪與回溯條件**: 
    - 推入候選節點: 對當前節點 `u` 的每個鄰居 `v`，先執行 `temp.push_back(v)`。
    - 抵達終點處理: 若 `v == alls.size() - 1`，將 `temp` 複製進 `result`，執行 `temp.pop_back()` 後以 `continue` 結束該分支。
    - 繼續探索與還原: 否則遞迴呼叫 `dfs(v, temp, result, alls)`，返回後執行 `temp.pop_back()` 還原路徑。
3. **複雜度分析**
    - **時間複雜度**: `O(2^V * V)`  (最壞情況下路徑數量呈指數成長，每條路徑最多包含 V 個節點)
    - **空間複雜度**: `O(P * V)`  (DFS 遞迴與當前路徑額外使用 `O(V)` 空間，其中 P 為合法路徑數量)

---

## 題目概述

**輸入:**
一個有向無環圖(DAG)的鄰接串列 `graph`(長度為 `n`，`graph[i]` 包含從節點 `i` 可直接前往的所有節點)。

**輸出:**
回傳二維陣列 `vector<vector<int>>`，包含從節點 `0` 到節點 `n - 1` 的所有可能路徑(順序不限)。

---

## 解題程式碼

[檔案連結](/Codes-Leetcode/0797-all-paths-from-source-to-target.cpp)

```cpp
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
```