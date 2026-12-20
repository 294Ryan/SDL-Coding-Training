#include <iostream>
#include <vector>
using namespace std;

bool check(int target, vector<int>& members){
    int left = 0;
    int right = members.size() - 1;
    int mid;
    while (left <= right){
        mid = (left + right) / 2;
        if (members[mid] == target){
            return true;
        } else if (members[mid] > target){
            right =  mid - 1;
        } else {
            left = mid + 1; 
        }    
    }
    return false;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int n, q;
    cin >> n >> q;
    vector<int> members(n);
    for (int i = 0; i < n; i++){
        cin >> members[i];
    }
    
    for (int i = 0; i < q; i++){
        int target;
        cin >> target;
        if (check(target, members))
            cout << "Yes" << '\n';
        else
            cout << "No" << '\n';
    }
    return 0;
<<<<<<< HEAD
}
=======
}
>>>>>>> 7a7eace865c09a34fef08a52c03f4a1a514709c3
