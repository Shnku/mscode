/*
Construction of the LL(1) parsing table M[A; a]
for each non-terminal A and terminal a.

- For each production A  -> alpha of the grammar, do the following:
  - For each terminal a in FIRST(alpha),
    - add A -> alpha to M[A; a].
  - If epsilon is in FIRST(alpha),
    - then for each terminal b in FOLLOW(A), add A -> alpha to M[A; b].
  - FOLLOW(A) includes $ for the start symbol, so this also fills M[A; $]
    when appropriate.

*/

#include "../first_follow/first_follow.cpp"
#include <algorithm>
#include <iomanip>
using namespace std;

// Lookahead and non-terminal symbols are keys, not character offsets.
typedef map<char, map<char, vector<production>>> parsingTable;

parsingTable construct_LL1_parsing_table(grammar g, FIRST first, FOLLOW follow,
                                         bool log = false) {
    parsingTable M;
    for (char A : g.nonTerminals) {
        for (char a : g.Terminals) {
            if (a != '#')
                M[A][a];
        }
        M[A]['$'];
    }

    // - For each production A  -> alpha of the grammar, do the following:
    for (const auto &p : g.Rules) {
        char A = p.lhs;
        string alpha = p.rhs;

        // - For each terminal a in FIRST(alpha),
        symbolSet first_of_alpha = find_first_of_string(alpha, g, first, false);
        for (char a : first_of_alpha.term) {
            if (a != '#') {
                log ? printf("Adding production %c->%s to M[%c; %c]\n", A,
                             alpha.c_str(), A, a)
                    : 0;
                M[A][a].push_back(p);
            }
        }

        // - If epsilon is in FIRST(alpha),
        if (first_of_alpha.contains('#')) {
            // then for each terminal b in FOLLOW(A), add A -> alpha to M[A; b].
            for (char b : follow[A].term) {
                if (b == '#')
                    continue;
                log ? printf("Adding production %c->%s to M[%c; %c] because ε "
                             "∈ FIRST(%s)\n",
                             A, alpha.c_str(), A, b, alpha.c_str())
                    : 0;
                M[A][b].push_back(p);
            }
        }
    }

    return M;
}

void print_parsing_table(const parsingTable &T, const grammar &g) {
    const ios::fmtflags originalFlags = cout.flags();
    vector<char> lookaheads;
    for (char terminal : g.Terminals) {
        if (terminal != '#')
            lookaheads.push_back(terminal);
    }
    lookaheads.push_back('$');

    vector<char> nonTerminals(g.nonTerminals.begin(), g.nonTerminals.end());
    vector<size_t> columnWidths(lookaheads.size(), 1);
    const size_t rowHeaderWidth = string("Non-terminal").size();

    auto cellText = [&T](char nonTerminal, char lookahead) {
        string text;
        auto row = T.find(nonTerminal);
        if (row != T.end()) {
            auto cell = row->second.find(lookahead);
            if (cell != row->second.end()) {
                for (const production &p : cell->second) {
                    if (!text.empty())
                        text += " | ";
                    text += p.lhs;
                    text += "->";
                    text += p.rhs;
                }
            }
        }
        return text.empty() ? string("-") : text;
    };

    for (size_t column = 0; column < lookaheads.size(); ++column) {
        for (char nonTerminal : nonTerminals) {
            columnWidths[column] =
                max(columnWidths[column],
                    cellText(nonTerminal, lookaheads[column]).size());
        }
    }

    auto printBorder = [&]() {
        cout << '+' << string(rowHeaderWidth + 2, '-') << '+';
        for (size_t width : columnWidths)
            cout << string(width + 2, '-') << '+';
        cout << '\n';
    };

    cout << "\nLL(1) Parsing Table\n";
    printBorder();
    cout << "| " << left << setw(rowHeaderWidth) << "Non-terminal" << " |";
    for (size_t column = 0; column < lookaheads.size(); ++column)
        cout << ' ' << setw(columnWidths[column]) << lookaheads[column] << " |";
    cout << '\n';
    printBorder();

    for (char nonTerminal : nonTerminals) {
        cout << "| " << left << setw(rowHeaderWidth) << nonTerminal << " |";
        for (size_t column = 0; column < lookaheads.size(); ++column)
            cout << ' ' << setw(columnWidths[column])
                 << cellText(nonTerminal, lookaheads[column]) << " |";
        cout << '\n';
    }
    printBorder();
    cout.flags(originalFlags);
}

/*

The main function....
*/
int main() {
    grammar g({
        "E->TH",
        "H->+TH",
        "H->#",
        "T->FJ",
        "J->*FJ",
        "J->#",
        "F->(E)",
        "F->i",
    });

    g.print_the_whole_grammer();
    FIRST first = find_first(g, false);
    FOLLOW follow = find_follow(g, first, false);
    cout << "\n\n<===################# Constructing LL(1) parsing table "
            "#################=>\n\n";
    parsingTable M = construct_LL1_parsing_table(g, first, follow, true);
    print_parsing_table(M, g);
}