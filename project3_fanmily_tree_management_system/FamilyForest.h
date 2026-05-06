#include <iostream>
#include <fstream>
#include <vector>
#include <map>
#include <string>
#include <queue>
#include <sstream>
using namespace std;

// 家谱成员结构体
struct Member {
    string name;             // 姓名
    string birth_date;       // 出生日期
    bool married;            // 婚否
    string address;          // 地址
    bool alive;              // 健在否
    string death_date;       // 死亡日期（若已死亡）
    vector<Member*> children; // 子女列表
    Member* parent;          // 父节点

    // 构造函数
    Member(string n, string bd, bool m, string addr, bool a, string dd = "");
};

class FamilyForest {
private:
    vector<Member*> roots;                    // 森林的根节点集合
    map<string, Member*> member_map;          // 姓名映射到成员对象的查找表

    void save_member(ofstream& file, Member* member); // 保存成员数据到文件
    void display_member(Member* member, int level);  // 显示成员信息（递归）
    void delete_subtree(Member* member);             // 删除成员及其子孙

public:
    FamilyForest();
    void add_root(string name, string birth_date, bool married, string address, bool alive, string death_date = ""); // 添加根节点
    void add_child(string parent_name, string child_name, string birth_date, bool married, string address, bool alive, string death_date = ""); // 添加子节点
    void display_forest();                // 显示整个家谱森林
    void display_generation(int generation); // 显示指定代数的所有成员
    void query_member_name(string name);     // 按姓名查询成员信息
    void save_to_file(const string& filename); // 保存家谱到文件
    void load_from_file(const string& filename); // 从文件加载家谱
    string determine_relationship(const string& name1, const string& name2); // 确定两人关系
    void add_child_to_member(const string& parent_name, const string& child_name, const string& birth_date, bool married, const string& address, bool alive, const string& death_date = ""); // 添加孩子
    void delete_member(const string& name); // 删除成员及其后代
    void modify_member(const string& name, const string& birth_date, bool married, const string& address, bool alive, const string& death_date = ""); // 修改成员信息
    void query_by_birth_date(const string& birth_date);//生日查找

};

// 构造函数实现
Member::Member(string n, string bd, bool m, string addr, bool a, string dd)
    : name(n), birth_date(bd), married(m), address(addr), alive(a), death_date(dd), parent(NULL) {}

// 家谱森林构造函数
FamilyForest::FamilyForest() {}

// 保存成员信息到文件
void FamilyForest::save_member(ofstream& file, Member* member) {
    if (!member) return;
    file << member->name << " " << member->birth_date << " " << member->married << " " << member->address << " "
        << member->alive << " " << member->death_date << "\n";
    for (Member* child : member->children) {
        save_member(file, child);
    }
}

// 显示成员信息（递归）
void FamilyForest::display_member(Member* member, int level) {
    if (!member) return;
    cout << string(level * 4, ' ') << "- " << member->name << " (" << member->birth_date << ")\n";
    for (Member* child : member->children) {
        display_member(child, level + 1);
    }
}

// 添加根节点
void FamilyForest::add_root(string name, string birth_date, bool married, string address, bool alive, string death_date) {
    Member* root = new Member(name, birth_date, married, address, alive, death_date);
    roots.push_back(root);
    member_map[name] = root;
}

// 添加子节点
void FamilyForest::add_child(string parent_name, string child_name, string birth_date, bool married, string address, bool alive, string death_date) {
    if (member_map.find(parent_name) == member_map.end()) {
        cout << "Error: Parent not found!\n";
        return;
    }
    Member* parent = member_map[parent_name];
    Member* child = new Member(child_name, birth_date, married, address, alive, death_date);
    child->parent = parent;
    parent->children.push_back(child);
    member_map[child_name] = child;
}

// 显示整个家谱森林
void FamilyForest::display_forest() {
    for (Member* root : roots) {
        display_member(root, 0);
        cout << "\n";
    }
}

