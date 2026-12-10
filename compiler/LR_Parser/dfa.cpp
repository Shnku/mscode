#include <iostream>
#include <map>
#include <set>
using namespace std;

// GENERIC DFA TEMPLATE (USING LIGHTWEIGHT STATE IDs)

/**
 * Keep your generic DFA design!
 * TIP: Instantiate it as DFA<int, char> (storing State IDs) rather than
 * DFA<State, char> so you don't copy heavy set<Item> objects in maps.
 */
template <typename StateID, typename Alphabet>
class DFA {
private:
    set<StateID> Q;
    set<Alphabet> A;
    map<pair<StateID, Alphabet>, StateID> P;
    StateID q0;
    set<StateID> F;

public:
    void setStartState(StateID start)
    {
        q0 = start;
        Q.insert(start);
    }

    void addAcceptState(StateID state)
    {
        Q.insert(state);
        F.insert(state);
    }

    void addTransition(StateID from, Alphabet symbol, StateID to)
    {
        Q.insert(from);
        Q.insert(to);
        A.insert(symbol);
        P[{ from, symbol }] = to;
    }

    void addAcceptingState(StateID state)
    {
        Q.insert(state);
        F.insert(state);
    }

    bool hasTransition(StateID from, Alphabet symbol) const
    {
        return P.find({ from, symbol }) != P.end();
    }

    StateID getTransition(StateID from, Alphabet symbol) const
    {
        return P.at({ from, symbol });
    }

    const map<pair<StateID, Alphabet>, StateID>& getTransitions() const
    {
        return P;
    }

    const set<StateID>& getStates() const
    {
        return Q;
    }

    StateID getStartState() const
    {
        return q0;
    }
};
