//#3561 Resulting String After Adjacent Removals - https://leetcode.com/problems/resulting-string-after-adjacent-removals/
#include <iostream>
#include <cassert>

using namespace std;

class Solution {
public:
    string resultingString(string s) {
        string result;
        for(int i = 0; i < (int)s.size(); i++)
        {
            if(!result.empty())
            {
                int diff = abs(result.back() - s[i]);
                if(diff == 1 || diff == 25)
                {
                    result.pop_back();
                    continue;
                }
            }
            result.push_back(s[i]);
        }
        return result;
    }
};


int main()
{
    Solution solution;
    string givenS = "abc";
    string expectedAnswer = "c";
    assert(solution.resultingString(givenS) == expectedAnswer);

    givenS = "adcb";
    expectedAnswer = "";
    assert(solution.resultingString(givenS) == expectedAnswer);

    return 0;
}
