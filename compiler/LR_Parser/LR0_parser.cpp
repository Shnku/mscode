#include <iomanip>
#include <iostream>
#include <map>
#include <set>
#include <string>
#include <vector>

#include "lr0_automation.cpp"

using namespace std;

// 5. LR(0) PARSING TABLE (ACTION & GOTO) & SHIFT-REDUCE DRIVER

enum class ActionType {
    SHIFT,
    REDUCE,
    ACCEPT,
    ERROR
};

struct Action {
    ActionType type = ActionType::ERROR;
    int value = -1; // Target state ID for SHIFT, or prod_id for REDUCE

    bool operator==(const Action& other) const
    {
        return type == other.type && value == other.value;
    }

    bool operator!=(const Action& other) const
    {
        return !(*this == other);
    }

    string toString() const
    {
        switch (type) {
        case ActionType::SHIFT:
            return "s" + to_string(value);
        case ActionType::REDUCE:
            return "r" + to_string(value);
        case ActionType::ACCEPT:
            return "acc";
        case ActionType::ERROR:
            return "";
        }
        return "";
    }
};

class LR0Parser {
private:
    const LR0Automaton& automaton;
    map<pair<int, char>, Action> actionTable;
    map<pair<int, char>, int> gotoTable;
    vector<string> conflicts;

    /**
     * Helper to insert an entry into ACTION[state, terminal] while detecting
     * Shift/Reduce or Reduce/Reduce conflicts.
     */
    void setAction(int stateId, char terminal, Action newAct)
    {
        auto key = make_pair(stateId, terminal);
        auto it = actionTable.find(key);
        if (it != actionTable.end() && it->second != newAct) {
            string conflictType = (it->second.type == ActionType::SHIFT || newAct.type == ActionType::SHIFT)
                ? "Shift/Reduce"
                : "Reduce/Reduce";
            conflicts.push_back(conflictType + " conflict in State I" + to_string(stateId) + " on terminal '" + string(1, terminal) + "': " + it->second.toString() + " vs " + newAct.toString());
            return;
        }
        actionTable[key] = newAct;
    }

public:
    explicit LR0Parser(const LR0Automaton& lr0Automaton)
        : automaton(lr0Automaton)
    {
        buildParseTable();
    }

    /**
     * Constructs the LR(0) ACTION and GOTO tables from the DFA states & transitions:
     * 1. GOTO: If delta(Ii, A) = Ij for non-terminal A, set GOTO[i, A] = j.
     * 2. SHIFT: If delta(Ii, a) = Ij for terminal a, set ACTION[i, a] = Shift j.
     * 3. REDUCE: If [A -> alpha .] is in Ii (A != S'), set ACTION[i, t] = Reduce (A -> alpha)
     *            for ALL terminals t (including '$').
     * 4. ACCEPT: If [S' -> S .] is in Ii, set ACTION[i, '$'] = Accept.
     */
    void buildParseTable()
    {
        const auto& aug = automaton.augGrammar;

        // Collect all terminal columns (including end-of-input '$')
        set<char> actionTerminals = aug.Terminals;
        actionTerminals.insert('$');

        // 1 & 2. Populate SHIFT (for terminals) and GOTO (for non-terminals) from DFA edges
        for (const auto& entry : automaton.dfa.getTransitions()) {
            int fromState = entry.first.first;
            char symbol = entry.first.second;
            int toState = entry.second;

            if (aug.isTerminal(symbol)) {
                setAction(fromState, symbol, { ActionType::SHIFT, toState });
            } else if (aug.isNonTerminal(symbol) && symbol != aug.StartSymbol) {
                gotoTable[{ fromState, symbol }] = toState;
            }
        }

        // 3 & 4. Populate REDUCE and ACCEPT from completed items (dot == rhs.size())
        for (const auto& state : automaton.states) {
            for (const auto& item : state.items) {
                const Production& prod = aug.Rules[item.prod_id];

                if (item.dot == static_cast<int>(prod.rhs.size())) {
                    if (item.prod_id == 0) {
                        // [S' -> S .] -> Accept on '$'
                        setAction(state.id, '$', { ActionType::ACCEPT, 0 });
                    } else {
                        // [A -> alpha .] -> Reduce by prod_id across ALL terminals + '$'
                        for (char t : actionTerminals) {
                            setAction(state.id, t, { ActionType::REDUCE, item.prod_id });
                        }
                    }
                }
            }
        }
    }

