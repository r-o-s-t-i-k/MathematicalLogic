// Created by rost on 12/21/26.

#include "src/solve.hpp"

#include <iostream>

int main() {
    const int n = 5;
    std::vector<int> col(n, 0);
    std::vector<std::vector<Edge>> graph(n);

    col[0] = 1;
    int id = 0;
    for (int v = 0; v < n; ++v) {
        for (int u = v + 1; u < n; ++u) {
            graph[v].emplace_back(u, id);
            graph[u].emplace_back(v, id);

            id++;
        }
    }

    std::vector<Disjunct> knf = BuildKnf(graph, id, col);

    auto disjuncts = knf;
    std::vector<LiteralState> result;
    std::vector<std::pair<int, int>> p;
    bool consistent = ResolutionMethod(disjuncts, id, result, p);

    if (consistent) {
        std::cout << "Противоречие не полученно\n";
        return 0;
    }

    std::cout << "Переменные\n";
    int eid = 0;
    for (int v = 0; v < n; ++v) {
        for (int u = v + 1; u < n; ++u) {
            std::cout << "p_" << eid << " - взято ли ребро (" << v << ", " << u << ")\n";
            eid++;
        }
    }

    std::cout << "\nФормула в виде КНФ:\n";
    bool first = true;
    for (auto& d : knf) {
        if (!first) {
            std::cout << " ^ ";
        }
        std::cout << d.ToString();
        first = false;
    }
    std::cout << '\n';

    // Выбираем, что было использованно в выводе
    std::vector<bool> print(disjuncts.size());
    for (size_t i = 0; i < knf.size(); ++i) {
        print[i] = true;
    }

    std::queue<int> q;
    q.push(disjuncts.size() - 1);
    print.back() = 1;

    while (!q.empty()) {
        int i = q.front();
        q.pop();

        if (p[i].first != -1 && !print[p[i].first]) {
            print[p[i].first] = 1;
            q.push(p[i].first);
        }
        if (p[i].second != -1 && !print[p[i].second]) {
            print[p[i].second] = 1;
            q.push(p[i].second);
        }
    }

    std::cout << "\nВывод противоречия методом резолюций:\n";
    int cid = 0;
    std::vector<int> ids(disjuncts.size());
    for (size_t i = 0; i < knf.size(); ++i) {
        ids[i] = cid++;

        std::cout << "C_" << ids[i] << " -> ";
        std::cout << disjuncts[i].ToString();
        std::cout << "\n";
    }

    for (size_t i = knf.size(); i < disjuncts.size(); ++i) {
        if (!print[i]) {
            continue;
        }
        ids[i] = cid++;

        std::cout << "C_" << ids[i] << ": C_" << ids[p[i].first] << ", C_" << ids[p[i].second]
                  << " -> ";
        std::cout << disjuncts[i].ToString();
        std::cout << "\n";
    }
}