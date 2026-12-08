// 原题测试 / 参考链接（保留上游原始地址）
// https://www.nowcoder.com/practice/7c4559f138e74ceb9ba57d76fd169967

// Source: src/class035/Code01_SetAllHashMap.java
// Generated from the Java AST; shared-reference arrays preserve Java mutation
// semantics.

#include <iostream>
#include <unordered_map>
using namespace std;

// setAll功能的哈希表

unordered_map<int, pair<int, int>> mp;

int setAllValue;
int setAllTime;
int cnt;

// 插入或修改
void put(int k, int v) {
    mp[k] = {v, cnt++};
}

// 全部修改
void setAll(int v) {
    setAllValue = v;
    setAllTime = cnt++;
}

// 查询
int get(int k) {
    if (mp.find(k) == mp.end()) {
        return -1;
    }

    auto value = mp[k];

    if (value.second > setAllTime) {
        return value.first;
    } else {
        return setAllValue;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, op, a, b;

    while (cin >> n) {
        mp.clear();

        setAllValue = 0;
        setAllTime = -1;
        cnt = 0;

        for (int i = 0; i < n; i++) {
            cin >> op;

            if (op == 1) {
                cin >> a >> b;
                put(a, b);
            } else if (op == 2) {
                cin >> a;
                cout << get(a) << '\n';
            } else {
                cin >> a;
                setAll(a);
            }
        }
    }

    return 0;
}
