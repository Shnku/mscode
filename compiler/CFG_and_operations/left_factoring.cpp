/*
In left factoring:
if rules are in form with common prefix `alpha`:
    A -> alpha beta1 | alpha beta2 | alpha beta3 ..
then we take common the 'common' part like this:
    A -> alpha A'
    A' -> beta1 | beta2 | beta3 ..
*/

#include "grammer.cpp"
#include <iostream>
#include <string>
#include <vector>

vector<Symbol> findLongestCommonPrefix(vector<Production> rules) {
    vector<Symbol> bestPrefix;
    for (int i = 0; i < rules.size(); i++) {
        for (int j = i + 1; j < rules.size(); j++) {
            // Find the longest common prefix between rules[i] and
            // rules[j]
            vector<Symbol> prefix;
            int k = 0;
            while (k < rules[i].rhs.size() && k < rules[j].rhs.size() &&
                   rules[i].rhs[k] == rules[j].rhs[k] &&
                   rules[i].rhs[k].type != SymbolType::EPSILON) {

                prefix.push_back(rules[i].rhs[k]);
                k++;
            }
            // Keep this prefix if it beats our current best length
            if (prefix.size() > bestPrefix.size()) {
                bestPrefix = prefix;
            }
        }
    }
    return bestPrefix;
}

bool factorNonTerminalOnce(Grammar &g, const Symbol &A) {
    vector<Production> rules = g.getRules(A);
    vector<Symbol> prefix = findLongestCommonPrefix(rules);

    // If no common prefix was found, return false
    if (prefix.empty())
        return false;

    // Remove the old production and add the new one
    for (auto &rule : rules) {
        g.removeProductionRule(rule);
    }

    // Create A' and build the two new rule
    Symbol A_prime = {A.name + "'", SymbolType::NON_TERMINAL};
    // Add rules A -> alpha A' to the grammar [lhs = A] [rhs = alpha A']
    vector<Symbol> rhs = {prefix.begin(), prefix.end()};
    rhs.push_back(A_prime);
    g.addNewProductionRule(A, rhs);

    // Add rules  A' -> beta1 | beta2 | beta3 .. to the grammar [lhs = A']
    for (auto &rule : rules) {
        if (rule.rhs.size() > prefix.size()) {
            vector<Symbol> beta(rule.rhs.begin() + prefix.size(),
                                rule.rhs.end());
            g.addNewProductionRule(A_prime, beta);
        } else {
            // If the rule is exactly equal to the prefix, we add epsilon
            g.addNewProductionRule(A_prime,
                                   {Symbol("eps", SymbolType::EPSILON)});
        }
    }
    return true;
}

void perform_left_factoring(Grammar &g) {
    bool changed = true;
    while (changed) {
        changed = false;
        for (auto &nonTerminal : g.nonTerm) {
            if (factorNonTerminalOnce(g, nonTerminal)) {
                changed = true;
            }
        }
    }
}

// main
int main() {
    // S -> i E t S | i E t S e S | a
    Grammar g = Grammar();
    Symbol S = Symbol("S", SymbolType::NON_TERMINAL);
    Symbol E = Symbol("E", SymbolType::NON_TERMINAL);
    g.setStartSymbol(S);
    Symbol i = Symbol("i", SymbolType::TERMINAL);
    Symbol t = Symbol("t", SymbolType::TERMINAL);
    Symbol e = Symbol("e", SymbolType::TERMINAL);
    Symbol a = Symbol("a", SymbolType::TERMINAL);

    g.addNewProductionRule(S, {i, E, t, S});
    g.addNewProductionRule(S, {i, E, t, S, e, S});
    g.addNewProductionRule(S, {a});
    cout << "Before left factoring:\n";
    cout << g;
    perform_left_factoring(g);
    cout << "After left factoring:\n";
    cout << g;
    return 0;
}