#include "dfa.cpp"
#include "grammar.cpp"
#include <queue>
#include <set>
#include <vector>

// LR(0) ITEM & STATE STRUCTURES

struct Item {
    int prod_id;
    int dot;

    bool operator<(const Item& other) const
    {
        if (prod_id != other.prod_id)
            return prod_id < other.prod_id;
        return dot < other.dot;
    }

    bool operator==(const Item& other) const
    {
        return prod_id == other.prod_id && dot == other.dot;
    }
};

struct State {
    int id;
    set<Item> kernel; // Unique identifier of a state
    set<Item> items; // Full closure (kernel + non-kernel items)
};

// ============================================================================
// LR(0) AUTOMATON BUILDER (CLOSURE, GOTO & CANONICAL COLLECTION)

class LR0Automaton {
public:
    AugmentedGrammar augGrammar;
    vector<State> states; // Index == State ID (0, 1, 2...)
    map<set<Item>, int> kernelToId; // O(log N) lookup to prevent duplicate states
    DFA<int, char> dfa; // Stores graph topology (Q, A, P, q0, F)

    explicit LR0Automaton(const Grammar& g)
        : augGrammar(g)
    {
        buildAutomaton();
    }

    /**
     * Computes CLOSURE(kernel):
     * 1. Starts with all items in the kernel.
     * 2. If [A -> alpha . B beta] is in the closure and B is a non-terminal,
     *    adds [B -> . gamma] for every production B -> gamma.
     * 3. Repeats until no new items can be added.
     */
    set<Item> computeClosure(const set<Item>& kernel) const
    {
        set<Item> closureSet = kernel;
        queue<Item> worklist;

        for (const auto& item : kernel) {
            worklist.push(item);
        }

        // Track non-terminals whose productions have already been expanded
        set<char> expandedNonTerminals;

        while (!worklist.empty()) {
            Item current = worklist.front();
            worklist.pop();

            const Production& prod = augGrammar.Rules[current.prod_id];

            // Check if the dot is before a symbol (not at the end of RHS)
            if (current.dot < static_cast<int>(prod.rhs.size())) {
                char nextSymbol = prod.rhs[current.dot];

                // Expand only if nextSymbol is a non-terminal and not yet expanded
                if (augGrammar.isNonTerminal(nextSymbol) && !expandedNonTerminals.count(nextSymbol)) {
                    expandedNonTerminals.insert(nextSymbol);

                    for (int i = 0; i < static_cast<int>(augGrammar.Rules.size()); ++i) {
                        if (augGrammar.Rules[i].lhs == nextSymbol) {
                            Item newItem { i, 0 }; // Dot at leftmost position (0)
                            if (closureSet.insert(newItem).second) {
                                worklist.push(newItem);
                            }
                        }
                    }
                }
            }
        }

        return closureSet;
    }

    /**
     * Helper to register a state from a kernel (or return its existing ID if already seen).
     */
    int getOrCreateState(const set<Item>& kernel)
    {
        auto it = kernelToId.find(kernel);
        if (it != kernelToId.end()) {
            return it->second; // Reuse existing state ID!
        }

        int newId = static_cast<int>(states.size());
        State newState;
        newState.id = newId;
        newState.kernel = kernel;
        newState.items = computeClosure(kernel);

        states.push_back(newState);
        kernelToId[kernel] = newId;
        dfa.addAcceptingState(newId); // In LR(0), all valid states are accepting states

        return newId;
    }

    /**
     * Builds the Canonical Collection of LR(0) Item Sets and populates the DFA.
     */
    void buildAutomaton()
    {
        // 1. Create initial state I0 from kernel { [S' -> .S] } (prod_id = 0, dot = 0)
        set<Item> initialKernel = { { 0, 0 } };
        int startId = getOrCreateState(initialKernel);
        dfa.setStartState(startId);

        // 2. BFS queue over state IDs to discover all reachable states
        queue<int> stateQueue;
        stateQueue.push(startId);

        while (!stateQueue.empty()) {
            int currId = stateQueue.front();
            stateQueue.pop();

            // Group all items in states[currId] by the symbol immediately after the dot
            // Preserves insertion/grammar order for deterministic state numbering
            map<char, set<Item>> nextKernels;
            vector<char> symbolOrder;

            for (const auto& item : states[currId].items) {
                const Production& prod = augGrammar.Rules[item.prod_id];

                // If dot is not at the end, advance it over nextSymbol
                if (item.dot < static_cast<int>(prod.rhs.size())) {
                    char nextSymbol = prod.rhs[item.dot];
                    if (nextKernels.find(nextSymbol) == nextKernels.end()) {
                        symbolOrder.push_back(nextSymbol);
                    }
                    nextKernels[nextSymbol].insert({ item.prod_id, item.dot + 1 });
                }
            }

            // Create or reuse target states for each transition symbol X
            for (char symbol : symbolOrder) {
                const set<Item>& targetKernel = nextKernels[symbol];
                int prevCount = static_cast<int>(states.size());
                int targetId = getOrCreateState(targetKernel);

                // Record transition delta(currId, symbol) = targetId in the DFA
                dfa.addTransition(currId, symbol, targetId);

                // If a brand-new state was created, enqueue it for expansion
                if (static_cast<int>(states.size()) > prevCount) {
                    stateQueue.push(targetId);
                }
            }
        }
    }

    /**
     * Pretty-prints all DFA states (kernel vs non-kernel items) and transitions.
     */
    void printAutomaton() const
    {
        cout << "=== AUGMENTED GRAMMAR ===\n";
        for (int i = 0; i < static_cast<int>(augGrammar.Rules.size()); ++i) {
            cout << "p" << i << ") " << augGrammar.Rules[i].lhs << " -> " << augGrammar.Rules[i].rhs << "\n";
        }

        cout << "\n=== CANONICAL LR(0) STATES & DFA TRANSITIONS ===\n";
        for (const auto& state : states) {
            cout << "\nState I" << state.id << ":\n";
            cout << "  [Kernel]\n";
            for (const auto& item : state.kernel) {
                printItem(item);
            }

            bool hasNonKernel = false;
            for (const auto& item : state.items) {
                if (!state.kernel.count(item)) {
                    if (!hasNonKernel) {
                        cout << "  [Closure / Non-Kernel]\n";
                        hasNonKernel = true;
                    }
                    printItem(item);
                }
            }

            cout << "  [Transitions]\n";
            for (const auto& entry : dfa.getTransitions()) {
                if (entry.first.first == state.id) {
                    cout << "    delta(I" << state.id << ", '" << entry.first.second << "') = I" << entry.second
                         << "\n";
                }
            }
        }
    }

private:
    void printItem(const Item& item) const
    {
        const Production& prod = augGrammar.Rules[item.prod_id];
        cout << "    p" << item.prod_id << ") " << prod.lhs << " -> ";
        for (int i = 0; i <= static_cast<int>(prod.rhs.size()); ++i) {
            if (i == item.dot)
                cout << ".";
            if (i < static_cast<int>(prod.rhs.size()))
                cout << prod.rhs[i];
        }
        cout << "\n";
    }
};