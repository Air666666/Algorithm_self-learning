// 原题测试 / 参考链接（保留上游原始地址）
// https://leetcode.cn/problems/insert-delete-getrandom-o1/

// Source: src/class035/Code03_InsertDeleteRandom.java
// Generated from the Java AST; shared-reference arrays preserve Java mutation
// semantics.

#include <iostream>
#include <unordered_map>
#include <vector>
#include <random>
using namespace std;

class RandomizedSet {
public:
    // 哈希表：数值 -> 在数组中的下标
    unordered_map<int, int> mp;

    // 动态数组
    vector<int> arr;

    // 随机数引擎
    mt19937 rng;

    RandomizedSet() {
        rng.seed(random_device{}());
    }

    // 插入元素
    bool insert(int val) {
        if (mp.find(val) != mp.end()) {
            return false;
        }

        mp[val] = arr.size();
        arr.push_back(val);

        return true;
    }

    // 删除元素
    bool remove(int val) {
        if (mp.find(val) == mp.end()) {
            return false;
        }

        int valIndex = mp[val];
        int endValue = arr.back();

        // 用最后一个元素覆盖要删除的元素
        arr[valIndex] = endValue;
        mp[endValue] = valIndex;

        // 删除数组最后一个元素
        arr.pop_back();

        // 删除哈希表中的记录
        mp.erase(val);

        return true;
    }

    // 随机获取一个元素
    int getRandom() {
        uniform_int_distribution<int> dist(0, arr.size() - 1);
        return arr[dist(rng)];
    }
};

/* Original teaching comments:
// 插入、删除和获取随机元素O(1)时间的结构
        // 测试链接 : https://leetcode.cn/problems/insert-delete-getrandom-o1/
*/
