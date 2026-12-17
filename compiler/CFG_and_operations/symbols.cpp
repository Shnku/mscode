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

    bool isTerminal() { return type == SymbolType::TERMINAL; }
    bool isNonTerminal() { return type == SymbolType::NON_TERMINAL; }
    bool isEpsilon() { return type == SymbolType::EPSILON; }
    bool isEndMarker() { return type == SymbolType::END_MARKER; }

    // Direct comparison equality
    bool operator==(Symbol &other) {
        return type == other.type && name == other.name;
    }
    // not equal
    bool operator!=(Symbol &other) { return !(*this == other); }

    //! Ordering (required for set and map)
    bool operator<(Symbol &other) {
        if (type != other.type)
            return type < other.type;
        return name < other.name;
    }
};