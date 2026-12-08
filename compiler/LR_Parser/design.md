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





#### Connecting with GOTO and ACTION

**The DFA state transitions can be directly converted to GOTO. _(for non-terminal)_**

**But have to define Action _(for terminal)_ seperately.**


