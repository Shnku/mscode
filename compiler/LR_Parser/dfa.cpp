#include <iostream>
#include <map>
#include <set>
#include <stdexcept>
#include <tuple>
#include <vector>

using namespace std;

// REMOVED: The empty State and Alphabet classes.
// The template <typename State, typename Alphabet> handles this.

template <typename State, typename Alphabet>
class DFA {
private:
    set<State> Q;
    set<Alphabet> A;
    map<pair<State, Alphabet>, State> P;
    State q0;
    set<State> F;

public:
    // Default constructor: Note that q0 needs a value.
    // If State is an int, it defaults to 0.
    DFA()
        : q0 {}
    {
    }

    DFA(set<State> states, set<Alphabet> alphabet, State start)
    {
        // Use -> instead of . for the this pointer, or just use the variable names
        this->Q = states;
        this->A = alphabet;
        this->q0 = start;
    }

    void set_final_states(set<State> final_states)
    {
        // Optional: Add validation here to ensure final_states is a subset of Q
        this->F = final_states;
    }

    void add_transition(State from, Alphabet input, State to)
    {
        if (Q.count(from) && Q.count(to) && A.count(input)) {
            P[{ from, input }] = to;
        } else {
            throw invalid_argument("State or Alphabet symbol not found in Q or A");
        }
    }

    State get_next_state(State current, Alphabet input) const
    {
        auto it = P.find({ current, input });
        if (it == P.end()) {
            throw runtime_error("Transition undefined for this state and symbol");
        }
        return it->second;
    }

    bool is_accepted(const vector<Alphabet>& input_sequence) const
    {
        State current = q0;
        for (const auto& symbol : input_sequence) {
            try {
                current = get_next_state(current, symbol);
            } catch (const runtime_error&) {
                return false;
            }
        }
        return F.count(current);
    }

    const set<State>& get_states() const { return Q; }
    const set<Alphabet>& get_alphabet() const { return A; }
    const set<State>& get_final_states() const { return F; }
    State get_start_state() const { return q0; }
};

int main()
{
    // Usage example:
    set<int> states = { 0, 1, 2 };
    set<char> alphabet = { 'a', 'b' };

    DFA<int, char> myDfa(states, alphabet, 0);
    myDfa.set_final_states({ 2 });

    myDfa.add_transition(0, 'a', 1);
    myDfa.add_transition(1, 'b', 2);

    vector<char> input = { 'a', 'b' };
    cout << (myDfa.is_accepted(input) ? "Accepted" : "Rejected") << endl;

    return 0;
}
