# Cocke-Younger-Kasami (CYK) Algorithm: Test Execution Report

The **Cocke-Younger-Kasami (CYK)** algorithm is a bottom-up dynamic programming parsing algorithm for Context-Free Grammars (CFGs). Given a formal grammar $G$ in **Chomsky Normal Form (CNF)** and an input string $w$ of length $n$, the algorithm determines whether $w \in L(G)$ in $O(n^3 \cdot |G|)$ time.

---

## 1. File Structure

- **[`sets_structure.c`](./cyk_algo/sets_structure.c)**: Defines the grammar data structures (`Rule`), efficient bitmask-based set representations (`Set`), set operators, and grammar rule matching routines (`get_terminal_lhs`, `get_matching_lhs`).
- **[`valid_cnf.c`](./cyk_algo/valid_cnf.c)**: Validates whether grammar rules conform to strict Chomsky Normal Form ($A \to a$ or $A \to BC$).
- **[`cyk.c`](./cyk_algo/cyk.c)**: Contains the core CYK table-filling algorithm (`cyk`), step-by-step split trace, pyramid table printing, and `Productions` data structure.
- **[`main.c`](./cyk_algo/main.c)**: Program supporting both **command-line arguments** (`./main <grammar_file> <word>`) and **interactive mode** (`./main`).
- **[`gmr_val.txt`](./cyk_algo/gmr_val.txt)**: Standard benchmark CNF grammar file.
- **[`gmr_anbn.txt`](./cyk_algo/gmr_anbn.txt)**: CNF grammar file generating $L = \{ a^n b^n \mid n \ge 1 \}$.
- **[`gmr_dyck.txt`](./cyk_algo/gmr_dyck.txt)**: CNF grammar file generating Dyck-1 balanced parentheses language.
- **[`gmr_inval.txt`](./cyk_algo/gmr_inval.txt)**: Sample non-CNF grammar file for negative validation testing.

---

## 2. Compilation & Usage

### Compilation

```bash
cd /home/shanku/Public/mscode/compiler/cyk_algo
gcc -Wall -Wextra main.c -o main
```

### Usage Modes

1. **Command-Line Mode (Recommended)**:

   ```bash
   ./main <grammar_file> <word>
   ```

2. **Interactive Mode**:

   ```bash
   ./main
   ```

---

## 3. Test Cases: Standard Grammar (`gmr_val.txt`)

### Grammar Rules (`gmr_val.txt`)

```text
S->AB
S->BC
A->BA
A->a
B->CC
B->b
C->AB
C->a
```

---

### Test Case 1: Word `"baaba"` ($n=5$) — Accepted

#### Command

```bash
./main gmr_val.txt baaba
```

#### Exact Output

