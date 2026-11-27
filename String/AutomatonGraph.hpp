#pragma once

#include "Automaton.hpp"
#include "Graph/RootedTree.hpp"

// the tree of a.link, rooted at 0
RootedTree link_tree(const LinkedAutomaton auto &a) {
    return RootedTree::from_parents(a.link);
}

// an edge v -> u with weight c for every transition
template<TableAutomaton A>
Graph<true, typename A::Char> transition_graph(const A &a) {
    Graph<true, typename A::Char> g(a.size());
    for (int v = 0; v < a.size(); v++)
        a.next[v].for_each([&](auto c, int u) { g.add_edge(v, u, c); });
    return g;
}
