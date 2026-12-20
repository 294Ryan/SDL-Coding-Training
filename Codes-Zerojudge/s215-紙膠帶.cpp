#include <iostream>
#include <vector>
#include <string>
#include <unordered_map>
#include <algorithm>
using namespace std;

int _max = 0;

void minus1(unordered_map<char, int>& windows, char key){
    if (windows[key] > 1){
        windows[key]--;
    }else{
        windows.erase(key);
    }
}

int calculate(const unordered_map<char, int>& windows, const vector<int>& limits){
    if (windows.size() != 3) return 0;
    
    int overLimitCount = 0;
    int overLimitValue = 0;
    int maxNow = 0;
    
    for (auto& [k, v] : windows){
        maxNow = max(maxNow, v);
        if (v > limits[k - 'a']){
            overLimitCount++;
            overLimitValue = v;
        }
    }
    if (overLimitCount > 1) return 0;
    if (overLimitCount == 1) return overLimitValue;
    return maxNow;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n;
    cin >> n;
    vector<int> limits(26);
    for (int i = 0; i < 26; i++) cin >> limits[i];
    string tape;
    cin >> tape;

    unordered_map<char, int> windows;
    int left = 0;
    for (int right = 0; right < n; right++){
        windows[tape[right]]++;
        // 種類超過3種 移動left直到<=3
        while (windows.size() > 3){
            minus1(windows, tape[left]);
            left++;
        }

        // 種類==3種時 縮小left檢查所有子區間
        if (windows.size() == 3){
            unordered_map<char, int> temp_win = windows;
            int temp_left = left;
            
            while (temp_win.size() == 3){
                int score = calculate(temp_win, limits);
                if (score > _max) _max = score;
                minus1(temp_win, tape[temp_left]);
                temp_left++;
            }
        }
    }
    cout << _max << "\n";
    return 0;
}