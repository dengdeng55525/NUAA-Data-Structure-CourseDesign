#include <iostream>
#include <fstream>
#include <cstdlib>
#include <ctime>
#include <stdexcept>
#include <vector>
#include <iomanip>
using namespace std;

// 定义客户结构体
struct task
{
    int id;             // 客户唯一标识
    int arrival_time;   // 到达时间
    int type;           // 业务类型（优先级）
    int service_time;   // 办理需要的时间
    int wait_time;      // 等待时间

    task(int i = 0, int at = 0, int ty = 0, int st = 0)
        : id(i), arrival_time(at), type(ty), service_time(st), wait_time(0) {}
};

// 定义链表节点
struct node
{
    task data;
    node* next;
    node(task t) : data(t), next(NULL) {}
};

// 队列,等待用户
struct linked_queue
{
    node* front; // 队首
    node* rear;  // 队尾

    linked_queue() : front(NULL), rear(NULL) {}

    void push(task t);
    void pop_task();
    task peek();
    bool is_empty();
    bool remove_task(int id); // 移除指定id的任务
};

// 服务窗口状态
struct slot
{
    int end_time;           // 完成时间
    int type;               // 当前任务类型
    int id;                 // 窗口编号123
    int current_task_id;    // 当前处理的任务ID-1空闲

    slot(int e = 0, int t = 0, int i = 0, int ct = -1)
        : end_time(e), type(t), id(i), current_task_id(ct) {}
};

//管理窗口的动态数组
struct dynamic_array
{
    slot* data;
    int size;//当前窗口数量
    int capacity;//总容量

    dynamic_array(int cap = 10) : size(0), capacity(cap) {
        data = new slot[capacity];
    }

    ~dynamic_array() {
        delete[] data;
    }

    void push_back(slot s);//末尾加窗口
    void erase(int index);//删除指定index窗口
    slot& get(int index);//获取指定位置窗口
};

// 实现队列的成员函数

// 插入任务，根据优先级插入
void linked_queue::push(task t)
{
    node* new_node = new node(t);
    if (rear == NULL) {
        front = rear = new_node;
    }
    else {
        // 插入时根据优先级（type）排序，业务类型越小优先级越高
        //如果比队首还小,直接做队首
        if (t.type < front->data.type)
        {
            new_node->next = front;
            front = new_node;
        }
        else
        {
            //遍历队列，找到合适位置插入
            node* current = front;
            node* prev = NULL;
            while (current != NULL && current->data.type <= t.type) {
                prev = current;
                current = current->next;
            }
            if (prev == NULL) { // 插入到头部
                new_node->next = front;
                front = new_node;
            }
            else {
                prev->next = new_node;
                new_node->next = current;
                if (current == NULL) { // 插入到尾部
                    rear = new_node;
                }
            }
        }
    }
}

// 弹出队首任务
void linked_queue::pop_task()
{
    if (front == NULL)
    {
        cout << "Queue is empty!" << endl;
        return;
    }
    node* temp = front;
    front = front->next;
    if (front == NULL)
    {
        rear = NULL;
    }
    delete temp;
}

// 查看队首任务
//获取队首客户的信息，但不移除该客户
task linked_queue::peek()
{
    if (front == NULL) 
    {
        cout << "Queue is empty!" << endl;
    }
    return front->data;
}

// 判断队列是否为空
bool linked_queue::is_empty()
{
    return front == NULL;
}

// 移除指定id的任务（模拟客户中途离队）
bool linked_queue::remove_task(int id)
{
    node* current = front;
    node* prev = NULL;
    while (current != NULL) 
    {
        //如果是队首客户，更新front指针
        //否则，更新前一个节点的next指针，跳过当前节点
        if (current->data.id == id)
        {
            if (prev == NULL) 
            { // 移除队首
                front = current->next;
                if (front == NULL) 
                {
                    rear = NULL;
                }
            }
            else 
            {
                prev->next = current->next;
                if (current->next == NULL)
                {
                    rear = prev;
                }
            }
            delete current;
            return true;
        }
        prev = current;
        current = current->next;
    }
    return false;
}

// 实现动态数组的成员函数

void dynamic_array::push_back(slot s)
{
    if (size == capacity)
    {
        //如果当前数组已满，则扩展数组容量为原来的两倍
        capacity *= 2;
        slot* new_data = new slot[capacity];
        //全部移动到新窗口去
        for (int i = 0; i < size; ++i) 
        {
            new_data[i] = data[i];
        }
        delete[] data;
        data = new_data;
    }
    data[size++] = s;
}

