#include "parser.h"
#include <string>
#include <vector>
#include <iostream>
#include <array>

namespace LatexSyntax
{
    constexpr std::array<std::string,1> keywords {"test"};
}
namespace LaTeXParser
{
    enum Token
    {
        T_plus,
        T_min,
        T_multiply,
        T_divide,
        T_pow,
        T_sqrt,
        T_variable,
        T_default,
    };
    // We start by being able to transform a string of LaTeX to a tree    
    class Node // this class contains the nodes of our trees, and substring containing the expression
    {
    public:
        enum Type
        {
            value,
            op,
            parent,
            func,
            string,
        };
    private:
        std::vector<Node*> children {};
        Node* parent{nullptr}; // needs to be a pointer, because the top node has no parent
        Token token{};
        Type type{};
        std::string substring{}; // The substring which will be parsed by the children
    public:
        Node(Token type):token{type}{};
        // overload << to print node and all children
        friend std::ostream& operator<<(std::ostream& out, Node);
        friend void printNode(const Node& node, int level);
        std::vector<Node*>& getChildren() {return children;}
        bool hasNephews() // checks if any of the siblings have children
        {
            if (!parent) return false; // Can't have any siblings if there aren't any parents
            std::vector<Node*> siblings {parent->getChildren()};
            for (Node* sibling : siblings)
            {
                if (sibling == this) continue;
                if (!sibling->getChildren().empty())
                {
                    return true;
                }
            }
            return false;

        }
        bool hasChildren()
        {
            return !children.empty();
        }

    };
/*
There will be a couple of different types of nodes:
    - Value node: a node holding a value
    - Operation node: a node holding an operation
    - Parent node: a node that is a parent to two values/parents and an operation, and gets
                    resolved to a value while traversing the tree
    - Function node: a node with only one sibling, a value node, that behaves as a function
                     e.g. a sin function, or a sqrt() function
    - String node: A temporary node which should all be transformed to meaningfull opeations during parsing
*/
/*
These nodes will be implemented as follows:
    - The string nodes will be used during parsing, and contain the following:
        1) A substring of the equation
        2) A type which it will be converted to during the next step of parsing; if 
            this node should be parsed further, it should be made a parent type
        3) A parent and children
    - A new tree with the same structure will be constructed from the string nodes, but with different types of nodes:
        All of these nodes inherit parent and children from the normal nodes, but only
            contain a value of their type: an operation, a function or a value
        The parent type node can't be 
*/
/*
To resolve elements of the tree from bottom to top, we need to implement a couple of functions:
 - A function to check if any siblings have children/check if one of the siblings is a parent node
 - A function to give a value to a parent node when resolving its children
*/
/*
To be able to convert LaTeX into a (ternairy) tree, we need the following:
    1) Run the bracket parser, because evaluation never happens across a bracket
       This parser make temporary children containing string_view 
    2) 
*/
/*
To be able to perform a calculation multiple times, we should be able to:
    - Pass arrays instead of numbers as node elements (easier option probably)
    - OR Change node elements easily based on an array of data
*/
/*
To be able to add new equations to resolve the parsing further we need a couple of things:
    1) start from the final equation
    2) parse the equation, still with string values
    3) when we're done, check if all leaves have values. If not, look for a new equation
    4) Do this until every leaf has a string that can be directly transformed into another node
*/
    // We need to define a recursive function to print the data
    void printNode(const Node& node, int level)
    {
        std::cout << "Data: " << node.token;
        static auto indentation{[](int level)->void{for (int i{};i<level;++i){std::cout<<'\t';}}};
        for (Node* child : node.children)
        {
            std::cout  << " Children: \n";
            indentation(level+1);
            printNode(*child,level + 1);
        }
    }
    std::ostream& operator<<(std::ostream& out, Node node)
    {
        printNode(node,0);
        return out << '\n';
    } // We can now display indented trees!

    Token LaTeXToToken(int& pos)
    {
        // Here, we will turn latex commands (starting with \\) into actual tokens and update the position of the interpreter
        // we thus need to make a string, fill it with letters until we encounter a space or bracket,
        // and then 
    }
    // now we need to be able to create nodes from strings
    // we will define a token for every simple math operation (+,-,/,*,^,sqrt())
    Token getToken(char expr, int& pos) // We may want to include an iterator to modify and return back
    {
        switch (expr)
        {
        case '*': return T_multiply;
        case '+': return T_plus;
        case '/': return T_divide;
        case '-': return T_min;
        case '\\': return LaTeXToToken(pos);
            // here, we want to first look
        default:
            // in the default case, we treat the character as a variable
        }
    }
    enum Jump
    {
        up,
        down,
        stay,
    };
    Jump isBrace(char t)
    {
        // This takes in a token t, and when a brace is encountered it will return a movement,
        // telling the parser to jump up or down a level in the tree
        switch (t)
        {
        case '{':
        case '(':
            return down;
        case '}':
        case ')':
            return up;
        default:
            return stay;
        }
    }
    // This braceresolver starts at level 0, creates a new node for every character, and when encountering a brace {
    // it will jump down a level, and when encountering a brace } it will go back up a level
    // This way, we get the correct layout to handle order of operations per level


    
}

//LaTeX syntax: upon encountering a backslash, every character is included until a space or some brace character

// The parser will check if a node doesn't have grandchildren, and then parse to a token
int main()
{
    using namespace LaTeXParser;
    Node node1 {T_default};
    Node node2 {T_plus};
    Node node3 {T_min};
    Node node4 {T_divide};

    std::cout << node1;

    return 0;
}
