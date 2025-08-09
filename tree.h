#pragma once
#include <iostream>
#include <stdlib.h>
#include <string>
#include <map>

class Node{
    public:
    std::string op;
    int val;
    bool isint;
    bool isvar; //to check if it is a variable we need to look up in the symbol table
    Node* leftChild;
    Node* rightChild;


    Node(){ leftChild = rightChild = NULL; }
    Node(std::string operation, bool isVar){
        op = operation;
        this->isvar = isVar;
        isint = false;
        leftChild = rightChild = NULL;
    }
    Node(int value){val = value; isint = true; leftChild = rightChild = NULL;}
};

    Node* recursiveParseTree();
    int evaluationTree(Node*, std::map<std::string, int>);


class BinTree{
    private:
    Node* root;

    public:
    BinTree(){ root = NULL;}
    void genTree(){root = recursiveParseTree();}
    int evalTree(std::map<std::string, int> table){ return evaluationTree(root, table);}

};