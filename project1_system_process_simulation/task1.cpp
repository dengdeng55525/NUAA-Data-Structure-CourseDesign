#define _CRT_SECURE_NO_WARNINGS

#include <windows.h>
#include <tlhelp32.h>
#include <psapi.h>
#include <iostream>
#include <string>
#include <ctime>
#include <iomanip>
#include <map>

using namespace std;

// 将 WCHAR* 转换为 string 格式，进程名称是wchar格式的
std::string widechar_to_string(const WCHAR* wstr)
{
    if (!wstr)
        return "";

    int size_needed = WideCharToMultiByte(CP_UTF8, 0, wstr, -1, NULL, 0, NULL, NULL);
    if (size_needed == 0)
        return "";

    std::string strTo(size_needed - 1, 0); // -1 去掉终止符
    WideCharToMultiByte(CP_UTF8, 0, wstr, -1, &strTo[0], size_needed, NULL, NULL);
    return strTo;
}

// 定义单向链表节点结构，用于存储当前活动进程
struct active_process {
    int pid;               // 进程ID
    string name;           // 进程名
    int duration;          // 持续时间（秒）
    int memory;         // 内存使用（字节）
    active_process* next;  // 指向下一个节点
};

// 定义双向链表节点结构，用于存储已结束进程
struct ended_process {
    string name;            // 进程名
    int duration;           // 持续时间（秒）
    time_t end_time;        // 结束时间
    time_t start_time;      // 开始时间
    ended_process* prev;    // 指向前一个节点
    ended_process* next;    // 指向下一个节点
};

// 向单向链表中添加或更新活动进程，并按内存从大到小排序
active_process* add_or_update_active_process(
    active_process* head,
    int pid,
    const string& name,
    SIZE_T memory,
    time_t start_time,
    map<int, time_t>& process_start_times) //由于时间一直变不好获取，获取pid对于时间的映射
{
    active_process* prev = NULL;
    active_process* curr = head;
    active_process* target = NULL;

    // 查找是否已存在该进程，则进行内存更新
    while (curr) {
        if (curr->pid == pid) {
            target = curr;
            break;
        }
        prev = curr;
        curr = curr->next;
    }

    if (target) {
        // 更新内存使用
        target->memory = memory;
    }
    else {
        // 新进程，创建节点
        target = new active_process;
        target->pid = pid;
        target->name = name;
        target->duration = 0;
        target->memory = memory;
        target->next = NULL;

        // 插入到链表中，按内存从大到小排序
        if (!head || memory > head->memory) {
            target->next = head;
            head = target;
        }//比头还大就当头
        else {
            active_process* current = head;
            while (current->next && current->next->memory >= memory) {
                current = current->next;
            }
            target->next = current->next;
            current->next = target;
        }//否则找到某点插入

        // 记录进程的启动时间
        process_start_times[pid] = start_time;
    }

    return head;
}

// 从单向链表中移除指定进程，并返回移除的进程节点
active_process* remove_active_process(active_process* head, int pid, active_process*& removed_process) {
    active_process* prev = NULL;
    active_process* curr = head;

    while (curr && curr->pid != pid) {//找到要移除的pid
        prev = curr;
        curr = curr->next;
    }

    if (!curr) {//无头
        removed_process = NULL;
        return head;
    }

    if (!prev) {//现在的
        head = curr->next;
    }
    else {
        prev->next = curr->next;
    }

    curr->next = NULL;
    removed_process = curr;
    return head;
}

// 更新所有活动进程的持续时间,所有进程时间加一

void update_durations(active_process* head) {
    active_process* curr = head;
    while (curr) {
        curr->duration++;
        curr = curr->next;
    }
}

// 打印当前活动进程列表
void print_active_processes(active_process* head) {
    cout << "当前活动进程: \n";
    active_process* curr = head;
    while (curr) {
        cout << "进程名: " << curr->name
            << ", PID: " << curr->pid
            << ", 持续时间: " << curr->duration << "s"
            << ", 内存使用: " << (curr->memory / 1024) << "KB\n";
        curr = curr->next;
    }
}

