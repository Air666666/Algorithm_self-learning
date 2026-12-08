// 原题测试 / 参考链接（保留上游原始地址）
// https://leetcode.cn/problems/insert-delete-getrandom-o1-duplicates-allowed/

// Source: src/class035/Code04_InsertDeleteRandomDuplicatesAllowed.java
// Generated from the Java AST; shared-reference arrays preserve Java mutation
// semantics.

#include <iostream>
#include <vector>
#include <unordered_map>
#include <unordered_set>
#include <random>
using namespace std;

class RandomizedCollection {
public:
    // 哈希表：元素 -> 该元素在数组中的所有下标
    unordered_map<int, unordered_set<int>> mp;

    // 动态数组
    vector<int> arr;

    // 随机数引擎
    mt19937 rng;

    RandomizedCollection() {
        rng.seed(random_device{}());
    }

    // 插入元素
    bool insert(int val) {
        arr.push_back(val);

        // 获取该元素对应的下标集合
        auto& set = mp[val];

        // 如果集合为空，说明之前不存在该元素
        bool ans = set.empty();

        // 记录新元素的下标
        set.insert(arr.size() - 1);

        return ans;
    }

    // 删除一个元素
    bool remove(int val) {
        if (mp.find(val) == mp.end()) {
            return false;
        }

        // val 对应的下标集合
        auto it = mp.find(val);
        auto& valSet = it->second;

        // 任意选择一个 val 的下标
        int valIndex = *valSet.begin();

        // 数组最后一个元素
        int endValue = arr.back();
        int endIndex = arr.size() - 1;

        if (val == endValue) {
            // 如果待删除元素就是最后一个元素
            valSet.erase(endIndex);
        } else {
            // 最后一个元素对应的下标集合
            auto& endValueSet = mp[endValue];

            // 将最后一个元素的下标改成 valIndex
            endValueSet.insert(valIndex);

            // 修改数组
            arr[valIndex] = endValue;

            // 删除原来的最后一个下标
            endValueSet.erase(endIndex);

            // 删除 val 原来的下标
            valSet.erase(valIndex);
        }

        // 删除数组最后一个元素
        arr.pop_back();

        // 如果 val 已经没有任何下标，删除哈希表记录
        if (valSet.empty()) {
            mp.erase(it);
        }

        return true;
    }

    // 随机获取一个元素
    int getRandom() {
        if (arr.empty()) {
            return -1;
        }

        uniform_int_distribution<size_t> dist(0, arr.size() - 1);

        return arr[dist(rng)];
    }
};


/* Original teaching comments:
// 插入、删除和获取随机元素O(1)时间且允许有重复数字的结构
        // 测试链接 :
        //
https://leetcode.cn/problems/insert-delete-getrandom-o1-duplicates-allowed/
*/
