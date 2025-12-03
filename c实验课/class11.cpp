#include <iostream>
#include <fstream>
#include <queue>
#include <vector>

using namespace std;

int main() {
    int n, m;
    string filename;

    // 获取文件名
    cout << "请输入包含输入数据的文件名: ";
    cin >> filename;

    // 打开文件
    ifstream infile(filename);
    if (!infile) {
        cerr << "无法打开文件!" << endl;
        return 1;
    }

    // 从文件中读取 n 和 m
    infile >> n >> m;

    vector<int> c_values(n);  // 存储每天的存储成本

    // 从文件中读取每天的存储成本
    for (int i = 0; i < n; ++i) {
        infile >> c_values[i];
    }

    infile.close();  // 读取完成后关闭文件

    // 优先队列，用于存储飞机的存储成本和生产天数，按照成本从大到小排序（最大堆）
    priority_queue<pair<int, int>> pq;

    int total_cost = 0;  // 总存储成本

    // 逐天处理飞机生产和售出
    for (int day = 0; day < n + m; ++day) {
        // 如果当前天数是生产期，将新生产的飞机加入优先队列
        if (day < n) {
            pq.push(make_pair(c_values[day], day));  // 每架飞机存入其存储成本和生产的天数
        }

        // 如果当前天数 >= m，表示可以开始出售飞机
        if (day >= m && !pq.empty()) {
            auto highest_cost_plane = pq.top();  // 取出存储成本最高的飞机
            pq.pop();  // 售出后从队列中删除

            // 计算该飞机的滞留天数
            int stay_days = day - highest_cost_plane.second;

            // 累加滞留成本
            total_cost += highest_cost_plane.first * stay_days;

        }
    }

    // 输出最终的总存储成本
    cout << "最小存储成本为: " << total_cost << endl;

    return 0;
}
