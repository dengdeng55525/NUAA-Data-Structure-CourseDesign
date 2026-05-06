#include <iostream>
#include <fstream>
#include <map>
#include <queue>
#include <vector>
#include <string>
#include <cstring>
#include <cstdlib>
using namespace std;

// 定义Huffman树的节点结构
struct huffman_node 
{
    char character;
    int frequency;
    huffman_node* left;
    huffman_node* right;

    huffman_node(char ch, int freq) : character(ch), frequency(freq), left(NULL), right(NULL) {}
    huffman_node(int freq, huffman_node* l, huffman_node* r) : character('\0'), frequency(freq), left(l), right(r) {}
};

//优先队列比较器
struct compare 
{
    bool operator()(huffman_node* a, huffman_node* b) {
        return a->frequency > b->frequency;
    }
};

// 递归生成Huffman编码
//通过递归遍历Huffman树，生成每个字符的Huffman编码
void generate_codes(huffman_node* root, string current_code, map<char, string>& codes_map)
{
    if (!root)
        return;
    if (root->left == NULL && root->right == NULL) {
        codes_map[root->character] = current_code;
        return;
    }
    generate_codes(root->left, current_code + "0", codes_map);
    generate_codes(root->right, current_code + "1", codes_map);
}

// 释放Huffman树的内存
void free_huffman_tree(huffman_node* root) {
    if (!root)
        return;
    free_huffman_tree(root->left);
    free_huffman_tree(root->right);
    delete root;
}

int main()
{
    string src_file = "source.txt";
    ifstream source_file(src_file);
    if (!source_file) {
        cerr << "无法打开 source.txt 文件。" << endl;
        return 1;
    }

    map<char, int> frequency_map;//频率，次数
    string all_text;
    char c;
    while (source_file.get(c)) {
        frequency_map[c]++;//类似于桶一样的map
        all_text += c;
    }
    source_file.close();

    //构建Huffman树
    priority_queue<huffman_node*, vector<huffman_node*>, compare> priority_queue;
    for (map<char, int>::iterator it = frequency_map.begin(); it != frequency_map.end(); ++it) {
        priority_queue.push(new huffman_node(it->first, it->second));
    }

    while (priority_queue.size() > 1) {
        huffman_node* left = priority_queue.top();
        priority_queue.pop();
        huffman_node* right = priority_queue.top();
        priority_queue.pop();
        huffman_node* parent = new huffman_node(left->frequency + right->frequency, left, right);
        priority_queue.push(parent);
    }

    huffman_node* root = NULL;
    if (!priority_queue.empty()) {
        root = priority_queue.top();
        priority_queue.pop();
    }

    // 3. 生成Huffman编码
    map<char, string> huffman_codes;
    generate_codes(root, "", huffman_codes);

    // 4. 保存Huffman.txt
    string huff_file = "Huffman.txt";
    ofstream huffman_file(huff_file, ios::out);
    if (!huffman_file) {
        cerr << "无法创建 Huffman.txt 文件。" << endl;
        free_huffman_tree(root);
        return 1;
    }

    huffman_file << "字符\t次数\t编码\n";
    for (map<char, int>::iterator it = frequency_map.begin(); it != frequency_map.end(); ++it) {
        string display_char;
        if (it->first == '\n')
            display_char = "\\n";
        else if (it->first == '\r')
            display_char = "\\r";
        else if (it->first == '\t')
            display_char = "\\t";
        else
            display_char = string(1, it->first);
        huffman_file << display_char << "\t" << it->second << "\t" << huffman_codes[it->first] << "\n";
    }
    huffman_file.close();

    // 5. 编码source.txt并保存到code.dat
    string code_file_path = "code.dat";
    ofstream code_file(code_file_path, ios::out | ios::binary);
    if (!code_file) {
        cerr << "无法创建 code.dat 文件。" << endl;
        free_huffman_tree(root);
        return 1;
    }

    string bit_string = "";
    for (size_t i = 0; i < all_text.size(); ++i) {
        bit_string += huffman_codes[all_text[i]];
    }

    // 将bit_string转换为字节并写入code.dat
    unsigned char byte = 0;
    int bit_count = 0;
    for (size_t i = 0; i < bit_string.size(); ++i) {
        byte = byte << 1;
        if (bit_string[i] == '1')
            byte |= 1;
        bit_count++;
        if (bit_count == 8) {
            code_file.put(byte);
            byte = 0;
            bit_count = 0;
        }
    }
    if (bit_count > 0) {
        byte = byte << (8 - bit_count); // 补齐剩余位
        code_file.put(byte);
    }
    code_file.close();

    // 6. 解码code.dat并保存到recode.txt
    string decode_file = "recode.txt";
    ifstream code_input_file(code_file_path, ios::in | ios::binary);
    if (!code_input_file) {
        cerr << "无法打开 code.dat 文件。" << endl;
        free_huffman_tree(root);
        return 1;
    }

    // 重新读取Huffman.txt以重建Huffman编码
    ifstream huffman_input_file(huff_file, ios::in);
    if (!huffman_input_file) {
        cerr << "无法打开 Huffman.txt 文件。" << endl;
        free_huffman_tree(root);
        return 1;
    }

    map<string, char> decoding_map;
    string line_read;
    getline(huffman_input_file, line_read); // 跳过标题行
    while (getline(huffman_input_file, line_read)) {
        if (line_read.empty())
            continue;
        // 解析行
        size_t pos_char = line_read.find('\t');
        size_t pos_freq = line_read.find('\t', pos_char + 1);
        if (pos_char == string::npos || pos_freq == string::npos)
            continue;
        string char_str = line_read.substr(0, pos_char);
        string freq_str = line_read.substr(pos_char + 1, pos_freq - pos_char - 1);
        string code_str = line_read.substr(pos_freq + 1);

        char actual_char;
        if (char_str == "\\n")
            actual_char = '\n';
        else if (char_str == "\\r")
            actual_char = '\r';
        else if (char_str == "\\t")
            actual_char = '\t';
        else
            actual_char = char_str[0];
        decoding_map[code_str] = actual_char;
    }
    huffman_input_file.close();

    // 读取code.dat并转换为bit字符串
    string encoded_bits = "";
    unsigned char read_byte;
    while (code_input_file.get(reinterpret_cast<char&>(read_byte))) {
        for (int i = 7; i >= 0; --i) {
            if (read_byte & (1 << i))
                encoded_bits += "1";
            else
                encoded_bits += "0";
        }
    }
    code_input_file.close();

    // 解码bit字符串
    ofstream recode_file(decode_file, ios::out | ios::binary);
    if (!recode_file) {
        cerr << "无法创建 recode.txt 文件。" << endl;
        free_huffman_tree(root);
        return 1;
    }

    string current_decoding = "";
    for (size_t i = 0; i < encoded_bits.size(); ++i) {
        current_decoding += encoded_bits[i];
        if (decoding_map.find(current_decoding) != decoding_map.end()) {
            recode_file.put(decoding_map[current_decoding]);
            current_decoding = "";
        }
    }
    recode_file.close();

    // 释放Huffman树的内存
    free_huffman_tree(root);

    cout << "Huffman编码和解码完成。" << endl;
    return 0;
}
