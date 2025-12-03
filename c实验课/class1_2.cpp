#include <iostream>
#include<vector>
using namespace std;


vector<int> factorial(int n) {
    vector<int> result(1, 1);
    for (int i = 2; i <= n; ++i) {
        int carry = 0; // 进位
        for (size_t j = 0; j < result.size() || carry; ++j) {
            if (j < result.size()) {
                int temp = result[j] * i + carry;
                result[j] = temp % 10; // 存储当前位
                carry = temp / 10; // 计算进位
            }
            else {
                if (carry) {
                    result.push_back(carry % 10);
                    carry /= 10;
                }
            }
        }
    }
    reverse(result.begin(), result.end());//反转数组
    return result;

    }
    void printNums(const vector<int>&number){
    for (int digit : number) {
        cout << digit;
    }
        cout << endl;
    }
int main()
{
    for (int i = 1; i <= 40; i++) {
        vector<int> result = factorial(i);
        cout << i << "!=";
        printNums(result);
    }
}
