//#2060 Check if an Original String Exists Given Two Encoded Strings - https://leetcode.com/problems/check-if-an-original-string-exists-given-two-encoded-strings/
#include <iostream>
#include <cassert>
#include <vector>
#include <functional>

using namespace std;

class Solution {
public:
    bool possiblyEquals(string s1, string s2) {
        vector<vector<vector<bool>>> failed(s1.size() + 1, vector<vector<bool>>(s2.size() + 1, vector<bool>(2000)));
        auto parseNumbers = [](string &s, int i, auto &&next)
        {
            for(int num = 0; s[i] >= '0' && s[i] <= '9';)
            {
                num = num * 10 + s[i] - '0';
                if(next(++i, num))
                    return true;
            }
            return false;
        };
        function<bool(int, int, int)> solve = [&](int i, int j, int dif) -> bool{
            if(!s1[i] && !s2[j])
                return dif == 0;
            if(failed[i][j][dif + 1000])
                return false;
            failed[i][j][dif + 1000] = true;
            if(s1[i] >= '0' && s1[i] <= '9')
                return parseNumbers(s1, i, [&](int k, int num) {return solve(k, j, dif + num); });
            if(s2[j] >= '0' && s2[j] <= '9')
                return parseNumbers(s2, j, [&](int k, int num) {return solve(i, k, dif - num); });
            if(dif < 0)
                return s1[i] && solve(i + 1, j, dif + 1);
            if(dif > 0)
                return s2[j] && solve(i, j + 1, dif - 1);
            return s1[i] == s2[j] && solve(i + 1, j + 1, 0);
        };
        return solve(0, 0, 0);
    }
};

int main()
{
    Solution solution;
    string givenS1 = "internationalization";
    string givenS2 = "i18n";
    bool expectedAnswer = true;
    assert(solution.possiblyEquals(givenS1, givenS2) == expectedAnswer);

    givenS1 = "a5b";
    givenS2 = "c5b";
    expectedAnswer = false;
    assert(solution.possiblyEquals(givenS1, givenS2) == expectedAnswer);

    return 0;
}
