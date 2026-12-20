#include <vector>
#include <algorithm>
#include <numeric>
using namespace std;

class Solution {
public:
    long long gcdSum(vector<int>& nums) {
        vector<int> prefixGcd;
        prefixGcd.reserve(nums.size());
        int temp = 1;
        int _gcd;

        for (int num: nums){
            temp = max(temp, num);
            _gcd = gcd(temp, num);
            prefixGcd.push_back(_gcd);
        }
        sort(prefixGcd.begin(), prefixGcd.end());
        int left = 0;
        int right = prefixGcd.size() - 1;
        long long sum = 0;
        while (left < right){
            sum += gcd(prefixGcd[left], prefixGcd[right]);
            left++;
            right--;
        }
        return sum;
    }
};