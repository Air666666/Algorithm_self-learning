// Source: src/class065/Code01_AStarAlgorithm.java
// Generated from the Java AST; shared-reference arrays preserve Java mutation
// semantics.

#include <iostream>
#include <vector>
#include <queue>
#include <cmath>
#include <climits>
#include <cstdlib>
#include <ctime>
#include <algorithm>

using namespace std;

// A*算法模版（对数器验证）
class Code01_AStarAlgorithm {

public:
    // 0:上，1:右，2:下，3:左
    static const int move[5];

    // Dijkstra算法
    // grid[i][j] == 0 代表障碍
    // grid[i][j] == 1 代表道路
    // 只能走上、下、左、右，不包括斜线方向
    // 返回从(startX, startY)到(targetX, targetY)的最短距离
    static int minDistance1(
        vector<vector<int>>& grid,
        int startX, int startY,
        int targetX, int targetY
    ) {
        if (grid[startX][startY] == 0 ||
            grid[targetX][targetY] == 0) {
            return -1;
        }

        int n = grid.size();
        int m = grid[0].size();

        vector<vector<int>> distance(
            n, vector<int>(m, INT_MAX)
        );

        distance[startX][startY] = 1;

        vector<vector<bool>> visited(
            n, vector<bool>(m, false)
        );

        // {行, 列, 从源点到当前点的距离}
        priority_queue<
            vector<int>,
            vector<vector<int>>,
            greater<vector<int>>
        > heap;

        heap.push({startX, startY, 1});

        while (!heap.empty()) {
            vector<int> cur = heap.top();
            heap.pop();

            int x = cur[0];
            int y = cur[1];

            if (visited[x][y]) {
                continue;
            }

            visited[x][y] = true;

            if (x == targetX && y == targetY) {
                return distance[x][y];
            }

            for (int i = 0; i < 4; i++) {
                int nx = x + move[i];
                int ny = y + move[i + 1];

                if (nx >= 0 && nx < n &&
                    ny >= 0 && ny < m &&
                    grid[nx][ny] == 1 &&
                    !visited[nx][ny] &&
                    distance[x][y] + 1 < distance[nx][ny]) {

                    distance[nx][ny] = distance[x][y] + 1;

                    heap.push({
                        nx,
                        ny,
                        distance[x][y] + 1
                    });
                }
            }
        }

        return -1;
    }

    // A*算法
    // grid[i][j] == 0 代表障碍
    // grid[i][j] == 1 代表道路
    // 只能走上、下、左、右，不包括斜线方向
    // 返回从(startX, startY)到(targetX, targetY)的最短距离
    static int minDistance2(
        vector<vector<int>>& grid,
        int startX, int startY,
        int targetX, int targetY
    ) {
        if (grid[startX][startY] == 0 ||
            grid[targetX][targetY] == 0) {
            return -1;
        }

        int n = grid.size();
        int m = grid[0].size();

        vector<vector<int>> distance(
            n, vector<int>(m, INT_MAX)
        );

        distance[startX][startY] = 1;

        vector<vector<bool>> visited(
            n, vector<bool>(m, false)
        );

        // {行, 列, 从源点出发的距离 + 当前点到终点的估计距离}
        priority_queue<
            vector<int>,
            vector<vector<int>>,
            greater<vector<int>>
        > heap;

        heap.push({
            startX,
            startY,
            1 + f1(startX, startY, targetX, targetY)
        });

        while (!heap.empty()) {
            vector<int> cur = heap.top();
            heap.pop();

            int x = cur[0];
            int y = cur[1];

            if (visited[x][y]) {
                continue;
            }

            visited[x][y] = true;

            if (x == targetX && y == targetY) {
                return distance[x][y];
            }

            for (int i = 0; i < 4; i++) {
                int nx = x + move[i];
                int ny = y + move[i + 1];

                if (nx >= 0 && nx < n &&
                    ny >= 0 && ny < m &&
                    grid[nx][ny] == 1 &&
                    !visited[nx][ny] &&
                    distance[x][y] + 1 < distance[nx][ny]) {

                    distance[nx][ny] = distance[x][y] + 1;

                    heap.push({
                        nx,
                        ny,
                        distance[x][y] + 1 +
                        f1(nx, ny, targetX, targetY)
                    });
                }
            }
        }

        return -1;
    }

    // 曼哈顿距离
    static int f1(int x, int y, int targetX, int targetY) {
        return abs(targetX - x) + abs(targetY - y);
    }

    // 对角线距离
    static int f2(int x, int y, int targetX, int targetY) {
        return max(
            abs(targetX - x),
            abs(targetY - y)
        );
    }

    // 欧式距离
    static double f3(int x, int y, int targetX, int targetY) {
        return sqrt(
            pow(targetX - x, 2) +
            pow(targetY - y, 2)
        );
    }

    // 为了测试：随机生成地图
    static vector<vector<int>> randomGrid(int n) {
        vector<vector<int>> grid(
            n, vector<int>(n)
        );

        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                if ((double)rand() / RAND_MAX < 0.3) {
                    // 每个格子有30%概率是0
                    grid[i][j] = 0;
                } else {
                    // 每个格子有70%概率是1
                    grid[i][j] = 1;
                }
            }
        }

        return grid;
    }
};

// 静态数组定义
const int Code01_AStarAlgorithm::move[5] = {
    -1, 0, 1, 0, -1
};

// 对数器测试
int main() {
    srand(time(nullptr));

    int len = 100;
    int testTime = 10000;

    cout << "功能测试开始" << endl;

    for (int i = 0; i < testTime; i++) {
        int n = rand() % len + 2;

        vector<vector<int>> grid =
            Code01_AStarAlgorithm::randomGrid(n);

        int startX = rand() % n;
        int startY = rand() % n;
        int targetX = rand() % n;
        int targetY = rand() % n;

        int ans1 = Code01_AStarAlgorithm::minDistance1(
            grid, startX, startY, targetX, targetY
        );

        int ans2 = Code01_AStarAlgorithm::minDistance2(
            grid, startX, startY, targetX, targetY
        );

        if (ans1 != ans2) {
            cout << "出错了!" << endl;
        }
    }

    cout << "功能测试结束" << endl;

    cout << "性能测试开始" << endl;

    vector<vector<int>> grid =
        Code01_AStarAlgorithm::randomGrid(4000);

    int startX = 0;
    int startY = 0;
    int targetX = 3900;
    int targetY = 3900;

    clock_t start, end;

    start = clock();

    int ans1 = Code01_AStarAlgorithm::minDistance1(
        grid, startX, startY, targetX, targetY
    );

    end = clock();

    cout << "运行dijkstra算法结果: "
         << ans1
         << ", 运行时间(毫秒): "
         << (double)(end - start) * 1000 / CLOCKS_PER_SEC
         << endl;

    start = clock();

    int ans2 = Code01_AStarAlgorithm::minDistance2(
        grid, startX, startY, targetX, targetY
    );

    end = clock();

    cout << "运行A*算法结果: "
         << ans2
         << ", 运行时间(毫秒): "
         << (double)(end - start) * 1000 / CLOCKS_PER_SEC
         << endl;

    cout << "性能测试结束" << endl;

    return 0;
}