void dynamic_array::erase(int index)
{
    for (int i = index; i < size - 1; ++i)
    {
        data[i] = data[i + 1];
    }
    size--;
    //找到窗口进行覆盖
}

slot& dynamic_array::get(int index)
{
    if (index < 0 || index >= size) {
        cout << ("Index out of bounds!") << endl;
    }
    return data[index];
}

// 函数：生成随机任务并写入文件
void generate_tasks(const char* filename, int num_tasks, int max_arrival, int max_service)
{
    ofstream fout(filename);
    if (!fout) {
        cout << "Cannot open file to write tasks!" << endl;
    }

    srand(time(0));
    for (int i = 1; i <= num_tasks; ++i) {
        int arrival_time = rand() % max_arrival; // 到达时间在0到max_arrival之间
        int type = (rand() % 2) + 1; // 业务类型1或2，1为高优先级
        int service_time = (rand() % max_service) + 1; // 服务时间在1到max_service之间
        fout << i << " " << arrival_time << " " << type << " " << service_time << endl;
    }

    fout.close();
}

// 函数：读取任务文件并插入队列
void read_tasks(const char* filename, linked_queue& tasks_queue)
{
    ifstream fin(filename);
    if (!fin) {
        cout << "Cannot open file to read tasks!" << endl;
        return;
    }

    int id, arrival, type, service;
    while (fin >> id >> arrival >> type >> service)
    {
        tasks_queue.push(task(id, arrival, type, service));
    }

    fin.close();
}

