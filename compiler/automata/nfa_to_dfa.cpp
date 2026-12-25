#include "automata_structure.cpp"
#include <iostream>
#include <map>
#include <numeric>
#include <string>
#include <vector>

using namespace std;

ostream &operator<<(ostream &os, const set<State> &states) {
    os << "{ ";
    for (const auto &state : states)
        os << state << " ";
    os << "}";
    return os;
}

// find epsilon closure of a set of states
set<State> findEpsilonClosure(const NFA &nfa, const set<State> &states) {
    set<State> closure = states;
    vector<State> stack(states.begin(), states.end());
    while (!stack.empty()) {
        State current = stack.back();
        stack.pop_back();
        set<State> epsilonTransitions = nfa.getTransition(current);
        for (const auto &state : epsilonTransitions) {
            if (closure.find(state) == closure.end()) {
                closure.insert(state);
                stack.push_back(state);
            }
        }
    }
    return closure;
}

// combine the states in a set into a single string
State combineStates(const set<State> &states,
                    map<State, set<State>> &stateMap) {
    string combined = accumulate(states.begin(), states.end(), string());
    State combinedState = combined.empty() ? "" : combined;
    stateMap[combinedState] = states;
    return combinedState;
}

// FUNCTION nfaToDfa(nfa):
DFA nfaToDfa(const NFA &nfa) {
    DFA dfa;
    map<State, set<State>> stateMap; // Map from DFA state to NFA states

    // initial = epsilonClosure({nfa.q0})
    set<State> initial = findEpsilonClosure(nfa, {nfa.q0});
    State dfainitstate = combineStates(initial, stateMap);
    dfa.setStartState(dfainitstate); // SET initial as DFA start state

    set<State> discovered = {dfainitstate}; // discovered = {initial}
    vector<State> pending = {dfainitstate}; // pending = [initial]

    // WHILE pending is not empty:
    while (!pending.empty()) {
        // current = remove last element from pending
        State current = pending.back();
        pending.pop_back();

        // FOR EACH alphabet symbol IN nfa.A:
        for (const auto &alpha : nfa.A) {
            set<State> destination; // empty set
            // FOR EACH state IN current:
            for (const State &state : stateMap[current]) {
                // reachable = nfa.getTransition(state, alphabet)
                set<State> reachable = nfa.getTransition(state, alpha);
                // destination = destination UNION reachable
                destination.insert(reachable.begin(), reachable.end());
            }

            // destination = epsilonClosure(destination)
            destination = findEpsilonClosure(nfa, destination);
            State newstate = combineStates(destination, stateMap);

            // IF destination is not in discovered:
            if (discovered.find(newstate) == discovered.end()) {
                discovered.insert(newstate); // ADD destination to discovered
                pending.push_back(newstate); // ADD destination to pending
            }
            // ADD TRANSITION: current --alphabet--> destination
            dfa.addTransition(current, alpha, newstate);

            // IF current contains any NFA accepting state:
            for (const State &state : stateMap[current]) {
                if (nfa.isAccepting(state)) {
                    // Mark current as DFA accepting state
                    dfa.addAcceptState(current);
                    break;
                }
            }
        }
    }
    return dfa;
}

int main() {
    NFA nfa;
    nfa.Q = {"q0", "q1", "q2", "q3", "q4"};
    nfa.A = {"a", "b"};
    nfa.q0 = "q0";
    nfa.F = {"q3", "q4"};
    nfa.addTransition("q0", "a", "q0");
    nfa.addTransition("q0", "b", "q0");
    nfa.addTransition("q0", "b", "q2");
    nfa.addTransition("q1", "a", "q3");
    nfa.addTransition("q1", "b", "q2");
    nfa.addTransition("q1", "b", "q3");
    nfa.addTransition("q2", "a", "q4");
    nfa.addTransition("q3", "a", "q4");

    cout << "NFA:\n" << nfa << endl;

    // cout << findDeltaClosure(nfa, {"q0"}, "b") << endl;

    DFA dfa = nfaToDfa(nfa);
    cout << "DFA:\n" << dfa << endl;
    return 0;
}