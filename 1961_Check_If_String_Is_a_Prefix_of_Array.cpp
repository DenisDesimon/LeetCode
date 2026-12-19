//#1961 Check If String Is a Prefix of Array - https://leetcode.com/problems/check-if-string-is-a-prefix-of-array/
#include <iostream>
#include <cassert>
#include <vector>

using namespace std;

class Solution {
public:
    bool isPrefixString(string s, vector<string>& words) {
        int i = 0, n = s.size();
        for(auto &word : words)
        {
            int j = 0, m = word.size();
            for(; j < m; j++, i++)
            {
                if(i == n || word[j] != s[i])
                    return false;
            }
            if(i == n)
                return true;
        }
        return i == n;
    }
};

int main()
{
    Solution solution;
    string givenS = "iloveleetcode";
    vector<string> givenWords = {"i", "love", "leetcode", "apples"};
    bool expectedAnswer = true;
    assert(solution.isPrefixString(givenS, givenWords) == expectedAnswer);

    givenS = "iloveleetcode";
    givenWords = {"apples", "i", "love", "leetcode", "apples"};
    expectedAnswer = false;
    assert(solution.isPrefixString(givenS, givenWords) == expectedAnswer);
    return 0;
}
