// Created by rost on 12/21/26.

#pragma once

#include <algorithm>
#include <queue>
#include <set>
#include <sstream>
#include <string>
#include <vector>

enum class LiteralState { ABSENT, NEGATIVE, POSITIVE };

struct Disjunct {
    std::vector<LiteralState> states;

    Disjunct(size_t n) : states(n, LiteralState::ABSENT) {}

    size_t Length() const {
        return states.size() - std::count(states.begin(), states.end(), LiteralState::ABSENT);
    }

    std::string ToString() const {
        std::stringstream res;
        res << "(";
        bool first = true;
        for (size_t k = 0; k < states.size(); ++k) {
            if (states[k] == LiteralState::ABSENT) {
                continue;
            }

            if (!first) {
                res << " v ";
            }

            if (states[k] == LiteralState::NEGATIVE) {
                res << "¬";
            }

            res << "p_" << k;

            first = false;
        }

        if (first) {
            res << "⊥";
        }
        res << ")";

        return res.str();
    }

    std::string ToLatexString() const {
        std::stringstream res;
        res << "(";
        bool first = true;
        for (size_t k = 0; k < states.size(); ++k) {
            if (states[k] == LiteralState::ABSENT) {
                continue;
            }

            if (!first) {
                res << " \\vee ";
            }

            if (states[k] == LiteralState::NEGATIVE) {
                res << " \\neg ";
            }

            res << " p_{" << k << "} ";

            first = false;
        }

        if (first) {
            res << " \\perp ";
        }
        res << ")";

        return res.str();
    }
};

bool Resolve(const Disjunct& a, const Disjunct& b, Disjunct& resolvent) {
    if (a.states.size() != b.states.size()) {
        return false;
    }

    size_t n = a.states.size();

    size_t pivot = n;
    for (size_t k = 0; k < n; ++k) {
        if (a.states[k] != LiteralState::ABSENT && b.states[k] != LiteralState::ABSENT &&
            a.states[k] != b.states[k]) {
            if (pivot != n) {
                return false;
            }

            pivot = k;
        }
    }

    if (pivot == n) {
        return false;
    }

    resolvent.states = a.states;
    for (size_t k = 0; k < n; ++k) {
        if (resolvent.states[k] == LiteralState::ABSENT) {
            resolvent.states[k] = b.states[k];
        }
    }
    resolvent.states[pivot] = LiteralState::ABSENT;

    return true;
}

bool ResolutionMethod(std::vector<Disjunct>& disjuncts, size_t n, std::vector<LiteralState>& result,
                      std::vector<std::pair<int, int>>& p) {
    result.assign(n, LiteralState::ABSENT);
    p.assign(disjuncts.size(), {-1, -1});

    std::set<std::vector<LiteralState>> used;
    std::vector<std::queue<int>> todo(n + 1);
    std::vector<int> done;

    for (size_t i = 0; i < disjuncts.size(); ++i) {
        used.insert(disjuncts[i].states);
        todo[disjuncts[i].Length()].push(i);

        if (disjuncts[i].Length() == 1) {
            for (size_t j = 0; j < n; ++j) {
                if (disjuncts[i].states[j] == LiteralState::ABSENT) {
                    continue;
                }
                result[j] = disjuncts[i].states[j];
                break;
            }
        }
    }

    bool consistent = todo[0].empty();
    while (consistent) {
        size_t len = 0;
        while (len <= n && todo[len].empty()) {
            ++len;
        }
        if (len > n) {
            break;
        }

        int i = todo[len].front();
        todo[len].pop();

        for (int j : done) {
            Disjunct d(n);
            if (!Resolve(disjuncts[i], disjuncts[j], d)) {
                continue;
            }
            if (used.contains(d.states)) {
                continue;
            }

            used.insert(d.states);

            disjuncts.emplace_back(d);
            p.emplace_back(i, j);

            if (d.Length() == 0) {
                consistent = false;
                break;
            }
            if (d.Length() == 1) {
                for (size_t k = 0; k < n; ++k) {
                    if (d.states[k] == LiteralState::ABSENT) {
                        continue;
                    }

                    result[k] = d.states[k];
                    break;
                }
            }

            todo[d.Length()].push(disjuncts.size() - 1);
        }
        done.push_back(i);
    }
    return consistent;
}

struct Edge {
    int to;
    int id;

    Edge() : to(-1), id(-1) {}

    Edge(int nto, int nid) : to(nto), id(nid) {}
};

std::vector<Disjunct> BuildKnf(const std::vector<std::vector<Edge>>& graph, int m,
                               const std::vector<int>& col) {
    size_t n = graph.size();

    std::vector<Disjunct> res;
    for (size_t v = 0; v < n; ++v) {
        for (uint mask = 0; mask < (1u << graph[v].size()); ++mask) {
            if (std::popcount(mask) % 2 == col[v]) {
                continue;
            }

            res.emplace_back(m);
            for (size_t e = 0; e < graph[v].size(); ++e) {
                if ((mask >> e) & 1) {
                    res.back().states[graph[v][e].id] = LiteralState::NEGATIVE;
                } else {
                    res.back().states[graph[v][e].id] = LiteralState::POSITIVE;
                }
            }
        }
    }

    return res;
}
