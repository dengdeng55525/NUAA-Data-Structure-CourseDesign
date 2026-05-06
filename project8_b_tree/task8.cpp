#include <iostream>
#include <fstream>
#include <sstream>
#include <cstdlib>
#include <cstdio>
#include <cstring>
#include <queue>
#include <iomanip>
#include <cmath>
using namespace std;

// 定义阶数 m=4
#define M 4

// 关键字类型
typedef int key_type;

// B-树节点结构
struct btree_node {
    int key_count;               // 当前节点的关键字数量
    key_type keys[M - 1];        // 关键字数组 (最多 3 个)
    btree_node* children[M];     // 子节点指针数组 (最多 4 个)
    bool is_leaf;                // 是否为叶子节点
    btree_node* parent;          // 指向父节点的指针

    // 构造函数
    btree_node(bool leaf = true, btree_node* par = NULL);
};

// B-树类
class btree {
private:
    btree_node* root;  // 根节点

    // 私有成员函数声明
    void insert_non_full(btree_node* node, key_type key);
    void split_child(btree_node* parent, int index);
    bool search(btree_node* node, key_type key) const;
    int find_key(btree_node* node, key_type key) const;
    void remove_from_leaf(btree_node* node, int idx);
    key_type get_pred(btree_node* node, int idx) const;
    key_type get_succ(btree_node* node, int idx) const;
    void remove_from_non_leaf(btree_node* node, int idx);
    void fill(btree_node* node, int idx);
    void borrow_from_prev(btree_node* node, int idx);
    void borrow_from_next(btree_node* node, int idx);
    void merge(btree_node* node, int idx);
    void remove_key_recursive(btree_node* node, key_type key);
    void print_btree_recursive(btree_node* node, int level, string indent, bool last) const;

public:
    // 构造函数
    btree();

    // 公有成员函数
    void insert_key(key_type key);
    bool search_key(key_type key) const;
    void remove_key(key_type key);
    void print_btree() const;
};


// 初始化节点
btree_node::btree_node(bool leaf, btree_node* par) 
{
    key_count = 0;
    is_leaf = leaf;
    parent = par;
    for (int i = 0; i < M; ++i) {
        children[i] = NULL;
    }
}

// B-树类构造函数
btree::btree() {
    root = NULL;
}

// 在非满节点中插入关键字
void btree::insert_non_full(btree_node* node, key_type key)
{
    int i = node->key_count - 1;
    //如果当前节点是叶子节点，直接在节点中找到合适的位置插入关键字
    if (node->is_leaf) {
        // 在叶子节点中找到插入位置
        while (i >= 0 && node->keys[i] > key) {
            node->keys[i + 1] = node->keys[i];
            i--;
        }
        node->keys[i + 1] = key;
        node->key_count += 1;
    }
    else {
        // 在非叶子节点中找到子节点进行插入
        while (i >= 0 && node->keys[i] > key)
            i--;
        i++;
        if (node->children[i]->key_count == M - 1) {
            // 如果子节点已满，先分裂
            split_child(node, i);
            if (node->keys[i] < key)
                i++;
        }
        //在找到合适位置进行插入
        insert_non_full(node->children[i], key);
    }
}

// 分裂子节点
void btree::split_child(btree_node* parent, int index)
{

    btree_node* y = parent->children[index];//要分裂的子节点
    btree_node* z = new btree_node(y->is_leaf, parent);//创建新节点，leaf类型和和y一样
    z->key_count = (M - 1) / 2;

    // 拷贝 y 的后半部分关键字到 z
    for (int j = 0; j < z->key_count; ++j)
        z->keys[j] = y->keys[j + (M + 1) / 2];

    y->key_count = (M - 1) / 2;

    // 如果 y 不是叶子节点，也要拷贝子节点指针
    if (!y->is_leaf) 
    {
        for (int j = 0; j < z->key_count + 1; ++j) 
        {
            z->children[j] = y->children[j + (M + 1) / 2];
            if (z->children[j] != NULL)
                z->children[j]->parent = z;
        }
    }



    // 在 parent 中插入新的关键字和子节点
    //关键字
    for (int j = parent->key_count; j > index; --j) 
    {
        parent->children[j + 1] = parent->children[j];
    }
    parent->children[index + 1] = z;
    //子节点
    for (int j = parent->key_count - 1; j >= index; --j)
    {
        parent->keys[j + 1] = parent->keys[j];
    }
    parent->keys[index] = y->keys[(M - 1) / 2];
    parent->key_count += 1;
}

