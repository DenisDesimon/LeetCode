//#2086 Minimum Number of Food Buckets to Feed the Hamsters - https://leetcode.com/problems/minimum-number-of-food-buckets-to-feed-the-hamsters/
#include <iostream>
#include <cassert>

using namespace std;

class Solution {
public:
    int minimumBuckets(string hamsters) {
        int result = 0;
        int n = hamsters.size();
        for(int i = 0; i < n; i++)
        {
            if(hamsters[i] != 'H')
                continue;
            if(i + 1 < n && hamsters[i + 1] != 'H')
            {
                result++;
                i += 2;
                continue;
            }
            if(i > 0 && hamsters[i - 1] != 'H')
            {
                result++;
                continue;
            }
            return -1;
        }
        return result;
    }
};

int main()
{
    Solution solution;
    string givenHamsters = "H..H";
    int expectedAnswer = 2;
    assert(solution.minimumBuckets(givenHamsters) == expectedAnswer);

    givenHamsters = "H..H";
    expectedAnswer = 2;
    assert(solution.minimumBuckets(givenHamsters) == expectedAnswer);

    return 0;
}