// 向双向链表中添加已结束进程，并按持续时间从小到大排序
ended_process* add_ended_process(ended_process* head, ended_process*& tail, const string& name, int duration, time_t start_time) {
    time_t now = time(NULL); // 结束时间
    ended_process* new_process = new ended_process;
    new_process->name = name;
    new_process->duration = duration;
    new_process->end_time = now;
    new_process->start_time = start_time;
    new_process->prev = NULL;
    new_process->next = NULL;
    //和之前一样进行排序
    if (!head || duration < head->duration) {
        new_process->next = head;
        if (head) 
            head->prev = new_process;
        head = new_process;
        if (!tail) 
            tail = new_process;
        return head;
    }

    ended_process* curr = head;
    while (curr->next && curr->next->duration <= duration) {
        curr = curr->next;
    }

    new_process->next = curr->next;
    new_process->prev = curr;
    if (curr->next)
        curr->next->prev = new_process;
    curr->next = new_process;

    if (!new_process->next)
        tail = new_process;

    return head;
}

// 打印已结束进程列表
void print_ended_processes(ended_process* head) {
    cout << "已结束进程: \n";
    ended_process* curr = head;
    while (curr) {
        struct tm end_timeinfo, start_timeinfo;
        localtime_s(&end_timeinfo, &curr->end_time);
        localtime_s(&start_timeinfo, &curr->start_time);
        cout << "进程名: " << curr->name
            << ", 持续时间: " << curr->duration << "s"
            << ", 开始时间: " << put_time(&start_timeinfo, "%Y-%m-%d %H:%M:%S")
            << ", 结束时间: " << put_time(&end_timeinfo, "%Y-%m-%d %H:%M:%S") << "\n";
        curr = curr->next;
    }
}

// 获取当前系统的进程列表
bool get_current_processes(map<int, pair<string, int> >& processes, map<int, time_t>& process_start_times_map) {
    // 创建一个快照，用于获取当前系统中的所有进程信息
    HANDLE h_snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (h_snapshot == INVALID_HANDLE_VALUE) {
        // 如果快照创建失败，则返回 false
        return false;
    }

    PROCESSENTRY32 pe; // 定义进程信息结构体
    pe.dwSize = sizeof(PROCESSENTRY32); // 设置结构体大小，必须初始化，否则 API 调用可能失败

    // 获取第一个进程的信息，如果失败，则关闭快照并返回 false
    if (!Process32First(h_snapshot, &pe)) {
        CloseHandle(h_snapshot);
        return false;
    }

    do {
        // 将 DWORD 类型的进程 ID 转换为 int 类型
        int pid = static_cast<int>(pe.th32ProcessID);

        // 将宽字符的进程名（pe.szExeFile）转换为string
        string name = widechar_to_string(pe.szExeFile);

        // 初始化变量用于存储进程的内存使用情况
        SIZE_T memory = 0;

        // 打开指定进程，获取其句柄（需要 PROCESS_QUERY_INFORMATION 和 PROCESS_VM_READ 权限）
        HANDLE h_process = OpenProcess(PROCESS_QUERY_INFORMATION | PROCESS_VM_READ, FALSE, static_cast<DWORD>(pid));
        if (h_process) {
            // 定义用于存储进程内存信息的结构体
            PROCESS_MEMORY_COUNTERS pmc;
            if (GetProcessMemoryInfo(h_process, &pmc, sizeof(pmc))) {
                // 获取当前进程的工作集内存（以字节为单位）
                memory = pmc.WorkingSetSize;
            }
            // 关闭进程句柄
            CloseHandle(h_process);
        }

        // 初始化变量用于存储进程的启动时间
        time_t start_time = 0;

        // 打开进程以获取其创建时间（需要 PROCESS_QUERY_INFORMATION 权限）
        HANDLE h_process_for_time = OpenProcess(PROCESS_QUERY_INFORMATION, FALSE, static_cast<DWORD>(pid));
        if (h_process_for_time) {
            FILETIME ft_creation, ft_exit, ft_kernel, ft_user;
            if (GetProcessTimes(h_process_for_time, &ft_creation, &ft_exit, &ft_kernel, &ft_user)) {
                // 转换 FILETIME（100 纳秒为单位，从 1601 年开始）到 time_t（从 1970 年开始，以秒为单位）
                ULARGE_INTEGER ull;
                ull.LowPart = ft_creation.dwLowDateTime;
                ull.HighPart = ft_creation.dwHighDateTime;
                start_time = (ull.QuadPart / 10000000ULL) - 11644473600ULL; // 转换到 Unix 时间戳
            }
            // 关闭进程句柄
            CloseHandle(h_process_for_time);
        }

        // 存储当前进程的基本信息，包括进程名和内存使用量
        processes[pid] = make_pair(name, static_cast<int>(memory));

        // 如果该进程是第一次出现，记录其启动时间
        if (process_start_times_map.find(pid) == process_start_times_map.end()) {
            process_start_times_map[pid] = start_time;
        }

    } while (Process32Next(h_snapshot, &pe)); // 获取下一个进程的信息，直到枚举完所有进程

    // 关闭快照句柄，释放资源
    CloseHandle(h_snapshot);

    // 返回 true 表示成功获取了所有进程信息
    return true;
}


