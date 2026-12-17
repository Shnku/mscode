#include <iostream>
#include <string>
using namespace std;

enum class SymbolType { TERMINAL, NON_TERMINAL, EPSILON, END_MARKER };

struct Symbol {
    string name;
    SymbolType type;

    Symbol() : name(""), type(SymbolType::TERMINAL) {}
    Symbol(string name) : name(name), type(SymbolType::TERMINAL) {}
    Symbol(string name, SymbolType type) : name(name), type(type) {}

    /*
    'const' needed as the STL libraries iterator set, maps etc are already
    used const so make it compatible
    */
    bool isTerminal() const { return type == SymbolType::TERMINAL; }
    bool isNonTerminal() const { return type == SymbolType::NON_TERMINAL; }
    bool isEpsilon() const { return type == SymbolType::EPSILON; }
    bool isEndMarker() const { return type == SymbolType::END_MARKER; }

    // Direct comparison equality
    bool operator==(const Symbol &other) const {
        return type == other.type && name == other.name;
    }
    // not equal
    bool operator!=(const Symbol &other) const { return !(*this == other); }

    //! Ordering (required for set and map)
    bool operator<(const Symbol &other) const {
        if (type != other.type)
            return type < other.type;
        return name < other.name;
    }

    // firend function used to overload << operator
    // to make it accessable outside the classs
    // the 'const' is must
    friend ostream &operator<<(ostream &os, const Symbol &s) {
        if (s.isEpsilon())
            return os << "ε";
        return os << s.name;
    }
};