// 查找关键字
bool btree::search(btree_node* node, key_type key) const
{
    int i = 0;
    while (i < node->key_count && key > node->keys[i])
        i++;
    if (i < node->key_count && node->keys[i] == key)
        return true;
    if (node->is_leaf)
        return false;
    return search(node->children[i], key);//逐层递归寻找
}

// 找到关键字在节点中的索引
int btree::find_key(btree_node* node, key_type key) const 
{
    int idx = 0;
    while (idx < node->key_count && node->keys[idx] < key)
        ++idx;
    return idx;
}

// 从叶子节点中删除关键字
void btree::remove_from_leaf(btree_node* node, int idx)
{
    for (int i = idx + 1; i < node->key_count; ++i)
        node->keys[i - 1] = node->keys[i];
    node->key_count -= 1;
}

// 获取前驱关键字
key_type btree::get_pred(btree_node* node, int idx) const
{
    //反正已经知道索引，那就从从根节点一直向下深挖
    //一直向下深挖知道选到最大的比node值最小的哪一个
    btree_node* cur = node->children[idx];
    while (!cur->is_leaf)
        cur = cur->children[cur->key_count];
    return cur->keys[cur->key_count - 1];
}

// 获取后继关键字
key_type btree::get_succ(btree_node* node, int idx) const {
    btree_node* cur = node->children[idx + 1];
    while (!cur->is_leaf)
        cur = cur->children[0];
    return cur->keys[0];
}

// 从非叶子节点中删除关键字
void btree::remove_from_non_leaf(btree_node* node, int idx)
{
    //获取当前节点中要删除的关键字 key = node->keys[idx]
    key_type key = node->keys[idx];


    //如果左子节点 children[idx] 的 key_count 大于或等于(M + 1) / 2，则存在足够的关键字可以从中借用。
    //    调用 get_pred 获取前驱关键字 pred
    //    用 pred 替换当前节点的关键字 key
    //    递归删除前驱关键字 pred
    //父亲下来兄弟上去
    if (node->children[idx]->key_count >= (M + 1) / 2) 
    {
        // 找到前驱
        key_type pred = get_pred(node, idx);
        node->keys[idx] = pred;
        remove_key_recursive(node->children[idx], pred);
    }

    //如果左子节点关键字数不足，但右子节点 children[idx + 1] 的 key_count 大于或等于(M + 1) / 2，则存在足够的关键字可以从中借用。
    //    调用 get_succ 获取后继关键字 succ
    //    用 succ 替换当前节点的关键字 key
    //    递归删除后继关键字 succ
    else if (node->children[idx + 1]->key_count >= (M + 1) / 2) 
    {
        // 找到后继
        key_type succ = get_succ(node, idx);
        node->keys[idx] = succ;
        remove_key_recursive(node->children[idx + 1], succ);
    }

    //父亲和兄弟都不富裕，就合并在删除
    else {
        // 合并子节点
        merge(node, idx);
        remove_key_recursive(node->children[idx], key);
    }
}

// 填充子节点
//如果子节点关键字数不足，尝试从相邻的兄弟节点借一个关键字；如果借用失败，则合并子节点
void btree::fill(btree_node* node, int idx) 
{
    //检查左右兄弟关键字是否足够
    if (idx != 0 && node->children[idx - 1]->key_count >= (M + 1) / 2)
        borrow_from_prev(node, idx);
    else if (idx != node->key_count && node->children[idx + 1]->key_count >= (M + 1) / 2)
        borrow_from_next(node, idx);
    else {
        if (idx != node->key_count)
            merge(node, idx);
        else
            merge(node, idx - 1);
    }
}

// 从前一个子节点借一个关键字
void btree::borrow_from_prev(btree_node* node, int idx) 
{
    btree_node* child = node->children[idx];
    btree_node* sibling = node->children[idx - 1];

    for (int i = child->key_count - 1; i >= 0; --i)
        child->keys[i + 1] = child->keys[i];
    //全部向右移位腾出空间
    //如果 child 不是叶子节点，将子节点指针也向右移动一位
    if (!child->is_leaf) {
        for (int i = child->key_count; i >= 0; --i)
            child->children[i + 1] = child->children[i];
    }

    //将父节点 node 的关键字 keys[idx -1] 移动到子节点 child 的最左端
    child->keys[0] = node->keys[idx - 1];
    if (!child->is_leaf)
        child->children[0] = sibling->children[sibling->key_count];

    //将兄弟节点 sibling 的最后一个关键字移动到父节点的关键字 keys[idx -1]
    node->keys[idx - 1] = sibling->keys[sibling->key_count - 1];


    //变换统计次数
    child->key_count += 1;
    sibling->key_count -= 1;
}

