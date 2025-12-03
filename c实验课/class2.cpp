#include<iostream>
#include <random>
#include <algorithm>
#include <array>
using namespace std;

const vector<string> suits = { "红桃", "方块", "草花", "黑桃" };
const vector<string> ranks = { "A" ,"2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K" };

void printCard(int number) {//输出拿到的牌

    if (number == 53) cout << "大王" << " ";
    else if (number == 54) cout << "小王" << " ";
    else if (number >= 1 && number <= 52) {
        int suit = (number - 1) / 13;
        int rank = (number - 1) % 13;
        cout << suits[suit] << "_" << ranks[rank] << " ";
    }
}

int main()
{
    array<int, 54> numbers;
    for (int i = 0; i < 54; i++) {
        numbers[i] = i + 1;
    }
    random_device rd; // 用于获取随机数种子
    mt19937 gen(rd()); // 以随机设备初始化 Mersenne Twister 生成器
    shuffle(numbers.begin(), numbers.end(), gen);	// 打乱数组
    /*总体思路：
    创建一个54大小的数组，将其顺序打乱
    第一次发牌每人5张，后面四次每人3张
    从打乱的数组中取对应位置的牌*/

    for (int i = 1; i <= 3; i++) {//获取每一个玩家的牌
        cout << "玩家" << i << ":";
        for (int j = 0; j < 51; j++) {
            if (j >= 5 * (i - 1) && j < 5 * i) {//取第一次发的五张牌
                int number = numbers[j];
                printCard(number);
            }
            int temp = (j - 15) % 9;
            if (temp >= (3 * i - 3) && temp < (3 * i) && j >= 15) {//取后面四次每次的三张牌共十二张
                int number = numbers[j];
                printCard(number);
            }
        }
        cout << endl;
    }
    cout << "底牌：";
    for (int j = 51; j < 54; j++) {//下标为51，52，53的数组元素为底牌
        int number = numbers[j];
        printCard(number);
    }
}