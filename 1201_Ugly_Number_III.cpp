//#1201 Ugly Number III - https://leetcode.com/problems/ugly-number-iii/
#include <iostream>
#include <cassert>
#include <numeric>
#include <algorithm>
using namespace std;

class Solution {
public:
    int nthUglyNumber(int n, int a, int b, int c) {
        long long lab = lcm(1LL * a, b);
        long long lbc = lcm(1LL * b, c);
        long long lac = lcm(1LL * a, c);
        long long labc = lcm(lab, c);
        auto count = [&](long long num){
            return num / a + num / b + num / c - num / lab - num / lbc - num / lac + num / labc;
        };
        long long left = 0, right = 1LL * n * min({a, b, c});
        while(left < right)
        {
            long long mid = (left + right) / 2;
            if(count(mid) < n)
                left = mid + 1;
            else
                right = mid;
        }
        return left;
    }
};

int main()
{
    Solution solution;
    int givenN = 3;
    int givenA = 2;
    int givenB = 3;
    int givenC = 5;
    int expectedAnswer = 4;
    assert(solution.nthUglyNumber(givenN, givenA, givenB, givenC) == expectedAnswer);

    givenN = 5;
    givenA = 2;
    givenB = 11;
    givenC = 13;
    expectedAnswer = 10;
    assert(solution.nthUglyNumber(givenN, givenA, givenB, givenC) == expectedAnswer);

    return 0;
}

