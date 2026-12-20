# 115/11/12-第二節 LeetCode 22 - Generate Parentheses

## 本節概述

- **題目**: [LeetCode 22 - Generate Parentheses](https://leetcode.com/problems/generate-parentheses/description/)
- **考點**: DFS回溯搜尋﹑剪枝

---

## 學習心得

本次學習主要練習**剪枝 DFS 回溯搜尋**，在枚舉長度為 `2n` 的括號字串時，同步維護左括號數量 `lc` 與右括號數量 `rc`，確保任意前綴都不會出現 "右括號多於左括號" 的情況。

在解題過程中最大的收穫是釐清了兩件事: 
1. `check()` 函式在迴圈結束後若直接回傳 `true` 而非 `_stack.empty()`，會漏掉未閉合的括號。
2. 在括號生成問題中，不需要每次都用 `stack` 重算整條字串，直接用 `rc < lc` 就能做 `O(1)` 剪枝。

---

## 解題思路

1. **選定演算法**: 題目要求列出所有由 `n` 對括號組成的合法組合，屬於典型的組合枚舉問題，適合使用 DFS 回溯搜尋逐步拼接 `'('` 與 `')'`。
2. **合法性與剪枝條件**: 
    - 左括號最多只能放 `n` 個: `lc < n` 才可放 `'('`。
    - 右括號不能超過左括號: `rc < lc` 才可放 `')'`(同時也隱含 `rc < n`)。
    - 當字串長度達到 `n * 2`時，存入 `ans` 並立即 `return`。

3. **修正原程式碼的問題**: 
    - **`check()` 邏輯漏洞**: 原寫法在 `for` 迴圈後直接 `return true;`，沒有檢查 `_stack.empty()`，在一般括號檢查時可能誤判未閉合字串。
    - **終止條件缺少 `return`**: `if (nowS.length() == n * 2)` 存入答案後沒有返回。
    - **效能浪費**: 每次遞迴都呼叫 `check(temp)` 會增加額外字串複製與堆疊操作，改用計數器 `lc`﹑`rc` 判斷即可。

    4. **複雜度分析**
    - **時間複雜度**: `O(4^n / sqrt(n))`。  (合法括號組合數量約為 `4^n / (n * sqrt(n))`，每個合法字串需要 `O(n)` 的時間運算到答案陣列中，兩者相乘即為 `O(4^n / sqrt(n))`)
    - **空間複雜度**: `O(n)`

---

## 題目概述

**輸入:**
傳入一個整數 `n`(`1 <= n <= 8`)，代表括號對數。

**輸出:**
回傳一個字串陣列，包含所有可能且格式正確(有效閉合)的 `n` 對括號組合(順序不限)。

---

## 解題程式碼

[檔案連結](/Codes-Leetcode/0022-generate-parentheses.cpp)

```cpp
#include <string>
#include <vector>
using namespace std;

class Solution {
public:
    void dfs(string& nowS, int lc, int rc, int n, vector<string>& ans) {
        if (nowS.length() == static_cast<size_t>(n * 2)) {
            ans.push_back(nowS);
            return;
        }

        if (lc < n) {
            nowS.push_back('(');
            dfs(nowS, lc + 1, rc, n, ans);
            nowS.pop_back();
        }

        if (rc < lc) {
            nowS.push_back(')');
            dfs(nowS, lc, rc + 1, n, ans);
            nowS.pop_back();
        }
    }

    vector<string> generateParenthesis(int n) {
        vector<string> ans;
        string nowS;
        nowS.reserve(n * 2);
        dfs(nowS, 0, 0, n, ans);
        return ans;
    }
};
```