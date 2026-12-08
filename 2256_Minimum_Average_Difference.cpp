//#2256 Minimum Average Difference - https://leetcode.com/problems/minimum-average-difference/
#include <iostream>
#include <cassert>
#include <vector>
using namespace std;

class Solution {
public:
    int minimumAverageDifference(vector<int>& nums) {
        int n = nums.size();
        long long prefix = 0;
        long long sum = 0;
        for(auto &num : nums)
            sum += num;
        long long minDiff = INT_MAX;
        int result = -1;
        for(int i = 0; i < n; i++)
        {
            prefix += nums[i];
            long long right = i == n - 1 ? 0 : (sum - prefix) / (n - i - 1);
            long long diff = abs(prefix / (i + 1) - right);
            if(minDiff > diff)
            {
                minDiff = diff;
                result = i;
            }
        }
        return result;
    }
};

int main()
{
    Solution solution;
    vector givenNums = {2, 5, 3, 9, 5, 3};
    int expectedAnswer = 3;
    assert(solution.minimumAverageDifference(givenNums) == expectedAnswer);

    givenNums = {0};
    expectedAnswer = 0;
    assert(solution.minimumAverageDifference(givenNums) == expectedAnswer);

    return 0;
}
