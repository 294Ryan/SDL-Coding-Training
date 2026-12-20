# 115/10/01-第一節: ZeroJudge e447 - queue練習

## 本節概述
- **題目**: [ZeroJudge e447. queue練習](https://zerojudge.tw/ShowProblem?problemid=e447)
- **考點**: 佇列

---

## 學習心得
本次學習旨在熟悉 C++ 中常用資料結構`佇列 Queue`的基本使用，本題為基礎的觀念練習，  
透過本題熟悉 Queue 的基本操作，包括 push﹑front 與 pop。
經由這次通過練習題目，為自己對佇列 Queue 的實作掌握度更加提升。

## 解題思路
1. **選定演算法**: 由於題目之要求完全契合 Queue "先進先出 FIFO" 的精神，故含括入`<queue>`標頭檔使用佇列作為程式實作資料結構。
2. **操作邏輯**: 
   - `1` :  加入元素 `queue.push(element)`
   - `2` :  讀取最前面元素之值 `queue.front()`
   - `3` :  移出最前面元素 `queue.pop()`

3. **複雜度分析**  
   - **時間複雜度**: O(N)
   - **空間複雜度**: O(N)

---

## 題目概述
**輸入:**
  第一行整數 N (1 <= N <= 10^5)  
  接下來N行，每一行一開始有一個整數，代表要進行何種操作:   
  - 1 : 後面再讀入一個整數，將其加入佇列尾端  
  - 2 : 輸出隊伍最前端的元素，如果當前隊伍內沒有元素，輸出 -1
  - 3 : 刪除隊伍最前端的元素，如果當前隊伍內沒有元素，請無視該操作  

**輸出:**
  對於每次 k=2 操作，輸出一個整數於一行，代表當時隊伍最前端的元素，如果當時隊伍內沒有元素，則輸出 -1
  
---

## 解題程式碼
[檔案連結](/Codes-Zerojudge/e447-queue練習.cpp)
```cpp
#include <iostream>
#include <queue>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n = 0;
    cin >> n;

    int _do;
    int num;    
    queue<int> que;
    for (int i = 0; i < n; i++){
        cin >> _do;
        if (_do == 1){
            cin >> num;
            que.push(num);
        }else if (_do == 2){
            if (que.size() == 0){
                cout << "-1" << "\n";
            }else{
                cout << que.front() << "\n";
            }
        }else{
            if (que.size() != 0){
                que.pop();
            }
        }
    }

    return 0;
}
```
