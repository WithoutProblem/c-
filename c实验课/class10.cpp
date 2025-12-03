#include <iostream>
#include <vector>
#include <queue>
#include <climits>

using namespace std;

struct Graph {
    int V;    // 顶点数（城市数）
    vector<vector<int>> adjMatrix;  // 邻接矩阵

    Graph(int V) : V(V), adjMatrix(V, vector<int>(V, INT_MAX)) {}

    // 添加边
    void addEdge(int u, int v, int w) {
        adjMatrix[u][v] = w;
        adjMatrix[v][u] = w;  // 双向公路
    }

    // Dijkstra算法
    vector<int> dijkstra(int src) {
        vector<int> dist(V, INT_MAX);
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;

        dist[src] = 0;
        pq.push({ 0, src });

        while (!pq.empty()) {
            int u = pq.top().second;
            pq.pop();

            for (int v = 0; v < V; ++v) {
                if (adjMatrix[u][v] != INT_MAX && dist[u] + adjMatrix[u][v] < dist[v]) {
                    dist[v] = dist[u] + adjMatrix[u][v];
                    pq.push({ dist[v], v });
                }
            }
        }

        return dist;
    }
};

int main() {
    int V, E;

    // 用户输入城市数量和边数
    cout << "请输入城市数量 (顶点数): ";
    cin >> V;
    cout << "请输入公路数量 (边数): ";
    cin >> E;

    Graph g(V);  // 创建图

    // 用户输入每个城市的电影票价
    vector<int> ticketPrices(V);
    cout << "请输入每个城市的电影票价: " << endl;
    for (int i = 0; i < V; ++i) {
        cout << "城市 " << i + 1 << ": ";
        cin >> ticketPrices[i];
    }

    // 用户输入每条边（城市之间的公路）及其过路费
    cout << "请输入每条边的信息 (起点 终点 过路费):" << endl;
    for (int i = 0; i < E; ++i) {
        int u, v, w;
        cout << "边 " << i + 1 << ": ";
        cin >> u >> v >> w;
        g.addEdge(u - 1, v - 1, w);  // 注意将输入的城市编号转化为 0 索引
    }

    // 计算每个城市看电影的最少成本
    vector<int> minCost(V, INT_MAX);
    for (int i = 0; i < V; ++i) {
        minCost[i] = ticketPrices[i];  // 本地看电影的成本
        vector<int> dist = g.dijkstra(i);
        for (int j = 0; j < V; ++j) {
            if (i != j) {
                minCost[i] = min(minCost[i], dist[j] + ticketPrices[j]);
            }
        }
    }

    // 输出每个城市看电影的最小成本
    cout << "每个城市看电影的最小成本为:" << endl;
    for (int i = 0; i < V; ++i) {
        cout << "城市 " << i + 1 << ": " << minCost[i] << endl;
    }

    return 0;
}
