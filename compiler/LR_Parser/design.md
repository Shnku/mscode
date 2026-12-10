# Designing LR parser plan

## Stapes

1. Augment The grammer
2. Create Canonial collection of LR(0) itemrs (DFA states)
3. GOTO and Action identification
4. Parse table

## What needed?

### DFAutomata design

We need to design the DFA of states  
just represent it as general DFA contains 5 tuple (Q,A,P,q0,F)  
Q = set of states  
A = set of input alphabets  
P = set of State transition functiones  
q0 = initial state  
F = set of final states  

### What each State contains? - augmented grammer productions

Each state contains the set of prodution rules with divided into kernel and non kernel items.

Suppose, the given grammer is:

```txt
S->AA
A->aA | b
```

The grammer is represented as augmented grammer. jusr add `S->S'` so:  
the production are numbered order, ~~the $0^{th}$ is the kernel items~~,  The items not having *position of dot at 0* are kernel items
and others are non kernel items *having dot at leftmost (didn't start processing).*

```txt
p0) S->S'$  [kernel]
--------
p1) S'->AA
p2) A->aA
p3) A->b
```

pass the updated production rules to grammer constructor to create augmented grammer.  

But we need a mechanism to keep track of `.` the position lookahead.
so modify the production rule structure:

```txt
rule.lhs
rule.rhs
rule.dot
```

like for `A->.aA` the `rule.dot=0` so next lookahead is `pos[0]=a`  
and for `A->a.A` the `rule.dot=1` so next lookahead is `pos[1]=A`  
and for `A->aA.` the `rule.dot=2` so next lookahead is `pos[2]=$` it reached the end.  
if `S->S'.$` then `rule.dot=1` and `pos[1]=$` the it is Accept anf goes to final state.

### Now how create the DFA transitions?

we need to keep track that there exists some state say 'S1' that takes input 'a' symbol .. so that whenever any other states 'S2' reads 'a' it will got to already existing state 'S1' instead creating new one like 'S3'.  
So, maintain a `map<input,state>` to simulate that.

> ![NOTE]  
> Let Create the new state and then compare if the new state is exixting then change the referance to the esisting state.

like for example take this  initial state:

```txt
state I0

p0) S->.S'$  [kernel]
--------

calculated closure

p1) S'->.AA
p2) A->.aA
p3) A->.b
```

processing rule 0, `S->S'.$`, `rule.dot=1` next symbol to scan is `$`.  $\delta(I_0,\$)=accept \ state$.  
processing rule 1, `S'->A.A`, `rule.dot=1` next symbol to scan is `A`. $\delta(I_0, A)=I_1$.
 we have to find closure again: expand state 1.

processing rule 2, `A->a.A`, $\delta(I_0,a)=I_2$.
processing rule 3, `A->b.`, $\delta(I_0, b)=I_3$.

iterating **production by production** inside a state and creating a new state for each rule:
> *"processing rule 1, `S'->A.A` ... $\delta(I_0, A) = I_1$. processing rule 2, `A->a.A`, $\delta(I_0, a) = I_2$."*

#### **What happens if a state has TWO items expecting the same symbol after the dot?**

For example, consider a state containing both:

* $E \rightarrow E \bullet + T$
* $E \rightarrow E \bullet + F$

If you process rule-by-rule, you would accidentally create **two separate states** on input `+`, violating the definition of a **Deterministic** Finite Automaton (DFA)!

**The Fix:** You must **group items by the symbol immediately after the dot** (`rhs[dot]`) first!
For a given state $I$ and a grammar symbol $X$:

1. Collect **all** items in $I$ where `rhs[dot] == X`.
2. Advance the dot (`dot + 1`) for *all* of them simultaneously to form the new state's **kernel**.
3. Run `CLOSURE()` on that entire kernel at once to get state $J = \text{GOTO}(I, X)$.

### Connecting with GOTO and ACTION

**The DFA state transitions can be directly converted to GOTO. *(for non-terminal)***

**But have to define Action *(for terminal)* seperately.**

* If state $I_i$ contains a completed item $[A \rightarrow \alpha\bullet]$ (where `dot == rhs.size()` and $A \neq S'$):
  * In pure **LR(0)**, you put `Reduce (A -> α)` across **ALL terminal columns (including `$`)** for row $i$ in the `ACTION` table.
  * *(Note: If you later upgrade to **SLR(1)**—which is much more practical—you only place `Reduce` in columns $a \in \text{FOLLOW}(A)$).*
* If any cell ends up with both a `Shift` and a `Reduce` (or two `Reduce` actions), your grammar has a **Shift/Reduce** or **Reduce/Reduce conflict** and is not LR(0).
