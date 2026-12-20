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
