#include <iostream>
#include <vector>
#include <queue>
#include <climits>
using namespace std;
//dij算法实现权值和最短路径搜寻
struct edge {
    int to;
    int cost;
};

struct node {
    int id;
    int max_cost;
    bool operator>(const node& other) const {//为了实现优先队列的比较功能，重载>号改变了优先队列的比较规则，让他变得从小到大排序
        return max_cost > other.max_cost;
    }
};

int main() {
    int n, m;
    cin >> n >> m;

    // 初始化图，使用邻接表存储
    vector<vector<edge>> graph(n + 1);

    for (int i = 0; i < m; ++i) {
        int a, b, c;
        cin >> a >> b >> c;
        graph[a].push_back({ b, c });
        graph[b].push_back({ a, c });
    }

    // 初始化最大施工天数数组，都设置为int最大值
    vector<int> max_cost(n + 1, 2147483647);
    max_cost[1] = 0;

    // 优先队列，存储节点和当前最大施工天数
    priority_queue<node, vector<node>, greater<node>> pq;
    pq.push({ 1, 0 });//将起点1压入队列，初始最大施工天数为0


    while (!pq.empty()) {
        node current = pq.top();
        pq.pop();

        int u = current.id;
        int cur_max_cost = current.max_cost;

        for (vector<edge>::iterator it = graph[u].begin(); it != graph[u].end(); ++it) {//遍历u的所有邻接节点v，如果找到新的最小值就交换将他压入优先队列
            int v = it->to;
            int cost = it->cost;
            int new_max_cost = max(cur_max_cost, cost);

            if (new_max_cost < max_cost[v]) {
                max_cost[v] = new_max_cost;
                node next = { v, new_max_cost };
                pq.push(next);
            }
        }
    }

    cout << max_cost[n] << endl;

    return 0;
}