#include <iostream>
#include <stack>
#include <string>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int t;
    cin >> t;

    string str;
    stack<bool> _stack; // true = (
    bool isValid;
    int count;
    for (int i = 0; i < t; i++){
        cin >> str;
        count = 0;
        _stack = stack<bool>();
        isValid = true;
        for (char& ch: str){
            if (ch == '('){
                _stack.push(true);
            }else{
                if (_stack.empty()){
                    isValid = false;
                    break;
                }
                _stack.pop();
                count++;
            }
        }
        if (!_stack.empty()) isValid = false;
        if (isValid)
            cout << count << "\n";
        else
            cout << 0 << "\n";
    }

    return 0;
}