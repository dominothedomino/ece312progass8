#include "tree.h"
#include "Parse.h"
#include <stdlib.h>
#include <string>
#include <map>

using namespace std;

Node* recursiveParseTree(){
    read_next_token(); //can do this without worry because the tree has a limited behavior set

    if(next_token_type == NUMBER){
        return new Node(token_number_value);
    }
    else if(next_token_type == NAME){
        return new Node(next_token(), true);  //going to put in next token as variable
    }
    else if(next_token_type == SYMBOL){
        string operation = next_token();

        Node* curNode = new Node(operation, false);
        if(operation == "!" || operation == "~"){
            curNode->leftChild = recursiveParseTree();
            return curNode;
        }
        else{
            curNode->leftChild = recursiveParseTree();
            curNode->rightChild = recursiveParseTree();
            return curNode;
        }

    }
    else{
        cout << "Error has occurred, following was entered incorrectly: " << next_token << endl;
        return NULL;
    }
}

int evaluationTree(Node* root, map<string, int> symTable){
    if(root->isint){
        return root->val;
    }
    else if(root->isvar){
        //look up for var in symbol table and return that
        if(symTable.find(root->op) != symTable.end()){
            return symTable[root->op];
        }
        else{
            cout << "variable " << root->op << " not declared";
            return 0;
        }
    }
    //need to test every symbol
    int leftChile = evaluationTree(root->leftChild, symTable);
    int rightChile;
    if(root->rightChild != NULL){
        rightChile = evaluationTree(root->rightChild, symTable);
    }
    if(root->op == "+") return (leftChile + rightChile);
    else if(root->op == "-") return (leftChile - rightChile);
    else if(root->op == "*") return (leftChile * rightChile);
    else if(root->op == "/") return (leftChile / rightChile);
    else if(root->op == "%") return (leftChile % rightChile);
    else if(root->op == "&") return (leftChile & rightChile);
    else if(root->op == "|") return (leftChile | rightChile);
    else if(root->op == "||"){
        if(leftChile || rightChile) return 1;
        else return 0;
    }
    else if(root->op == "&&"){
        if(leftChile && rightChile) return 1;
        else return 0;
    }
    else if(root->op == "!"){
        if(leftChile) return 0;
        else return 1;
    }
    else if(root->op == "~") return (-leftChile);
    else if(root->op == "<"){
        if(leftChile < rightChile) return 1;
        else return 0;
    }
    else if(root->op == ">"){
        if(leftChile > rightChile) return 1;
        else return 0;
    }
    else if(root->op == "<="){
        if(leftChile <= rightChile) return 1;
        else return 0;
    }
    else if(root->op == ">="){
        if(leftChile >= rightChile) return 1;
        else return 0;
    }
    else if(root->op == "=="){
        if(leftChile == rightChile) return 1;
        else return 0;
    }
    else if(root->op == "!="){
        if(leftChile != rightChile) return 1;
        else return 0;
    }
    else{
        //debug, shouldn't realistically ever get here
        cout << "Invalid operator: " << root->op << endl;
        return 0;
    }
}