```text

Grammar rules:
S->AB
S->BC
A->BA
A->a
B->CC
B->b
C->AB
C->a

Grammar is in valid CNF.

Testing word: "baaba"

--- Level 1: Substrings of length 1 (Terminals) ---
P=1: char 'b' -> T[1][1] = { B }
P=2: char 'a' -> T[2][1] = { A C }
P=3: char 'a' -> T[3][1] = { A C }
P=4: char 'b' -> T[4][1] = { B }
P=5: char 'a' -> T[5][1] = { A C }

--- Level 2: Substrings of length 2 ---

Calculating T[1][2] for substring "ba":
  split k=1: T[1][1] { B }  x  T[2][1] { A C }  ->  matches: { A S }
  => Combined T[1][2] = { A S }

Calculating T[2][2] for substring "aa":
  split k=1: T[2][1] { A C }  x  T[3][1] { A C }  ->  matches: { B }
  => Combined T[2][2] = { B }

Calculating T[3][2] for substring "ab":
  split k=1: T[3][1] { A C }  x  T[4][1] { B }  ->  matches: { C S }
  => Combined T[3][2] = { C S }

Calculating T[4][2] for substring "ba":
  split k=1: T[4][1] { B }  x  T[5][1] { A C }  ->  matches: { A S }
  => Combined T[4][2] = { A S }

--- Level 3: Substrings of length 3 ---

Calculating T[1][3] for substring "baa":
  split k=1: T[1][1] { B }  x  T[2][2] { B }  ->  matches: { }
  split k=2: T[1][2] { A S }  x  T[3][1] { A C }  ->  matches: { }
  => Combined T[1][3] = { }

Calculating T[2][3] for substring "aab":
  split k=1: T[2][1] { A C }  x  T[3][2] { C S }  ->  matches: { B }
  split k=2: T[2][2] { B }  x  T[4][1] { B }  ->  matches: { }
  => Combined T[2][3] = { B }

Calculating T[3][3] for substring "aba":
  split k=1: T[3][1] { A C }  x  T[4][2] { A S }  ->  matches: { }
  split k=2: T[3][2] { C S }  x  T[5][1] { A C }  ->  matches: { B }
  => Combined T[3][3] = { B }

--- Level 4: Substrings of length 4 ---

Calculating T[1][4] for substring "baab":
  split k=1: T[1][1] { B }  x  T[2][3] { B }  ->  matches: { }
  split k=2: T[1][2] { A S }  x  T[3][2] { C S }  ->  matches: { }
  split k=3: T[1][3] { }  x  T[4][1] { B }  ->  matches: { }
  => Combined T[1][4] = { }

Calculating T[2][4] for substring "aaba":
  split k=1: T[2][1] { A C }  x  T[3][3] { B }  ->  matches: { C S }
  split k=2: T[2][2] { B }  x  T[4][2] { A S }  ->  matches: { A }
  split k=3: T[2][3] { B }  x  T[5][1] { A C }  ->  matches: { A S }
  => Combined T[2][4] = { A C S }

--- Level 5: Substrings of length 5 ---

Calculating T[1][5] for substring "baaba":
  split k=1: T[1][1] { B }  x  T[2][4] { A C S }  ->  matches: { A S }
  split k=2: T[1][2] { A S }  x  T[3][3] { B }  ->  matches: { C S }
  split k=3: T[1][3] { }  x  T[4][2] { A S }  ->  matches: { }
  split k=4: T[1][4] { }  x  T[5][1] { A C }  ->  matches: { }
  => Combined T[1][5] = { A C S }

CYK Parse Table (Position, Length):
Level 5 (L=5): T[1][5]={ A C S }  
Level 4 (L=4): T[1][4]={ }  T[2][4]={ A C S }  
Level 3 (L=3): T[1][3]={ }  T[2][3]={ B }  T[3][3]={ B }  
Level 2 (L=2): T[1][2]={ A S }  T[2][2]={ B }  T[3][2]={ C S }  T[4][2]={ A S }  
Level 1 (L=1): T[1][1]={ B }  T[2][1]={ A C }  T[3][1]={ A C }  T[4][1]={ B }  T[5][1]={ A C }  

Result: Word "baaba" is ACCEPTED by the grammar.
```

---

### Test Case 2: Word `"ab"` ($n=2$) — Accepted

#### Command

```bash
./main gmr_val.txt ab
```

#### Exact Output

```text

Grammar rules:
S->AB
S->BC
A->BA
A->a
B->CC
B->b
C->AB
C->a

Grammar is in valid CNF.

Testing word: "ab"

--- Level 1: Substrings of length 1 (Terminals) ---
P=1: char 'a' -> T[1][1] = { A C }
P=2: char 'b' -> T[2][1] = { B }

--- Level 2: Substrings of length 2 ---

Calculating T[1][2] for substring "ab":
  split k=1: T[1][1] { A C }  x  T[2][1] { B }  ->  matches: { C S }
  => Combined T[1][2] = { C S }

CYK Parse Table (Position, Length):
Level 2 (L=2): T[1][2]={ C S }  
Level 1 (L=1): T[1][1]={ A C }  T[2][1]={ B }  

Result: Word "ab" is ACCEPTED by the grammar.
```

---

### Test Case 3: Word `"a"` ($n=1$) — Rejected

#### Command

```bash
./main gmr_val.txt a
```

