#include <iostream>
using namespace std;

int main()
{
    int Fibonacci[20] = { 0 };
    Fibonacci[0] = 1;
    Fibonacci[1] = 1;
    int month = 12;
    for (int i = 2; i <= month; i++){
        Fibonacci[i] = Fibonacci[i - 2] + Fibonacci[i - 1];

    }
    cout << "12个月后兔子数量为：" << Fibonacci[12]<<"对";
}

