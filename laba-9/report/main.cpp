#include <iostream>
#include <queue>
#include <vector>

int main(void) {
    int n, m;
    std::cin >> n >> m;

    std::vector<std::vector<int>> graph(n);

    int v1, v2;
    for (int i = 0; i < m; ++i) {
        std::cin >> v1 >> v2;
        --v1;
        --v2;
        graph[v1].push_back(v2);
        graph[v2].push_back(v1);
    }

    struct v_info {
        bool visited;
        int group_index;
    };

    std::vector<v_info> vertexes;
    vertexes.resize(n, {false, -1});

    std::queue<int> next_vertexes;

    for (int group = 0;; ++group) {
        int start_v = 0;
        for (; start_v < n && vertexes[start_v].visited; ++start_v) {}
        if (start_v >= n) {
            break;
        }

        next_vertexes.push(start_v);
        vertexes[start_v].visited = true;

        while (!next_vertexes.empty()) {
            int v = next_vertexes.front();
            next_vertexes.pop();
            vertexes[v].group_index = group;

            for (int next_v : graph[v]) {
                if (!vertexes[next_v].visited) {
                    vertexes[next_v].visited = true;
                    next_vertexes.push(next_v);
                }
            }
        }
    }

    std::vector<std::vector<int>> groups;

    for (int v = 0; v < n; ++v) {
        int g_i = vertexes[v].group_index;
        if (g_i >= groups.size()) {
            groups.resize(g_i + 1);
        }
        groups[g_i].push_back(v);
    }

    for (auto& g : groups) {
        for (auto& elem : g) {
            std::cout << ++elem << ' ';
        }
        std::cout << '\n';
    }
}