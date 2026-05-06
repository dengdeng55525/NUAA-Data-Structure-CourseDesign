#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <map>
#include <queue>
#include <utility> //std::pair
#include <climits>
#include <string>
#include <algorithm>

using namespace std;

//公交站点
struct stop {
    int stop_id;              // 站点ID
    vector<int> routes;       // 经过该站点的线路ID
};

//公交线路
struct route {
    int route_id;             // 线路ID
    vector<int> stops;        // 该线路上的所有站点ID（按顺序）
};

// 全局映射
map<int, stop> stops_map;     // stop_id -> stop信息
map<int, route> routes_map;   // route_id -> route信息

// 邻接表：adjacency_map[s] 存储若干 (neighbor_stop, route_id)
map<int, vector<pair<int, int>>> adjacency_map;

void load_txt_data(const string& txt_filename) {
    ifstream file(txt_filename.c_str());
    if (!file.is_open()) {
        // 如果文件打开失败，输出错误信息并退出
        cerr << "文件打开失败: " << txt_filename << endl;
        return;
    }

    string line;

    // 跳过第一行数据（假设是标题）
    getline(file, line);

    while (getline(file, line)) {
        stringstream ss(line);
        int route_id, route_stop_index, stop_id;

        // 按照格式解析数据，提取线路ID、线路内站点索引和站点ID
        ss >> route_id >> route_stop_index >> stop_id;

        // 如果解析失败，输出错误信息并跳过当前行
        if (ss.fail()) {
            cerr << "解析错误，行内容: " << line << endl;
            continue;
        }

        // 如果站点ID不存在于映射中，初始化站点结构体
        if (stops_map.find(stop_id) == stops_map.end()) {
            stop new_stop;
            new_stop.stop_id = stop_id;
            stops_map[stop_id] = new_stop;
        }
        // 将当前线路ID加入该站点的线路列表
        stops_map[stop_id].routes.push_back(route_id);

        // 如果线路ID不存在于映射中，初始化线路结构体
        if (routes_map.find(route_id) == routes_map.end()) {
            route new_route;
            new_route.route_id = route_id;
            routes_map[route_id] = new_route;
        }
        // 将当前站点ID加入该线路的站点列表
        routes_map[route_id].stops.push_back(stop_id);
    }

    file.close(); // 关闭文件
}

//构建邻接表（连接相邻站点，并记录线路ID）

void build_adjacency_map() {
    // 遍历所有线路
    for (map<int, route>::iterator it = routes_map.begin(); it != routes_map.end(); ++it) {//通过it迭代器遍历
        int current_route_id = it->first;//保存下来线路和站点
        const vector<int>& stops_list = it->second.stops;

        // 仅连接相邻的站点
        for (int i = 0; i + 1 < stops_list.size(); ++i) {
            int current_stop = stops_list[i];
            int next_stop = stops_list[i + 1];

            // 连接当前站点到下一个站点，记录线路ID
            adjacency_map[current_stop].push_back(make_pair(next_stop, current_route_id));
            // 连接下一个站点到当前站点，记录线路ID（双向）
            adjacency_map[next_stop].push_back(make_pair(current_stop, current_route_id));
        }
    }
}

//输出路径（包含线路信息）

void print_path(map<int, pair<int, int>>& prev, int start_stop, int end_stop) {
    vector<pair<int, int>> path; // 用于存储路径的站点和线路
    int current_stop = end_stop; // 从终点开始回溯

    // 从目标站点回溯到起始站点
    while (current_stop != start_stop) {
        if (prev.find(current_stop) == prev.end()) {
            // 如果路径中缺少站点，输出错误信息
            cerr << "错误: 路径中缺少站点ID " << current_stop << endl;
            return;
        }
        int route_id = prev[current_stop].second; // 获取到达当前站点的线路ID
        path.push_back(make_pair(current_stop, route_id)); // 将当前站点和线路加入路径
        current_stop = prev[current_stop].first; // 更新当前站点为前一个站点
    }
    path.push_back(make_pair(start_stop, -1)); // 添加起始站点

    reverse(path.begin(), path.end()); // 反转路径从起始到终点

    cout << "具体路径: " << endl;
    for (size_t i = 0; i < path.size(); ++i) {
        int stop_id = path[i].first;
        int route_id = path[i].second;
        cout << "站点ID: " << stop_id;
        if (route_id != -1) {
            cout << " -> 乘坐线路ID: " << route_id;
        }
        cout << endl;
    }
}

 //Dijkstra 算法查找最少经过站点数的乘车路线

