//#1202 Smallest String With Swaps - https://leetcode.com/problems/smallest-string-with-swaps/
#include <iostream>
#include <cassert>
#include <vector>
#include <unordered_map>
#include <queue>
using namespace std;

class Solution {
    int find(int cur, vector<int> &parents)
    {
        if(parents[cur] == -1)
            return cur;
        return parents[cur] = find(parents[cur], parents);
    }
public:
    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        int n = s.size();
        vector<int> parents(n, -1);
        unordered_map<int, priority_queue<char, vector<char>, greater<char>>> parentStr;
        string result;
        for(auto &pair : pairs)
        {
            int leftParent = find(pair[0], parents);
            int rightParent = find(pair[1], parents);
            if(leftParent != rightParent)
            {
                parents[rightParent] = leftParent;
            }
        }
        for(int i = 0; i < n; i++)
        {
            int parent = find(i, parents);
            if(parent == i)
                continue;
            if(!parentStr.count(parent))
            {
                parentStr[parent].push(s[parent]);
                parentStr[parent].push(s[i]);
            }
            else
                parentStr[parent].push(s[i]);
        }
        for(int i = 0; i < n; i++)
        {
            int parent = find(i, parents);
            if(!parentStr.count(parent))
                result += s[i];
            else
            {
                result += parentStr[parent].top();
                parentStr[parent].pop();
            }
        }
        return result;
    }
};

int main()
{
    Solution solution;
    string givenS = "dcab";
    vector<vector<int>> givenPairs = {{0, 3}, {1, 2}};
    string expectedAnswer = "bacd";
    assert(solution.smallestStringWithSwaps(givenS, givenPairs) == expectedAnswer);

    givenS = "cba";
    givenPairs = {{0, 1}, {1, 2}};
    expectedAnswer = "abc";
    assert(solution.smallestStringWithSwaps(givenS, givenPairs) == expectedAnswer);

    return 0;
}
