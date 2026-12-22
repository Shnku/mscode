#include <vector>
using namespace std;

template <typename T> struct Set {
    vector<T> items;

    // Insert only if not already present (preserves insertion order)
    void insert(const T &value) {
        if (count(value) == 0) {
            items.push_back(value);
        }
    }

    // Returns 1 if found, 0 if not (matches std::set::count)
    size_t count(const T &value) const {
        for (const T &x : items) {
            if (x == value)
                return 1;
        }
        return 0;
    }

    bool empty() const { return items.empty(); }
    size_t size() const { return items.size(); }

    // Allows range-based for loops: for (const Symbol& s : g.nonTerm)
    auto begin() { return items.begin(); }
    auto end() { return items.end(); }
    auto begin() const { return items.begin(); }
    auto end() const { return items.end(); }
};