int main()
{
    // 生成任务文件
    const char* filename = "tasks.txt";
    int num_tasks = 20;        // 生成20个客户
    int max_arrival = 30;      // 到达时间最大值
    int max_service = 10;      // 服务时间最大值

    generate_tasks(filename, num_tasks, max_arrival, max_service);
    cout << "任务已生成并写入文件 " << filename << endl;

    // 初始化队列并读取任务
    linked_queue tasks;
    read_tasks(filename, tasks);
    cout << "任务已从文件 " << filename << " 读取到队列中。" << endl;

    // 初始化窗口队列
    dynamic_array slots;
    int num_windows = 3; // 窗口数量
    for (int i = 1; i <= num_windows; ++i)
    {
        slots.push_back(slot(0, 0, i)); // 初始化每个窗口为空闲
    }

    // 等待时间统计
    vector<int> wait_times(num_tasks + 1, 0); // wait_times[0] 未使用，客户ID从1开始

    int current_time = 0;  // 当前时间
    int step = 1;          // 步骤编号

    // 使用vector存储所有任务，以便随机选择客户是否离队
    vector<task> all_tasks;

    // 重新读取任务文件到all_tasks
    ifstream fin_all(filename);
    if (!fin_all) {
        cerr << "Cannot open file to read tasks into all_tasks!" << endl;
        return 1;
    }
    int id, arrival, type, service;
    while (fin_all >> id >> arrival >> type >> service) {
        all_tasks.push_back(task(id, arrival, type, service));
    }
    fin_all.close();




    // 队列中已加入的客户ID
    vector<int> queued_ids;

    // 主循环：模拟时间流逝
    while (!tasks.is_empty() || slots.size > 0)//有客户或者存在未完成窗口，则时间流逝
    {
        // 处理当前时间点到达的客户
        while (!tasks.is_empty())
        {
            task current_task = tasks.peek();
            if (current_task.arrival_time > current_time)
            {
                break;
            }
            tasks.pop_task();
            // 将客户加入队列
            // 根据优先级已在push中处理
            queued_ids.push_back(current_task.id);
            // 在这里可以记录客户进入队列的时间，如果需要
            // 例如，all_tasks[current_task.id - 1].wait_time = current_time - current_task.arrival_time;
            // 但等待时间将在服务时计算
            cout << "Step " << step++ << ": 当前时间 " << current_time
                << " - 客户 " << current_task.id << " 到达，业务类型 "
                << current_task.type << "，服务时间 " << current_task.service_time << " 分钟。" << endl;
        }

        // 更新窗口状态，释放已完成的任务
        for (int i = 0; i < slots.size; ++i)
        {
            slot& s = slots.get(i);
            if (s.end_time <= current_time && s.type != 0)
            {
                cout << "Step " << step++ << ": 当前时间 " << current_time
                    << " - 窗口 " << s.id << " 完成任务，任务ID "
                    << s.current_task_id << "，完成时间 " << s.end_time << endl;
                s.type = 0; // 窗口空闲
                s.current_task_id = -1;
            }
        }

        // 处理客户中途离队的情况
        // 遍历队列中的客户，随机决定是否离队
        // 为简单起见，这里以10%的概率让每个等待的客户离队
        if (!queued_ids.empty()) {
            linked_queue temp_queue;
            vector<int> remaining_ids;
            for (size_t q = 0; q < queued_ids.size(); ++q) {
                int q_id = queued_ids[q];
                double prob = (double)rand() / RAND_MAX;
                if (prob < 0.1) { // 10%的概率离队
                    cout << "Step " << step++ << ": 当前时间 " << current_time
                        << " - 客户 " << q_id << " 中途离队。" << endl;
                    // 记录离队的等待时间为当前_time - arrival_time
                    wait_times[q_id] = current_time - all_tasks[q_id - 1].arrival_time;
                }
                else {
                    remaining_ids.push_back(q_id);
                }
            }
            queued_ids = remaining_ids;
        }

        // 分配任务到空闲窗口
        for (int i = 0; i < slots.size; ++i)
        {
            slot& s = slots.get(i);
            if (s.type == 0 && !queued_ids.empty())
            {
                // 查找符合窗口处理能力的客户
                int assigned_index = -1;
                for (size_t q = 0; q < queued_ids.size(); ++q) {
                    int q_id = queued_ids[q];
                    task current_task = all_tasks[q_id - 1];
                    // 判断窗口是否可以处理该业务类型
                    if ((s.id == 1 && current_task.type == 1) ||
                        (s.id == 2 && current_task.type == 2) ||
                        (s.id == 3)) {
                        // 窗口3可以处理任意类型
                        assigned_index = q;
                        break;
                    }
                }
                if (assigned_index != -1) {
                    int q_id = queued_ids[assigned_index];
                    task current_task = all_tasks[q_id - 1];
                    // 分配任务到窗口
                    s.type = current_task.type;
                    s.end_time = current_time + current_task.service_time;
                    s.current_task_id = q_id;
                    // 计算等待时间
                    current_task.wait_time = current_time - current_task.arrival_time;
                    wait_times[q_id] = current_task.wait_time;
                    cout << "Step " << step++ << ": 当前时间 " << current_time
                        << " - 分配任务，客户ID " << q_id << "（类型 "
                        << current_task.type << "）到窗口 " << s.id
                        << "，预计完成时间 " << s.end_time
                        << "，等待时间 " << current_task.wait_time << " 分钟。" << endl;
                    // 从队列中移除该客户
                    queued_ids.erase(queued_ids.begin() + assigned_index);
                }
            }
        }

        // 增加时间
        current_time++;

        // 终止条件：所有窗口空闲且队列为空
        bool all_slots_free = true;
        for (int i = 0; i < slots.size; ++i) {
            if (slots.get(i).type != 0) {
                all_slots_free = false;
                break;
            }
        }
        if (all_slots_free && tasks.is_empty()) {
            break;
        }
    }

    // 处理剩余窗口任务，直到所有任务完成
    bool tasks_remaining = true;
    while (tasks_remaining)
    {
        // 更新窗口状态，释放已完成的任务
        for (int i = 0; i < slots.size; ++i)
        {
            slot& s = slots.get(i);
            if (s.end_time <= current_time && s.type != 0)
            {
                cout << "Step " << step++ << ": 当前时间 " << current_time
                    << " - 窗口 " << s.id << " 完成任务，任务ID "
                    << s.current_task_id << "，完成时间 " << s.end_time << endl;
                s.type = 0; // 窗口空闲
                s.current_task_id = -1;
            }
        }

        // 增加时间
        current_time++;

        // 检查是否还有任务在窗口中处理
        tasks_remaining = false;
        for (int i = 0; i < slots.size; ++i) {
            if (slots.get(i).type != 0) {
                tasks_remaining = true;
                break;
            }
        }
    }

    // 输出每位客户的等待时间
    cout << "\n各客户的等待时间：" << endl;
    cout << left << setw(10) << "客户ID" << setw(15) << "到达时间"
        << setw(10) << "业务类型" << setw(15) << "服务时间"
        << setw(15) << "等待时间" << endl;
    for (size_t i = 0; i < all_tasks.size(); ++i) {
        int cid = all_tasks[i].id;
        cout << left << setw(10) << cid
            << setw(15) << all_tasks[i].arrival_time
            << setw(10) << all_tasks[i].type
            << setw(15) << all_tasks[i].service_time
            << setw(15) << wait_times[cid] << endl;
    }

    return 0;
}
