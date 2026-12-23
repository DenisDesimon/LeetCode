//#3545 Minimum Deletions for At Most K Distinct Characters - https://leetcode.com/problems/minimum-deletions-for-at-most-k-distinct-characters/
#include <iostream>
#include <cassert>
#include <algorithm>

using namespace std;

class Solution {
public:
    int minDeletion(string s, int k) {
        int count[26] = {0};
        int result = 0;
        for(auto &letter : s)
            count[letter - 'a']++;
        sort(count, count + 26);
        for(int i = 0; i < 26 - k; i++)
            result += count[i];
        return result;
    }
};

int main()
{
    Solution solution;
    string givenS = "abc";
    int givenK = 2;
    int expectedAnswer = 1;
    assert(solution.minDeletion(givenS, givenK) == expectedAnswer);

    givenS = "yyyzz";
    givenK = 1;
    expectedAnswer = 2;
    assert(solution.minDeletion(givenS, givenK) == expectedAnswer);

    return 0;
}
