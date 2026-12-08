//#3934 Smallest Unique Subarray - https://leetcode.com/problems/smallest-unique-subarray/
#include <iostream>
#include <cassert>
#include <vector>
#include <unordered_map>

using namespace std;

class Solution {
public:
    int smallestUniqueSubarray(vector<int>& nums) {
        long long MOD = 1e9 + 7;
        long long BASE = 1e8 + 7;
        int n = nums.size();

        vector<long long> hashes(n + 1);
        vector<long long> bases(n + 1);
        bases[0] = 1;
        for(int i = 0; i < n; i++)
        {
            hashes[i + 1] = (hashes[i] * BASE + nums[i]) % MOD;
            bases[i + 1] = bases[i] * BASE % MOD;
        }

        auto check = [&](int len){
            unordered_map<long long, int> count;
            for(int left = 0; left + len <= n; left++)
            {
                int right = left + len;
                long long key = (hashes[right] - hashes[left] * bases[len] % MOD + MOD) % MOD;
                count[key]++;
            }
            for(auto &[key, times] : count)
            {
                if(times == 1)
                    return true;
            }
            return false;
        };

        int left = 1, right = n;
        while(left < right)
        {
            int mid = left + (right - left) / 2;
            if(check(mid))
            {
                right = mid;
            }
            else
                left = mid + 1;
        }
        return left;
    }
};

int main()
{
    Solution solution;
    vector givenNums = {3, 3, 3};
    int expectedAnswer = 3;
    assert(solution.smallestUniqueSubarray(givenNums) == expectedAnswer);

    givenNums = {2, 1, 2, 3, 3};
    expectedAnswer = 1;
    assert(solution.smallestUniqueSubarray(givenNums) == expectedAnswer);

    return 0;
}
