// 原题测试 / 参考链接（保留上游原始地址）
// https://leetcode.cn/problems/network-delay-time

// Source: src/class064/Code01_DijkstraLeetcode.java
// Generated from the Java AST; shared-reference arrays preserve Java mutation
// semantics.
#include <algorithm>
#include <climits>
#include <queue>
#include <utility>
#include <vector>

using namespace std;

class Solution {
public:
    // 默认使用：链式前向星 + 反向索引堆
    int networkDelayTime(vector<vector<int>>& times, int n, int s) {
        return networkDelayTime2(times, n, s);
    }

    // 1. 动态建图 + 普通堆的实现
    int networkDelayTime1(vector<vector<int>>& times, int n, int s) {
        vector<vector<pair<int, int>>> graph(n + 1);
        for (const auto& edge : times) {
            graph[edge[0]].push_back({edge[1], edge[2]});
        }

        vector<int> distance(n + 1, INT_MAX);
        distance[s] = 0;
        vector<bool> visited(n + 1, false);

        using P = pair<int, int>;
        priority_queue<P, vector<P>, greater<P>> heap;
        heap.push({s, 0});

        while (!heap.empty()) {
            int u = heap.top().first;
            heap.pop();
            if (visited[u]) {
                continue;
            }
            visited[u] = true;
            for (const auto& edge : graph[u]) {
                int v = edge.first;
                int w = edge.second;
                if (!visited[v] && distance[u] != INT_MAX && distance[u] + w < distance[v]) {
                    distance[v] = distance[u] + w;
                    heap.push({v, distance[v]});
                }
            }
        }

        int ans = INT_MIN;
        for (int i = 1; i <= n; ++i) {
            if (distance[i] == INT_MAX) {
                return -1;
            }
            ans = max(ans, distance[i]);
        }
        return ans;
    }

    // 2. 链式前向星 + 反向索引堆的实现
    static constexpr int MAXN = 101;
    static constexpr int MAXM = 6001;

    int head[MAXN];
    int nxt[MAXM];
    int to[MAXM];
    int weight[MAXM];
    int cnt;

    int heap[MAXN];
    int where[MAXN];
    int heapSize;
    int distance[MAXN];

    void build(int n) {
        cnt = 1;
        heapSize = 0;
        fill(head + 1, head + n + 1, 0);
        fill(where + 1, where + n + 1, -1);
        fill(distance + 1, distance + n + 1, INT_MAX);
    }

    void addEdge(int u, int v, int w) {
        nxt[cnt] = head[u];
        to[cnt] = v;
        weight[cnt] = w;
        head[u] = cnt++;
    }

    void swapNode(int i, int j) {
        int tmp = heap[i];
        heap[i] = heap[j];
        heap[j] = tmp;
        where[heap[i]] = i;
        where[heap[j]] = j;
    }

    void heapInsert(int i) {
        while (i > 0 && distance[heap[i]] < distance[heap[(i - 1) / 2]]) {
            swapNode(i, (i - 1) / 2);
            i = (i - 1) / 2;
        }
    }

    void heapify(int i) {
        int l = i * 2 + 1;
        while (l < heapSize) {
            int best = (l + 1 < heapSize && distance[heap[l + 1]] < distance[heap[l]]) ? (l + 1) : l;
            best = (distance[heap[best]] < distance[heap[i]]) ? best : i;
            if (best == i) {
                break;
            }
            swapNode(best, i);
            i = best;
            l = i * 2 + 1;
        }
    }

    void addOrUpdateOrIgnore(int v, int c) {
        if (where[v] == -1) {
            heap[heapSize] = v;
            where[v] = heapSize++;
            distance[v] = c;
            heapInsert(where[v]);
        } else if (where[v] >= 0) {
            if (c < distance[v]) {
                distance[v] = c;
                heapInsert(where[v]);
            }
        }
    }

    int pop() {
        int ans = heap[0];
        swapNode(0, --heapSize);
        heapify(0);
        where[ans] = -2;
        return ans;
    }

    bool isEmpty() const {
        return heapSize == 0;
    }

    int networkDelayTime2(vector<vector<int>>& times, int n, int s) {
        build(n);
        for (const auto& edge : times) {
            addEdge(edge[0], edge[1], edge[2]);
        }
        addOrUpdateOrIgnore(s, 0);
        while (!isEmpty()) {
            int u = pop();
            for (int ei = head[u]; ei > 0; ei = nxt[ei]) {
                if (distance[u] != INT_MAX) {
                    addOrUpdateOrIgnore(to[ei], distance[u] + weight[ei]);
                }
            }
        }
        int ans = INT_MIN;
        for (int i = 1; i <= n; ++i) {
            if (distance[i] == INT_MAX) {
                return -1;
            }
            ans = max(ans, distance[i]);
        }
        return ans;
    }
};
