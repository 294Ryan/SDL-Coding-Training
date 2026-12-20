#include <iostream>
#include <vector>
using namespace std;

int _min;
vector<vector<char>> answers;

void dfs(int nowCopy, int left, int total, int nowTimes, vector<char>& dos, char lastDo){
    if (nowTimes > _min) return;
    if (left < 0) return;
    if (left == 0) {
        if (nowTimes < _min){
            _min = nowTimes;
            answers.clear();
        }
        answers.push_back(dos);
        return;
    }

    // Ctrl + C
    int screen = total - left;
    if (lastDo != 'C' && screen != nowCopy){
        int newCopy = screen;
        dos.push_back('C');
        dfs(newCopy, left, total, nowTimes + 1, dos, 'C');
        dos.pop_back();
    }

    // Ctrl + V
    dos.push_back('V');
    dfs(nowCopy, left - nowCopy, total, nowTimes + 1, dos, 'V');
    dos.pop_back();
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int n;
    while (cin >> n){
        _min = 10000;
        answers.clear();

        vector<char> dos = {'C'};
        dfs(1, n - 1, n, 1, dos, 'C');
        cout << "min : " << _min << '\n';
        cout << "way : " << answers.size() << '\n';
        for (vector<char>& ans : answers){
            cout << "Ctrl ";
            for (int i = 0; i < (int)ans.size(); i++){
                cout << ans[i];
                if (i != ans.size() - 1)
                    cout << " + ";
            }
            cout << '\n';
        }
    }
    return 0;
}
