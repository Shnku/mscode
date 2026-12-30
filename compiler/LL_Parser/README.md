# LL(1) Parser Design

## What is it?

## What Needed in addition

- first follow computation
- tabuler representation
- parsing

### Construction of a predictive parsing table

**INPUT**: Grammar G.  
**OUTPUT**: Parsing table M.  
**METHOD**:

- For each production $A \rightarrow \alpha$ of the grammar, do the following:

  - For each terminal $a$ in $FIRST(\alpha)$,
    - add $A\rightarrow \alpha$
    to $M[A; a]$.

  - If $\epsilon$ is in $FIRST(\alpha)$,
    - then for each terminal b in $FOLLOW(A)$, add $A\rightarrow \alpha$ to $M[A; b]$.  
  - If $\epsilon$ is in $FIRST(\alpha)$ and $a$ is in $FOLLOW(A)$,
    - add $A\rightarrow \alpha$ to
    $M[A; \$]$ as well.  

If, after performing the above, there is no production at all in M[A; a], then
set M[A; a] to error (which we normally representby an empty entry in the
table).

### Testing with grammer

#### Input

Must be in left recursion removed form

```txt
"E->TH",
"H->+TH",
"H->#",
"T->FJ",
"J->*FJ",
"J->#",
"F->(E)",
"F->i",
```

#### Output

```txt

+====================================================================================+
|                               THE GRAMMAR                                          |
+====================================================================================+
| Non-Terminals    : { E, F, H, J, T, }                                             |
| Terminals        : { #, (, ), *, +, i, }                                          |
| Start symbol     : E                                                              |
| Production Rules : { E->TH, H->+TH, H->#, T->FJ, J->*FJ, J->#, F->(E), F->i, }    |
+------------------------------------------------------------------------------------+

:::first set:: [ FIRST(E)-> {(, i, }, FIRST(F)-> {(, i, }, FIRST(H)-> {#, +, }, FIRST(J)-> {#, *, }, FIRST(T)-> {(, i, }, ]
:::follow set:: [ FOLLOW(E)-> {$, ), }, FOLLOW(F)-> {$, ), *, +, }, FOLLOW(H)-> {$, ), }, FOLLOW(J)-> {$, ), +, }, FOLLOW(T)-> {$, ), +, }, ]


<===################# Constructing LL(1) parsing table #################=>

Adding production E->TH to M[E; (]
Adding production E->TH to M[E; i]
Adding production H->+TH to M[H; +]
Adding production H-># to M[H; $] because ε ∈ FIRST(#)
Adding production H-># to M[H; )] because ε ∈ FIRST(#)
Adding production T->FJ to M[T; (]
Adding production T->FJ to M[T; i]
Adding production J->*FJ to M[J; *]
Adding production J-># to M[J; $] because ε ∈ FIRST(#)
Adding production J-># to M[J; )] because ε ∈ FIRST(#)
Adding production J-># to M[J; +] because ε ∈ FIRST(#)
Adding production F->(E) to M[F; (]
Adding production F->i to M[F; i]

LL(1) Parsing Table
+--------------+--------+------+--------+--------+-------+------+
| Non-terminal | (      | )    | *      | +      | i     | $    |
+--------------+--------+------+--------+--------+-------+------+
| E            | E->TH  | -    | -      | -      | E->TH | -    |
| F            | F->(E) | -    | -      | -      | F->i  | -    |
| H            | -      | H-># | -      | H->+TH | -     | H-># |
| J            | -      | J-># | J->*FJ | J->#   | -     | J-># |
| T            | T->FJ  | -    | -      | -      | T->FJ | -    |
+--------------+--------+------+--------+--------+-------+------+

```