void find_min_stops_route(int start_stop, int end_stop) {
    if (start_stop == end_stop) {
        cout << "起始站点和目标站点相同: " << start_stop << endl;
        return;
    }

    // 定义优先队列，按距离升序排列
    typedef pair<int, int> pii; // (distance, stop_id)
    priority_queue<pii, vector<pii>,greater<pii>> pq;//greater从小到大排序

    map<int, int> distance_map; // 记录每个站点的最小距离，{距离，站点}
    map<int, pair<int, int>> prev_map; // 路径记录：{当前站点, {前一个站点, 使用的线路}}

    // 初始化起点
    distance_map[start_stop] = 0;
    pq.push(make_pair(0, start_stop));//压进起始点进优先队列

    while (!pq.empty()) {
        pair<int, int> current = pq.top();
        pq.pop();

        int current_distance = current.first;
        int current_stop = current.second;

        // 如果已经找到更短的路径，跳过
        if (current_distance > distance_map[current_stop]) {
            continue;
        }

        // 如果到达目标站点，输出结果并返回
        if (current_stop == end_stop) {
            cout << "最少经过站点数: " << distance_map[current_stop] << endl;
            print_path(prev_map, start_stop, end_stop);
            return;
        }

        // 遍历相邻站点
        if (adjacency_map.find(current_stop) == adjacency_map.end()) {
            continue; // 当前站点没有相邻站点
        }

        vector<pair<int, int>> neighbors = adjacency_map[current_stop];
        for (int i = 0; i < neighbors.size(); ++i) {
            int neighbor_stop = neighbors[i].first;
            int route_id = neighbors[i].second;
            int new_distance = current_distance + 1; // 每走一步距离加1

            // 如果找到更短的路径
            if (distance_map.find(neighbor_stop) == distance_map.end() || new_distance < distance_map[neighbor_stop]) {
                distance_map[neighbor_stop] = new_distance;//更新距离，记录路径，压入邻居节点
                prev_map[neighbor_stop] = make_pair(current_stop, route_id);
                pq.push(make_pair(new_distance, neighbor_stop));
            }
        }
    }

    cout << "未找到路线" << endl;
}

// 查找最少换乘的乘车路线，bfs实现
void find_min_transfer_route(int start_stop, int end_stop) {
    queue<int> q; // 队列：当前站点
    map<int, int> transfers; // 记录每个站点从起点到当前站点所需的最少换乘次数。
    map<int, pair<int, int>> prev; // 路径记录：{当前站点, {前一个站点, 使用的线路}}

    q.push(start_stop);
    transfers[start_stop] = 0; // 起始站点换乘次数为0

    while (!q.empty()) {
        int current_stop = q.front();
        q.pop();

        // 如果到达目标站点，输出结果并返回
        if (current_stop == end_stop) {
            cout << "最少换乘次数: " << transfers[current_stop] << endl;
            print_path(prev, start_stop, end_stop);
            return;
        }

        // 遍历当前站点经过的所有线路和邻接站点
        for (int i = 0; i < stops_map[current_stop].routes.size(); ++i) {
            int route_id = stops_map[current_stop].routes[i];//外层遍历stop
            for (int j = 0; j < routes_map[route_id].stops.size(); ++j) {//内层遍历route
                int neighbor_stop = routes_map[route_id].stops[j];//遍历线路上的所有站点neighbor_stop
                if (transfers.find(neighbor_stop) == transfers.end() || transfers[neighbor_stop] > transfers[current_stop] + 1)
                    //如果 neighbor_stop 尚未访问过，或者其当前记录的换乘次数大于从 current_stop 经过当前线路的换乘次数，则更新
                {
                    // 更新换乘次数和路径记录
                    transfers[neighbor_stop] = transfers[current_stop] + 1;
                    prev[neighbor_stop] = make_pair(current_stop, route_id);
                    q.push(neighbor_stop);
                }
            }
        }
    }

    cout << "未找到路线" << endl;
}


int main() 
{
    string txt_filename = "3_???????_17270?.txt";

    cout << "正在加载数据..." << endl;
    load_txt_data(txt_filename);

    // 构建邻接表
    cout << "正在构建邻接表..." << endl;
    build_adjacency_map();

    int start_stop, end_stop;
    cout << "请输入起始站点ID: ";
    cin >> start_stop;
    cout << "请输入目标站点ID: ";
    cin >> end_stop;

    // 检查站点是否存在
    if (stops_map.find(start_stop) == stops_map.end()) {
        cerr << "起始站点ID不存在: " << start_stop << endl;
        return 1;
    }
    if (stops_map.find(end_stop) == stops_map.end()) {
        cerr << "目标站点ID不存在: " << end_stop << endl;
        return 1;
    }

    // 查找最少换乘路线
    cout << "查找最少换乘路线..." << endl;
    find_min_transfer_route(start_stop, end_stop);

    // 查找最少经过站点路线
    cout << "查找最少经过站点路线..." << endl;
    find_min_stops_route(start_stop, end_stop);

    return 0;
}
