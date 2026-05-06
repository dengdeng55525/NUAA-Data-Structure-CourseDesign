#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>
#include <cstdlib>
#include <ctime>
#include <string>
#include <queue>
#include <chrono>

using namespace std;

// 全局数组，用于存储读入的数据
int dataArray[100001] = { 0 };

// 生成测试数据文件
void createDataFiles() {
    const int fileCount = 10;
    const int dataLength = 100000;

    srand(static_cast<unsigned>(time(nullptr)));

    for (int fIdx = 0; fIdx < fileCount; ++fIdx) {
        vector<int> dataVec;
        // 根据不同索引生成不同类型的数据
        if (fIdx == 0) {
            // 第一份：正序
            for (int n = 1; n <= dataLength; ++n) {
                dataVec.push_back(n);
            }
        }
        else if (fIdx == 1) {
            // 第二份：逆序
            for (int n = dataLength; n >= 1; --n) {
                dataVec.push_back(n);
            }
        }
        else {
            // 其余份：随机
            for (int n = 0; n < dataLength; ++n) {
                dataVec.push_back(rand() % dataLength + 1);
            }
        }

        string fname = "new_sample_" + to_string(fIdx + 1) + ".txt";
        ofstream outFile(fname);
        if (outFile.is_open()) {
            for (int val : dataVec) {
                outFile << val << "\n";
            }
            outFile.close();
            cout << "File " << fname << " created." << endl;
        }
        else {
            cerr << "Failed to open " << fname << endl;
        }
    }
}

// 对有两个参数的排序函数进行计时
void measureSort(const string& name, void(*sortFunc)(int[], int), int arr[], int length) {
    auto startTime = chrono::high_resolution_clock::now();
    sortFunc(arr, length);
    auto endTime = chrono::high_resolution_clock::now();
    chrono::duration<double> elapsed = endTime - startTime;
    cout << name << " elapsed time: " << elapsed.count() << " s" << endl;
}

// 对有三个参数的排序函数进行计时
void measureSort(const string& name, void(*sortFunc)(int[], int, int), int arr[], int left, int right) {
    auto startTime = chrono::high_resolution_clock::now();
    sortFunc(arr, left, right);
    auto endTime = chrono::high_resolution_clock::now();
    chrono::duration<double> elapsed = endTime - startTime;
    cout << name << " elapsed time: " << elapsed.count() << " s" << endl;
}

// 插入排序
void insertionSort(int arr[], int length) {
    for (int i = 1; i < length; i++) {
        if (arr[i] < arr[i - 1]) {
            int tmp = arr[i];
            int idx = i;
            while (idx > 0 && tmp < arr[idx - 1]) {
                arr[idx] = arr[idx - 1];
                idx--;
            }
            arr[idx] = tmp;
        }
    }
}

// 希尔排序
void shellSorting(int arr[], int n) {
    for (int gap = n / 2; gap > 0; gap /= 2) {
        for (int i = gap; i < n; i++) {
            int temp = arr[i];
            int j = i;
            while (j - gap >= 0 && arr[j - gap] > temp) {
                arr[j] = arr[j - gap];
                j -= gap;
            }
            arr[j] = temp;
        }
    }
}

// 冒泡排序（如需测试可在 main 中解注）
void bubbleSorting(int arr[], int n) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n - 1 - i; j++) {
            if (arr[j] > arr[j + 1]) {
                int t = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = t;
            }
        }
    }
}

// 三者取中法，获得枢纽值
int tripleMedian(int arr[], int left, int right) {
    int mid = (left + right) / 2;
    if (arr[left] > arr[mid])  swap(arr[left], arr[mid]);
    if (arr[mid] > arr[right]) swap(arr[mid], arr[right]);
    if (arr[left] > arr[mid])  swap(arr[left], arr[mid]);
    swap(arr[mid], arr[left]);
    return arr[left];
}

// 快速排序分区
int partitioning(int arr[], int left, int right) {
    int pivot = tripleMedian(arr, left, right);
    int i = left, j = right;
    while (i < j) {
        while (i < j && arr[j] >= pivot) j--;
        if (i < j) arr[i++] = arr[j];
        while (i < j && arr[i] <= pivot) i++;
        if (i < j) arr[j--] = arr[i];
    }
    arr[i] = pivot;
    return i;
}

// 快速排序
void quickSorting(int arr[], int left, int right) {
    if (left < right) {
        int pivotPos = partitioning(arr, left, right);
        quickSorting(arr, left, pivotPos - 1);
        quickSorting(arr, pivotPos + 1, right);
    }
}

// 选择排序
void selectSorting(int arr[], int length) {
    for (int i = 0; i < length; i++) {
        int minIndex = i;
        int minVal = arr[i];
        for (int j = i + 1; j < length; j++) {
            if (arr[j] < minVal) {
                minVal = arr[j];
                minIndex = j;
            }
        }
        if (minIndex != i) {
            int t = arr[i];
            arr[i] = arr[minIndex];
            arr[minIndex] = t;
        }
    }
}

// 调整堆
void heapify(int arr[], int startPos, int endPos) {
    int tmpVal = arr[startPos];
    int child = 2 * startPos + 1;
    for (; child <= endPos; child = 2 * child + 1) {
        if (child + 1 <= endPos && arr[child] < arr[child + 1]) {
            child++;
        }
        if (tmpVal >= arr[child]) {
            break;
        }
        arr[startPos] = arr[child];
        startPos = child;
    }
    arr[startPos] = tmpVal;
}

