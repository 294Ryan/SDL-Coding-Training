#include <bits/stdc++.h>
using namespace std;

int N;
int A[17][17];
int dp[1 << 17][17];    // dp[mask][last] = 排入 mask 末尾 last 的最小衝突
int minCost;
vector<int> bestPath, curPath;
bool used[17];

// 用 dp 驗證 當前狀態 (mask, last, cost) 是否還有機會達到 minCost
bool canReach(int mask, int last, int cost) {
    int fullMask = (1 << N) - 1;
    int remaining = INT_MAX;
    for (int endLast = 0; endLast < N; endLast++) {
        if (dp[fullMask][endLast] != INT_MAX)
            remaining = min(remaining, dp[fullMask][endLast] - dp[mask][last] + cost);
    }
    return remaining == minCost;
}

void backtrack(int mask, int last, int cost) {
    if ((int)curPath.size() == N) {
        bestPath = curPath;
        return;
    }

    for (int next = 0; next < N; next++) {
        if (mask & (1 << next)) continue;

        int addCost = (last == -1) ? 0 : A[last][next];
        int newMask = mask | (1 << next);
        int newCost = cost + addCost;

        if (newCost > minCost) continue;   // 剪枝 已超標

        // 驗證 選 next 後還有機會湊到 minCost
        // 即 dp[newMask][next] 存在且對應的全局最優能對上
        bool valid = false;
        int fullMask = (1 << N) - 1;
        for (int endLast = 0; endLast < N; endLast++) {
            if (dp[fullMask][endLast] == INT_MAX) continue;
            if (dp[newMask][next] != INT_MAX &&
                newCost - dp[newMask][next] + dp[fullMask][endLast] == minCost) {
                valid = true;
                break;
            }
        }
        if (!valid) continue;

        curPath.push_back(next + 1);
        backtrack(newMask, next, newCost);
        if (!bestPath.empty()) return;     // 已找到字典序最小 直接返回
        curPath.pop_back();
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> N;
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            cin >> A[i][j];

    //// DP ////
    const int INF = INT_MAX / 2;
    for (int mask = 0; mask < (1 << N); mask++)
        fill(dp[mask], dp[mask] + N, INF);

    for (int i = 0; i < N; i++)
        dp[1 << i][i] = 0;

    for (int mask = 1; mask < (1 << N); mask++) {
        for (int last = 0; last < N; last++) {
            if (!(mask & (1 << last))) continue;
            if (dp[mask][last] == INF) continue;
            for (int next = 0; next < N; next++) {
                if (mask & (1 << next)) continue;
                int newMask = mask | (1 << next);
                int newCost = dp[mask][last] + A[last][next];
                if (newCost < dp[newMask][next])
                    dp[newMask][next] = newCost;
            }
        }
    }

    //// 取得最小 cost ////
    int fullMask = (1 << N) - 1;
    minCost = INF;
    for (int last = 0; last < N; last++)
        minCost = min(minCost, dp[fullMask][last]);

    //// 回溯找字典序最小路徑 ////
    backtrack(0, -1, 0);
    cout << minCost << "\n";
    for (int i = 0; i < N; i++)
        cout << bestPath[i] << " \n"[i == N - 1];

    return 0;
}