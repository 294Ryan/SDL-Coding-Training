# 115/11/26-第二節 LeetCode - Sum of GCD of Formed Pairs

## 本節概述
- **題目**: [LeetCode - Sum of GCD of Formed Pairs](https://leetcode.com/problems/sum-of-gcd-of-formed-pairs/)
- **考點**: 前綴最大值、排序、雙指標

---

## 學習心得
本次練習將題目拆解為 "計算前綴最大值與當前元素的 GCD" 與 "排序後雙指標配對" 兩個階段：先用 `temp` 維護目前為止的最大值並計算 `gcd(temp, num)` 存入 `prefixGcd`，再將其由小到大排序，最後透過左右指標配對累加 GCD。

這次解題學到了在解這樣的題目的時候可以先對 `prefixGcd` **排序再做首尾配對**，能讓數量級較接近或具代表性的元素成對計算，避免暴力枚舉所有 `O(n^2)` 組合。

---

## 解題思路
1. **建立 `prefixGcd` 陣列**: 走訪 `nums` 時，以 `temp = max(temp, num)` 更新前綴最大值，並計算 `_gcd = gcd(temp, num)` 加入 `prefixGcd`。

2. **排序與雙指標累加**:
    - 將 `prefixGcd` 升冪排序（`sort`）。
    - 令 `left = 0`、`right = prefixGcd.size() - 1`，當 `left < right` 時將 `gcd(prefixGcd[left], prefixGcd[right])` 累加進 `sum`，並同步向內移動指標。

3. **複雜度分析**
    - **時間複雜度**: `O(n log n + n log V)`（建構與雙指標每次 `gcd` 約 `O(log V)`，排序為 `O(n log n)`，其中 `V` 為值域上限）
    - **空間複雜度**: `O(n)`（儲存 `prefixGcd` 陣列）

---

## 題目概述
**輸入:**
一個整數陣列 `nums`。

**輸出:**
回傳 `long long`，為依據前綴 GCD 陣列排序後配對計算之 GCD 總和。

---

## 解題程式碼

[檔案連結](/Codes-Leetcode/3867-sum-of-gcd-of-formed-pairs.cpp)

```cpp
#include <vector>
#include <algorithm>
#include <numeric>
using namespace std;

class Solution {
public:
    long long gcdSum(vector<int>& nums) {
        vector<int> prefixGcd;
        prefixGcd.reserve(nums.size());
        int temp = 1;
        int _gcd;

        for (int num: nums){
            temp = max(temp, num);
            _gcd = gcd(temp, num);
            prefixGcd.push_back(_gcd);
        }
        sort(prefixGcd.begin(), prefixGcd.end());
        int left = 0;
        int right = prefixGcd.size() - 1;
        long long sum = 0;
        while (left < right){
            sum += gcd(prefixGcd[left], prefixGcd[right]);
            left++;
            right--;
        }
        return sum;
    }
};
```