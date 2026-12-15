// 原题测试 / 参考链接（保留上游原始地址）
// https://www.luogu.com.cn/problem/P2910

// Source: src/class065/Code02_Floyd.java
// Generated from the Java AST; shared-reference arrays preserve Java mutation
// semantics.

#include <iostream>
#include <algorithm>
#include <climits>

using namespace std;

class Code02_Floyd {

public:
    static const int MAXN = 101;
    static const int MAXM = 10001;

    static int path[MAXM];
    static int distance[MAXN][MAXN];

    static int n, m, ans;

    // 初始时设置任意两点之间的最短距离为无穷大
    // 表示任何路不存在
    static void build() {
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                distance[i][j] = INT_MAX;
            }
        }
    }

    // Floyd算法
    static void floyd() {
        // O(N^3)的过程
        // 枚举每个跳板
        // 注意：跳板要最先枚举！
        for (int bridge = 0; bridge < n; bridge++) {
            for (int i = 0; i < n; i++) {
                for (int j = 0; j < n; j++) {

                    // i -> ... -> bridge -> ... -> j
                    // distance[i][j]能不能缩短
                    if (distance[i][bridge] != INT_MAX &&
                        distance[bridge][j] != INT_MAX &&
                        distance[i][j] >
                        distance[i][bridge] + distance[bridge][j]) {

                        distance[i][j] =
                            distance[i][bridge] + distance[bridge][j];
                    }
                }
            }
        }
    }

    static void solve() {
        while (cin >> n >> m) {

            for (int i = 0; i < m; i++) {
                cin >> path[i];
                path[i]--;
            }

            // 初始化距离矩阵
            build();

            // 读入邻接矩阵
            for (int i = 0; i < n; i++) {
                for (int j = 0; j < n; j++) {
                    cin >> distance[i][j];
                }
            }

            // Floyd算法求任意两点之间的最短距离
            floyd();

            // 计算按照path顺序经过所有城市的最短距离
            ans = 0;

            for (int i = 1; i < m; i++) {
                ans += distance[path[i - 1]][path[i]];
            }

            cout << ans << '\n';
        }
    }
};

// 静态变量定义
int Code02_Floyd::path[MAXM];
int Code02_Floyd::distance[MAXN][MAXN];

int Code02_Floyd::n = 0;
int Code02_Floyd::m = 0;
int Code02_Floyd::ans = 0;

int main() {

    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    Code02_Floyd::solve();

    return 0;
}