// 显示指定代数的所有成员
void FamilyForest::display_generation(int generation) {
    for (Member* root : roots) {
        queue<pair<Member*, int>> q;
        q.push(make_pair(root, 1));
        while (!q.empty()) {
            pair<Member*, int> current = q.front();
            q.pop();
            if (current.second == generation) {
                cout << current.first->name << "\n";
            }
            for (Member* child : current.first->children) {
                q.push(make_pair(child, current.second + 1));
            }
        }
    }
}

void FamilyForest::query_by_birth_date(const string& birth_date) {
    bool found = false; // 标记是否找到匹配成员
    for (const auto& pair : member_map) { // 遍历所有成员
        Member* member = pair.second;
        if (member->birth_date == birth_date) { // 如果出生日期匹配
            if (!found) {
                cout << "Members with birth date " << birth_date << ":\n";
                found = true;
            }
            cout << "Name: " << member->name
                << "\nMarried: " << (member->married ? "Yes" : "No")
                << "\nAddress: " << member->address
                << "\nAlive: " << (member->alive ? "Yes" : "No")
                << (member->alive ? "" : ("\nDeath Date: " + member->death_date)) << "\n";

            if (member->parent) {
                cout << "Parent: " << member->parent->name << "\n";
            }
            else {
                cout << "Parent: None\n";
            }

            if (!member->children.empty()) {
                cout << "Children: ";
                for (Member* child : member->children) {
                    cout << child->name << ", ";
                }
                cout << "\n";
            }
            else {
                cout << "Children: None\n";
            }
            //cout << "-------------------------\n";
        }
    }
    if (!found) {
        cout << "No members found with birth date " << birth_date << ".\n";
    }
}

// 按姓名查询成员信息
void FamilyForest::query_member_name(string name) {
    if (member_map.find(name) == member_map.end()) {
        cout << "Error: Member not found!\n";
        return;
    }
    Member* member = member_map[name];
    cout << "Name: " << member->name << "\nBirth Date: " << member->birth_date
        << "\nMarried: " << (member->married ? "Yes" : "No")
        << "\nAddress: " << member->address
        << "\nAlive: " << (member->alive ? "Yes" : "No")
        << (member->alive ? "" : ("\nDeath Date: " + member->death_date)) << "\n";
    if (member->parent) {
        cout << "Parent: " << member->parent->name << "\n";
    }
    else {
        cout << "Parent: None\n";
    }
    if (!member->children.empty()) {
        cout << "Children: ";
        for (Member* child : member->children) {
            cout << child->name << ", ";
        }
        cout << "\n";
    }
    else {
        cout << "Children: None\n";
    }
}

// 删除成员及其后代
void FamilyForest::delete_subtree(Member* member) {
    for (Member* child : member->children) {
        delete_subtree(child);
    }
    member_map.erase(member->name);
    delete member;
}

void FamilyForest::delete_member(const string& name) {
    if (member_map.find(name) == member_map.end()) {
        cout << "Error: Member not found!\n";
        return;
    }
    Member* member = member_map[name];
    if (member->parent) {
        vector<Member*>& siblings = member->parent->children;
        siblings.erase(remove(siblings.begin(), siblings.end(), member), siblings.end());
    }
    else {
        roots.erase(remove(roots.begin(), roots.end(), member), roots.end());
    }
    delete_subtree(member);
}

// 修改成员信息
void FamilyForest::modify_member(const string& name, const string& birth_date, bool married, const string& address, bool alive, const string& death_date) {
    if (member_map.find(name) == member_map.end()) {
        cout << "Error: Member not found!\n";
        return;
    }
    Member* member = member_map[name];
    member->birth_date = birth_date;
    member->married = married;
    member->address = address;
    member->alive = alive;
    member->death_date = death_date;
}