int main() {
    active_process* active_head = NULL; // 当前活动进程的链表头
    ended_process* ended_head = NULL;   // 已结束进程的链表头
    ended_process* ended_tail = NULL;   // 已结束进程的链表尾

    // 记录进程启动时间
    map<int, time_t> process_start_times;

    // 记录前一次的进程列表
    map<int, pair<string, int> > previous_processes;//<pid，<内存名，内存用量>>

    // 程序将持续的时间（例如10秒）
    int total_duration = 10;

    for (int i = 0; i < total_duration; ++i)
    {
        system("cls"); // 清屏 

        // 获取当前时间
        time_t now = time(NULL);
        struct tm local_time;
        localtime_s(&local_time, &now);

        cout << "当前时间: " << put_time(&local_time, "%Y-%m-%d %H:%M:%S") << endl;

        // 获取当前系统的进程列表存在map里
        map<int, pair<string, int> > current_processes;
        if (!get_current_processes(current_processes, process_start_times)) {
            cout << "无法获取进程信息。" << endl;
            return 1;
        }

        // 更新活动进程链表
        
        // 首先，更新持续时间
        update_durations(active_head);

        // 检查哪些进程是新的，哪些是持续存在的
        //迭代所有存current的map，将他们加入链表
        for (map<int, pair<string, int> >::iterator it = current_processes.begin(); it != current_processes.end(); ++it) {
            int pid = it->first;
            string name = it->second.first;
            int memory = it->second.second;

            active_head = add_or_update_active_process(active_head, pid, name, memory, process_start_times[pid], process_start_times);
        }

        // 检查哪些进程已经结束
        //遍历上一次记录的所有进程,对每个进程检查它是否仍然存在于 current_processe当前进程列表中,如果 current_processes 中找不到该 pid，说明这个进程已经结束。
        map<int, pair<string, int> >::iterator it_prev = previous_processes.begin();
        for (it_prev; it_prev != previous_processes.end(); ++it_prev) {
            int pid = it_prev->first;
            if (current_processes.find(pid) == current_processes.end()) {//找不到则返回end
                // 进程已结束，移除节点，加入到双向链表中
                active_process* removed_process = NULL;
                active_head = remove_active_process(active_head, pid, removed_process);
                if (removed_process) {
                    // 获取结束时间和持续时间
                    //定义的map此时就能从pid找到时间了
                    time_t start_time = process_start_times[pid];
                    int duration = removed_process->duration;

                    ended_head = add_ended_process(ended_head, ended_tail, removed_process->name, duration, start_time);
                    delete removed_process;

                    // 从启动时间记录中移除
                    process_start_times.erase(pid);
                }
                    // 添加到已结束进程链表
            }
        }

        // 更新前一次的进程列表
        previous_processes = current_processes;

        // 打印活动进程
        print_active_processes(active_head);

        // 打印已结束进程
        print_ended_processes(ended_head);

        cout << "\n正在更新，请等待..." << endl;
        Sleep(1000); // 等待1秒钟
    }

    // 检查总时间结束后是否仍有活动进程
    if (active_head) {
        cout << "\n到达 " << total_duration << " 秒，以下为未完成的活动进程信息:\n";
        print_active_processes(active_head);
    }

    // 释放活动进程链表内存
    active_process* curr_active = active_head;
    while (curr_active) {
        active_process* temp = curr_active;
        curr_active = curr_active->next;
        delete temp;
    }

    // 释放已结束进程链表内存
    ended_process* curr_ended = ended_head;
    while (curr_ended) {
        ended_process* temp = curr_ended;
        curr_ended = curr_ended->next;
        delete temp;
    }

    return 0;
}
