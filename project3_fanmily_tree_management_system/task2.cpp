#include <iostream>
#include <string>
#include <cstdlib> // 用于清屏
#include "FamilyForest.h" 

using namespace std;

void clear_screen() 
{
    system("cls"); 
}

void display_menu() {
    cout << "\n=============== 家谱管理系统 ===============\n";
    cout << "1. 添加根节点\n";
    cout << "2. 添加子节点\n";
    cout << "3. 显示家谱森林\n";
    cout << "4. 显示指定代数的所有成员\n";
    cout << "5. 按姓名查询成员信息\n";
    cout << "6. 按出生日期查询成员\n";
    cout << "7. 确定两人关系\n";
    cout << "8. 删除成员及其后代\n";
    cout << "9. 修改成员信息\n";
    cout << "10. 保存家谱到文件\n";
    cout << "11. 从文件加载家谱\n";
    cout << "0. 退出系统\n";
    cout << "==========================================\n";
    cout << "请输入您的选择：";
}

void handle_option(FamilyForest& forest) {
    int choice;
    cin >> choice;

    switch (choice) {
    case 1: { // 添加根节点
        string name, birth_date, address, death_date;
        bool married, alive;
        cout << "请输入根节点的姓名：";
        cin >> name;
        cout << "请输入出生日期（格式：YYYY-MM-DD）：";
        cin >> birth_date;
        cout << "是否已婚（1表示已婚，0表示未婚）：";
        cin >> married;
        cout << "请输入地址：";
        cin >> address;
        cout << "是否健在（1表示健在，0表示去世）：";
        cin >> alive;
        if (!alive) {
            cout << "请输入死亡日期（格式：YYYY-MM-DD）：";
            cin >> death_date;
        }
        forest.add_root(name, birth_date, married, address, alive, death_date);
        cout << "根节点添加成功！\n";
        break;
    }
    case 2: { // 添加子节点
        string parent_name, child_name, birth_date, address, death_date;
        bool married, alive;
        cout << "请输入父节点的姓名：";
        cin >> parent_name;
        cout << "请输入子节点的姓名：";
        cin >> child_name;
        cout << "请输入出生日期（格式：YYYY-MM-DD）：";
        cin >> birth_date;
        cout << "是否已婚（1表示已婚，0表示未婚）：";
        cin >> married;
        cout << "请输入地址：";
        cin >> address;
        cout << "是否健在（1表示健在，0表示去世）：";
        cin >> alive;
        if (!alive) {
            cout << "请输入死亡日期（格式：YYYY-MM-DD）：";
            cin >> death_date;
        }
        forest.add_child(parent_name, child_name, birth_date, married, address, alive, death_date);
        cout << "子节点添加成功！\n";
        break;
    }
    case 3: { // 显示家谱森林
        forest.display_forest();
        break;
    }
    case 4: { // 显示指定代数的所有成员
        int generation;
        cout << "请输入代数：";
        cin >> generation;
        forest.display_generation(generation);
        break;
    }
    case 5: { // 按姓名查询成员信息
        string name;
        cout << "请输入要查询的姓名：";
        cin >> name;
        forest.query_member_name(name);
        break;
    }
    case 6: { // 按出生日期查询成员
        string birth_date;
        cout << "请输入出生日期（格式：YYYY-MM-DD）：";
        cin >> birth_date;
        forest.query_by_birth_date(birth_date);
        break;
    }
    case 7: { // 确定两人关系
        string name1, name2;
        cout << "请输入第一个人的姓名：";
        cin >> name1;
        cout << "请输入第二个人的姓名：";
        cin >> name2;
        string relationship = forest.determine_relationship(name1, name2);
        cout << "两人关系为：" << relationship << "\n";
        break;
    }
    case 8: { // 删除成员及其后代
        string name;
        cout << "请输入要删除的成员姓名：";
        cin >> name;
        forest.delete_member(name);
        cout << "成员及其后代删除成功！\n";
        break;
    }
    case 9: { // 修改成员信息
        string name, birth_date, address, death_date;
        bool married, alive;
        cout << "请输入要修改的成员姓名：";
        cin >> name;
        cout << "请输入新的出生日期（格式：YYYY-MM-DD）：";
        cin >> birth_date;
        cout << "是否已婚（1表示已婚，0表示未婚）：";
        cin >> married;
        cout << "请输入新的地址：";
        cin >> address;
        cout << "是否健在（1表示健在，0表示去世）：";
        cin >> alive;
        if (!alive) {
            cout << "请输入新的死亡日期（格式：YYYY-MM-DD）：";
            cin >> death_date;
        }
        forest.modify_member(name, birth_date, married, address, alive, death_date);
        cout << "成员信息修改成功！\n";
        break;
    }
    case 10: { // 保存家谱到文件
        string filename;
        cout << "请输入保存的文件名：";
        cin >> filename;
        forest.save_to_file(filename);
        cout << "家谱保存成功！\n";
        break;
    }
    case 11: { // 从文件加载家谱
        string filename;
        cout << "请输入要加载的文件名：";
        cin >> filename;
        forest.load_from_file(filename);
        cout << "家谱加载成功！\n";
        break;
    }
    case 0: { // 退出系统
        cout << "感谢使用家谱管理系统！再见！\n";
        exit(0);
    }
    default:
        cout << "无效的选择，请重新输入！\n";
    }

    cout << "\n操作完成，按任意键返回主菜单...\n";
    cin.ignore();
    cin.get(); // 等待用户输入后返回主菜单
    clear_screen();
}

int main() {
    FamilyForest forest;

    while (true) {
        display_menu();
        handle_option(forest);
    }

    return 0;
}
