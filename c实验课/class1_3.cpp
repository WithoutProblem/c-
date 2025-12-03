#include <iostream>
#include <vector>
using namespace std;
// 函数用于生成杨辉三角的一行
vector<int> generateRow(int n) {
    vector<int> row(n, 1); // 初始化这一行，每个元素都是1
    for (int i = 1; i < n; ++i) {
        row[i] = row[i - 1] * (n - i) / i; // 计算杨辉三角的每个元素
    }
    return row;
}

int main() {
    int rows;
    cout << "请输入杨辉三角的行数: ";
    cin >> rows; // 用户输入行数

    // 检查输入是否有效
    if (rows <= 0) {
        cout << "行数必须是正整数。" << endl;
        return 1;
    }

    // 生成并打印杨辉三角
    for (int i = 1; i <= rows; ++i) {
        vector<int> row = generateRow(i);
        for (int num : row) {
            cout << num << " ";
        }
        cout << endl; // 每打印完一行换行
    }

    return 0;
}