// 保存家谱到文件
void FamilyForest::save_to_file(const string& filename) {
    ofstream file(filename.c_str());
    if (!file) {
        cout << "Error: Unable to open file!\n";
        return;
    }
    for (Member* root : roots) {
        save_member(file, root);
    }
    file.close();
}
//文件读入格式  角色类别 名字 出生日期 婚否 地址 健在否 父亲名字 死亡日期
//R为根节点，C为子节点
void FamilyForest::load_from_file(const string& filename) {
    ifstream file(filename.c_str());
    if (!file) {
        cout << "Error: Unable to open file!\n";
        return;
    }

    string line;
    int line_number = 0; // 行号计数器

    while (getline(file, line)) {
        line_number++; // 每读取一行，行号加1

        if (line.empty()) continue; // 跳过空行

        // 去除注释（忽略 "//" 后的内容）
        size_t comment_pos = line.find("//");
        if (comment_pos != string::npos) {
            line = line.substr(0, comment_pos);
        }

        stringstream ss(line);
        string role, name, birth_date, address, father_name, death_date;
        string married_str, alive_str;
        bool married, alive;

        // 检查数据的结构，避免不完整或不规范的行
        ss >> role;
        if (role != "R" && role != "C") {
            cout << "Error [Line " << line_number << "]: Invalid role type for line: " << line << "\n";
            continue;
        }

        // 对role为R或C的后续字段进行读取
        if (!(ss >> name >> birth_date >> married_str >> address >> alive_str)) {
            cout << "Error [Line " << line_number << "]: Invalid data format for line: " << line << "\n";
            continue;
        }

        // 检查姓名格式（只能是字母和下划线）
        if (name.empty() || !isalpha(name[0])) {
            cout << "Error [Line " << line_number << "]: Invalid name format for " << name << "\n";
            continue;
        }

        // 检查出生日期格式（仅允许数字和短横线）
        if (birth_date.empty() || birth_date.find_first_not_of("0123456789-") != string::npos) {
            cout << "Error [Line " << line_number << "]: Invalid birth date format for " << birth_date << "\n";
            continue;
        }

        // 检查婚姻状态和是否健在的转换
        married = (married_str == "1");
        alive = (alive_str == "1");

        if (role == "R") {
            // 如果是根节点，只有根节点没有父节点
            death_date = ""; // 根节点没有死亡日期
            if (member_map.find(name) == member_map.end()) {
                add_root(name, birth_date, married, address, alive, death_date);
            }
            else {
                cout << "Error [Line " << line_number << "]: Root " << name << " already exists!\n";
            }
        }
        else if (role == "C") {
            // 如果是子节点，还需要父节点
            if (!(ss >> father_name)) {
                cout << "Error [Line " << line_number << "]: Parent name missing for child " << name << "\n";
                continue;
            }

            // 检查父节点是否存在
            if (father_name.empty() || father_name == "Unknown") {
                cout << "Error [Line " << line_number << "]: Child " << name << " has an invalid parent name: " << father_name << "\n";
                continue;
            }

            if (member_map.find(father_name) == member_map.end()) {
                cout << "Error [Line " << line_number << "]: Parent " << father_name << " not found for child " << name << "\n";
                continue;
            }

            // 检查循环父子关系：如果父节点已经是子节点的父亲，跳过
            Member* father = member_map[father_name];
            Member* current = father;
            while (current != nullptr) {
                if (current->name == name) {
                    cout << "Error [Line " << line_number << "]: Circular parent-child relationship detected for " << name << " and " << father_name << "\n";
                    continue;
                }
                current = current->parent; // 向上递归检查父节点
            }

            // 父节点存在且没有循环父子关系，调用 add_child
            if (!(ss >> death_date)) {
                death_date = ""; // 如果死亡日期为空，初始化为空字符串
            }
            add_child(father_name, name, birth_date, married, address, alive, death_date);
        }
    }

    file.close();
}





// 确定两人关系
string FamilyForest::determine_relationship(const string& name1, const string& name2) {
    if (member_map.find(name1) == member_map.end() || member_map.find(name2) == member_map.end()) {
        return "Error: One or both members not found!";
    }
    Member* member1 = member_map[name1];
    Member* member2 = member_map[name2];

    if (member1->parent == member2) {
        return name1 + " is a child of " + name2;
    }
    else if (member2->parent == member1) {
        return name1 + " is a parent of " + name2;
    }
    else if (member1->parent && member2->parent && member1->parent == member2->parent) {
        return name1 + " and " + name2 + " are siblings";
    }
    else {
        return "No direct relationship found.";
    }
}