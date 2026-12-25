#include <iostream>
#include <ostream>
#include <set>
#include <vector>

using namespace std;

using State = string;
using Alphabet = string;
const string EPSILON = "ε";

struct Automaton {
    set<State> Q;
    set<Alphabet> A;
    State q0;
    set<State> F;

    void setStartState(const State &state) { q0 = state, Q.insert(state); }

    void addAcceptState(const State &state) {
        Q.insert(state), F.insert(state);
    }

    void addNewState(const State &state) { Q.insert(state); }

    bool isAccepting(const State &state) const { return F.count(state) > 0; }

    friend ostream &operator<<(ostream &os, const Automaton &aut) {
        os << "Q: { ";
        for (const auto &state : aut.Q)
            os << state << " ";
        os << "}\n";
        os << "A: { ";
        for (const auto &symbol : aut.A)
            os << symbol << " ";
        os << "}\n";
        os << "q0: " << aut.q0 << "\n";
        os << "F: { ";
        for (const auto &state : aut.F)
            os << state << " ";
        os << "}\n";
        return os;
    }
};

template <typename Destination> struct Transition {
    State from;
    Alphabet input;
    Destination to;

    bool operator==(const Transition &other) const {
        return from == other.from && input == other.input && to == other.to;
    }
};

// DFA structure.
// =================================
struct DFA : public Automaton {
    // transitions in form: Q x A -> Q
    using T = Transition<State>;
    vector<T> transitions;

    void addTransition(const State &from, const Alphabet &input,
                       const State &to) {
        this->Q.insert(from), this->Q.insert(to), this->A.insert(input);
        // if the transition already exist not allowed in DFA. so error
        for (auto &t : transitions) {
            if (t.from == from && t.input == input) {
                cout << "Error: DFA transition already exists for state "
                     << from << " and input " << input << ".\n";
                return;
            }
        }
        transitions.push_back({from, input, to});
    }

    State getTransition(const State &from, const Alphabet &input) const {
        State destination;
        for (const auto &t : transitions) {
            if (t.from == from && t.input == input)
                destination = t.to;
        }
        return destination;
    }

    friend ostream &operator<<(ostream &os, const DFA &dfa) {
        os << Automaton(dfa);
        os << "Transitions:-----\n";
        for (const auto &t : dfa.transitions)
            os << "delta(" << t.from << ", " << t.input << ") = " << t.to
               << ",\n";
        return os;
    }
};

// NFA structure.
// =================================
struct NFA : public Automaton {
    // transitions in form: Q x A -> P(Q)
    using T = Transition<set<State>>;
    vector<T> transitions;

    void addTransition(const State &from, const Alphabet &input,
                       const State &to) {
        this->Q.insert(from), this->Q.insert(to), this->A.insert(input);
        // if the transition already exist but with a different destination, we
        // need to merge the destinations
        for (auto &t : transitions) {
            if (t.from == from && t.input == input) {
                t.to.insert(to);
                return;
            }
        }
        transitions.push_back({from, input, {to}});
    }
    // Epsilon transition...
    void addTransition(const State &from, const State &to) {
        this->Q.insert(from), this->Q.insert(to);
        for (auto &t : transitions) {
            if (t.from == from && t.input == EPSILON) {
                t.to.insert(to);
                return;
            }
        }
        transitions.push_back({from, EPSILON, {to}});
    }

    set<State> getTransition(const State &from, const Alphabet &input) const {
        for (const auto &t : transitions) {
            if (t.from == from && t.input == input)
                return t.to;
        }
        return {};
    }
    // get epsilon transition from a state
    set<State> getTransition(const State &from) const {
        for (const auto &t : transitions) {
            if (t.from == from && t.input == EPSILON)
                return t.to;
        }
        return {};
    }

    friend ostream &operator<<(ostream &os, const NFA &nfa) {
        os << Automaton(nfa);
        os << "Transitions:------\n";
        for (const auto &t : nfa.transitions) {
            os << "delta(" << t.from << ", " << t.input << ") = ";
            for (const auto &dest : t.to)
                os << dest << ", ";
            os << "\n";
        }
        return os;
    }
};

/*
---------------------main-------------------------
*/
#ifdef TEST

/// check the executable behavior.
int main() {

#ifdef TEST_DFA
    DFA aut;
#endif

#ifdef TEST_NFA
    NFA aut;
#endif

    aut.setStartState("q0");
    aut.addAcceptState("q2");

    aut.addTransition("q0", "a", "q1");
    aut.addTransition("q1", "b", "q2");
    cout << "Automaton:" << aut;
    cout << "\n";
    aut.addTransition("q1", "b", "q1");
    cout << "Automaton:\n";
    aut.addTransition("q1", "q2");
    cout << "Automaton:\n";
    cout << aut;
    return 0;
}

#endif