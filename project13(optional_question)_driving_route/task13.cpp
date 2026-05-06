#include <iostream>
#include <fstream>
#include <vector>
#include <map>
#include <queue>
#include <climits>
#include <algorithm>
#include <cstring>
#include <limits>

using namespace std;

// 道路结构：表示从当前节点到 to 的一条路
// t=0 表示大道, t=1 表示小道
struct edge {
    int to;
    int t;
    int c;
};

// 优先队列中存储的状态
// cost: 当前累积疲劳度
// u:    当前所在的节点
// s:    当前连续小道长度
struct state {
    long long cost;
    int u;
    int s;
    state(long long cost_val, int u_val, int s_val)
        : cost(cost_val), u(u_val), s(s_val) {}
};

// 自定义的优先队列比较：最小 cost 优先
struct my_cmp {
    bool operator()(const state& a, const state& b) {
        return a.cost > b.cost;
    }
};

// 用一个极大的值表示“无限大”,防止爆掉
static const long long inf_value = 9223372036854775807;

int main() {
    fstream a1;
    a1.open("input.txt", ios::in);
    if (!a1) {
        cerr << "can't open file." << endl;
        return 1;
    }

    cout << "open the file successfully" << endl;

    int n, m;
    a1 >> n >> m;

    // 使用邻接表
    vector< vector<edge> > graph(n + 1);
    //我们用 graph[u] 存放从 u 出发能走的边(含目标节点、类型、大道或小道长度)
   
    for (int i = 0; i < m; i++) {
        int tt, aa, bb, cc;
        a1 >> tt >> aa >> bb >> cc;
        // 无向图，需插入两条边
        edge e1;
        e1.to = bb;
        e1.t = tt;
        e1.c = cc;

        edge e2;
        e2.to = aa;
        e2.t = tt;
        e2.c = cc;

        graph[aa].push_back(e1);
        graph[bb].push_back(e2);
    }
    a1.close();

    // dist_vec[u][s] 表示“到达节点 u 时，连续小道长度为 s 的最小疲劳度”
    // 用 map 来存储，因为 s 可能比较大、不连续
    vector< map<int, long long> > dist_vec(n + 1);

    // prev_state_vec[u][s] = (prev_node, prev_s)，存储前一条路，用于恢复路径
    vector< map<int, pair<int, int> > > prev_state_vec(n + 1);

    // 初始状态：从 1 号路口出发，连续小道长度 s=0，疲劳度=0
    dist_vec[1][0] = 0;

    //我们用一个优先队列存(cost, u, s)，让“疲劳度 cost 最小”的状态先被拿出来处理
    priority_queue<state, vector<state>, my_cmp> pq;
    pq.push(state(0, 1, 0));

    // 用于剪枝，表示当前找到的从 1 到 n 的最优代价（若尚未找到则依然是 inf）
    long long best_so_far = inf_value;

    while (!pq.empty()) {
        state st = pq.top();
        pq.pop();

        long long cur_cost = st.cost;
        int u = st.u;
        int s = st.s;

        // 如果已经有更优解，且当前状态 cost >= 更优解，则无须再展开
        if (cur_cost >= best_so_far) {
            continue;
        }

        // 如果 dist_vec[u][s] 不存在，或者记录比当前 cost 小，则说明这是个陈旧状态
        if (dist_vec[u].find(s) == dist_vec[u].end()
            || dist_vec[u][s] < cur_cost) {
            continue;
        }

        // 若到达终点 n，更新 best_so_far
        if (u == n) {
            if (cur_cost < best_so_far) {
                best_so_far = cur_cost;
            }
            // 可以选择 continue；不再展开，因为 u==n 已经是终点
            continue;
        }

        // 从 u 出发，遍历相邻道路
        for (int i = 0; i < graph[u].size(); i++) 
        {
            edge e = graph[u][i];
            int v = e.to;
            int t = e.t;
            int c = e.c;

            // 如果是大道 (t=0)，疲劳度加 c，小道连续长度归零
            if (t == 0) {
                long long new_cost = cur_cost + c;
                int new_s = 0;
                if (new_cost < best_so_far) {
                    if (dist_vec[v].find(new_s) == dist_vec[v].end()
                        || dist_vec[v][new_s] > new_cost) {
                        dist_vec[v][new_s] = new_cost;
                        prev_state_vec[v][new_s] = make_pair(u, s);
                        pq.push(state(new_cost, v, new_s));
                    }
                }
            }
            // 小道 (t=1)，连续小道长度从 s -> s + c
            else {
                // 增量： (s+c)^2 - s^2
                long long inc = (long long)(s + c) * (s + c)
                    - (long long)s * s;
                long long new_cost = cur_cost + inc;
                int new_s = s + c;

                if (new_cost < best_so_far) {
                    if (dist_vec[v].find(new_s) == dist_vec[v].end()
                        || dist_vec[v][new_s] > new_cost) {
                        dist_vec[v][new_s] = new_cost;
                        prev_state_vec[v][new_s] = make_pair(u, s);
                        pq.push(state(new_cost, v, new_s));
                    }
                }
            }
        }
    }

    // 得到最小疲劳度
    long long ans = best_so_far;
    if (ans == inf_value) 
    {
        // 说明到达不了 n
        cout << "no path from 1 to " << n << endl;
        return 0;
    }

    cout << ans << endl;

    // 找到哪种 s 能取得 ans
    // 在 dist_vec[n] 里，找最小的 cost == ans
    int best_s = 0;
    for (map<int, long long>::iterator it = dist_vec[n].begin();
        it != dist_vec[n].end(); ++it) {
        if (it->second == ans) {
            best_s = it->first;
            break;
        }
    }

    // 恢复最优路径
    vector<int> path;
    int cur_node = n;
    int cur_s = best_s;
    // 一直回溯，直到回到 (1, 0)
    while (!(cur_node == 1 && cur_s == 0)) 
    {
        path.push_back(cur_node);
        pair<int, int> p = prev_state_vec[cur_node][cur_s];
        int prev_node = p.first;
        int prev_s = p.second;
        cur_node = prev_node;
        cur_s = prev_s;
    }
    // 起点
    path.push_back(1);

    // 路径是倒序的，反转一下
    reverse(path.begin(), path.end());

    // 输出最优路径
    cout << "best path: ";
    for (size_t i = 0; i < path.size(); i++) {
        cout << path[i];
        if (i + 1 < path.size()) cout << " -> ";
    }
    cout << endl;

    // 输出每个节点的最小疲劳度
    cout << "min fatigue to each node:" << endl;
    for (int uu = 1; uu <= n; uu++) {
        long long best_cost_u = inf_value;
        for (map<int, long long>::iterator it = dist_vec[uu].begin();
            it != dist_vec[uu].end(); ++it) {
            if (it->second < best_cost_u) {
                best_cost_u = it->second;
            }
        }
        cout << "node " << uu << ": ";
        if (best_cost_u == inf_value) {
            cout << "unreachable" << endl;
        }
        else {
            cout << best_cost_u << endl;
        }
    }
    cout << inf_value << endl;
    return 0;
}