#### Exact Output

```text

Grammar rules:
S->AB
S->BC
A->BA
A->a
B->CC
B->b
C->AB
C->a

Grammar is in valid CNF.

Testing word: "a"

--- Level 1: Substrings of length 1 (Terminals) ---
P=1: char 'a' -> T[1][1] = { A C }

CYK Parse Table (Position, Length):
Level 1 (L=1): T[1][1]={ A C }  

Result: Word "a" is REJECTED by the grammar.
```

---

### Test Case 4: Word `"bba"` ($n=3$) — Rejected

#### Command

```bash
./main gmr_val.txt bba
```

#### Exact Output

```text

Grammar rules:
S->AB
S->BC
A->BA
A->a
B->CC
B->b
C->AB
C->a

Grammar is in valid CNF.

Testing word: "bba"

--- Level 1: Substrings of length 1 (Terminals) ---
P=1: char 'b' -> T[1][1] = { B }
P=2: char 'b' -> T[2][1] = { B }
P=3: char 'a' -> T[3][1] = { A C }

--- Level 2: Substrings of length 2 ---

Calculating T[1][2] for substring "bb":
  split k=1: T[1][1] { B }  x  T[2][1] { B }  ->  matches: { }
  => Combined T[1][2] = { }

Calculating T[2][2] for substring "ba":
  split k=1: T[2][1] { B }  x  T[3][1] { A C }  ->  matches: { A S }
  => Combined T[2][2] = { A S }

--- Level 3: Substrings of length 3 ---

Calculating T[1][3] for substring "bba":
  split k=1: T[1][1] { B }  x  T[2][2] { A S }  ->  matches: { A }
  split k=2: T[1][2] { }  x  T[3][1] { A C }  ->  matches: { }
  => Combined T[1][3] = { A }

CYK Parse Table (Position, Length):
Level 3 (L=3): T[1][3]={ A }  
Level 2 (L=2): T[1][2]={ }  T[2][2]={ A S }  
Level 1 (L=1): T[1][1]={ B }  T[2][1]={ B }  T[3][1]={ A C }  

Result: Word "bba" is REJECTED by the grammar.
```

---

### Test Case 5: Word `"aabb"` ($n=4$) — Rejected

#### Command

```bash
./main gmr_val.txt aabb
```

#### Exact Output

```text

Grammar rules:
S->AB
S->BC
A->BA
A->a
B->CC
B->b
C->AB
C->a

Grammar is in valid CNF.

Testing word: "aabb"

--- Level 1: Substrings of length 1 (Terminals) ---
P=1: char 'a' -> T[1][1] = { A C }
P=2: char 'a' -> T[2][1] = { A C }
P=3: char 'b' -> T[3][1] = { B }
P=4: char 'b' -> T[4][1] = { B }

--- Level 2: Substrings of length 2 ---

Calculating T[1][2] for substring "aa":
  split k=1: T[1][1] { A C }  x  T[2][1] { A C }  ->  matches: { B }
  => Combined T[1][2] = { B }

Calculating T[2][2] for substring "ab":
  split k=1: T[2][1] { A C }  x  T[3][1] { B }  ->  matches: { C S }
  => Combined T[2][2] = { C S }

Calculating T[3][2] for substring "bb":
  split k=1: T[3][1] { B }  x  T[4][1] { B }  ->  matches: { }
  => Combined T[3][2] = { }

--- Level 3: Substrings of length 3 ---

Calculating T[1][3] for substring "aab":
  split k=1: T[1][1] { A C }  x  T[2][2] { C S }  ->  matches: { B }
  split k=2: T[1][2] { B }  x  T[3][1] { B }  ->  matches: { }
  => Combined T[1][3] = { B }

Calculating T[2][3] for substring "abb":
  split k=1: T[2][1] { A C }  x  T[3][2] { }  ->  matches: { }
  split k=2: T[2][2] { C S }  x  T[4][1] { B }  ->  matches: { }
  => Combined T[2][3] = { }

--- Level 4: Substrings of length 4 ---

Calculating T[1][4] for substring "aabb":
  split k=1: T[1][1] { A C }  x  T[2][3] { }  ->  matches: { }
  split k=2: T[1][2] { B }  x  T[3][2] { }  ->  matches: { }
  split k=3: T[1][3] { B }  x  T[4][1] { B }  ->  matches: { }
  => Combined T[1][4] = { }

CYK Parse Table (Position, Length):
Level 4 (L=4): T[1][4]={ }  
Level 3 (L=3): T[1][3]={ B }  T[2][3]={ }  
Level 2 (L=2): T[1][2]={ B }  T[2][2]={ C S }  T[3][2]={ }  
Level 1 (L=1): T[1][1]={ A C }  T[2][1]={ A C }  T[3][1]={ B }  T[4][1]={ B }  

Result: Word "aabb" is REJECTED by the grammar.
```

