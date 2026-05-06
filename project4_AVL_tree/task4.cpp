#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>

using namespace std;

struct Node {
    int val;
    Node* l;
    Node* r;
    int h;

    Node(int x) : val(x), l(nullptr), r(nullptr), h(1) {}
};

int height(Node* n);
int balance(Node* n);
Node* rotateR(Node* y);
Node* rotateL(Node* x);
Node* insert(Node* n, int key);
bool find(Node* n, int key);
Node* remove(Node* root, int key);
Node* minNode(Node* n);
vector<int> primes(int max);
void task1(Node*& tree, const vector<int>& p);
void task2(Node*& tree, const vector<int>& p);
void task3(Node*& tree);

int height(Node* n) {
    return n ? n->h : 0;
}

// 计算平衡因子
int balance(Node* n) {
    return n ? height(n->l) - height(n->r) : 0;
}

// 右旋操作
Node* rotateR(Node* y) {
    Node* x = y->l;
    Node* t = x->r;

    // 旋转
    x->r = y;
    y->l = t;

    // 更新高度
    y->h = max(height(y->l), height(y->r)) + 1;
    x->h = max(height(x->l), height(x->r)) + 1;

    return x;
}

// 左旋操作
Node* rotateL(Node* x) {
    Node* y = x->r;
    Node* t = y->l;

    // 旋转
    y->l = x;
    x->r = t;

    // 更新高度
    x->h = max(height(x->l), height(x->r)) + 1;
    y->h = max(height(y->l), height(y->r)) + 1;

    return y;
}

// 获取右子树最小值节点
Node* minNode(Node* n) {
    Node* cur = n;
    while (cur && cur->l)
        cur = cur->l;
    return cur;
}

// 插入操作
Node* insert(Node* n, int key) {
    if (!n) return new Node(key);

    if (key < n->val)
        n->l = insert(n->l, key);
    else if (key > n->val)
        n->r = insert(n->r, key);
    else
        return n; // 重复值不插入

    // 更新当前节点的高度
    n->h = 1 + max(height(n->l), height(n->r));

    // 检查平衡
    int bal = balance(n);

    // 左左情况
    if (bal > 1 && key < n->l->val)
        return rotateR(n);

    // 右右情况
    if (bal < -1 && key > n->r->val)
        return rotateL(n);

    // 左右情况
    if (bal > 1 && key > n->l->val) {
        n->l = rotateL(n->l);
        return rotateR(n);
    }

    // 右左情况
    if (bal < -1 && key < n->r->val) {
        n->r = rotateR(n->r);
        return rotateL(n);
    }

    return n;
}

// 查找操作
bool find(Node* n, int key) {
    if (!n)
        return false;
    if (key == n->val)
        return true;
    else if (key < n->val)
        return find(n->l, key);
    else
        return find(n->r, key);
}

// 删除操作
Node* remove(Node* root, int key) {
    if (!root)
        return root;

    if (key < root->val)
        root->l = remove(root->l, key);
    else if (key > root->val)
        root->r = remove(root->r, key);
    else {
        if (!root->l || !root->r) {
            Node* temp = root->l ? root->l : root->r;
            if (!temp) {
                temp = root;
                root = nullptr;
            }
            else {
                *root = *temp;
            }
            delete temp;
        }
        else {
            Node* temp = minNode(root->r);
            root->val = temp->val;
            root->r = remove(root->r, temp->val);
        }
    }

    if (!root)
        return root;

    // 更新当前节点的高度
    root->h = max(height(root->l), height(root->r)) + 1;

    // 检查平衡
    int bal = balance(root);

    // 左左情况
    if (bal > 1 && balance(root->l) >= 0)
        return rotateR(root);

    // 右右情况
    if (bal < -1 && balance(root->r) <= 0)
        return rotateL(root);

    // 左右情况
    if (bal > 1 && balance(root->l) < 0) {
        root->l = rotateL(root->l);
        return rotateR(root);
    }

    // 右左情况
    if (bal < -1 && balance(root->r) > 0) {
        root->r = rotateR(root->r);
        return rotateL(root);
    }

    return root;
}

// 获取1-10000范围内的质数
vector<int> primes(int max) {
    vector<bool> isP(max + 1, true);
    isP[0] = isP[1] = false;
    for (int i = 2; i * i <= max; ++i) {
        if (isP[i]) {
            for (int j = i * i; j <= max; j += i)
                isP[j] = false;
        }
    }
    vector<int> p;
    for (int i = 2; i <= max; ++i) {
        if (isP[i])
            p.push_back(i);
    }
    return p;
}

// 任务1: 查询200-300的质数是否在树中
void task1(Node*& tree, const vector<int>& p) {
    ofstream out("tree1.txt");
    for (int i = 200; i <= 300; ++i) {
        if (find(p.begin(), p.end(), i) != p.end()) {
            out << i << " " << (find(tree, i) ? "yes" : "no") << endl;
        }
    }
    out.close();
}

// 任务2: 删除500-2000的质数，并查询600-700的质数是否在树中
void task2(Node*& tree, const vector<int>& p) {
    ofstream out("tree2.txt");
    for (int i = 500; i <= 2000; ++i) {
        if (find(p.begin(), p.end(), i) != p.end()) {
            tree = remove(tree, i);
        }
    }
    for (int i = 600; i <= 700; ++i) {
        if (find(p.begin(), p.end(), i) != p.end()) {
            out << i << " " << (find(tree, i) ? "yes" : "no") << endl;
        }
    }
    out.close();
}

// 任务3: 插入1-1000的偶数，并查询100-200的偶数是否在树中
void task3(Node*& tree) {
    ofstream out("tree3.txt");
    for (int i = 2; i <= 1000; i += 2) {
        tree = insert(tree, i);
    }
    for (int i = 100; i <= 200; i += 2) {
        out << i << " " << (find(tree, i) ? "yes" : "no") << endl;
    }
    out.close();
}

int main() {
    vector<int> p = primes(10000);  // 获取质数列表
    Node* tree = nullptr;

    // 插入所有质数到树中
    for (int prime : p) {
        tree = insert(tree, prime);
    }

    // 执行任务
    task1(tree, p);
    task2(tree, p);
    task3(tree);
    cout << "please see this in files" << endl;
    return 0;
}
