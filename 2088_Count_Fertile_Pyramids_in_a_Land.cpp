//#2088 Count Fertile Pyramids in a Land - https://leetcode.com/problems/count-fertile-pyramids-in-a-land/
#include <iostream>
#include <cassert>
#include <algorithm>

using namespace std;

class Solution {
public:
    int countPyramids(vector<vector<int>>& grid) {
        int n = grid.size();
        int m = grid.front().size();
        vector<vector<int>> countApex(n, vector<int>(m, -1));
        int result = 0;
        for(int i = n - 1; i >= 0; i--)
        {
            for(int j = 0; j < m; j++)
            {
                if(!grid[i][j])
                    continue;
                if(j == 0 || i == n - 1 || j == m - 1)
                    countApex[i][j] = 0;
                else
                    countApex[i][j] = min({countApex[i + 1][j - 1], countApex[i + 1][j], countApex[i + 1][j + 1]}) + 1;
                result += countApex[i][j];
            }
        }
        for(int i = 0; i < n; i++)
        {
            for(int j = 0; j < m; j++)
            {
                if(!grid[i][j])
                {
                    countApex[i][j] = -1;
                    continue;
                }
                if(j == 0 || i == 0 || j == m - 1)
                    countApex[i][j] = 0;
                else
                    countApex[i][j] = min({countApex[i - 1][j - 1], countApex[i - 1][j], countApex[i - 1][j + 1]}) + 1;
                result += countApex[i][j];
            }
        }
        return result;
    }
};

int main()
{
    Solution solution;
    vector<vector<int>> givenGrid = {{0, 1, 1, 0}, {1, 1, 1, 1}};;
    int expectedAnswer = 2;
    assert(solution.countPyramids(givenGrid) == expectedAnswer);

    givenGrid = {{1, 1, 1}, {1, 1, 1}};
    expectedAnswer = 2;
    assert(solution.countPyramids(givenGrid) == expectedAnswer);

    return 0;
}
