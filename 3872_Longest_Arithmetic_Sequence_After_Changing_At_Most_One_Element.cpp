//#3872 Longest Arithmetic Sequence After Changing At Most One Element - https://leetcode.com/problems/longest-arithmetic-sequence-after-changing-at-most-one-element/
#include <iostream>
#include <cassert>
#include <vector>

using namespace std;

class Solution {
public:
    int longestArithmetic(vector<int>& nums) {
        int n = nums.size();
        vector<int> diff(n + 1, -1e7);
        for(int i = 1; i < n; i++)
            diff[i] = nums[i] - nums[i - 1];
        vector<int> left(n + 1, 1), right(n + 1, 1);
        int result = 0;
        for(int i = 1; i < n; i++)
        {
            if(diff[i] == diff[i - 1])
                left[i] = left[i - 1] + 1;
            result = max(result, left[i] + 1);
        }
        for(int i = n - 2; i >= 0; i--)
        {
            if(diff[i] == diff[i + 1])
                right[i] = right[i + 1] + 1;
        }
        for(int i = 1; i < n - 1; i++)
        {
            int doubleDiff = diff[i] + diff[i + 1];
            int l = doubleDiff == diff[i - 1] * 2 ? left[i - 1] : 0;
            int r = doubleDiff == diff[i + 2] * 2 ? right[i + 2] : 0;
            result = max(result, l + r + 2);
        }
        return min(result, n - 1) + 1;
    }
};

int main()
{
    Solution solution;
    vector<int> givenNums = {9, 7, 5, 10, 1};
    int expectedAnswer = 5;
    assert(solution.longestArithmetic(givenNums) == expectedAnswer);

    givenNums = {1, 2, 6, 7};
    expectedAnswer = 3;
    assert(solution.longestArithmetic(givenNums) == expectedAnswer);

    return 0;
}
