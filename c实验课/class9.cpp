#include <iostream>
#include <vector>
#include <queue>
#include <map>
#include <list>

using namespace std;

class Graph {
private:
    int V; // 顶点数
    vector<list<int>> adj; // 邻接表
    map<string, int> vertexIndex; // 顶点名称到索引的映射
    map<int, string> indexVertex; // 索引到顶点名称的映射

    void DFSUtil(int v, vector<bool>& visited) {
        visited[v] = true;
        cout << indexVertex[v] << " "; // 输出顶点名称
        for (int adjV : adj[v]) {
            if (!visited[adjV]) {
                DFSUtil(adjV, visited);
            }
        }
    }

    void BFSUtil(int s, vector<bool>& visited) {
        queue<int> q;
        q.push(s);
        visited[s] = true;

        while (!q.empty()) {
            int v = q.front();
            q.pop();
            cout << indexVertex[v] << " "; // 输出顶点名称

            for (int adjV : adj[v]) {
                if (!visited[adjV]) {
                    visited[adjV] = true;
                    q.push(adjV);
                }
            }
        }
    }

public:
    Graph(int V) {
        this->V = V;
        adj.resize(V);
    }

    void addEdge(string v, string w) {
        int vIndex = vertexIndex[v];
        int wIndex = vertexIndex[w];
        adj[vIndex].push_back(wIndex);
        adj[wIndex].push_back(vIndex); // 如果是无向图，需要添加这行
    }

    void DFS(string v) {
        vector<bool> visited(V, false);
        DFSUtil(vertexIndex[v], visited);
    }

    void BFS(string s) {
        vector<bool> visited(V, false);
        BFSUtil(vertexIndex[s], visited);
    }

    void addVertex(string name) {
        if (vertexIndex.find(name) == vertexIndex.end()) {
            int index = vertexIndex.size();
            vertexIndex[name] = index;
            indexVertex[index] = name;
        }
    }
};

int main() {
    int V;
    cout << "请输入顶点数: ";
    cin >> V;

    Graph g(V);

    cout << "请输入顶点名称:" << endl;
    for (int i = 0; i < V; ++i) {
        string vertexName;
        cin >> vertexName;
        g.addVertex(vertexName);
    }

    int E;
    cout << "请输入边数: ";
    cin >> E;

    cout << "请输入边(格式为：起点 终点):" << endl;
    for (int i = 0; i < E; ++i) {
        string v, w;
        cin >> v >> w;
        g.addEdge(v, w);
    }

    string start;
    cout << "请输入起始顶点进行DFS: ";
    cin >> start;
    cout << "深度优先搜索的结果为: ";
    g.DFS(start);
    cout << endl;

    cout << "请输入起始顶点进行BFS: ";
    cin >> start;
    cout << "广度优先搜索的结果为: ";
    g.BFS(start);
    cout << endl;

    return 0;
}