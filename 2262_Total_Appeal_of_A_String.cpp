//#2262 Total Appeal of A String - https://leetcode.com/problems/total-appeal-of-a-string/
#include <iostream>
#include <cassert>
#include <vector>

using namespace std;

class Solution {
public:
    long long appealSum(string s) {
        int lastIdx[26];
        for(int i = 0; i < 26; i++)
            lastIdx[i] = -1;
        int n = s.size();
        long long result = 0;
        for(int i = 0; i < n; i++)
        {
            int letter = s[i] - 'a';
            result += (long long)(i - lastIdx[letter]) * (n - i);
            lastIdx[letter] = i;
        }
        return result;
    }
};

int main()
{
    Solution solution;
    string givenS = "abbca";
    int expectedAnswer = 28;
    assert(solution.appealSum(givenS) == expectedAnswer);

    givenS = "code";
    expectedAnswer = 20;
    assert(solution.appealSum(givenS) == expectedAnswer);

    return 0;
}
