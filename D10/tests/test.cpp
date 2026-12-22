// Created by rost on 12/21/26.

#include "../src/solve.hpp"

#include <bit>
#include <initializer_list>
#include <random>

#include <gtest/gtest.h>

namespace rost_tests {

bool operator==(const Disjunct& lhs, const Disjunct& rhs) {
    if (lhs.states.size() != rhs.states.size()) {
        return false;
    }

    size_t n = lhs.states.size();
    for (size_t i = 0; i < n; ++i) {
        if (lhs.states[i] != rhs.states[i]) {
            return false;
        }
    }
    return true;
}

TEST(RostTestsuite, DisjunctLength1) {
    Disjunct d(4);

    ASSERT_EQ(d.Length(), 0);

    d.states[0] = LiteralState::POSITIVE;
    d.states[2] = LiteralState::NEGATIVE;

    ASSERT_EQ(d.Length(), 2);

    d.states[1] = LiteralState::POSITIVE;

    ASSERT_EQ(d.Length(), 3);
}

TEST(RostTestsuite, DisjunctToString1) {
    Disjunct d(3);

    ASSERT_EQ(d.ToString(), "(⊥)");

    d.states[0] = LiteralState::NEGATIVE;
    d.states[2] = LiteralState::POSITIVE;

    ASSERT_EQ(d.ToString(), "(¬p_0 v p_2)");
}

TEST(RostTestsuite, Resolve1) {
    // p_1 v p_2, p_1 v ~p_2 -> p_1
    Disjunct a1(2), b1(2), res1(2), correct1(2);
    a1.states[0] = LiteralState::POSITIVE;
    a1.states[1] = LiteralState::POSITIVE;

    b1.states[0] = LiteralState::POSITIVE;
    b1.states[1] = LiteralState::NEGATIVE;

    ASSERT_TRUE(Resolve(a1, b1, res1));

    correct1.states[0] = LiteralState::POSITIVE;
    correct1.states[1] = LiteralState::ABSENT;

    ASSERT_TRUE(res1 == correct1);

    // p_1 v ~p_2 v ~p_3, p_1 v p_2 v ~p_3 -> p_1 v ~p_3
    Disjunct a2(3), b2(3), res2(3), correct2(3);
    a2.states[0] = LiteralState::POSITIVE;
    a2.states[1] = LiteralState::NEGATIVE;
    a2.states[2] = LiteralState::NEGATIVE;

    b2.states[0] = LiteralState::POSITIVE;
    b2.states[1] = LiteralState::POSITIVE;
    b2.states[2] = LiteralState::NEGATIVE;

    ASSERT_TRUE(Resolve(a2, b2, res2));

    correct2.states[0] = LiteralState::POSITIVE;
    correct2.states[1] = LiteralState::ABSENT;
    correct2.states[2] = LiteralState::NEGATIVE;

    ASSERT_TRUE(res2 == correct2);

    // p_1, ~p_1
    Disjunct a3(1), b3(1), res3(1), correct3(1);
    a3.states[0] = LiteralState::POSITIVE;
    b3.states[0] = LiteralState::NEGATIVE;

    ASSERT_TRUE(Resolve(a3, b3, res3));

    correct3.states[0] = LiteralState::ABSENT;

    ASSERT_TRUE(res3 == correct3);

    // p_1, p_1
    Disjunct a4(1), b4(1), res4(1), correct4(1);
    a4.states[0] = LiteralState::POSITIVE;
    b4.states[0] = LiteralState::POSITIVE;

    ASSERT_FALSE(Resolve(a4, b4, res4));

    correct4.states[0] = LiteralState::ABSENT;

    ASSERT_TRUE(res4 == correct4);

    // p_1 v ~p_2, ~p_1 v p_2 -> p_1 v ~p_1 or p_2 v ~p_2 -
    Disjunct a5(2), b5(2), res5(2), correct5(2);
    a5.states[0] = LiteralState::POSITIVE;
    a5.states[1] = LiteralState::NEGATIVE;
    b5.states[0] = LiteralState::NEGATIVE;
    b5.states[1] = LiteralState::POSITIVE;

    ASSERT_FALSE(Resolve(a5, b5, res5));

    correct5.states[0] = LiteralState::ABSENT;
    correct5.states[1] = LiteralState::ABSENT;

    ASSERT_TRUE(res5 == correct5);
}

TEST(RostTestsuite, ResolveDifferentSizes) {
    Disjunct a(2), b(3), res(2);

    a.states[0] = LiteralState::POSITIVE;
    b.states[0] = LiteralState::NEGATIVE;

    ASSERT_FALSE(Resolve(a, b, res));
}

TEST(RostTestsuite, ResolutionMethodEmpty1) {
    std::vector<Disjunct> disjuncts;

    std::vector<LiteralState> result;
    std::vector<std::pair<int, int>> p;

    ASSERT_TRUE(ResolutionMethod(disjuncts, 2, result, p));

    ASSERT_EQ(result.size(), 2);
    ASSERT_EQ(p.size(), 0);
}

TEST(RostTestsuite, ResolutionMethodContradiction1) {
    // p, ~p -> ⊥
    std::vector<Disjunct> disjuncts;

    disjuncts.emplace_back(1);
    disjuncts.back().states[0] = LiteralState::POSITIVE;

    disjuncts.emplace_back(1);
    disjuncts.back().states[0] = LiteralState::NEGATIVE;

    std::vector<LiteralState> result;
    std::vector<std::pair<int, int>> p;

    ASSERT_FALSE(ResolutionMethod(disjuncts, 1, result, p));

    ASSERT_EQ(disjuncts.size(), 3);
    ASSERT_EQ(disjuncts.back().Length(), 0);

    ASSERT_EQ(p.size(), 3);
    ASSERT_EQ(p.back(), std::make_pair(1, 0));
}

TEST(RostTestsuite, ResolutionMethodUnit1) {
    // (p_0 v p_1), (~p_0 v p_1) -> p_1
    std::vector<Disjunct> disjuncts;

    disjuncts.emplace_back(2);
    disjuncts.back().states[0] = LiteralState::POSITIVE;
    disjuncts.back().states[1] = LiteralState::POSITIVE;

    disjuncts.emplace_back(2);
    disjuncts.back().states[0] = LiteralState::NEGATIVE;
    disjuncts.back().states[1] = LiteralState::POSITIVE;

    std::vector<LiteralState> result;
    std::vector<std::pair<int, int>> p;

    ASSERT_TRUE(ResolutionMethod(disjuncts, 2, result, p));

    ASSERT_EQ(disjuncts.size(), 3);

    Disjunct correct(2);
    correct.states[1] = LiteralState::POSITIVE;

    ASSERT_TRUE(disjuncts.back() == correct);
    ASSERT_EQ(result[1], LiteralState::POSITIVE);
}

TEST(RostTestsuite, ResolutionMethodEmptyClause1) {
    // КНФ уже содержит пустой дизъюнкт
    std::vector<Disjunct> disjuncts;
    disjuncts.emplace_back(2);

    std::vector<LiteralState> result;
    std::vector<std::pair<int, int>> p;

    ASSERT_FALSE(ResolutionMethod(disjuncts, 2, result, p));
}

TEST(RostTestsuite, BuildKnf1) {
    // Изолированная вершина с col = 0
    // Получаем пустую КНФ
    std::vector<int> col1 = {0};
    std::vector<std::vector<Edge>> graph1 = {{}};

    auto res1 = BuildKnf(graph1, 0, col1);
    std::vector<Disjunct> correct1 = std::vector<Disjunct>();

    ASSERT_EQ(res1.size(), correct1.size());

    for (size_t i = 0; i < res1.size(); ++i) {
        ASSERT_TRUE(res1[i] == correct1[i]);
    }
}

TEST(RostTestsuite, BuildKnfIsolatedVertex1) {
    // Изолированная вершина с col = 1
    // Условие невыполнимо, поэтому получаем пустой дизъюнкт
    std::vector<int> col = {1};
    std::vector<std::vector<Edge>> graph = {{}};

    auto res = BuildKnf(graph, 0, col);

    ASSERT_EQ(res.size(), 1);
    ASSERT_EQ(res[0].Length(), 0);
}

TEST(RostTestsuite, BuildKnfOneEdge1) {
    // Две вершины, соединённые одним ребром
    // Для обеих вершин col = 0, поэтому ребро не должно быть выбрано
    std::vector<int> col = {0, 0};
    std::vector<std::vector<Edge>> graph(2);

    graph[0].emplace_back(1, 0);
    graph[1].emplace_back(0, 0);

    auto res = BuildKnf(graph, 1, col);

    ASSERT_EQ(res.size(), 2);

    Disjunct correct(1);
    correct.states[0] = LiteralState::NEGATIVE;

    ASSERT_TRUE(res[0] == correct);
    ASSERT_TRUE(res[1] == correct);
}

TEST(RostTestsuite, BuildKnfOneEdge2) {
    // Для первой вершины col = 0, для второй col = 1
    // Получаем ~p_0 ^ p_0 - противоречие
    std::vector<int> col = {0, 1};
    std::vector<std::vector<Edge>> graph(2);

    graph[0].emplace_back(1, 0);
    graph[1].emplace_back(0, 0);

    auto res = BuildKnf(graph, 1, col);

    ASSERT_EQ(res.size(), 2);

    Disjunct negative(1);
    negative.states[0] = LiteralState::NEGATIVE;

    Disjunct positive(1);
    positive.states[0] = LiteralState::POSITIVE;

    ASSERT_TRUE(res[0] == negative);
    ASSERT_TRUE(res[1] == positive);
}
}  // namespace rost_tests

