#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

// 递归函数，返回最少操作次数
int minOperations(vector<int>& heights, int l, int r) {
    if (l > r) return 0; // 无效区间，返回0
    if (all_of(heights.begin() + l, heights.begin() + r + 1, [](int x) { return x == 0; })) return 0; // 全为0，不需要操作

    // 找到区间内的最小值
    int minHeight = *min_element(heights.begin() + l, heights.begin() + r + 1);

    // 将区间内所有楼房高度减去最小值，这算一次操作
    for (int i = l; i <= r; ++i) {
        heights[i] -= minHeight;
    }

    // 记录这次操作
    int operations = 1;

    // 递归处理非零的子区间
    int i = l;
    while (i <= r) {
        // 跳过为0的部分
        while (i <= r && heights[i] == 0) {
            ++i;
        }
        if (i > r) break;
        int start = i;
        while (i <= r && heights[i] > 0) {
            ++i;
        }
        // 递归处理子区间
        operations += minOperations(heights, start, i - 1);
    }

    return operations;
}

int main() {
    int n;
    cout << "请输入楼房的数量：";
    cin >> n;

    vector<int> heights(n);
    cout << "请输入每栋楼房的高度：";
    for (int i = 0; i < n; ++i) {
        cin >> heights[i];
    }

    // 计算最少操作次数
    int result = minOperations(heights, 0, n - 1);
    cout << "最少操作次数: " << result << endl;

    return 0;
}
