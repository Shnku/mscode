#include "LR0_parser.cpp"
#include <iostream>
using namespace std;

// ============================================================================
// EXAMPLE DRIVER (YOUR GRAMMAR: S -> AA, A -> aA | b)
// ============================================================================

int main()
{
    Grammar g;
    g.nonTerminals = { 'S', 'A' };
    g.Terminals = { 'a', 'b' };
    g.StartSymbol = 'S';
    g.Rules = { { 'S', "AA" }, { 'A', "aA" }, { 'A', "b" } };

    // Step 1 & 2: Build Augmented Grammar and LR(0) DFA
    LR0Automaton lr0(g);
    lr0.printAutomaton();

    // Step 3 & 4: Build LR(0) ACTION/GOTO Tables & Parse Inputs
    LR0Parser parser(lr0);
    parser.printParseTable();

    parser.parse("aabb"); // Valid string: S -> AA -> aAA -> aaAA -> aabA -> aabb
    parser.parse("aba"); // Invalid string: missing final 'b'

    return 0;
}