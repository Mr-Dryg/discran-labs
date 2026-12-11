#include <chrono>
#include <cstdio>
#include <queue>
#include <random>
#include <vector>

using Edges = std::vector<std::pair<int, int>>;
using Groups = std::vector<std::vector<int>>;

// Наивный алгоритм: транзитивное замыкание Уоршелла, O(n^3).
Groups solve_naive(int n, const Edges& edges) {
    std::vector<std::vector<char>> r(n, std::vector<char>(n, 0));
    for (int i = 0; i < n; ++i) r[i][i] = 1;
    for (auto [a, b] : edges) { r[a - 1][b - 1] = 1; r[b - 1][a - 1] = 1; }
    for (int k = 0; k < n; ++k)
        for (int i = 0; i < n; ++i)
            if (r[i][k])
                for (int j = 0; j < n; ++j)
                    if (r[k][j]) r[i][j] = 1;
    std::vector<char> done(n, 0);
    Groups groups;
    for (int v = 0; v < n; ++v) {
        if (done[v]) continue;
        groups.emplace_back();
        for (int u = v; u < n; ++u)
            if (r[v][u]) { done[u] = 1; groups.back().push_back(u + 1); }
    }
    return groups;
}

// Эффективный вариант: тот же BFS, но указатель start_v не сбрасывается в 0.
Groups solve_bfs(int n, const Edges& edges) {
    std::vector<std::vector<int>> graph(n);
    for (auto [a, b] : edges) { --a; --b; graph[a].push_back(b); graph[b].push_back(a); }
    std::vector<int> comp(n, -1);
    std::queue<int> q;
    int groups = 0;
    for (int s = 0; s < n; ++s) {
        if (comp[s] != -1) continue;
        comp[s] = groups; q.push(s);
        while (!q.empty()) {
            int v = q.front(); q.pop();
            for (int u : graph[v]) if (comp[u] == -1) { comp[u] = groups; q.push(u); }
        }
        ++groups;
    }
    Groups res(groups);
    for (int v = 0; v < n; ++v) res[comp[v]].push_back(v + 1);
    return res;
}

template <class F>
double timeit(F f, int reps = 7) {
    double best = 0;
    for (int i = 0; i < reps; ++i) {
        auto t0 = std::chrono::steady_clock::now();
        auto r = f();
        auto t1 = std::chrono::steady_clock::now();
        volatile size_t sink = r.size(); (void)sink;
        best += std::chrono::duration<double>(t1 - t0).count();
    }
    return best / reps;
}

std::mt19937 rng(12345);
Edges random_edges(int n, int m) {
    std::uniform_int_distribution<int> d(1, n);
    Edges e;
    for (int i = 0; i < m; ++i) e.push_back({d(rng), d(rng)});
    return e;
}

int main() {
    // 1. Корректность
    int tests = 3000, multi = 0, single = 0;
    for (int t = 0; t < tests; ++t) {
        int n = std::uniform_int_distribution<int>(1, 12)(rng);
        int m = std::uniform_int_distribution<int>(1, 2 * n)(rng);
        auto e = random_edges(n, m);
        auto a = solve_bfs(n, e), b = solve_naive(n, e);
        if (a != b) { std::printf("MISMATCH on test %d\n", t); return 1; }
        (a.size() == 1 ? single : multi)++;
    }
    std::printf("Correctness vs naive: OK (%d random tests, %d with one component, %d with several)\n", tests, single, multi);

    // 2. Сравнение с наивным алгоритмом
    std::printf("\nn     m     bfs, s           naive, s         ratio\n");
    for (int n : {50, 100, 200, 400, 800}) {
        auto e = random_edges(n, 2 * n);
        double a = timeit([&] { return solve_bfs(n, e); });
        double b = timeit([&] { return solve_naive(n, e); });
        std::printf("%-5d %-5d %.9f  %.9f  %.1f\n", n, 2 * n, a, b, b / a);
    }

    // 3. Масштабирование: m = n, случайный граф
    std::printf("\nn       m       random, s     path(1 comp), s   ns/(n+m) random\n");
    for (int n : {12500, 25000, 50000, 100000}) {
        auto e = random_edges(n, n);
        Edges p;
        for (int i = 1; i < n; ++i) p.push_back({i, i + 1});
        p.push_back({1, 2});
        double a = timeit([&] { return solve_bfs(n, e); });
        double b = timeit([&] { return solve_bfs(n, p); });
        std::printf("%-7d %-7d %.6f      %.6f          %.2f\n", n, n, a, b, a * 1e9 / (2.0 * n));
    }

    return 0;
}