namespace claude_tests {

using Clauses = std::vector<Disjunct>;
using Proof = std::vector<std::pair<int, int>>;

// Литералы как в DIMACS: +1 это p_0, -2 это ¬p_1
Disjunct Make(size_t n, std::initializer_list<int> literals) {
    Disjunct d(n);
    for (int l : literals) {
        d.states[std::abs(l) - 1] = l > 0 ? LiteralState::POSITIVE : LiteralState::NEGATIVE;
    }
    return d;
}

// Бит k в values задаёт значение p_k
bool Holds(const Clauses& knf, uint32_t values) {
    return std::all_of(knf.begin(), knf.end(), [values](const Disjunct& d) {
        for (size_t k = 0; k < d.states.size(); ++k) {
            LiteralState need = (values >> k) & 1 ? LiteralState::POSITIVE : LiteralState::NEGATIVE;
            if (d.states[k] == need) {
                return true;
            }
        }
        return false;
    });
}

bool BruteForceSat(const Clauses& knf, size_t n) {
    for (uint32_t values = 0; values < (1u << n); ++values) {
        if (Holds(knf, values)) {
            return true;
        }
    }
    return false;
}

// Каждый выведенный дизъюнкт обязан быть резольвентой двух более ранних
void CheckProof(const Clauses& all, const Proof& p, size_t input_size) {
    ASSERT_EQ(all.size(), p.size());
    for (size_t i = 0; i < all.size(); ++i) {
        auto [a, b] = p[i];
        if (i < input_size) {
            EXPECT_EQ(a, -1);
            EXPECT_EQ(b, -1);
            continue;
        }
        ASSERT_TRUE(a >= 0 && static_cast<size_t>(a) < i);
        ASSERT_TRUE(b >= 0 && static_cast<size_t>(b) < i);
        Disjunct d(all[i].states.size());
        ASSERT_TRUE(Resolve(all[a], all[b], d));
        EXPECT_EQ(d.states, all[i].states);
    }
}

std::vector<std::vector<Edge>> MakeGraph(int n, const std::vector<std::pair<int, int>>& edges) {
    std::vector<std::vector<Edge>> graph(n);
    for (int id = 0; id < static_cast<int>(edges.size()); ++id) {
        auto [v, u] = edges[id];
        graph[v].emplace_back(u, id);
        graph[u].emplace_back(v, id);
    }
    return graph;
}

// ---------- Disjunct ----------

TEST(ClaudeTestsuite, DisjunctLength) {
    EXPECT_EQ(Make(4, {}).Length(), 0u);
    EXPECT_EQ(Make(4, {1, -3}).Length(), 2u);
    EXPECT_EQ(Make(3, {1, 2, 3}).Length(), 3u);
}

TEST(ClaudeTestsuite, DisjunctToString) {
    EXPECT_EQ(Make(3, {}).ToString(), "(⊥)");
    EXPECT_EQ(Make(3, {2}).ToString(), "(p_1)");
    EXPECT_EQ(Make(3, {1, -3}).ToString(), "(p_0 v ¬p_2)");
}

TEST(ClaudeTestsuite, DisjunctToLatexString) {
    EXPECT_EQ(Make(3, {}).ToLatexString(), "( \\perp )");
    EXPECT_EQ(Make(3, {1, -3}).ToLatexString(), "( p_{0}  \\vee  \\neg  p_{2} )");
}

// ---------- Resolve ----------

TEST(ClaudeTestsuite, Resolve1) {
    Disjunct r(4);
    ASSERT_TRUE(Resolve(Make(4, {1, 2}), Make(4, {-1, 3}), r));
    EXPECT_EQ(r.states, Make(4, {2, 3}).states);
}

TEST(ClaudeTestsuite, ResolveMergesCommonLiterals) {
    Disjunct r(3);
    ASSERT_TRUE(Resolve(Make(3, {1, 2}), Make(3, {-1, 2}), r));
    EXPECT_EQ(r.states, Make(3, {2}).states);
}

TEST(ClaudeTestsuite, ResolveToEmpty) {
    Disjunct r(1);
    ASSERT_TRUE(Resolve(Make(1, {1}), Make(1, {-1}), r));
    EXPECT_EQ(r.Length(), 0u);
}

TEST(ClaudeTestsuite, ResolveIsSymmetric) {
    Disjunct ab(3);
    Disjunct ba(3);
    ASSERT_TRUE(Resolve(Make(3, {1, -2}), Make(3, {2, 3}), ab));
    ASSERT_TRUE(Resolve(Make(3, {2, 3}), Make(3, {1, -2}), ba));
    EXPECT_EQ(ab.states, ba.states);
}

TEST(ClaudeTestsuite, ResolveFailureKeepsOutput) {
    const Disjunct before = Make(3, {3});
    Disjunct r = before;

    EXPECT_FALSE(Resolve(Make(3, {1}), Make(3, {2}), r));          // нет контрарной пары
    EXPECT_FALSE(Resolve(Make(3, {1, 2}), Make(3, {1, 2}), r));    // одинаковые
    EXPECT_FALSE(Resolve(Make(3, {1, 2}), Make(3, {-1, -2}), r));  // две контрарные пары
    EXPECT_FALSE(Resolve(Make(2, {1}), Make(3, {-1}), r));         // разные размеры
    EXPECT_EQ(r.states, before.states);
}

// ---------- ResolutionMethod ----------

TEST(ClaudeTestsuite, ResolutionMethod1) {
    Clauses d = {Make(2, {1, 2}), Make(2, {1, -2}), Make(2, {-1, 2}), Make(2, {-1, -2})};
    std::vector<LiteralState> result;
    Proof p;

    ASSERT_FALSE(ResolutionMethod(d, 2, result, p));
    EXPECT_EQ(d.back().Length(), 0u);
    CheckProof(d, p, 4);
}

TEST(ClaudeTestsuite, ResolutionMethodSatisfiable) {
    Clauses d = {Make(2, {1, 2}), Make(2, {-1, 2})};
    std::vector<LiteralState> result;
    Proof p;

    ASSERT_TRUE(ResolutionMethod(d, 2, result, p));
    ASSERT_EQ(result.size(), 2u);
    EXPECT_EQ(result[0], LiteralState::ABSENT);
    EXPECT_EQ(result[1], LiteralState::POSITIVE);  // выведен юнит p_1
    CheckProof(d, p, 2);
}

TEST(ClaudeTestsuite, ResolutionMethodEmptyFormula) {
    Clauses d;
    std::vector<LiteralState> result;
    Proof p;

    EXPECT_TRUE(ResolutionMethod(d, 3, result, p));
    EXPECT_EQ(result, std::vector<LiteralState>(3, LiteralState::ABSENT));
    EXPECT_TRUE(p.empty());
}

TEST(ClaudeTestsuite, ResolutionMethodResetsOutputs) {
    Clauses d = {Make(2, {1})};
    std::vector<LiteralState> result(7, LiteralState::NEGATIVE);
    Proof p(5, {3, 3});

    ASSERT_TRUE(ResolutionMethod(d, 2, result, p));
    EXPECT_EQ(result.size(), 2u);
    EXPECT_EQ(p, Proof(1, {-1, -1}));
}

// Формула с пустым дизъюнктом невыполнима
TEST(ClaudeTestsuite, ResolutionMethodEmptyClauseInInput) {
    Clauses d = {Make(1, {})};
    std::vector<LiteralState> result;
    Proof p;

    EXPECT_FALSE(ResolutionMethod(d, 1, result, p));
}

// Сверка с полным перебором на случайных формулах (фиксированный seed)
TEST(ClaudeTestsuite, ResolutionMethodMatchesBruteForce) {
    std::mt19937 gen(12345);
    const size_t n = 4;

    for (int test = 0; test < 500; ++test) {
        Clauses knf;
        const size_t count = 1 + gen() % 12;
        while (knf.size() < count) {
            Disjunct c(n);
            for (auto& s : c.states) {
                s = static_cast<LiteralState>(gen() % 3);
            }
            if (c.Length() > 0) {
                knf.push_back(c);
            }
        }

        Clauses d = knf;
        std::vector<LiteralState> result;
        Proof p;
        const bool consistent = ResolutionMethod(d, n, result, p);

        SCOPED_TRACE("test " + std::to_string(test));
        ASSERT_EQ(consistent, BruteForceSat(knf, n));
        CheckProof(d, p, knf.size());

        // Всё, что попало в result, должно следовать из формулы
        if (consistent) {
            for (uint32_t values = 0; values < (1u << n); ++values) {
                if (!Holds(knf, values)) {
                    continue;
                }
                for (size_t k = 0; k < n; ++k) {
                    if (result[k] != LiteralState::ABSENT) {
                        EXPECT_EQ((values >> k) & 1, result[k] == LiteralState::POSITIVE ? 1u : 0u);
                    }
                }
            }
        }
    }
}

// ---------- BuildKnf ----------

TEST(ClaudeTestsuite, BuildKnf1) {
    // Путь 0 - 1 - 2
    auto knf = BuildKnf(MakeGraph(3, {{0, 1}, {1, 2}}), 2, {1, 0, 1});

    const Clauses expected = {Make(2, {1}), Make(2, {-1, 2}), Make(2, {1, -2}), Make(2, {2})};
    ASSERT_EQ(knf.size(), expected.size());
    for (size_t i = 0; i < knf.size(); ++i) {
        EXPECT_EQ(knf[i].states, expected[i].states) << i;
    }
}

TEST(ClaudeTestsuite, BuildKnfIsolatedVertex) {
    EXPECT_TRUE(BuildKnf(MakeGraph(1, {}), 0, {0}).empty());

    auto knf = BuildKnf(MakeGraph(1, {}), 0, {1});
    ASSERT_EQ(knf.size(), 1u);
    EXPECT_EQ(knf[0].Length(), 0u);
}

// КНФ истинна ровно тогда, когда чётность степени каждой вершины равна её цвету
TEST(ClaudeTestsuite, BuildKnfSemantics) {
    const std::vector<std::pair<int, int>> edges = {{0, 1}, {1, 2}, {2, 0}, {2, 3}};
    const auto graph = MakeGraph(4, edges);

    for (uint32_t colors = 0; colors < 16; ++colors) {
        std::vector<int> col(4);
        for (int v = 0; v < 4; ++v) {
            col[v] = (colors >> v) & 1;
        }
        auto knf = BuildKnf(graph, 4, col);

        for (uint32_t values = 0; values < 16; ++values) {
            bool expected = true;
            for (int v = 0; v < 4; ++v) {
                uint32_t incident = 0;
                for (const Edge& e : graph[v]) {
                    incident += (values >> e.id) & 1;
                }
                expected &= static_cast<int>(incident % 2) == col[v];
            }
            EXPECT_EQ(Holds(knf, values), expected) << colors << ' ' << values;
        }
    }
}

// ---------- Всё вместе: цейтинские формулы ----------

// Для связного графа формула выполнима <=> сумма цветов чётна
TEST(ClaudeTestsuite, TseitinParity) {
    const auto graph = MakeGraph(4, {{0, 1}, {0, 2}, {0, 3}, {1, 2}, {1, 3}, {2, 3}});

    for (uint32_t colors = 0; colors < 16; ++colors) {
        std::vector<int> col(4);
        for (int v = 0; v < 4; ++v) {
            col[v] = (colors >> v) & 1;
        }
        auto d = BuildKnf(graph, 6, col);
        const size_t input_size = d.size();
        std::vector<LiteralState> result;
        Proof p;

        SCOPED_TRACE("colors " + std::to_string(colors));
        EXPECT_EQ(ResolutionMethod(d, 6, result, p), std::popcount(colors) % 2 == 0);
        CheckProof(d, p, input_size);
    }
}

}  // namespace claude_tests

