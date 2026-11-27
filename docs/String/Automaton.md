---
title: Automaton
documentation_of: ../../String/Automaton.hpp
---

The common interface of the string automata, and the transition tables that set their alphabet.

## Concepts

```cpp
template<typename A> concept Automaton;         // Char, size(), go(v, c)
template<typename A> concept LinkedAutomaton;   // Automaton with link
template<typename A> concept TableAutomaton;    // Automaton with next
```

* States are $0, \dots$, `size() - 1`, and $0$ is the root (the empty string, except in `PalindromicTree`). `go(v, c)` is the next state, or $-1$ if there is none.
* `link[v]` is the fail / suffix link, $-1$ for the root. It always points to a state of a shorter string, so `link` is a tree rooted at $0$: [`link_tree`](AutomatonGraph.hpp.html) works on any `LinkedAutomaton`.
* `next[v]` is the `NextTable` of $v$: [`transition_graph`](AutomatonGraph.hpp.html) works on any `TableAutomaton`.

| | `Automaton` | `LinkedAutomaton` | `TableAutomaton` |
| --- | --- | --- | --- |
| [KMP](KMP.hpp.html) | yes | yes | no, `go` compares with the pattern |
| [Trie](Trie.hpp.html) | yes | no | yes |
| [AhoCorasick](AhoCorasick.hpp.html) | yes | yes | yes |
| [SuffixAutomaton](SuffixAutomaton.hpp.html) | yes | yes | yes |
| [PalindromicTree](PalindromicTree.hpp.html) | yes | yes | yes |

## Transition tables

The transitions of one state. Automata such as [Trie](Trie.hpp.html) take one as a template parameter, which sets both the alphabet and how transitions are stored.

```cpp
template<typename N> concept NextTable; // Char, get(c), set(c, v), for_each(f)
template<int K, int base = 'a'> struct ArrayNext; // characters in [base, base + K)
template<typename Key = int> struct MapNext;      // any characters, in a std::map
using Lower = ArrayNext<26, 'a'>;
using Upper = ArrayNext<26, 'A'>;
using Digit = ArrayNext<10, '0'>;
```

* Characters are passed as they are (e.g. `'c'`, not `2`), so you never subtract `'a'` yourself, and edges of [`transition_graph`](AutomatonGraph.hpp.html) carry the real characters.
* `get(c)` returns $-1$ if there is no transition. `ArrayNext` does not check that `c` is in range.
* `ArrayNext` is $O(1)$ per operation and uses $4K$ bytes per state. `MapNext` is $O(\log \sigma)$ and only stores the existing transitions; use it for large alphabets or integer strings.
* `for_each(f)` calls `f(c, v)` for every transition, in increasing order of `c`.

## Examples

### Example: a custom alphabet

Any struct with the same four members works, e.g. DNA strings with 4 entries per state instead of 26. The struct goes outside `main`, since a local class cannot have the template `for_each`.

```cpp
struct DNA {
    using Char = char;
    static int id(char c) { return std::string_view("ACGT").find(c); }
    std::array<int, 4> a{-1, -1, -1, -1};
    int get(char c) const { return a[id(c)]; }
    void set(char c, int v) { a[id(c)] = v; }
    void for_each(auto f) const {
        for (int i = 0; i < 4; i++)
            if (a[i] != -1) f("ACGT"[i], a[i]);
    }
};
static_assert(NextTable<DNA>);
```

```cpp
Trie<DNA> trie;
trie.insert(std::string("GATTACA"));
```

### Example: integer strings

```cpp
Trie<MapNext<int>> trie;
int v = trie.insert(std::vector<int>{1000000000, -5, 7});
```
