//#672 Bulb Switcher II - https://leetcode.com/problems/bulb-switcher-ii/
#include <iostream>
#include <cassert>
#include <set>
#include <vector>
using namespace std;

class Solution {
public:
    int flipLights(int n, int presses) {
        set<vector<int>> statuses;
        for(int mask = 0; mask < 16; mask++)
        {
            int count = __builtin_popcount(mask);
            if(count % 2 != presses % 2 || count > presses)
                continue;
            vector<int> status;
            for(int i = 1; i <= min(n, 6); i++)
            {
                int bulb = 1;
                bulb ^= (mask & 1);
                bulb ^= (mask & 2) && i % 2 == 0;
                bulb ^= (mask & 4) && i % 2;
                bulb ^= (mask & 8) && i % 3;
                status.push_back(bulb);
            }
            statuses.insert(status);
        }
        return statuses.size();
    }
};

int main()
{
    Solution solution;
    int givenN = 2;
    int givenPresses = 1;
    int expectedAnswer = 3;
    assert(solution.flipLights(givenN, givenPresses) == expectedAnswer);

    givenN = 2;
    givenPresses = 1;
    expectedAnswer = 3;
    assert(solution.flipLights(givenN, givenPresses) == expectedAnswer);

    return 0;
}
