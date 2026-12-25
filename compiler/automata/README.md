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
