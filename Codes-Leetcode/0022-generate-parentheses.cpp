#include <stack>
#include <string>
#include <vector>
using namespace std;

class Solution {
public:
    bool check(string s){
        stack<char> _stack;
        for (char ch: s){
            if (ch == '('){
                _stack.push(ch);
            }else{  // ')' 
                if (_stack.empty()) return false;
                _stack.pop();
            }
        }
        return true;
    }

    void dfs(string nowS,int lc, int rc, int n, vector<string>& ans){
        if (nowS.length() == n*2) ans.push_back(nowS);
        string temp;
        if (lc < n){
            temp = nowS + "(";
            if (check(temp)){
                dfs(temp, lc+1, rc, n, ans);
            }
        }
        
        if (rc < n){
            temp = nowS + ")";
            if (check(temp)){
                dfs (temp, lc, rc+1, n, ans);
            }
        }
    }

    vector<string> generateParenthesis(int n) {
        vector<string> ans;
        dfs("", 0, 0, n, ans);
        return ans;
    }
};