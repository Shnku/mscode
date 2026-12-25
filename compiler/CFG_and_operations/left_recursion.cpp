/*
Left-Recursion
if any productions in form immediate left:
    A -> A alpha1 | A alpha2 | A alpha3 | beta1 | beta2 | beta3
then we make it indirect:
    A -> beta1 A' | beta2 A' | beta3 A'
    A' -> alpha1 A' | alpha2 A' | alpha3 A' | epsilon

One thing:
here (A) (A') are single Symbol
but (beta1), (alpha1) these are collection of symbol : vector<Symbol>
*/

#include "grammer.cpp"
#include <vector>

void eliminateImmediate(Grammar &g, const Symbol &A) {
    // Split A's rules into two buckets (alphas and betas)
    vector<Production> rules = g.getRules(A);
    vector<vector<Symbol>> alphas, betas;

    for (auto &rule : rules) {
        if (!rule.rhs.empty() && rule.rhs[0] == A) {
            // A -> A alpha1 format, [0]=A, [1..end]=alpha1
            alphas.push_back(
                vector<Symbol>(rule.rhs.begin() + 1, rule.rhs.end()));
        } else {
            // A -> beta1 format, This is a beta rule Store it in betas
            betas.push_back(rule.rhs);
        }
    }
    // If alphas.empty() (or betas.empty()), just return;
    // A has no immediate left recursion.
    if (alphas.empty() || betas.empty())
        return;

    // Remove the old production and add the new one
    for (auto &rule : rules) {
        g.removeProductionRule(rule);
    }

    // Create A' and build the two new rule
    Symbol A_prime = {A.name + "'", SymbolType::NON_TERMINAL};
    // Add rules A -> beta1 A' to the grammar [lhs = A] [rhs = beta A']
    for (auto &beta : betas) {
        vector<Symbol> rhs = {beta.begin(), beta.end()};
        rhs.push_back(A_prime);
        g.addNewProductionRule(A, rhs);
    }
    // Add rules  A -> alpha1 A' to the grammar [lhs = A'] [rhs = alpha1 A']
    for (auto &alpha : alphas) {
        vector<Symbol> rhs = {alpha.begin(), alpha.end()};
        rhs.push_back(A_prime);
        g.addNewProductionRule(A_prime, rhs);
    }
    // A' -> epsilon
    g.addNewProductionRule(A_prime, {Symbol("eps", SymbolType::EPSILON)});
}

void substitute(Grammar &g, const Symbol &Ai, const Symbol &Aj) {
    vector<Production> aiRules = g.getRules(Ai);
    vector<Production> ajRules = g.getRules(Aj);

    // Replace each production in form Ai -> Aj gamma
    // by Ai -> beta gamma where,
    // Aj -> beta

    for (auto &aiRule : aiRules) {
        if (!aiRule.rhs.empty() && aiRule.rhs[0] == Aj) {
            // Found a rule of the form Ai -> Aj gamma
            vector<Symbol> gamma(aiRule.rhs.begin() + 1, aiRule.rhs.end());
            // Remove the original rule
            g.removeProductionRule(aiRule);
            // Add new rules Ai -> beta gamma for each beta in Aj's rules
            for (auto &ajRule : ajRules) {
                vector<Symbol> newRhs = ajRule.rhs;
                newRhs.insert(newRhs.end(), gamma.begin(), gamma.end());
                g.addNewProductionRule(Ai, newRhs);
            }
        }
    }
}

void remove_left_recursion(Production p, Grammar g) {
    // arrange nonterminal in order
    vector<Symbol> orderedNonTerm = g.nonTerm.items;
    for (const Symbol &Ai : orderedNonTerm) {

        // Phase 1: Substitute every earlier nonterminal Aj into Ai
        for (const Symbol &Aj : orderedNonTerm) {
            if (Aj == Ai)
                break;

            substitute(g, Ai, Aj);

            // Phase 2: Clean up any immediate left recursion on Ai
            eliminateImmediate(g, Ai);
        }
    }
}

int main() {
    Grammar G;
    cout << G;
}