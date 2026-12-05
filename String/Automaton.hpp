#pragma once

// transitions of one automaton state, -1 if absent
template<typename N>
concept TransitionTable = std::default_initializable<N> && requires(N &n, const N &cn, typename N::Char c, int v) {
    { cn.get(c) } -> std::same_as<int>;
    n.set(c, v);
    cn.for_each([](typename N::Char, int) {});
};

// characters in [base, base + K)
template<int K, int base = 'a'>
struct ArrayNext {
    using Char = int;
    std::array<int, K> a;
    ArrayNext() { a.fill(-1); }
    int get(Char c) const { return a[c - base]; }
    void set(Char c, int v) { a[c - base] = v; }
    // f(c, v) in increasing order of c
    void for_each(auto f) const {
        for (int i = 0; i < K; i++)
            if (a[i] != -1) f(base + i, a[i]);
    }
};

template<typename Key = int>
struct MapNext {
    using Char = Key;
    std::map<Key, int> m;
    int get(const Key &c) const {
        auto it = m.find(c);
        return it == m.end() ? -1 : it->second;
    }
    void set(const Key &c, int v) { m[c] = v; }
    // f(c, v) in increasing order of c
    void for_each(auto f) const {
        for (auto &[c, v] : m) f(c, v);
    }
};

// states are 0..size()-1 with root 0, transition(v, c) is the next state or -1
template<typename A>
concept Automaton = requires(const A &a, int v, const typename A::Char &c) {
    { a.size() } -> std::same_as<int>;
    { a.transition(v, c) } -> std::same_as<int>;
};
// link[v] is the fail / suffix link, -1 for the root
template<typename A>
concept LinkedAutomaton = Automaton<A> && requires(const A &a) {
    { a.link } -> std::convertible_to<const std::vector<int> &>;
};
// next[v] stores the transitions of v
template<typename A>
concept TableAutomaton = Automaton<A> && TransitionTable<std::ranges::range_value_t<decltype(A::next)>>;

using Lower = ArrayNext<26, 'a'>;
using Upper = ArrayNext<26, 'A'>;
using Digit = ArrayNext<10, '0'>;
