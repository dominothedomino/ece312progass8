#include "Parse.h"
#include "tree.h"
#include <iostream>
#include <stdlib.h>
#include <map>


using namespace std;

bool checkForType(){
    string temp = peek_next_token();
    if(temp == "text" || temp == "output" || temp == "var" || temp == "set" || next_token_type == SYMBOL){
        if(temp[0] == ' ' || temp[0] == '\t' || temp[0] == '\n') return false;
        else return true;
    }else return false;
}

void textFunc(){
    string temp;
    while(!checkForType() && next_token_type != END){
        read_next_token();
        temp = next_token();
        cout << next_token() << endl;
    }
}

void outputFunc(map<string, int>& symbolTable){
    //purely parsing the statements
    BinTree temp;
    temp.genTree();
    int result = temp.evalTree(symbolTable);
    cout << result << endl;
    return;
}

void varFunc(map<string, int>& symbolTable){
    read_next_token();
    string tempVar = next_token();
    int tempRes;
    BinTree tempTree;
    tempTree.genTree();
    tempRes = tempTree.evalTree(symbolTable);
    if(symbolTable.find(tempVar) != symbolTable.end()){
        cout << "variable " << tempVar << " incorrectly re-initialized" << endl;
        symbolTable.at(tempVar) = tempRes;
    }
    else{
        symbolTable.insert({tempVar, tempRes});
    }
}

void setFunc(map<string, int>& symbolTable){
    read_next_token();
    string tempVar = next_token();
    BinTree tempTree;
    tempTree.genTree();
    int tempRes = tempTree.evalTree(symbolTable);
    if(symbolTable.find(tempVar) == symbolTable.end()){
        cout << "variable " << tempVar << " not declared" << endl;
        symbolTable.insert({tempVar, tempRes});
    }
    else{
        symbolTable.at(tempVar) = tempRes;
    }
}



void pa8(){
    map<string, int> symbolTable;
    string curName;
    read_next_token();
    TokenType curType = next_token_type;
    while(curType != END){
        if(curType == SYMBOL){
            skip_line();
        }
        else{
            //has to be name
            curName = next_token();
            if(curName == "text"){
                textFunc();
            }
            else if(curName == "output"){
                outputFunc(symbolTable);
            }
            else if(curName == "set"){
                setFunc(symbolTable);
            }
            else if(curName == "var"){
                varFunc(symbolTable);
            }
            else{
                cout << "Invalid access word: " << curName << endl;
            }
        }
        read_next_token();
        curType = next_token_type;
    }
}


int main(){
 set_input("test_grader.blip");
 pa8();
 return 0;
}