namespace chatgpt_tests {
namespace {

using LS = LiteralState;

// Создаёт дизъюнкт из списка пар: индекс переменной и её состояние.
Disjunct MakeDisjunct(size_t n, std::initializer_list<std::pair<size_t, LS>> literals) {
    Disjunct d(n);

    for (const auto& [index, state] : literals) {
        d.states.at(index) = state;
    }

    return d;
}

}  // namespace

// ------------------------------------------------------------
// Disjunct
// ------------------------------------------------------------

TEST(ChatGPTTestsuite, DisjunctTest_Length) {
    Disjunct empty(3);
    EXPECT_EQ(empty.Length(), 0);

    Disjunct single = MakeDisjunct(3, {{1, LS::POSITIVE}});
    EXPECT_EQ(single.Length(), 1);

    Disjunct multiple = MakeDisjunct(4, {{0, LS::NEGATIVE}, {2, LS::POSITIVE}, {3, LS::NEGATIVE}});
    EXPECT_EQ(multiple.Length(), 3);
}

TEST(ChatGPTTestsuite, DisjunctTest_ToString) {
    Disjunct d = MakeDisjunct(3, {{0, LS::NEGATIVE}, {2, LS::POSITIVE}});

    EXPECT_EQ(d.ToString(), "(¬p_0 v p_2)");
}

TEST(ChatGPTTestsuite, DisjunctTest_EmptyToString) {
    Disjunct d(3);

    EXPECT_EQ(d.ToString(), "(⊥)");
}

// ------------------------------------------------------------
// Resolve
// ------------------------------------------------------------

TEST(ChatGPTTestsuite, ResolveTest_ResolvesOneComplementaryPair) {
    // a = (p_0 v p_1 v ¬p_3)
    Disjunct a = MakeDisjunct(4, {{0, LS::POSITIVE}, {1, LS::POSITIVE}, {3, LS::NEGATIVE}});

    // b = (¬p_1 v p_2 v ¬p_3)
    Disjunct b = MakeDisjunct(4, {{1, LS::NEGATIVE}, {2, LS::POSITIVE}, {3, LS::NEGATIVE}});

    Disjunct resolvent(4);

    ASSERT_TRUE(Resolve(a, b, resolvent));

    // Результат: (p_0 v p_2 v ¬p_3)
    EXPECT_EQ(resolvent.states,
              (std::vector<LS>{LS::POSITIVE, LS::ABSENT, LS::POSITIVE, LS::NEGATIVE}));

    EXPECT_EQ(resolvent.Length(), 3);
}

TEST(ChatGPTTestsuite, ResolveTest_ResolvesComplementaryPairAtFirstPosition) {
    Disjunct a = MakeDisjunct(3, {{0, LS::POSITIVE}, {2, LS::NEGATIVE}});

    Disjunct b = MakeDisjunct(3, {{0, LS::NEGATIVE}, {1, LS::POSITIVE}});

    Disjunct resolvent(3);

    ASSERT_TRUE(Resolve(a, b, resolvent));

    EXPECT_EQ(resolvent.states, (std::vector<LS>{LS::ABSENT, LS::POSITIVE, LS::NEGATIVE}));
}

TEST(ChatGPTTestsuite, ResolveTest_DoesNotResolveWithoutComplementaryPair) {
    Disjunct a = MakeDisjunct(3, {{0, LS::POSITIVE}});

    Disjunct b = MakeDisjunct(3, {{1, LS::NEGATIVE}});

    Disjunct resolvent(3);

    EXPECT_FALSE(Resolve(a, b, resolvent));
}

TEST(ChatGPTTestsuite, ResolveTest_DoesNotResolveIdenticalLiterals) {
    Disjunct a = MakeDisjunct(2, {{0, LS::POSITIVE}});

    Disjunct b = MakeDisjunct(2, {{0, LS::POSITIVE}});

    Disjunct resolvent(2);

    EXPECT_FALSE(Resolve(a, b, resolvent));
}

TEST(ChatGPTTestsuite, ResolveTest_DoesNotResolveTwoComplementaryPairs) {
    // a = (p_0 v ¬p_1)
    Disjunct a = MakeDisjunct(2, {{0, LS::POSITIVE}, {1, LS::NEGATIVE}});

    // b = (¬p_0 v p_1)
    Disjunct b = MakeDisjunct(2, {{0, LS::NEGATIVE}, {1, LS::POSITIVE}});

    Disjunct resolvent(2);

    EXPECT_FALSE(Resolve(a, b, resolvent));
}

TEST(ChatGPTTestsuite, ResolveTest_DoesNotResolveDifferentSizes) {
    Disjunct a(2);
    Disjunct b(3);

    Disjunct resolvent(2);

    EXPECT_FALSE(Resolve(a, b, resolvent));
}

// ------------------------------------------------------------
// ResolutionMethod
// ------------------------------------------------------------

TEST(ChatGPTTestsuite, ResolutionMethodTest_FindsContradictionBetweenUnitClauses) {
    // (p_0) ^ (¬p_0)
    std::vector<Disjunct> disjuncts = {MakeDisjunct(1, {{0, LS::POSITIVE}}),
                                       MakeDisjunct(1, {{0, LS::NEGATIVE}})};

    std::vector<LS> result;
    std::vector<std::pair<int, int>> parents;

    EXPECT_FALSE(ResolutionMethod(disjuncts, 1, result, parents));

    // Должна быть получена пустая дизъюнкция.
    ASSERT_EQ(disjuncts.back().Length(), 0);

    // Для последней дизъюнкции должны быть записаны родители.
    EXPECT_EQ(parents.back(), std::make_pair(1, 0));
}

TEST(ChatGPTTestsuite, ResolutionMethodTest_FindsContradictionAfterDerivingUnitClause) {
    // (p_0 v p_1)
    // (¬p_0 v p_1)
    // (¬p_1)
    //
    // Первые две дизъюнкции дают (p_1).
    // Затем (p_1) и (¬p_1) дают пустую дизъюнкцию.

    std::vector<Disjunct> disjuncts = {MakeDisjunct(2, {{0, LS::POSITIVE}, {1, LS::POSITIVE}}),

                                       MakeDisjunct(2, {{0, LS::NEGATIVE}, {1, LS::POSITIVE}}),

                                       MakeDisjunct(2, {{1, LS::NEGATIVE}})};

    std::vector<LS> result;
    std::vector<std::pair<int, int>> parents;

    EXPECT_FALSE(ResolutionMethod(disjuncts, 2, result, parents));

    ASSERT_EQ(disjuncts.back().Length(), 0);
}

TEST(ChatGPTTestsuite, ResolutionMethodTest_ReturnsTrueForConsistentFormula) {
    // (p_0 v p_1) ^ (p_0)
    std::vector<Disjunct> disjuncts = {MakeDisjunct(2, {{0, LS::POSITIVE}, {1, LS::POSITIVE}}),

                                       MakeDisjunct(2, {{0, LS::POSITIVE}})};

    std::vector<LS> result;
    std::vector<std::pair<int, int>> parents;

    EXPECT_TRUE(ResolutionMethod(disjuncts, 2, result, parents));

    EXPECT_EQ(result.size(), 2);
}

TEST(ChatGPTTestsuite, ResolutionMethodTest_HandlesEmptyFormula) {
    std::vector<Disjunct> disjuncts;

    std::vector<LS> result;
    std::vector<std::pair<int, int>> parents;

    EXPECT_TRUE(ResolutionMethod(disjuncts, 3, result, parents));

    EXPECT_EQ(result.size(), 3);
    EXPECT_TRUE(parents.empty());
}

// ------------------------------------------------------------
// BuildKnf
// ------------------------------------------------------------

TEST(ChatGPTTestsuite, BuildKnfTest_BuildsContradictoryFormulaForTwoVertices) {
    // Граф:
    //
    // 0 --- 1
    //
    // Для вершины 0 требуется нечётная степень,
    // для вершины 1 — чётная.
    //
    // Следовательно, одновременно должны выполняться:
    // p_0 и ¬p_0.

    std::vector<std::vector<Edge>> graph(2);

    graph[0].emplace_back(1, 0);
    graph[1].emplace_back(0, 0);

    std::vector<int> col = {1, 0};

    auto disjuncts = BuildKnf(graph, 1, col);

    ASSERT_EQ(disjuncts.size(), 2);

    EXPECT_EQ(disjuncts[0].states[0], LS::POSITIVE);
    EXPECT_EQ(disjuncts[1].states[0], LS::NEGATIVE);

    std::vector<LS> result;
    std::vector<std::pair<int, int>> parents;

    EXPECT_FALSE(ResolutionMethod(disjuncts, 1, result, parents));
}

TEST(ChatGPTTestsuite, BuildKnfTest_BuildsConsistentFormulaForTwoVertices) {
    // Для обеих вершин требуется чётная степень.
    // Достаточно не выбирать ребро.

    std::vector<std::vector<Edge>> graph(2);

    graph[0].emplace_back(1, 0);
    graph[1].emplace_back(0, 0);

    std::vector<int> col = {0, 0};

    auto disjuncts = BuildKnf(graph, 1, col);

    ASSERT_EQ(disjuncts.size(), 2);

    EXPECT_EQ(disjuncts[0].states[0], LS::NEGATIVE);
    EXPECT_EQ(disjuncts[1].states[0], LS::NEGATIVE);

    std::vector<LS> result;
    std::vector<std::pair<int, int>> parents;

    EXPECT_TRUE(ResolutionMethod(disjuncts, 1, result, parents));
}
}  // namespace chatgpt_tests