//#2301 Match Substring After Replacement - https://leetcode.com/problems/match-substring-after-replacement/
#include <iostream>
#include <cassert>
#include <vector>
using namespace std;

class Solution {
public:
    bool matchReplacement(string s, string sub, vector<vector<char>>& mappings) {
        int n = sub.size();
        bool possibleOptions[75][75] = {false};
        for(auto &mapping : mappings)
        {
            possibleOptions[mapping[0] - '0'][mapping[1] - '0'] = true;
        }
        for(int i = 0; i + n <= (int)s.size(); i++)
        {
            int j = i;
            for(; j - i < n; j++)
            {
                if(sub[j - i] != s[j] && !possibleOptions[sub[j - i] - '0'][s[j] - '0'])
                    break;
            }
            if(j - i == n)
                return true;
        }
        return false;
    }
};

int main()
{
    Solution solution;
    string givenS = "fool3e7bar";
    string givenSub = "leet";
    vector<vector<char>> givenMappings = {{'e', '3'}, {'t', '7'}, {'t', '8'}};
    bool expectedAnswer = true;
    assert(solution.matchReplacement(givenS, givenSub, givenMappings) == expectedAnswer);

    givenS = "fool3e7bar";
    givenSub = "leet";
    givenMappings = {{'e', '3'}, {'t', '7'}, {'t', '8'}};
    expectedAnswer = true;
    assert(solution.matchReplacement(givenS, givenSub, givenMappings) == expectedAnswer);

    return 0;
}
