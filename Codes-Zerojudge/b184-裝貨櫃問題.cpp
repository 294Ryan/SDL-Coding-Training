#include <iostream>
#include<algorithm>
using namespace std;

const int CAPACITY = 100;

int main(){
    int N;
    while (cin >> N){
        //// initialize ////
        int** goods = new int*[N];
        for (int i = 0; i < N; i++){
            goods[i] = new int[2];
            cin >> goods[i][0] >> goods[i][1];
        }

        int** dp = new int*[N + 1];
        for (int i = 0; i <= N; i++){
            dp[i] = new int[CAPACITY + 1];
            for (int j = 0; j <= CAPACITY; j++){
                dp[i][j] = 0;    // 初始化為0
            }
        }

        //// main ////
        for (int item = 1; item < N + 1; item++){
            int v = goods[item - 1][0];
            int c = goods[item - 1][1];

            for (int i = 0; i <= CAPACITY; i++){
                if (v <= i){
                    // 放得下 留下價值高的組合
                    dp[item][i] = max<int>(dp[item - 1][i], c + dp[item - 1][i - v]);
                }else{
                    // 放不下 繼承上一個
                    dp[item][i] = dp[item - 1][i];
                }
            }
        }

        cout << dp[N][CAPACITY] << endl;

        //// release ////
        for (int i = 0; i < N; i++){
            delete[] goods[i];
        }
        delete[] goods;

        for (int i = 0; i <= N; i++){
            delete[] dp[i];
        }
        delete[] dp;
    }

    return 0;
}