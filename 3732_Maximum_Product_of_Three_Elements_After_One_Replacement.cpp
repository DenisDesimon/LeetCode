//#3732 Maximum Product of Three Elements After One Replacement - https://leetcode.com/problems/maximum-product-of-three-elements-after-one-replacement/
#include <iostream>
#include <cassert>
#include <vector>

using namespace std;


class Solution {
public:
    long long maxProduct(vector<int>& nums) {
        int firstMax = INT_MIN;
        int secondMax = INT_MIN;
        for(auto & num : nums)
        {
            int cur = abs(num);
            if(cur > firstMax)
            {
                secondMax = firstMax;
                firstMax = cur;
            }
            else if(cur > secondMax)
                secondMax = cur;
        }
        return (long long)firstMax * secondMax * 1e5;
    }
};

int main()
{
    Solution solution;
    vector<int> givenNums = {-5, 7, 0};
    long long expectedAnswer = 3500000;
    assert(solution.maxProduct(givenNums) == expectedAnswer);

    givenNums = {-4, -2, -1, -3};
    expectedAnswer = 1200000;
    assert(solution.maxProduct(givenNums) == expectedAnswer);

    return 0;
}
