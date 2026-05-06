#include <iostream>
#include <vector>
#include <fstream>
using namespace std;

const int n = 20;
const int m = 20;
vector<vector<int>> maze(n, vector<int>(m));
vector<vector<int>> path(n, vector<int>(m));
int step = 1;
int counte = 0;
const int limit = 100;

// 文件
void load(const string& file) {
    ifstream in(file);
    if (!in.is_open()) {
        cerr << "无法打开文件: " << file << endl;
        exit(1);
    }
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) {
            in >> maze[i][j];
        }
    }
    in.close();
}

// 打印
void print() {
    for (int i = 0; i < n; ++i)
    {
        for (int j = 0; j < m; ++j)
        {
            if (path[i][j] > 0)
            { // 如果是路径上的标记
                cout << path[i][j] << " ";
            }
            else
            {
                cout << maze[i][j] << " ";
            }
        }
        cout << endl;
    }
    cout << endl;
}

// 判断是否是出口
bool exit(int x, int y, int sx, int sy)
{
    return (x == 0 || x == n - 1 || y == 0 || y == m - 1) && maze[x][y] == 0 && !(x == sx && y == sy);
}

// 深度优先搜索探索迷宫
void dfs(int x, int y, int sx, int sy) {
    if (counte >= limit)
        return;

    if (x < 0 || x >= n || y < 0 || y >= m || maze[x][y] != 0 || path[x][y] > 0) {
        return; // 边界条件或撞墙返回
    }

    // 标记当前步数
    path[x][y] = step++;

    // 如果到达出口
    if (exit(x, y, sx, sy))
    {
        cout << "探索解：" << endl;
        print(); // 输出解
        counte++;
    }
    else
    {
        // 探索四个方向
        dfs(x + 1, y, sx, sy); // 下
        dfs(x - 1, y, sx, sy); // 上
        dfs(x, y + 1, sx, sy); // 右
        dfs(x, y - 1, sx, sy); // 左
    }

    // 回溯
    path[x][y] = 0;
    --step;
}

int main()
{
    string file = "maze.txt";

    // 从文件加载迷宫
    load(file);

    // 打印原始迷宫
    cout << "原始迷宫：" << endl;
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) {
            cout << maze[i][j] << " ";
        }
        cout << endl;
    }
    cout << endl;

    // 遍历边界寻找入口
    for (int i = 0; i < n; ++i)
    {
        for (int j = 0; j < m; ++j)
        {
            if (counte >= limit)
                break; // 达到限制，直接停止
            if ((i == 0 || i == n - 1 || j == 0 || j == m - 1) && maze[i][j] == 0)
            {
                cout << "从入口 (" << i << ", " << j << ") 开始探索：" << endl;
                step = 1;
                path.assign(n, vector<int>(m, 0)); // 重置path
                dfs(i, j, i, j); // 找到所有路径
            }
        }
    }

    cout << "探索结束，仅输出前 " << counte << " 个结果。" << endl;
    return 0;
}
