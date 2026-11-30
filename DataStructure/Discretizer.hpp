#pragma once

// Comp is a strict weak order; a and b are equal if neither comp(a, b) nor comp(b, a).
template<typename T, typename Comp = std::less<>>
struct Discretizer {
    std::vector<T> vals;
    bool built = false;
    Comp comp;
    explicit Discretizer(Comp _comp = Comp()): comp(_comp) {}
    template<std::ranges::input_range R>
        requires std::convertible_to<std::ranges::range_reference_t<const R &>, T>
    explicit Discretizer(const R &r, Comp _comp = Comp()): comp(_comp) {
        add(r);
        build();
    }
    void add(const T &x) {
        assert(!built);
        vals.emplace_back(x);
    }
    template<std::ranges::input_range R>
        requires std::convertible_to<std::ranges::range_reference_t<const R &>, T>
    void add(const R &r) {
        for (const auto &x : r) add(x);
    }
    void build() {
        assert(!built);
        built = true;
        std::ranges::sort(vals, comp);
        auto [first, last] = std::ranges::unique(vals, [&](const T &a, const T &b) { return !comp(a, b); });
        vals.erase(first, last);
    }
    int size() const {
        assert(built);
        return int(vals.size());
    }
    const T &operator[](int i) const {
        assert(built);
        return vals[i];
    }
    // first index with vals[i] >= x, i.e., comp(vals[i], x) is false
    int lower(const T &x) const {
        assert(built);
        return int(std::ranges::lower_bound(vals, x, comp) - vals.begin());
    }
    // first index with vals[i] > x, i.e., comp(x, vals[i]) is true
    int upper(const T &x) const {
        assert(built);
        return int(std::ranges::upper_bound(vals, x, comp) - vals.begin());
    }
    // last index with vals[i] <= x, -1 if none
    int floor_id(const T &x) const {
        return upper(x) - 1;
    }
    // -1 if x has not been added
    int id(const T &x) const {
        int i = lower(x);
        return i < size() && !comp(x, vals[i]) ? i : -1;
    }
    bool contains(const T &x) const {
        return id(x) != -1;
    }
    // ids of all elements of r, -1 for those not added
    template<std::ranges::input_range R>
        requires std::convertible_to<std::ranges::range_reference_t<const R &>, T>
    std::vector<int> compress(const R &r) const {
        std::vector<int> res;
        for (const auto &x : r) res.emplace_back(id(x));
        return res;
    }
};
