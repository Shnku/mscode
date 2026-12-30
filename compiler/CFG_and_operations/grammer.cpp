#include "myset.cpp"
#include "symbols.cpp"
#include <cstddef>
#include <set>
#include <sstream>
#include <string>
#include <vector>

// the specifications for CFG only single symbol in left
struct Production {
    Symbol lhs;
    vector<Symbol> rhs;

    Production() {}
    Production(Symbol l, vector<Symbol> r) : lhs(l), rhs(r) {}

    // equality check between two productions..
    bool operator==(const Production &other) const {
        return lhs == other.lhs && rhs == other.rhs;
    }

    // rhs startwith maching prefix
    bool rhs_startsWith(const vector<Symbol> &prefix) {
        if (rhs.size() < prefix.size())
            return false;
        for (size_t i = 0; i < prefix.size(); ++i) {
            if (rhs[i] != prefix[i])
                return false;
        }
        return true;
    }

    // firend function used to overload << operator
    // to make it accessable outside the classs
    friend ostream &operator<<(ostream &os, const Production &p) {
        os << p.lhs << " -> ";
        for (size_t i = 0; i < p.rhs.size(); ++i) {
            os << p.rhs[i];
            if (i + 1 < p.rhs.size())
                os << " ";
        }
        return os;
    }
};

// 4 tuple representation (Terminals,NON_TERMINAL,Start,Production)
struct Grammar {
    Set<Symbol> term;
    Set<Symbol> nonTerm;
    Symbol startSym;
    vector<Production> rules;

    /*
    Defining the constructor create form scratch........
    Grammer input format:
        Grammar g({
            "E -> E + T",
            "E -> T",
            "T -> T * F",
            "T -> F",
            "F -> ( E )",
            "F -> id"
        });
    so, need to first split at "->"
    */
    Grammar(const vector<string> &rawRules) {
        // pass 1 to determine the nonterminals..
        for (string rule : rawRules) {
            int pos = rule.find("->");

            stringstream lside(rule.substr(0, pos));
            string left;
            lside >> left; // extracts without spaces
            Symbol lhsSym(left, SymbolType::NON_TERMINAL);
            if (nonTerm.empty())
                startSym = lhsSym;
            nonTerm.insert(lhsSym);
        }
        // pass 2 to get nonterminals.. and productions
        for (string rule : rawRules) {
            addNewProductionRule(rule);
        }
    }
    // copy constructor..
    Grammar(const Grammar &copy) {
        term = copy.term;
        nonTerm = copy.nonTerm;
        startSym = copy.startSym;
        rules = copy.rules;
    }
    // default constructor..
    Grammar() {}

    void setStartSymbol(const Symbol &s) { startSym = s; }

    vector<Production> getRules(const Symbol &lhs) const {
        vector<Production> matches;
        for (const Production &rule : rules) {
            if (rule.lhs == lhs) {
                matches.push_back(rule);
            }
        }
        return matches;
    }

    void addNewProductionRule(Symbol lhs, vector<Symbol> rhs) {
        Production p(lhs, rhs);
        for (Production rule : rules) {
            if (rule == p)
                return;
        }
        nonTerm.insert(lhs);
        for (Symbol s : rhs) {
            if (s.isTerminal())
                term.insert(s);
            else if (s.isNonTerminal())
                nonTerm.insert(s);
        }
        rules.push_back(p);
    }

    void addNewProductionRule(const string &rule) {
        int pos = rule.find("->");
        if (pos == string::npos)
            return;

        stringstream lside(rule.substr(0, pos));
        string left;
        lside >> left; // extracts without spaces
        if (left.empty())
            return;

        stringstream rside(rule.substr(pos + 2));
        string token;
        vector<Symbol> rhs;
        while (rside >> token) {
            if (token == "eps" || token == "ε") {
                rhs.push_back(Symbol(token, SymbolType::EPSILON));
            } else if (nonTerm.count(Symbol(token, SymbolType::NON_TERMINAL))) {
                rhs.push_back(Symbol(token, SymbolType::NON_TERMINAL));
            } else {
                rhs.push_back(Symbol(token, SymbolType::TERMINAL));
            }
        }
        // Reuses duplicate checking + term/nonTerm updates
        addNewProductionRule(Symbol(left, SymbolType::NON_TERMINAL), rhs);
    }

    void removeProductionRule(const Production &p) {
        for (auto it = rules.begin(); it != rules.end(); ++it) {
            if (*it == p) {
                rules.erase(it);
                break;
            }
        }
    }

    void createNewNonTerminal(string nt) {
        nonTerm.insert(Symbol(nt, SymbolType::NON_TERMINAL));
    }

    // printing the formatted output; overloaded <<
    friend ostream &operator<<(ostream &os, const Grammar &g) {
        os << "Start Symbol: " << g.startSym << "\nNon-Terminals: { ";
        for (const Symbol &nt : g.nonTerm)
            os << nt << " ";
        os << "}\nTerminals: { ";
        for (const Symbol &t : g.term)
            os << t << " ";
        os << "}\nProductions:\n";
        for (size_t i = 0; i < g.rules.size(); ++i) {
            os << "  [" << i << "] " << g.rules[i] << "\n";
        }
        return os;
    }
};

/*
*
*
-------------------------------------------------------------------------
*Testing this file only
run with:
g++ grammer.cpp -DTEST -o grammer && ./grammer
*/

#ifdef TEST

int main() {
    Grammar g({
        "E -> E + T",
        "E -> T",
        "T -> T * F",
        "T -> F",
        "F -> ( E )",
        "F -> id",
    });

    cout << g;
    g.addNewProductionRule("F -> int");
    cout << g;
    g.addNewProductionRule(Symbol("Rt", SymbolType::NON_TERMINAL),
                           vector<Symbol>{Symbol("abc"), Symbol("def")});
    cout << g;
}

#endif