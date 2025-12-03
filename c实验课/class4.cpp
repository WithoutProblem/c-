#include <iostream>
#include <vector>
#include <sstream>

using namespace std;

// 函数用于从字符串中读取整数并填充到vector中
vector<int> readArray(string input) {
    vector<int> array;
    stringstream ss(input);
    string item;
    while (getline(ss, item, ',')) {
        array.push_back(stoi(item));
    }
    return array;
}

// 合并两个有序数组的函数
vector<int> mergeSortedArrays(vector<int>& A, vector<int>& B) {
    int n = A.size();
    int m = B.size();
    vector<int> merged(n + m);
    int i = 0, j = 0, k = 0;

    while (i < n && j < m) {
        if (A[i] < B[j]) {
            merged[k++] = A[i++];
        }
        else {
            merged[k++] = B[j++];
        }
    }

    while (i < n) {
        merged[k++] = A[i++];
    }

    while (j < m) {
        merged[k++] = B[j++];
    }

    return merged;
}

int main() {
    string inputA, inputB;

    cout << "请输入数组A，用逗号分隔: ";
    getline(cin, inputA);
    cout << "请输入数组B，用逗号分隔: ";
    getline(cin, inputB);

    vector<int> A = readArray(inputA);
    vector<int> B = readArray(inputB);
    vector<int> result = mergeSortedArrays(A, B);

    cout << "合并后的数组: ";
    for (int num : result) {
        cout << num << " ";
    }
    cout << endl;

    return 0;
}