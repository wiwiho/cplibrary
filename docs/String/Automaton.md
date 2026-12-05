---
title: Automaton
documentation_of: ../../String/Automaton.hpp
status: stable
---

The common interface of the string automata, and the transition tables that set their alphabet.

## Concepts

:::concept{name="Automaton"}

::source

States are $0, \dots$, `size() - 1`.

- `A::Char`: the character type.
- `size()`: the number of states.
- `transition(v, c)`: the next state along the transition from state `v` with character `c`, or $-1$ if it yields an invalid state.
:::

The following concepts define additional features to automata.

:::concept{name="LinkedAutomaton"}

```cpp
template<typename A> concept LinkedAutomaton;
```

An `Automaton` with fail links.

- `link[v]`: the fail link, $-1$ for the root. It always points to a state of a shorter string, so `link` is a tree. [`link_tree`](AutomatonGraph.hpp) works on any `LinkedAutomaton` and returns a [`RootedTree`](/Graph/RootedTree.hpp/) representing the fail link tree.
:::

:::concept{name="TableAutomaton"}

```cpp
template<typename A> concept TableAutomaton;
```

An `Automaton` that stores transitions in tables. `transition(v, c)` is always the transition function of the automaton, while `next` holds the transitions that are stored explicitly, which may be only some of them:

- If `next[v].get(c)` is `u` and not $-1$, then `transition(v, c)` is also `u`.
- If `next[v].get(c)` is $-1$, the transition is not stored, but `transition(v, c)` may still exist: it may be computed from other data (e.g. fail links) or default to some state.

How much is stored depends on the automaton; each one says it in its own page.

- `next[v]`: the `TransitionTable` of $v$. [`transition_graph`](AutomatonGraph.hpp) works on any `TableAutomaton` and returns a [`Graph`](/Graph/Graph.hpp/) with the stored transitions as edges, not those that only `transition` gives.

> [!WARNING]
> To get the transition, call `transition(v, c)`. Use `next` only when the stored transitions are what you want, e.g. to iterate over the edges of a trie.

:::

## Transition tables

The transitions of one state. Automata may take one as a template parameter, which sets both the alphabet and how transitions are stored.

Characters are passed as they are (e.g. `'c'`, not `2`), so you never subtract `'a'` yourself, and edges of [`transition_graph`](AutomatonGraph.hpp) carry the real characters.

:::concept{name="TransitionTable"}

```cpp
template<typename N> concept TransitionTable;
```

- `Char`: the character type.
- `get(c)`: the state reached by `c`, or $-1$ if no transition by `c` is stored.
- `set(c, v)`: sets the transition by `c` to `v`.
- `for_each(f)`: calls `f(c, v)` for every transition, in increasing order of `c`.
:::

:::struct{name="ArrayNext<K, base>"}

```cpp
template<int K, int base = 'a'> struct ArrayNext;
```

Characters in $[\mathrm{base}, \mathrm{base} + K)$, stored in an array. $O(1)$ per operation, and $4K$ bytes per state.

- `int K`: the alphabet size.
- `int base`: the smallest character.

> [!WARNING]
> `get` and `set` do not check that `c` is in range.

:::

:::struct{name="MapNext<Key>"}

```cpp
template<typename Key = int> struct MapNext;
```

Any characters, in a `std::map`. $O(\log \sigma)$ per operation, and only stores the existing transitions; use it for large alphabets or integer strings.

- `typename Key`: the character type.
:::

:::type{name="Lower, Upper, Digit" pattern="using Lower"}

```cpp
using Lower = ArrayNext<26, 'a'>;
using Upper = ArrayNext<26, 'A'>;
using Digit = ArrayNext<10, '0'>;
```

:::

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
static_assert(TransitionTable<DNA>);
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
