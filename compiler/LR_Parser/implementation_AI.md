# Designing LR(0) Parser Plan

## Overview & Pipeline Steps

1. **Augment the Grammar**: Introduce a new start symbol $S'$ and production $S' \rightarrow S$.
2. **Build Canonical Collection of LR(0) Items (DFA)**: Compute `CLOSURE` and `GOTO` to construct all DFA states and transitions.
3. **Construct Parsing Tables (`ACTION` & `GOTO`)**: Map DFA transitions and completed items into table entries while checking for conflicts.
4. **Shift-Reduce Stack Driver**: Parse an input stream using the state stack and lookup tables.

---

## 1. Data Structures

Before writing algorithms, define clean abstractions so we don't duplicate production strings or compare huge sets repeatedly.

### Grammar & Production

```txt
Structure Production:
    lhs : Symbol          // Left-hand side non-terminal
    rhs : List<Symbol>    // Right-hand side sequence of symbols (empty list for epsilon)

Structure Grammar:
    nonTerminals : Set<Symbol>
    terminals    : Set<Symbol>
    startSymbol  : Symbol
    rules        : List<Production>
```

### Augmented Grammar

```txt
Structure AugmentedGrammar extends Grammar:
    originalStart : Symbol

    Constructor(baseGrammar):
        copy nonTerminals, terminals, rules from baseGrammar
        originalStart = baseGrammar.startSymbol
        startSymbol = new unique symbol S' (must not collide with existing symbols)
        add S' to nonTerminals
        insert Production(S', [originalStart]) at index 0   // Always Rule 0!
```

### LR(0) Item & State

Instead of storing strings with a `.` character inside every state, represent each item as an integer pair `(prod_id, dot)`:

```txt
Structure Item:
    prod_id : Integer     // Index into AugmentedGrammar.rules
    dot     : Integer     // Position of '.' (0 <= dot <= length(rhs))

Structure State:
    id     : Integer
    kernel : Set<Item>    // Unique signature of the state
    items  : Set<Item>    // Full closure (kernel + non-kernel items)
```

### Generic DFA Representation

Represent the automaton as the standard 5-tuple $(Q, \Sigma, \delta, q_0, F)$ using lightweight integer `StateID`s instead of heavy `State` objects:

```txt
Class DFA<StateID, Symbol>:
    Q  : Set<StateID>                       // All state IDs
    A  : Set<Symbol>                        // Alphabet (terminals + non-terminals)
    P  : Map<(StateID, Symbol), StateID>    // Transition table delta(state, symbol) -> next_state
    q0 : StateID                            // Initial state ID (0)
    F  : Set<StateID>                       // Accepting states (all valid LR(0) states)
```

---

## 2. Step-by-Step Algorithms (Pseudocode)

### Step 1: Augment the Grammar

Suppose the input grammar is:

```txt
S -> AA
A -> aA | b
```

After augmentation (do **not** append `$` to the production body; `$` is only an end-of-input marker used during table construction and parsing):

```txt
p0) S' -> S       [Rule 0: augmented start production]
p1) S  -> AA
p2) A  -> aA
p3) A  -> b
```

**Kernel vs. Non-Kernel Rule:**

- **Kernel items**: The initial item `(p0, dot = 0)` i.e. `S' -> .S`, **plus** any item with `dot > 0`.
- **Non-kernel items**: Any item with `dot == 0` (except `S' -> .S`) generated dynamically by `CLOSURE`.

---

### Step 2: `CLOSURE` and `GOTO` (Building the Canonical LR(0) DFA)

#### Algorithm: `CLOSURE(kernelItems)`

Expands all non-terminals immediately to the right of the dot.

