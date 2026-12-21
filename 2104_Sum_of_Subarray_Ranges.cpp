//#2104 Sum of Subarray Ranges - https://leetcode.com/problems/sum-of-subarray-ranges/
#include <iostream>
#include <cassert>
#include <vector>
#include <stack>

using namespace std;

class Solution {
public:
    long long subArrayRanges(vector<int>& nums) {
        long long result = 0;
        int n = nums.size();
        stack<int> indices;
        for(int right = 0; right <= n; right++)
        {
            while(!indices.empty() && (right == n || nums[indices.top()] >= nums[right]))
            {
                int mid = indices.top();
                indices.pop();
                int left = indices.empty() ? - 1 : indices.top();
                result -= (long long)nums[mid] * (right - mid) * (mid - left);
            }
            indices.push(right);
        }
        indices.pop();
        for(int right = 0; right <= n; right++)
        {
            while(!indices.empty() && (right == n || nums[indices.top()] <= nums[right]))
            {
                int mid = indices.top();
                indices.pop();
                int left = indices.empty() ? -1 : indices.top();
                result += (long long)nums[mid] * (right - mid) * (mid - left);
            }
            indices.push(right);
        }
        return result;
    }
};

int main()
{
    Solution solution;
    vector<int> givenNums = {1, 2, 3};
    int expectedAnswer = 4;
    assert(solution.subArrayRanges(givenNums) == expectedAnswer);

    givenNums = {4, -2, -3, 4, 1};
    expectedAnswer = 59;
    assert(solution.subArrayRanges(givenNums) == expectedAnswer);

    return 0;
}
