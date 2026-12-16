//#3738 Longest Non-Decreasing Subarray After Replacing at Most One Element - https://leetcode.com/problems/longest-non-decreasing-subarray-after-replacing-at-most-one-element/
#include <iostream>
#include <cassert>
#include <vector>

using namespace std;

class Solution {
public:
    int longestSubarray(vector<int>& nums) {
        int result = 0;
        int left = 0;
        int prev = 0;
        int n = nums.size();
        while(left < n)
        {
            int right = left;
            while(right + 1 < n && nums[right] <= nums[right + 1])
                right++;
            int cur = right - left + 1;
            result = max(result, min(n, cur + 1));
            if(left > 0 && (cur == 1 || prev == 1 || nums[left - 2] <= nums[left] || nums[left - 1] <= nums[left + 1]))
            {
                result = max(result, cur + prev);
            }
            prev = cur;
            left = right + 1;
        }
        return result;
    }
};

int main()
{
    Solution solution;
    vector<int> givenNums = {1, 2, 3, 1, 2};
    int expectedAnswer = 4;
    assert(solution.longestSubarray(givenNums) == expectedAnswer);

    givenNums = {2, 2, 2, 2, 2};
    expectedAnswer = 5;
    assert(solution.longestSubarray(givenNums) == expectedAnswer);

    return 0;
}