```txt
Function CLOSURE(kernelItems):
    closureSet = copy of kernelItems
    worklist   = Queue initialized with kernelItems
    expanded   = empty Set<Symbol>      // Prevents redundant loops on the same non-terminal

    while worklist is not empty:
        item = worklist.pop()
        prod = rules[item.prod_id]

        if item.dot < length(prod.rhs):
            nextSym = prod.rhs[item.dot]

            if nextSym is in nonTerminals AND nextSym is not in expanded:
                add nextSym to expanded
                for each rule_index, rule in rules:
                    if rule.lhs == nextSym:
                        newItem = Item(rule_index, dot = 0)
                        if newItem is not in closureSet:
                            add newItem to closureSet
                            worklist.push(newItem)

    return closureSet
```

#### Algorithm: `BUILD_AUTOMATON(augGrammar)`

Uses a map `kernelToId : Map<Set<Item>, Integer>` so checking whether a state already exists takes $O(\log N)$ time instead of comparing full item sets rule-by-rule.

```txt
Function BUILD_AUTOMATON(augGrammar):
    states     = empty List<State>
    kernelToId = empty Map<Set<Item>, Integer>
    dfa        = new DFA<Integer, Symbol>()

    Helper Function GET_OR_CREATE_STATE(kernel):
        if kernel exists in kernelToId:
            return kernelToId[kernel]

        newId = length(states)
        newState = State(id = newId, kernel = kernel, items = CLOSURE(kernel))
        append newState to states
        kernelToId[kernel] = newId
        dfa.addAcceptState(newId)
        return newId

    // Initialize I0 with kernel { S' -> .S }
    startId = GET_OR_CREATE_STATE( { Item(prod_id = 0, dot = 0) } )
    dfa.setStartState(startId)

    queue = Queue([startId])

    while queue is not empty:
        currId = queue.pop()

        // Group items by the symbol immediately after the dot
        nextKernels = empty Map<Symbol, Set<Item>>

        for each item in states[currId].items:
            prod = rules[item.prod_id]
            if item.dot < length(prod.rhs):
                sym = prod.rhs[item.dot]
                add Item(item.prod_id, item.dot + 1) to nextKernels[sym]

        // Create/reuse target states for each outgoing symbol
        for each (sym, targetKernel) in nextKernels:
            prevSize = length(states)
            targetId = GET_OR_CREATE_STATE(targetKernel)
            dfa.addTransition(currId, sym, targetId)

            if length(states) > prevSize:      // Brand-new state discovered
                queue.push(targetId)

    return (states, dfa)
```

---

### Step 3: Constructing `ACTION` and `GOTO` Tables

Two lookup tables drive the parser:

- `ACTION[state_id, terminal]` $\rightarrow$ `Shift j` | `Reduce rule_k` | `Accept` | `Error`
- `GOTO[state_id, nonTerminal]` $\rightarrow$ `next_state_id`

```txt
Function BUILD_PARSE_TABLE(states, dfa, augGrammar):
    actionTable = empty Map<(Integer, Symbol), Action>
    gotoTable   = empty Map<(Integer, Symbol), Integer>
    conflicts   = empty List<String>
    allTerminals = augGrammar.terminals union { '$' }

    Helper Function SET_ACTION(stateId, terminal, newAction):
        if (stateId, terminal) exists in actionTable AND actionTable[stateId, terminal] != newAction:
            record conflict (Shift/Reduce or Reduce/Reduce) in conflicts
            return
        actionTable[stateId, terminal] = newAction

    // 1. Populate SHIFT and GOTO from DFA transitions
    for each ((fromState, sym), toState) in dfa.transitions:
        if sym is in augGrammar.terminals:
            SET_ACTION(fromState, sym, Shift(toState))
        else if sym is in augGrammar.nonTerminals AND sym != augGrammar.startSymbol:
            gotoTable[fromState, sym] = toState

    // 2. Populate REDUCE and ACCEPT from completed items (dot == length(rhs))
    for each state in states:
        for each item in state.items:
            prod = rules[item.prod_id]
            if item.dot == length(prod.rhs):
                if item.prod_id == 0:
                    // Completed S' -> S. triggers Accept on end-of-input '$'
                    SET_ACTION(state.id, '$', Accept)
                else:
                    // Pure LR(0): Reduce across ALL terminals including '$'
                    for each t in allTerminals:
                        SET_ACTION(state.id, t, Reduce(item.prod_id))

    return (actionTable, gotoTable, conflicts)
```