---

## 4. Test Cases: Language $L = \{ a^n b^n \mid n \ge 1 \}$ (`gmr_anbn.txt`)

### Grammar Rules (`gmr_anbn.txt`)

```text
S->AX
S->AB
X->SB
A->a
B->b
```

---

### Test Case 6: Word `"aabb"` ($n=4$) — Accepted

#### Command

```bash
./main gmr_anbn.txt aabb
```

#### Exact Output

```text

Grammar rules:
S->AX
S->AB
X->SB
A->a
B->b

Grammar is in valid CNF.

Testing word: "aabb"

--- Level 1: Substrings of length 1 (Terminals) ---
P=1: char 'a' -> T[1][1] = { A }
P=2: char 'a' -> T[2][1] = { A }
P=3: char 'b' -> T[3][1] = { B }
P=4: char 'b' -> T[4][1] = { B }

--- Level 2: Substrings of length 2 ---

Calculating T[1][2] for substring "aa":
  split k=1: T[1][1] { A }  x  T[2][1] { A }  ->  matches: { }
  => Combined T[1][2] = { }

Calculating T[2][2] for substring "ab":
  split k=1: T[2][1] { A }  x  T[3][1] { B }  ->  matches: { S }
  => Combined T[2][2] = { S }

Calculating T[3][2] for substring "bb":
  split k=1: T[3][1] { B }  x  T[4][1] { B }  ->  matches: { }
  => Combined T[3][2] = { }

--- Level 3: Substrings of length 3 ---

Calculating T[1][3] for substring "aab":
  split k=1: T[1][1] { A }  x  T[2][2] { S }  ->  matches: { }
  split k=2: T[1][2] { }  x  T[3][1] { B }  ->  matches: { }
  => Combined T[1][3] = { }

Calculating T[2][3] for substring "abb":
  split k=1: T[2][1] { A }  x  T[3][2] { }  ->  matches: { }
  split k=2: T[2][2] { S }  x  T[4][1] { B }  ->  matches: { X }
  => Combined T[2][3] = { X }

--- Level 4: Substrings of length 4 ---

Calculating T[1][4] for substring "aabb":
  split k=1: T[1][1] { A }  x  T[2][3] { X }  ->  matches: { S }
  split k=2: T[1][2] { }  x  T[3][2] { }  ->  matches: { }
  split k=3: T[1][3] { }  x  T[4][1] { B }  ->  matches: { }
  => Combined T[1][4] = { S }

CYK Parse Table (Position, Length):
Level 4 (L=4): T[1][4]={ S }  
Level 3 (L=3): T[1][3]={ }  T[2][3]={ X }  
Level 2 (L=2): T[1][2]={ }  T[2][2]={ S }  T[3][2]={ }  
Level 1 (L=1): T[1][1]={ A }  T[2][1]={ A }  T[3][1]={ B }  T[4][1]={ B }  

Result: Word "aabb" is ACCEPTED by the grammar.
```

---

### Test Case 7: Word `"aab"` ($n=3$) — Rejected

#### Command

```bash
./main gmr_anbn.txt aab
```

#### Exact Output

