//#3500 Minimum Cost to Divide Array Into Subarrays - https://leetcode.com/problems/minimum-cost-to-divide-array-into-subarrays/
#include <iostream>
#include <cassert>
#include <vector>

using namespace std;

class Solution {
public:
    long long minimumCost(vector<int>& nums, vector<int>& cost, int k) {
        int n = nums.size();
        vector<long long> prefixNums(n + 1), prefixCost(n + 1);
        for(int i = 1; i <= n; i++)
        {
            prefixNums[i] = prefixNums[i - 1] + nums[i - 1];
            prefixCost[i] = prefixCost[i - 1] + cost[i - 1];
        }
        vector<long long> dp(n + 1, LLONG_MAX);
        dp[0] = 0;
        for(int right = 1; right <= n; right++)
        {
            for(int left = 0; left < right; left++)
            {
                dp[right] = min(dp[right], dp[left] + prefixNums[right] * (prefixCost[right] - prefixCost[left]) +
                                (prefixCost[n] - prefixCost[left]) * k);
            }
        }
        return dp[n];
    }
};

int main()
{
    Solution solution;
    vector<int> givenNums = {3, 1, 4};
    vector<int> givenCost = {4, 6, 6};
    int givenK = 1;
    long long expectedAnswer = 110;
    assert(solution.minimumCost(givenNums, givenCost, givenK) == expectedAnswer);

    givenNums = {4, 8, 5, 1, 14, 2, 2, 12, 1};
    givenCost = {7, 2, 8, 4, 2, 2, 1, 1, 2};
    givenK = 7;
    expectedAnswer = 985;
    assert(solution.minimumCost(givenNums, givenCost, givenK) == expectedAnswer);

    return 0;
}