---

### Step 4: Shift-Reduce Stack Driver (`PARSE`)

```txt
Function PARSE(inputTokens, actionTable, gotoTable, augGrammar):
    append '$' to inputTokens
    stateStack  = Stack([0])      // Push initial state I0
    symbolStack = Stack(['$'])    // Parallel symbol stack (for trace / AST building)
    ip = 0                        // Input pointer

    while true:
        currState = stateStack.top()
        lookahead = inputTokens[ip]
        action    = actionTable.get((currState, lookahead), default = Error)

        if action is Shift(nextState):
            stateStack.push(nextState)
            symbolStack.push(lookahead)
            ip = ip + 1

        else if action is Reduce(prod_id):
            prod = augGrammar.rules[prod_id]
            k = length(prod.rhs)

            // Pop k states and k symbols (k = 0 if epsilon production)
            repeat k times:
                stateStack.pop()
                symbolStack.pop()

            exposedState = stateStack.top()
            if (exposedState, prod.lhs) not in gotoTable:
                return Failure("Missing GOTO transition")

            stateStack.push(gotoTable[exposedState, prod.lhs])
            symbolStack.push(prod.lhs)

        else if action is Accept:
            return Success

        else:
            return Failure("Syntax error at state " + currState + " on token " + lookahead)
```

---

## 3. Anticipated Edge Cases & Potential Problems

Planning ahead for issues that commonly break LR(0) implementations:

1. **Processing Transitions Rule-by-Rule Instead of Grouping by Symbol**:
   - *Problem*: If a state contains two items expecting the same symbol (e.g., `E -> E . + T` and `E -> E . + F`), iterating rule-by-rule creates two separate states on `+`, violating DFA determinism.
   - *Solution*: Always bucket items into `nextKernels[sym]` first before creating states.

2. **Infinite Loops in `CLOSURE` on Left-Recursive Grammars**:
   - *Problem*: Rules like `E -> E + T` or `A -> A a` will repeatedly enqueue `E -> .E + T` if you don't track visited items/non-terminals.
   - *Solution*: Track `expanded` non-terminals inside `CLOSURE` and only push items that are newly inserted into `closureSet`.

3. **Epsilon Productions ($A \rightarrow \epsilon$)**:
   - *Problem*: If a rule has an empty RHS (`rhs = []`), `dot` starts at `0`, which immediately equals `length(rhs)`.
   - *Solution*: Ensure `CLOSURE` adds `(prod_id, dot = 0)` as a completed item right away, and ensure `PARSE` pops `0` items (`repeat 0 times`) when reducing by an $\epsilon$-production.

4. **LR(0) Conflicts (Shift/Reduce & Reduce/Reduce)**:
   - *Problem*: Pure LR(0) places `Reduce` in **every** terminal column whenever a state has a completed item. Even simple grammars like `S -> E + S | E` fail LR(0) because the state with `S -> E . + S` and `S -> E .` has a Shift/Reduce conflict on `+`.
   - *Solution*: Detect and report conflicts explicitly in `SET_ACTION`. (Future upgrade path: compute `FOLLOW` sets and restrict `Reduce` entries to $t \in \text{FOLLOW}(A)$ to upgrade the parser to **SLR(1)** without changing the DFA or driver!).

5. **Augmented Symbol Collision**:
   - *Problem*: Hardcoding `S'` as a single `char` like `'S'` or `'$'` collides with user grammars.
   - *Solution*: Validate that the augmented start symbol does not already exist in `terminals` or `nonTerminals` (or use `std::string` symbols instead of `char` so multi-character tokens like `id`, `num`, and `S'` work cleanly).

6. **Comparing Full Closures vs. Kernels**:
   - *Problem*: Comparing entire `items` sets across all states is slow and error-prone.
   - *Solution*: Two LR(0) states have identical closures if and only if their `kernel` sets are identical—index states solely by `kernel` in `kernelToId`.
