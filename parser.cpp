#include "parser.h"
#include <string>
#include <vector>
#include <iostream>
#include <array>
#include <sstream>
#include <exception>

namespace LatexSyntax
{
    constexpr std::array<std::string,1> keywords {"test"};
}
namespace LaTeXParser
{
    enum class Token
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
    private:
        std::vector<Node> m_children {}; // the parent class is the owner of its children
        Node* m_parent{nullptr}; // needs to be a pointer, because the top node has no parent
    public:
        Node(){};
        virtual std::string getData() const
        {
            return "";
        }
        // overload << to print node and all children with indentation
        friend std::ostream& operator<<(std::ostream& out,const Node& node);
        friend void printNode(const Node& node, int level);
        const std::vector<Node>& getChildren() const {return m_children;}
        bool hasNephews() // checks if any of the siblings have children
        {
            if (!m_parent) return false; // Can't have any siblings if there aren't any parents
            const std::vector<Node>& siblings {m_parent->getChildren()};
            for (const Node& sibling : siblings)
            {
                if (&sibling == this) continue; // its own children aren't nephews
                if (!sibling.getChildren().empty())
                {
                    return true;
                }
            }
            return false;

        }
        bool hasChildren()
        {
            return !m_children.empty();
        }

        void addChild(Node&& node) // children must always have a parent, so they need to be passed as rvalue
        {
            m_children.push_back(node);
            node.m_parent = this;
        }

    };
    class ValNode : public Node
    {
    private:
        std::vector<double> m_values{}; // Correct size should be provided during construction
        // A function to add multiple elements will be provided with the .csv reader
    public:
        ValNode(int amt_val=1) 
        {
            m_values.reserve(amt_val);
        }
        std::string getData() const override;

        void addValue(double val)
        {
            m_values.push_back(val);
        }

    };
    class OpNode : public Node
    {
    public:
        enum Operation
        {
            plus,
            minus,
            multiply,
            divide,
            root,
            pow,
        };
    private:
        Operation op{};
    public: 
        OpNode() {};
        std::string getData() const override;
        
    };
    class PNode : public Node // parent node
    {
    // should not have any extra members, but should have a function to be replaced by a ValNode
    // when all of its children have resolved
    public:
        PNode(){};


    };
    class FNode : public Node // function node
    {
        // This mode may be expanded in the futute, when more functions are required
    };
    class SNode : public Node // string node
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
        std::string_view substring {};
    public:
        SNode(){}
        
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
        std::cout << "Data: " << node.getData();
        static auto indentation{[](int level)->void{for (int i{};i<level;++i){std::cout<<'\t';}}};
        for (const Node& child : node.m_children)
        {
            std::cout  << " Children: \n";
            indentation(level+1);
            printNode(child,level + 1);
        }
    }
    std::ostream& operator<<(std::ostream& out,const Node& node)
    {
        printNode(node,0);
        return out << '\n';
    } // We can now display indented trees!
    std::string ValNode::getData() const
    {
        std::stringstream ss{};
        ss << m_values[0];
        std::string data{};
        ss >> data;
        return data;
    }
    std::string OpNode::getData() const
    {
        switch (op)
        {
        case OpNode::plus: return "+";
        case OpNode::minus: return "-";
        case OpNode::multiply: return "*";
        case OpNode::divide: return "/";
        case OpNode::root: return "root";
        case OpNode::pow: return "^";
        }
        throw std::runtime_error("No valid operation");
    }

    // now we need to be able to create nodes from strings
    // we will define a token for every simple math operation (+,-,/,*,^,sqrt())
    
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

    return 0;
}
