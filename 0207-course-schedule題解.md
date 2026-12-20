# 115/11/19-第二節 LeetCode 207 - Course Schedule

## 本節概述
- **題目**: [LeetCode 207 - Course Schedule](https://leetcode.com/problems/course-schedule/)
- **考點**: 有向圖環偵測﹑DFS 走訪﹑三色標記法

---

## 學習心得

本次學習到了如何以**三色標記法**進行有向圖環偵測，在判斷課程是否能全部修完時，透過 `visit` 陣列區分 `未訪問(0)` ﹑ `訪問中(1)` 與 `已完全檢查(2)`，避免在有向圖中重複走訪已確認安全的節點，同時抓出修課依賴中的循環。

在解題過程中最大的收穫為: 
1. 有向圖的環偵測不能只用布林 `visited`，必須區分 "目前遞迴路徑上的節點(1)" 與 "已確認無環的節點(2)"，否則會導致誤判。
2. 建圖時需對齊先修方向: 本題程式碼將 `arr[0]` 指向 `arr[1]`(課程依賴先修)，只要任一子樹遇到 `visit[v] == 1`，即可立刻判定無法修完所有課程。

---

## 解題思路

1. **選定演算法**: 題目等價於判斷課程先修依賴組成的有向圖是否存在環(DAG 判定)，決定使用三色 DFS 走訪搭配鄰接串列 `_map`。
2. **走訪與去重條件**: 
    - 環路判斷: 若 `visit[u] == 1`，代表回到目前遞迴堆疊中的節點，存在環，回傳 `false`。
    - 剪枝快取: 若 `visit[u] == 2`，代表該節點及其所有可達子孫皆已確認無環，直接回傳 `true`。
    - 標記與遞迴: 將 `visit[u]` 設為 `1` 後走訪 `_map[u]` 的每個鄰居 `v`; 若任一遞迴回傳 `false` 則提早結束，全部通過後再將 `visit[u]` 設為 `2`。


3. **複雜度分析**
    - **時間複雜度**: `O(V + E)`，其中 `V` 為課程數(`numCourses`)，`E` 為先修條件數(`prerequisites.size()`)
    - **空間複雜度**: `O(V + E)`


---

## 題目概述

**輸入:**
課程總數 `numCourses` 與先修條件陣列 `prerequisites`(每個元素 `[a, b]` 表示修課程 `a` 前必須先修完 `b`)。

**輸出:**
回傳布林值 `bool`: 若不存在循環依賴﹑可完成所有課程則回傳 `true`，否則回傳 `false`。

---

## 解題程式碼

[檔案連結](/Codes-Leetcode/0207-course-schedule.cpp)

```cpp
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
```