// 堆排序
void heapSorting(int arr[], int length) {
    for (int i = length / 2 - 1; i >= 0; i--) {
        heapify(arr, i, length - 1);
    }
    for (int j = length - 1; j > 0; j--) {
        swap(arr[0], arr[j]);
        heapify(arr, 0, j - 1);
    }
}

// 归并操作
void merging(int arr[], int left, int mid, int right) {
    int* tempArr = new int[right - left + 1];
    int idx1 = left, idx2 = mid + 1, idxTemp = 0;

    while (idx1 <= mid && idx2 <= right) {
        if (arr[idx1] <= arr[idx2]) {
            tempArr[idxTemp++] = arr[idx1++];
        }
        else {
            tempArr[idxTemp++] = arr[idx2++];
        }
    }
    while (idx1 <= mid)  tempArr[idxTemp++] = arr[idx1++];
    while (idx2 <= right) tempArr[idxTemp++] = arr[idx2++];

    for (int k = 0; k < (right - left + 1); k++) {
        arr[left + k] = tempArr[k];
    }
    delete[] tempArr;
}

// 归并子过程
void subMerge(int arr[], int seg, int length) {
    int startPos = 0;
    while (startPos + 2 * seg - 1 < length) {
        merging(arr, startPos, startPos + seg - 1, startPos + 2 * seg - 1);
        startPos += 2 * seg;
    }
    if (startPos + seg - 1 < length) {
        merging(arr, startPos, startPos + seg - 1, length - 1);
    }
}

// 归并排序(两两归并的迭代方式)
void mergeSorting(int arr[], int length) {
    for (int segSize = 1; segSize < length; segSize *= 2) {
        subMerge(arr, segSize, length);
    }
}

// 基数排序
void radixSorting(int arr[], int length) {
    queue<int> bin[10];
    int base = 1;
    // 假设最大数为 5 位
    for (int round = 0; round < 5; round++) {
        for (int i = 0; i < length; i++) {
            int digit = (arr[i] / base) % 10;
            bin[digit].push(arr[i]);
        }
        int index = 0;
        for (int b = 0; b < 10; b++) {
            while (!bin[b].empty()) {
                arr[index++] = bin[b].front();
                bin[b].pop();
            }
        }
        base *= 10;
    }
}

// 计数桶数组
int freq[100001] = { 0 };

// 桶排序(仅计数，不对原数组做重新排列输出)
void bucketCounting(int arr[], int length) {
    for (int i = 0; i < 100001; i++) {
        freq[i] = 0;  // 初始化
    }
    for (int i = 0; i < length; i++) {
        freq[arr[i]]++;
    }
}

int main() {
    // 如果需要生成样本文件，可调用此函数
    // createDataFiles();

    cout << "file";
    int userChoice;
    cin >> userChoice;

    string fileToOpen = "sample_" + to_string(userChoice) + ".txt";
    fstream inFile(fileToOpen);
    if (!inFile) {
        cerr << "Failed to open " << fileToOpen << endl;
        return 1;
    }
    cout << "File " << fileToOpen << " is open successfully.\n";

    int countNum = 0;
    while (countNum < 100001 && inFile >> dataArray[countNum]) {
        countNum++;
    }
    inFile.close();

    // 准备一个临时数组，测试不同的排序算法
    int tmpArray[100001];

    cout << "\nCompare different sorting algorithms:\n";

    // 1. 插入排序
    copy(dataArray, dataArray + countNum, tmpArray);
    measureSort("Insertion Sort", insertionSort, tmpArray, countNum);

    // 2. 希尔排序
    copy(dataArray, dataArray + countNum, tmpArray);
    measureSort("Shell Sort", shellSorting, tmpArray, countNum);

    // 3. 冒泡排序（若需要测试则取消注释）
    /*
    copy(dataArray, dataArray + countNum, tmpArray);
    measureSort("Bubble Sort", bubbleSorting, tmpArray, countNum);
    */

    // 4. 快速排序
    copy(dataArray, dataArray + countNum, tmpArray);
    measureSort("Quick Sort", quickSorting, tmpArray, 0, countNum - 1);

    // 5. 选择排序
    copy(dataArray, dataArray + countNum, tmpArray);
    measureSort("Selection Sort", selectSorting, tmpArray, countNum);

    // 6. 堆排序
    copy(dataArray, dataArray + countNum, tmpArray);
    measureSort("Heap Sort", heapSorting, tmpArray, countNum);

    // 7. 归并排序
    copy(dataArray, dataArray + countNum, tmpArray);
    measureSort("Merge Sort", mergeSorting, tmpArray, countNum);

    // 8. 基数排序
    copy(dataArray, dataArray + countNum, tmpArray);
    measureSort("Radix Sort", radixSorting, tmpArray, countNum);

    cout << "\nBucket counting:\n";
    bucketCounting(dataArray, countNum);
    for (int val = 0; val < 100001; val++) {
        if (freq[val] > 0) {
            cout << "Value " << val << ": " << freq[val] << " time(s)\n";
        }
    }

    return 0;
}