```text

Grammar rules:
S->AX
S->AB
X->SB
A->a
B->b

Grammar is in valid CNF.

Testing word: "aab"

--- Level 1: Substrings of length 1 (Terminals) ---
P=1: char 'a' -> T[1][1] = { A }
P=2: char 'a' -> T[2][1] = { A }
P=3: char 'b' -> T[3][1] = { B }

--- Level 2: Substrings of length 2 ---

Calculating T[1][2] for substring "aa":
  split k=1: T[1][1] { A }  x  T[2][1] { A }  ->  matches: { }
  => Combined T[1][2] = { }

Calculating T[2][2] for substring "ab":
  split k=1: T[2][1] { A }  x  T[3][1] { B }  ->  matches: { S }
  => Combined T[2][2] = { S }

--- Level 3: Substrings of length 3 ---

Calculating T[1][3] for substring "aab":
  split k=1: T[1][1] { A }  x  T[2][2] { S }  ->  matches: { }
  split k=2: T[1][2] { }  x  T[3][1] { B }  ->  matches: { }
  => Combined T[1][3] = { }

CYK Parse Table (Position, Length):
Level 3 (L=3): T[1][3]={ }  
Level 2 (L=2): T[1][2]={ }  T[2][2]={ S }  
Level 1 (L=1): T[1][1]={ A }  T[2][1]={ A }  T[3][1]={ B }  

Result: Word "aab" is REJECTED by the grammar.
```

---

## 5. Test Case 8: Dyck-1 Balanced Parentheses Language (`gmr_dyck.txt`)

### Grammar Rules (`gmr_dyck.txt`)

```text
S->SS
S->AC
S->AB
C->SB
A->a
B->b
```

### Word `"abab"` ($n=4$) — Accepted

#### Command

```bash
./main gmr_dyck.txt abab
```

#### Exact Output

```text

Grammar rules:
S->SS
S->AC
S->AB
C->SB
A->a
B->b

Grammar is in valid CNF.

Testing word: "abab"

--- Level 1: Substrings of length 1 (Terminals) ---
P=1: char 'a' -> T[1][1] = { A }
P=2: char 'b' -> T[2][1] = { B }
P=3: char 'a' -> T[3][1] = { A }
P=4: char 'b' -> T[4][1] = { B }

--- Level 2: Substrings of length 2 ---

Calculating T[1][2] for substring "ab":
  split k=1: T[1][1] { A }  x  T[2][1] { B }  ->  matches: { S }
  => Combined T[1][2] = { S }

Calculating T[2][2] for substring "ba":
  split k=1: T[2][1] { B }  x  T[3][1] { A }  ->  matches: { }
  => Combined T[2][2] = { }

Calculating T[3][2] for substring "ab":
  split k=1: T[3][1] { A }  x  T[4][1] { B }  ->  matches: { S }
  => Combined T[3][2] = { S }

--- Level 3: Substrings of length 3 ---

Calculating T[1][3] for substring "aba":
  split k=1: T[1][1] { A }  x  T[2][2] { }  ->  matches: { }
  split k=2: T[1][2] { S }  x  T[3][1] { A }  ->  matches: { }
  => Combined T[1][3] = { }

Calculating T[2][3] for substring "bab":
  split k=1: T[2][1] { B }  x  T[3][2] { S }  ->  matches: { }
  split k=2: T[2][2] { }  x  T[4][1] { B }  ->  matches: { }
  => Combined T[2][3] = { }

--- Level 4: Substrings of length 4 ---

Calculating T[1][4] for substring "abab":
  split k=1: T[1][1] { A }  x  T[2][3] { }  ->  matches: { }
  split k=2: T[1][2] { S }  x  T[3][2] { S }  ->  matches: { S }
  split k=3: T[1][3] { }  x  T[4][1] { B }  ->  matches: { }
  => Combined T[1][4] = { S }

CYK Parse Table (Position, Length):
Level 4 (L=4): T[1][4]={ S }  
Level 3 (L=3): T[1][3]={ }  T[2][3]={ }  
Level 2 (L=2): T[1][2]={ S }  T[2][2]={ }  T[3][2]={ S }  
Level 1 (L=1): T[1][1]={ A }  T[2][1]={ B }  T[3][1]={ A }  T[4][1]={ B }  

Result: Word "abab" is ACCEPTED by the grammar.
```

