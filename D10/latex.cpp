// Created by rost on 12/21/26.

#include "src/solve.hpp"

#include <fstream>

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

    if (!consistent) {
        return 1;
    }

    std::ofstream latex("latex.txt");

    latex << "\\paragraph{Переменные}:\\\\\n";
    latex << "\\begin{itemize}\n";
    int eid = 0;
    for (int v = 0; v < n; ++v) {
        for (int u = v + 1; u < n; ++u) {
            latex << "\t\\item $p_{" << eid << "}$ - взято ли ребро $(" << v << ", " << u << ")$\n";
            eid++;
        }
    }
    latex << "\\end{itemize}\n";

    latex << "\\paragraph{Формула в виде КНФ}:\\\\\n";
    latex << "$";
    bool first = true;
    for (auto& d : knf) {
        if (!first) {
            latex << " \\wedge ";
        }
        latex << d.ToLatexString();
        first = false;
    }
    latex << "$\\\\\n";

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

    latex << "\\paragraph{Вывод противоречия методом резолюций}:\\\\\n";
    latex << "{ \\allowdisplaybreaks\n";
    latex << "\\begin{align*}\n";
    int cid = 0;
    std::vector<int> ids(disjuncts.size());
    for (size_t i = 0; i < knf.size(); ++i) {
        ids[i] = cid++;

        latex << "C_{" << ids[i] << "} &\\to ";
        latex << disjuncts[i].ToLatexString();
        latex << "\\\\\n";
    }

    for (size_t i = knf.size(); i < disjuncts.size(); ++i) {
        if (!print[i]) {
            continue;
        }
        ids[i] = cid++;

        latex << "C_{" << ids[i] << "} : C_{" << ids[p[i].first] << "}, C_{" << ids[p[i].second]
              << "} &\\to ";
        latex << disjuncts[i].ToLatexString();
        latex << "\\\\\n";
    }
    latex << "\\end{align*}\n";
    latex << "}\n";

    latex.close();
}