// 从后一个子节点借一个关键字
void btree::borrow_from_next(btree_node* node, int idx) {
    btree_node* child = node->children[idx];
    btree_node* sibling = node->children[idx + 1];

    
    child->keys[child->key_count] = node->keys[idx];
    if (!child->is_leaf)
        child->children[child->key_count + 1] = sibling->children[0];

    
    node->keys[idx] = sibling->keys[0];

    
    for (int i = 1; i < sibling->key_count; ++i)
        sibling->keys[i - 1] = sibling->keys[i];
    if (!sibling->is_leaf) {
        for (int i = 1; i <= sibling->key_count; ++i)
            sibling->children[i - 1] = sibling->children[i];
    }

    child->key_count += 1;
    sibling->key_count -= 1;
}

// 合并两个子节点
//合并当前节点 node 的第 idx 个子节点 child 与其右兄弟节点 sibling
void btree::merge(btree_node* node, int idx) {
    btree_node* child = node->children[idx];
    btree_node* sibling = node->children[idx + 1];
    //中间关键字位置
    int t = (M + 1) / 2;

    //兄弟节点移到子节点
    child->keys[t - 1] = node->keys[idx];

    for (int i = 0; i < sibling->key_count; ++i)
        child->keys[i + t] = sibling->keys[i];

    if (!child->is_leaf)
    {
        for (int i = 0; i <= sibling->key_count; ++i) {
            child->children[i + t] = sibling->children[i];
            if (child->children[i + t] != NULL)
                child->children[i + t]->parent = child;
        }
    }

    //更新子节点关键字次数
    child->key_count += sibling->key_count + 1;

    //父节点移除关键字和指针
    for (int i = idx + 1; i < node->key_count; ++i) 
    {
        node->keys[i - 1] = node->keys[i];
        node->children[i] = node->children[i + 1];
    }
    node->children[node->key_count] = NULL;
    node->key_count -= 1;

    // 删除合并后的兄弟节点
    delete sibling;
}

// 递归删除关键字
void btree::remove_key_recursive(btree_node* node, key_type key) {
    int idx = find_key(node, key);
    //依次删除叶子节点和非叶子节点
    if (idx < node->key_count && node->keys[idx] == key) 
    {
        if (node->is_leaf)
            remove_from_leaf(node, idx);
        else
            remove_from_non_leaf(node, idx);
    }
    else {
        if (node->is_leaf) 
        {
            cout << "Key " << key << " not found in the B-Tree." << endl;
            return;
        }

        bool flag = (idx == node->key_count);
        //确保目标子节点 children[idx] 至少有 (M+1)/2 - 1 个关键字
        //如果目标子节点关键字数不足，调用 fill 函数进行填充（通过借用或合并）。
        if (node->children[idx]->key_count < (M + 1) / 2 - 1)
            fill(node, idx);

        //递归逐层删除
        if (flag && idx > node->key_count)
            remove_key_recursive(node->children[idx - 1], key);
        else
            remove_key_recursive(node->children[idx], key);
    }
}

// 打印B-Tree结构
void btree::print_btree_recursive(btree_node* node, int level, string indent, bool last) const 
{
    //btree_node* node：当前正在打印的节点
    //int level：当前节点所在的层级（根节点为0）
    //string indent：用于缩进的字符串，表示当前节点的前置空格和符号
    //bool last：指示当前节点是否为其父节点的最后一个子节点，用于决定打印 └─ 还是 ├─
    if (node != NULL) 
    {
        //打印当前节点
        cout << indent;
        if (level > 0) {
            if (last)
                cout << "└─ ";
            else
                cout << "├─ ";
        }
        cout << "[Layer " << level << "] Keys: ";
        for (int i = 0; i < node->key_count; ++i)
            cout << node->keys[i] << " ";
        cout << endl;
        //改进缩进符号
        string new_indent = indent;
        if (level > 0) {
            if (last)
                new_indent += "    ";
            else
                new_indent += "│   ";
        }

        //递归打印，每层
        for (int i = 0; i < node->key_count + 1; ++i)
        {
            if (node->children[i] != NULL)
            {
                print_btree_recursive(node->children[i], level + 1, new_indent, i == node->key_count);
            }
        }
    }
}

// 插入关键字的外部接口
void btree::insert_key(key_type key)
{
    if (root == NULL) {
        // 如果树为空，创建根节点
        root = new btree_node();
        root->keys[0] = key;
        root->key_count = 1;
    }
    else
    {
        if (root->key_count == M - 1)
        {
            // 根节点已满，需要分裂
            btree_node* new_root = new btree_node(false);
            new_root->children[0] = root;
            root->parent = new_root;
            split_child(new_root, 0);
            int i = 0;
            if (new_root->keys[0] < key)
                i++;
            insert_non_full(new_root->children[i], key);
            root = new_root;
        }
        else {
            insert_non_full(root, key);
        }
    }
}

