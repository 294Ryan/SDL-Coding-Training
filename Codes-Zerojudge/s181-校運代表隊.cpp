#include <iostream>
#include <vector>
using namespace std;

int n, m, r, k, t;
vector<vector<int>> datas;
int nowFound = 0;
vector<int> ans;

bool dfs(int startId, vector<int>& classCount, vector<bool>& skillUsed, vector<int>& nowGot){
    if (nowGot.size() == k){    // 選滿 k 個人
        nowFound++;
        if (nowFound == t){
            ans = nowGot;
            return true;    // 找到第t組解
        }
        return false;
    }
    
    for (int i = startId; i <= m * r; ++i){
        int cIdx = (i - 1) / r;                 // 班級編號 (0~m-1)
        int skill = datas[cIdx][(i - 1) % r];   // 專長編號
        
        if (classCount[cIdx] < 2 && !skillUsed[skill]){
            classCount[cIdx]++;
            skillUsed[skill] = true;
            nowGot.push_back(i);
            
            if (dfs(i + 1, classCount, skillUsed, nowGot)){
                return true;
            }
            
            // 回溯
            nowGot.pop_back();
            skillUsed[skill] = false;
            classCount[cIdx]--;
        }
    }
    
    return false;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    cin >> n >> m >> r >> k >> t;
    
    datas.resize(m, vector<int>(r));
    for (int i = 0; i < m; i++){
        for (int j = 0; j < r; j++){
            cin >> datas[i][j];
        }
    }
    
    vector<int> classCount(m, 0);
    vector<bool> skillUsed(n + 1, false);
    vector<int> nowGot;
    
    // 從學生編號 1 開始找
    dfs(1, classCount, skillUsed, nowGot);
    
    for (int i = 0; i < k; i++){
        cout << ans[i];
        if (i != k - 1) cout << " ";
    }
    cout << "\n";
    
    return 0;
}