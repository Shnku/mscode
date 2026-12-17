#include "symbols.cpp"
#include <vector>

struct Node {
    Symbol symbol;
    vector<Node> children;

    Node(const Symbol &sym) : symbol(sym) {}

    // insert childe node..
    void insertChild(const Node &node) { children.push_back(node); }
    // check if no children then it is leaf..
    bool isLeaf() const { return children.empty(); }

    // for comparing 2 node.
    bool operator==(const Node &other) const {
        return symbol == other.symbol && children == other.children;
    }
};

struct ParseTree {
    Node root;

    ParseTree(const Symbol &startSym) : root(startSym) {}

    // Traverse  find the last node
    Node *findNode(Node &currentNode) {
        if (currentNode.isLeaf())
            return &currentNode; // Found it!
        for (Node &child : currentNode.children) {
            Node *found = findNode(child);
            if (found != nullptr)
                return found;
        }
        return nullptr; // All leaves are terminals
    }
    // find the node with specific search symbol.
    Node *findNode(Node &currentNode, const Symbol &searchSymbol) {
        if (currentNode.isLeaf() && currentNode.symbol == searchSymbol)
            return &currentNode;
        for (Node &child : currentNode.children) {
            Node *found = findNode(child, searchSymbol);
            if (found != nullptr)
                return found;
        }
        return nullptr;
    }

    // Add children into a specific target leaf
    bool addToLeaf(Node *targetNode, const vector<Symbol> &newSymbols) {
        if (targetNode == nullptr || !targetNode->isLeaf())
            return false;
        for (const Symbol &sym : newSymbols) {
            targetNode->insertChild(Node(sym));
        }
        return true;
    }

    // printing the tree structure ...
    void printTree(const Node &current, const string &prefix = "",
                   bool isLast = true, bool isRoot = true) const {
        if (isRoot)
            cout << current.symbol << "\n";
        else
            cout << prefix << (isLast ? "└── " : "├── ") << current.symbol
                 << "\n";
        string nextPrefix = isRoot ? "" : (prefix + (isLast ? "    " : "│   "));
        for (size_t i = 0; i < current.children.size(); ++i) {
            bool childIsLast = (i + 1 == current.children.size());
            printTree(current.children[i], nextPrefix, childIsLast, false);
        }
    }
    // overloaded
    void printTree() const { printTree(root, "", true, true); }
};

/*
*
*
-------------------------------------------------------------------------
*Testing this file only
run with:
g++ parsetree.cpp -DTEST -o parsetree && ./parsetree
*/

#ifdef TEST

int main() {
    // Define test symbols
    // E -> E + T
    // T -> id
    // f -> id
    Symbol E{"E", SymbolType::NON_TERMINAL};
    Symbol T{"T", SymbolType::NON_TERMINAL};
    Symbol F{"F", SymbolType::NON_TERMINAL};
    Symbol plus{"+", SymbolType::TERMINAL};
    Symbol id{"id", SymbolType::TERMINAL};

    // Start tree with root <E>
    ParseTree tree(E);

    cout << "Expanded E -> T + T:\n";
    Node *eLeaf = tree.findNode(tree.root, E);
    tree.addToLeaf(eLeaf, {T, plus, T});
    tree.printTree();
    cout << "Expanded T -> F:\n";
    Node *firstLeaf = tree.findNode(tree.root);
    tree.addToLeaf(firstLeaf, {F});
    tree.printTree();
    cout << "Expanded F -> id:\n";
    Node *nextLeaf = tree.findNode(tree.root);
    tree.addToLeaf(nextLeaf, {id});
    tree.printTree();
    cout << "Expanded T -> id:\n";
    Node *rightT = tree.findNode(tree.root, T);
    tree.addToLeaf(rightT, {id});
    tree.printTree();

    return 0;
}

#endif