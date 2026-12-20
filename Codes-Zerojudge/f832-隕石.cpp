#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);

    int n, m;
    cin >> n >> m;

    vector<int> Ws(n);
    for (int i = 0; i < n; i++) cin >> Ws[i];
    sort(Ws.begin(), Ws.end(), [](int a, int b){return a > b;} );

    vector<int> Cs(m);
    for (int i  = 0; i < m; i++) cin >> Cs[i];
    sort(Cs.begin(), Cs.end(), [](int a, int b){return a > b;} );

    long long _sum = 0;
    int wsPtr = 0;
    for (int csPtr = 0; csPtr < m; csPtr++){
        while (wsPtr < n){
            if (Cs[csPtr] >= Ws[wsPtr]){
                _sum += Ws[wsPtr];
                wsPtr++;
                break;
            }
            wsPtr++;
        }
    }

    cout << _sum;

    return 0;
}