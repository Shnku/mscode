#include "symbols.cpp"
#include <map>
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
};

// 4 tuple representation (Terminals,NON_TERMINAL,Start,Production)

struct Grammar {
    set<Symbol> term;
    set<Symbol> nonTerm;
    Symbol startSym;
    vector<Production> rules;

    /*
    Defining the constructor........
    Grammer input format:
        Grammar g({
            "E -> E + T | T",
            "T -> T * F | F",
            "F -> ( E ) | id"
        });
    so, need to first split at "->" and then at "|"
    */
    Grammar(const vector<string> &rawRules) {
        // pass 1 to determine the nonterminals..
        for (string rule : rawRules) {
            int pos = rule.find("->");
            stringstream left = stringstream(rule.substr(0, pos));
            if (nonTerm.empty()) {
                startSym = left.str();
            }
            nonTerm.insert(Symbol(left.str(), SymbolType::NON_TERMINAL));
        }
        // pass 2 to get nonterminals.. and productions
        for (string rule : rawRules) {
            int pos = rule.find("->");
            stringstream lside = stringstream(rule.substr(0, pos));

            // right side need to process ..
            stringstream rside =
                stringstream(rule.substr(pos + 2, rule.size()));
            // split symbol by symbol seperate by whitespace
            string token;
            vector<Symbol> rhs;
            while (rside >> token) {
                if (token == "eps" || token == "ε") {
                    rhs.push_back(Symbol(token, SymbolType::EPSILON));
                } else if (nonTerm.count(token)) {
                    rhs.push_back(Symbol(token, SymbolType::NON_TERMINAL));
                } else {
                    Symbol element = Symbol(token, SymbolType::TERMINAL);
                    term.insert(element);
                    rhs.push_back(element);
                }
            }
            rules.push_back(Production(lside.str(), rhs));
        }
    }
};