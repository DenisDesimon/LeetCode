//#1357 Apply Discount Every n Orders - https://leetcode.com/problems/apply-discount-every-n-orders/
#include <iostream>
#include <cassert>
#include <vector>
using namespace std;

class Cashier {
    int price[201];
    int n, discount;
    int customerCount;
public:
    Cashier(int n, int discount, vector<int>& products, vector<int>& prices) : n(n), discount(discount), customerCount(1) {
        int m = products.size();
        for(int i = 0; i < m; i++)
            price[products[i]] = prices[i];
    }

    double getBill(vector<int> product, vector<int> amount) {
        double result = 0;
        for(int i = 0; i < (int)product.size(); i++)
            result += price[product[i]] * amount[i];
        if(customerCount % n == 0)
            result *= ((100.0 - discount) / 100);
        customerCount++;
        return result;
    }
};

int main()
{
    int givenN = 3;
    int givenDiscount = 50;
    vector<int> givenProducts = {1, 2, 3, 4, 5, 6, 7};
    vector<int> givenPrices = {100, 200, 300, 400, 300, 200, 100};
    vector<int> givenProduct = {1, 2};
    vector<int> givenAmount = {1, 2};
    double expectedAnswer = 500;
    Cashier cashier(givenN, givenDiscount, givenProducts, givenPrices);
    assert(cashier.getBill(givenProduct, givenAmount) == expectedAnswer);

    givenProduct = {3, 7};
    givenAmount = {10, 10};
    expectedAnswer = 4000;
    assert(cashier.getBill(givenProduct, givenAmount) == expectedAnswer);


    givenProduct = {1, 2, 3, 4, 5, 6, 7};
    givenAmount = {1, 1, 1, 1, 1, 1, 1};
    expectedAnswer = 800;
    assert(cashier.getBill(givenProduct, givenAmount) == expectedAnswer);

    return 0;
}

