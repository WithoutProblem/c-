#include <iostream>
#include <queue>
#include <string>

using namespace std;

int main() {
    int numMen, numWomen, numRounds;
    queue<string> menQueue, womenQueue; // 使用队列处理配对

    // 输入男生信息
    cout << "请输入男舞人数: ";
    cin >> numMen;
    cout << "输入跳舞者的姓名: ";
    for (int i = 0; i < numMen; ++i) {
        string name;
        cin >> name;
        menQueue.push(name);
    }

    // 输入女生信息
    cout << "请输入女舞人数: ";
    cin >> numWomen;
    cout << "输入跳舞者的姓名: ";
    for (int i = 0; i < numWomen; ++i) {
        string name;
        cin >> name;
        womenQueue.push(name);
    }

    // 输入舞会轮数
    cout << "请输入舞会的轮数: ";
    cin >> numRounds;

    // 进行每一轮的配对
    for (int round = 1; round <= numRounds; ++round) {
        cout << "第" << round << "轮的配对情况:" << endl;
        int pairs = min(menQueue.size(), womenQueue.size());

        for (int i = 0; i < pairs; ++i) {
            string man = menQueue.front();
            menQueue.pop();
            string woman = womenQueue.front();
            womenQueue.pop();

            cout << "配对的舞伴: " << man << " 和 " << woman << endl;

            // 轮次结束后将他们放回队列末尾
            menQueue.push(man);
            womenQueue.push(woman);
        }

        // 输出未配对的跳舞者姓名
        if (menQueue.size() > womenQueue.size()) {
            cout << "本轮出场的未配对舞者: " << menQueue.front() << endl;
        }
        else if (womenQueue.size() > menQueue.size()) {
            cout << "本轮出场的未配对舞者: " << womenQueue.front() << endl;
        }
    }

    return 0;
}
