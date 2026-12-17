//#2295 Replace Elements in an Array - https://leetcode.com/problems/replace-elements-in-an-array/
#include <iostream>
#include <cassert>
#include <vector>
#include <unordered_map>

using namespace std;

class Solution {
public:
    vector<int> arrayChange(vector<int>& nums, vector<vector<int>>& operations) {
        unordered_map<int, int> numPos;
        int n = nums.size();
        for(int i = 0; i < n; i++)
            numPos[nums[i]] = i;
        for(auto &operation : operations)
        {
            int idx = numPos[operation[0]];
            numPos.erase(operation[0]);
            numPos[operation[1]] = idx;
            nums[idx] = operation[1];
        }
        return nums;
    }
};

int main()
{
    Solution solution;
    vector<int> givenNums = {1, 2, 4, 6};
    vector<vector<int>> givenOperations = {{1, 3}, {4, 7}, {6, 1}};
    vector<int> expectedAnswer = {3, 2, 7, 1};
    assert(solution.arrayChange(givenNums, givenOperations) == expectedAnswer);

    givenNums = {1, 2};
    givenOperations = {{1, 3}, {2, 1}, {3, 2}};
    expectedAnswer = {2, 1};
    assert(solution.arrayChange(givenNums, givenOperations) == expectedAnswer);

    return 0;
}