// 查找关键字的外部接口
bool btree::search_key(key_type key) const {
    if (root == NULL)
        return false;
    return search(root, key);
}

// 删除关键字的外部接口
void btree::remove_key(key_type key)
{
    if (!root) {
        cout << "B-Tree is empty. Cannot delete key " << key << "." << endl;
        return;
    }

    remove_key_recursive(root, key);

    // 如果根节点的关键字数为0，更新根节点
    if (root->key_count == 0)//如果根节点的 key_count 为0，且根节点不是叶子节点，说明树的高度减
    {//找到根节点让他变为leaf
        btree_node* tmp = root;
        if (root->is_leaf)
            root = NULL;
        else
        {
            root = root->children[0];
            root->parent = NULL;
        }
        delete tmp;
    }
}

// 打印 B-Tree 结构，垂直、层次状输出
void btree::print_btree() const {
    if (!root) {
        cout << "B-Tree is empty." << endl;
        return;
    }

    print_btree_recursive(root, 0, "", true);
    cout << endl;
}

// 显示菜单
void display_menu() {
    cout << "=== B-Tree 操作菜单 ===" << endl;
    cout << "1. 插入关键字 (INSERT)" << endl;
    cout << "2. 删除关键字 (DELETE)" << endl;
    cout << "3. 查找关键字 (SEARCH)" << endl;
    cout << "4. 显示 B-Tree 结构" << endl;
    cout << "5. 从文件读取命令" << endl;
    cout << "6. 退出" << endl;
    cout << "请输入选项 (1-6): ";
}

// 主函数
int main() {
    btree my_tree;
    cout << "您所构建的b-树的阶数是" << M << endl;
    while (true) {
        display_menu();
        
        int choice;
        cin >> choice;

        if (choice == 1) { // 插入
            int key;
            cout << "请输入要插入的关键字 (整数): ";
            cin >> key;
            my_tree.insert_key(key);
            cout << "插入 " << key << " 后的 B-Tree:" << endl;
            my_tree.print_btree();
        }
        else if (choice == 2) { // 删除
            int key;
            cout << "请输入要删除的关键字 (整数): ";
            cin >> key;
            my_tree.remove_key(key);
            cout << "删除 " << key << " 后的 B-Tree:" << endl;
            my_tree.print_btree();
        }
        else if (choice == 3) { // 查找
            int key;
            cout << "请输入要查找的关键字 (整数): ";
            cin >> key;
            bool found = my_tree.search_key(key);
            if (found)
                cout << "关键字 " << key << " 在 B-Tree 中找到。" << endl;
            else
                cout << "关键字 " << key << " 不在 B-Tree 中。" << endl;
            cout << endl;
        }
        else if (choice == 4) { // 显示
            my_tree.print_btree();
        }
        else if (choice == 5) { // 从文件读取
            string filename;
            cout << "请输入输入文件名 (例如 input.txt): ";
            cin >> filename;
            ifstream fin(filename.c_str());
            if (!fin.is_open()) {
                cout << "无法打开文件: " << filename << endl;
                continue;
            }

            string line;
            while (getline(fin, line))
            {
                if (line.empty())
                    continue;
                string cmd;
                int value;
                istringstream iss(line);
                iss >> cmd >> value;

                if (cmd == "INSERT") {
                    cout << "\n[COMMAND] INSERT " << value << endl;
                    my_tree.insert_key(value);
                    my_tree.print_btree();
                }
                else if (cmd == "DELETE") {
                    cout << "\n[COMMAND] DELETE " << value << endl;
                    my_tree.remove_key(value);
                    my_tree.print_btree();
                }
                else if (cmd == "SEARCH") {
                    cout << "\n[COMMAND] SEARCH " << value << endl;
                    bool found = my_tree.search_key(value);
                    if (found)
                        cout << "[SEARCH RESULT] Key " << value << " found." << endl;
                    else
                        cout << "[SEARCH RESULT] Key " << value << " not found." << endl;
                    cout << endl;
                }
                else {
                    cout << "未知命令: " << cmd << endl;
                }
            }
            fin.close();
            cout << "文件 " << filename << " 读取完成。" << endl;
        }
        else if (choice == 6) { // 退出
            cout << "退出程序。" << endl;
            break;
        }
        else {
            cout << "无效的选项，请重新输入。" << endl;
        }
    }

    return 0;
}
