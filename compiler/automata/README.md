# Automata Design & NFA to DFA Conversion

## Automata design

We need to design the DFA of states  
just represent it as general DFA contains 5 tuple (Q,A,P,q0,F)  
Q = set of states  
A = set of input alphabets  
P = set of State transition functions  
q0 = initial state  
F = set of final states  

## NFA and DFA

- The NFA will contains **ε/empty transitions** (for ε-NFA)
  - So, to convert to DFA we have to find the epsilon-closure and then combine the states together.

- In NFA from some state, reading a symbol can lead to **multiple states**.
  - This is not allowed in DFA, there we take combination set of these states

### **The main thing to do is manage the state combination**

#### **1. Common automaton structure**

Create a generic structure that stores the properties shared by both DFA and NFA.  
**Here `using State = int;` and `using Alphabet = string;` used for naming Convention**

```cpp
struct Automaton {
    set<State> Q;       // States
    set<Alphabet> A;      // Input alphabet
    State q0;           // Initial state
    set<State> F;       // Accepting states
};
```

Both `NFA` and `DFA` inherit from this structure.

#### **2. Transition representation**

Create a generic transition structure:

```cpp
template<typename Destination>
struct Transition {
    State from;
    Alphabet input;
    Destination to;
};
```

This allows the same structure to represent both types of transitions.

| Automaton | Transition type                     | Meaning                     |
| --------- | ---------------------------------   | --------------------------- |
| DFA       | `Transition<int, string, int>`      | One destination state       |
| NFA       | `Transition<int, string, set<int>>` | Multiple destination states |

Store these transitions in a `vector`.

```cpp
vector<Transition<State, Alphabet, Destination>> transitions;
```

#### **3. DFA and NFA classes**

class hierarchy will look like this:

- **Automaton**
  - Common states, alphabet, start state, accepting states
- **DFA**
  - One destination per transition
- **NFA**
  - Multiple destinations per transition
  - Both classes will have their own transition storage and transition-related methods.

## **Your NFA → DFA conversion plan**

### **1. Overall design**

You decided to represent both NFA and DFA states using strings.

For example:

- NFA states: `q0`, `q1`, `q2`, ...
- DFA states: generated names representing subsets of NFA states.

A DFA state is not directly a set in your `DFA` class. Instead, you maintain a mapping that remembers which NFA subset each DFA state represents.

Your central data structure is:

```cpp
map<State, set<State>> stateMap;
```

DFA state → NFA states represented by that DFA state

For example:

| DFA state | NFA subset |
| --------- | ---------- |
| `q0q1`    | `{q0, q1}` |
| `q2q3`    | `{q2, q3}` |
| `q4`      | `{q4}`     |

*Note: These are illustrative names from your current concatenation approach, not guaranteed collision-free.*

### **2. Epsilon closure**

Your `findEpsilonClosure()` function calculates all states reachable through zero or more epsilon transitions.

Algorithm:

1. Initialize `closure` with the supplied states.
2. Push all supplied states onto a stack.
3. Pop one state.
4. Find its epsilon transitions.
5. For every destination not already in `closure`:
   - Insert it into `closure`.
   - Push it onto the stack.
6. Repeat until the stack becomes empty.
7. Return the closure.

Mathematically:

$$ \epsilon\text{-closure}(S) = {q\mid q\text{ is reachable from some }s\in S \text{ using only }\epsilon\text{ transitions}} $$

Your implementation uses DFS with a visited set.

### **3. Representing DFA states**

Your `combineStates()` function converts an NFA subset into a string identifier.

For example:

$$ {q_0,q_1,q_2}\rightarrow q_0q_1q_2 $$

It also stores the relationship:

```cpp
stateMap[combinedState] = states;
```

This lets you recover the original NFA subset whenever you process a DFA state.

### **4. Initialize the DFA**

The initial DFA state is the epsilon closure of the NFA initial state:

$$ S_0=\epsilon\text{-closure}({q_0}) $$

Your implementation:

```cpp
set<State> initial = findEpsilonClosure(nfa, {nfa.q0});
State dfainitstate = combineStates(initial, stateMap);
dfa.setStartState(dfainitstate);
```

Then initialize two collections:

```cpp
set<State> discovered = {dfainitstate};
vector<State> pending = {dfainitstate};
```

Their responsibilities:

| Collection   | Purpose                                                                    |
| ------------ | -------------------------------------------------------------------------- |
| `discovered` | Keeps track of every DFA state already generated                           |
| `pending`    | Keeps track of DFA states whose outgoing transitions still need processing |

### **5. Construct DFA transitions**

This is the central part of your algorithm.

While `pending` is not empty:

1. Remove one DFA state from `pending`.
2. Retrieve its corresponding NFA subset using `stateMap`.
3. For every alphabet symbol in the NFA:
   - Initialize an empty destination set.
   - For every NFA state in the current subset:
     - Find its NFA transition for the current symbol.
     - Add all reachable states to the destination set.
   - Calculate the epsilon closure of the combined destination set.
   - Convert that subset into a DFA state identifier.
   - Check whether the resulting DFA state is already discovered.
   - If new, add it to `discovered` and `pending`.
   - Add the DFA transition.

The mathematical operation is:

$$ \boxed{ \delta_D(S,a)= \epsilon\text{-closure} \left( \bigcup\_{q\in S}\delta_N(q,a) \right) } $$

This formula is the heart of your conversion.

### **6. Determine accepting DFA states**

A DFA state is accepting if its represented NFA subset contains at least one NFA accepting state.

$$ \boxed{ F_D={S\mid S\cap F_N\neq\emptyset} } $$

Your implementation checks each NFA state represented by the current DFA state:

```cpp
for (const State &state : stateMap[current]) {
    if (nfa.isAccepting(state)) {
        dfa.addAcceptState(current);
        break;
    }
}
```

The condition is correct. One small improvement: move this check outside the alphabet loop because acceptance does not depend on the input symbol.

### **7. Termination**

Continue processing until:

```cpp
pending.empty()
```

At this point, every discovered DFA state has had its outgoing transitions processed.

Return the constructed DFA.

### **Important remaining checks in your current implementation**

You asked to follow your own implementation, so I'm not suggesting a redesign. Just keep these points in mind:

1. **State-name collisions:** `combineStates()` can generate identical strings for different subsets. This is the main remaining correctness issue. Generated unique names with a reverse mapping would preserve your design.
2. **Accepting-state check:** Move it outside the alphabet loop.
3. **Empty subset:** Your current approach can represent it as `""`, but a named dead state is safer. Decide whether you want a complete or partial DFA.
4. **Transition completeness:** Your current code creates a transition for every alphabet symbol, provided your DFA transition structure permits it.

**Your conversion algorithm is now conceptually in place.** The important achievement is that you understand how a DFA state represents an entire NFA subset, and how the worklist progressively discovers all reachable subsets.
