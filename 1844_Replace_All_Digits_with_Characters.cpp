//#1844 Replace All Digits with Characters - https://leetcode.com/problems/replace-all-digits-with-characters/
#include <iostream>
#include <cassert>

using namespace std;

class Solution {
public:
    string replaceDigits(string s) {
        for(int i = 1; i < (int)s.size(); i += 2)
        {
            s[i] = s[i - 1] + (s[i] - '0');
        }
        return s;
    }
};

int main()
{
    Solution solution;
    string givenS = "a1c1e1";
    string expectedAnswer = "abcdef";
    assert(solution.replaceDigits(givenS) == expectedAnswer);

    givenS = "a1b2c3d4e";
    expectedAnswer = "abbdcfdhe";
    assert(solution.replaceDigits(givenS) == expectedAnswer);

    return 0;
}
