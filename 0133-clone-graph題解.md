# 115/11/19-第一節 LeetCode 133 - Clone Graph

## 本節概述
- **題目**: [LeetCode 133 - Clone Graph](https://leetcode.com/problems/clone-graph/)
- **考點**: DFS 圖走訪﹑雜湊表記憶化﹑深拷貝

---

## 學習心得

本次學習主要練習**帶記憶化的 DFS 圖複製**，在走訪連通無向圖時，透過 `unordered_map<Node*, Node*>` 建立原節點指標到新節點指標的映射，確保每個節點只會被配置一次，同時正確還原所有相鄰邊的連接關係。

在解題過程中最大的收穫為: 
1. 為避免遇到環狀結構無窮遞迴，必須先建立 `newNode` 並寫入 `visited`，再遞迴走訪 `neighbors`。
2. 複製圖不能只複製 `val` 或直接共用 `neighbors` 指標，必須把所有鄰居都替換成對應的新節點指標，才算真正的深拷貝。

---

## 解題思路

1. **選定演算法**: 題目要求回傳一張結構與數值完全相同﹑但節點皆為全新配置的圖，決定使用 DFS 遞迴走訪搭配 `visited` 雜湊表做記憶化。

2. **走訪與去重條件**: 
    - 空圖防呆: 若 `oriNode == nullptr`，直接回傳 `nullptr`。
    - 已複製判斷: 若 `visited` 中已存在 `oriNode`，直接回傳 `visited[oriNode]`，避免重複建點與環狀無窮遞迴。
    - 建點與連線: 建立 `newNode` 並存入 `visited[oriNode] = newNode` 後，走訪 `oriNode->neighbors`，將 `creating(item)` 的回傳值推入 `newNode->neighbors`。

4. **複雜度分析**
    - **時間複雜度**: `O(V + E)`  其中 `V` 為節點數 `E` 為邊數。
    - **空間複雜度**: `O(V)`

---

## 題目概述

**輸入:**
傳入連通無向圖中某個節點的指標 `node`(範圍為 `0 <= n <= 100`，節點值唯一且對應其 1-indexed 編號)。

**輸出:**
回傳複製後圖形對應節點的指標 `Node*`，所有節點與鄰接串列皆須為獨立的新實例。

---

## 解題程式碼

[檔案連結](/Codes-Leetcode/0133-clone-graph.cpp)

```cpp
/*
// Definition for a Node.
class Node {
public:
    int val;
    vector<Node*> neighbors;
    Node() {
        val = 0;
        neighbors = vector<Node*>();
    }
    Node(int _val) {
        val = _val;
        neighbors = vector<Node*>();
    }
    Node(int _val, vector<Node*> _neighbors) {
        val = _val;
        neighbors = _neighbors;
    }
};
*/

#include <vector>
#include <unordered_map>
using namespace std;

class Solution {
private:
    // oldNode : newNode
    unordered_map<Node*, Node*> visited;

    Node* creating(Node* oriNode) {
        if (oriNode == nullptr) return nullptr;

        // 若節點已複製過，直接傳回已建好的節點指標，避免無窮遞迴
        if (visited.find(oriNode) != visited.end()) {
            return visited[oriNode];
        }

        Node* newNode = new Node(oriNode->val);
        visited[oriNode] = newNode;
        for (Node* item : oriNode->neighbors) {
            newNode->neighbors.push_back(creating(item));
        }

        return newNode;
    }

public:
    Node* cloneGraph(Node* node) {
        return creating(node);
    }
};
```