---

## 6. Test Case 9: Non-CNF Grammar Early Validation Exit (`gmr_inval.txt`)

### Grammar Rules (`gmr_inval.txt`)

```text
S->AB
S->aB
A->BA
A->a
```

#### Command

```bash
./main gmr_inval.txt test
```

#### Exact Output

```text

Grammar rules:
S->AB
S->aB
A->BA
A->a

Error: Grammar is NOT in valid Chomsky Normal Form (CNF)!
```

*(Process exits with return code 1 immediately without running the CYK table calculation).*

---

## 7. Test Case 10: Interactive Mode (`./main`)

#### Command

```bash
printf "1\n4\nS->AB\nA->a\nB->b\nS->BA\nab\n" | ./main
```

#### Exact Output

```text
Usage: ./main <grammar_file> [word]

Or select an option below:
1. Manual user input
2. Read from file
Enter choice (1 or 2): 
Enter number of rules: Enter rule 1 (e.g. S->AB or A->a): Enter rule 2 (e.g. S->AB or A->a): Enter rule 3 (e.g. S->AB or A->a): Enter rule 4 (e.g. S->AB or A->a): 
Enter word to test: 
Grammar rules:
S->AB
A->a
B->b
S->BA

Grammar is in valid CNF.

Testing word: "ab"

--- Level 1: Substrings of length 1 (Terminals) ---
P=1: char 'a' -> T[1][1] = { A }
P=2: char 'b' -> T[2][1] = { B }

--- Level 2: Substrings of length 2 ---

Calculating T[1][2] for substring "ab":
  split k=1: T[1][1] { A }  x  T[2][1] { B }  ->  matches: { S }
  => Combined T[1][2] = { S }

CYK Parse Table (Position, Length):
Level 2 (L=2): T[1][2]={ S }  
Level 1 (L=1): T[1][1]={ A }  T[2][1]={ B }  

Result: Word "ab" is ACCEPTED by the grammar.
```

---

## 8. Summary Comparison Matrix

| Case # | Execution Command | Grammar File | Word | Actual Outcome | Status |
| :------: | :------------------ | :------------: | :----: | :--------------: | :------: |
| **1** | `./main gmr_val.txt baaba` | `gmr_val.txt` | `"baaba"` | ACCEPTED ($S \in T[1][5]$) | **PASS** |
| **2** | `./main gmr_val.txt ab` | `gmr_val.txt` | `"ab"` | ACCEPTED ($S \in T[1][2]$) | **PASS** |
| **3** | `./main gmr_val.txt a` | `gmr_val.txt` | `"a"` | REJECTED ($S \notin T[1][1]$) | **PASS** |
| **4** | `./main gmr_val.txt bba` | `gmr_val.txt` | `"bba"` | REJECTED ($S \notin T[1][3]$) | **PASS** |
| **5** | `./main gmr_val.txt aabb` | `gmr_val.txt` | `"aabb"` | REJECTED ($T[1][4] = \emptyset$) | **PASS** |
| **6** | `./main gmr_anbn.txt aabb` | `gmr_anbn.txt` | `"aabb"` | ACCEPTED ($S \in T[1][4]$) | **PASS** |
| **7** | `./main gmr_anbn.txt aab` | `gmr_anbn.txt` | `"aab"` | REJECTED ($T[1][3] = \emptyset$) | **PASS** |
| **8** | `./main gmr_dyck.txt abab` | `gmr_dyck.txt` | `"abab"` | ACCEPTED ($S \in T[1][4]$) | **PASS** |
| **9** | `./main gmr_inval.txt test` | `gmr_inval.txt` | `"test"` | Rejected: Not CNF | **PASS** |
| **10** | `./main` (Interactive) | Manual 4 rules | `"ab"` | ACCEPTED ($S \in T[1][2]$) | **PASS** |
