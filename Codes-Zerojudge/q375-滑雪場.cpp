#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n;
    cin >> n;
    long long hMin, hMax;
    cin >> hMin >> hMax;
    vector<long long> heights(n);
    for (int i = 0; i < n; i++) cin >> heights[i];

    long long totalCount = 0;
    int left = 0;
    long long lastMin = -1;
    long long lastMax = -1;

    // 雙指標 滑動視窗
    for (int right = 0; right < n; right++){
        long long now = heights[right];
        if (now < hMin || now > hMax) {
            left = right + 1;
            lastMin = -1;
            lastMax = -1;
            continue;
        }
        if (now == hMin) lastMin = right;
        if (now == hMax) lastMax = right;

        if (lastMin != -1 && lastMax != -1) {
            // 合法的起始點可以從 left 到 min(last_min, last_max)
            long long validBound = min(lastMin, lastMax);
            totalCount += (validBound - left + 1);
        }
    }
    cout << totalCount << "\n";
    return 0;
}