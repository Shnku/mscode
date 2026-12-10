#include <iostream>
#include <set>
#include <string>
#include <vector>
using namespace std;

// PRODUCTION & GRAMMAR STRUCTURES

struct Production {
    char lhs;
    string rhs;
};

struct Grammar {
    set<char> nonTerminals;
    set<char> Terminals;
    char StartSymbol;
    vector<Production> Rules;
};

/**
 * AugmentedGrammar wraps or extends Grammar.
 * Using composition/inheritance keeps your original Grammar intact
 * while guaranteeing Rule 0 is always S' -> S.
 */
struct AugmentedGrammar : public Grammar {
    char originalStartSymbol;

    AugmentedGrammar(const Grammar& baseGrammar, char augStart = '\'')
    {
        // Copy base fields
        this->nonTerminals = baseGrammar.nonTerminals;
        this->Terminals = baseGrammar.Terminals;
        this->originalStartSymbol = baseGrammar.StartSymbol;

        // Pick a safe character for S' (e.g., '^' or '@' if '\'' is awkward)
        // Ensure augStart isn't already used in the grammar
        if (nonTerminals.count(augStart) || Terminals.count(augStart)) {
            throw invalid_argument("Augmented start symbol collides with existing grammar symbol.");
        }

        this->StartSymbol = augStart;
        this->nonTerminals.insert(augStart);

        // Rule 0 is ALWAYS S' -> S
        this->Rules.push_back({ augStart, string(1, originalStartSymbol) });

        // Append all original rules starting at index 1
        for (const auto& rule : baseGrammar.Rules) {
            this->Rules.push_back(rule);
        }
    }

    bool isNonTerminal(char symbol) const
    {
        return nonTerminals.count(symbol) > 0;
    }

    bool isTerminal(char symbol) const
    {
        return Terminals.count(symbol) > 0;
    }
};