    bool hasConflicts() const
    {
        return !conflicts.empty();
    }

    /**
     * Pretty-prints the LR(0) ACTION and GOTO parse table.
     */
    void printParseTable() const
    {
        const auto& aug = automaton.augGrammar;
        vector<char> terms(aug.Terminals.begin(), aug.Terminals.end());
        terms.push_back('$');

        vector<char> nonTerms;
        for (char nt : aug.nonTerminals) {
            if (nt != aug.StartSymbol)
                nonTerms.push_back(nt);
        }

        cout << "\n=== LR(0) PARSING TABLE ===\n";
        cout << left << setw(8) << "State" << "| ";
        for (char t : terms)
            cout << setw(6) << t;
        cout << "| ";
        for (char nt : nonTerms)
            cout << setw(6) << nt;
        cout << "\n"
             << string(12 + 6 * (terms.size() + nonTerms.size()), '-') << "\n";

        for (const auto& state : automaton.states) {
            cout << left << setw(8) << ("I" + to_string(state.id)) << "| ";
            for (char t : terms) {
                auto it = actionTable.find({ state.id, t });
                cout << setw(6) << (it != actionTable.end() ? it->second.toString() : "");
            }
            cout << "| ";
            for (char nt : nonTerms) {
                auto it = gotoTable.find({ state.id, nt });
                cout << setw(6) << (it != gotoTable.end() ? to_string(it->second) : "");
            }
            cout << "\n";
        }

        if (hasConflicts()) {
            cout << "\n[!] GRAMMAR IS NOT LR(0) - CONFLICTS DETECTED:\n";
            for (const auto& c : conflicts) {
                cout << "  - " << c << "\n";
            }
        }
    }

    /**
     * Runs the table-driven LR Shift-Reduce stack driver on an input string.
     */
    bool parse(const string& rawInput, bool trace = true) const
    {
        if (hasConflicts()) {
            cout << "\nCannot parse reliably: LR(0) table contains conflicts.\n";
            return false;
        }

        const auto& aug = automaton.augGrammar;
        string input = rawInput + "$";
        vector<int> stateStack = { automaton.dfa.getStartState() };
        string symbolStack = "$";
        size_t ip = 0;

        if (trace) {
            cout << "\n=== PARSING TRACE FOR INPUT: \"" << rawInput << "\" ===\n";
            cout << left << setw(18) << "State Stack" << setw(15) << "Symbols" << setw(15)
                 << "Input"
                 << "Action\n";
            cout << string(65, '-') << "\n";
        }

        while (true) {
            int currState = stateStack.back();
            char lookahead = input[ip];

            auto it = actionTable.find({ currState, lookahead });
            Action act = (it != actionTable.end()) ? it->second : Action { ActionType::ERROR, -1 };

            if (trace) {
                string stackStr;
                for (int s : stateStack)
                    stackStr += to_string(s) + " ";
                cout << left << setw(18) << stackStr << setw(15) << symbolStack << setw(15)
                     << input.substr(ip);
            }

            if (act.type == ActionType::SHIFT) {
                if (trace)
                    cout << "Shift " << act.value << "\n";
                stateStack.push_back(act.value);
                symbolStack.push_back(lookahead);
                ip++;
            } else if (act.type == ActionType::REDUCE) {
                const Production& prod = aug.Rules[act.value];
                if (trace) {
                    cout << "Reduce by p" << act.value << ") " << prod.lhs << " -> " << prod.rhs << "\n";
                }

                // Pop |rhs| states and symbols from the stacks
                for (size_t k = 0; k < prod.rhs.size(); ++k) {
                    stateStack.pop_back();
                    symbolStack.pop_back();
                }

                // Consult GOTO[exposedState, lhs]
                int exposedState = stateStack.back();
                auto gotoIt = gotoTable.find({ exposedState, prod.lhs });
                if (gotoIt == gotoTable.end()) {
                    if (trace)
                        cout << "ERROR: Missing GOTO entry!\n";
                    return false;
                }

                stateStack.push_back(gotoIt->second);
                symbolStack.push_back(prod.lhs);
            } else if (act.type == ActionType::ACCEPT) {
                if (trace)
                    cout << "ACCEPT!\n";
                return true;
            } else {
                if (trace) {
                    cout << "SYNTAX ERROR at state I" << currState << " on symbol '" << lookahead << "'\n";
                }
                return false;
            }
        }
    }
};
