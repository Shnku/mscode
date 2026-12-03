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
P = State transition functiones  
q0 = initial state  
F = set of final states  

### What each State contains? - augmented grammer productiones

Each state cotains the set of prodution rules with devided into kernel and nonkernel items.

Suppose, the given grammer is:

```txt
S->AA
A->aA | b
```

The grammer is represented as augmented grammer. jusr add `S->S'` so:

```txt
S->S'$  [kernel]
--------
S'->AA
A->aA
A->b
```

But we need a mechanism to keep track of `.` the position lookahead.
so modify the production rule structure

```txt
rule.lhs
rule.rhs
rule.dot
```

like for `A->.aA` the `rule.dot=0` so next lookahead is `pos[0]=a`  
and for `A->a.A` the `rule.dot=1` so next lookahead is `pos[1]=A`  
and for `A->aA.` the `rule.dot=2` so next lookahead is `pos[2]=$` it reached the end.  
if `S->S'.$` then `rule.dot=1` and `pos[1]=$` the it is Accept anf goes to final state.
