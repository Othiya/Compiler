#include<bits/stdc++.h>
using namespace std;
#include"ScopeTable.h"
//ofstream outfile("output.txt");


///////////////////////////////////////////////////////////////////   SymbolTable


int ScopeTable::count = 0; // needed for scopetabe id


class SymbolTable{

private:
  int tableCount;
  ScopeTable* currentTable;
  
public:
  SymbolTable(int count){
    tableCount=count;
    currentTable = new ScopeTable(NULL,tableCount);
  }
  
  void enterScope(){
    currentTable->increaseChildren();
    currentTable=new ScopeTable(currentTable,tableCount);
    //outfile<<"Scope Table "<<currentTable->getID()<<" created"<<endl;
  }

  void exitScope(){
    if(currentTable->getParent()!=NULL){

        ScopeTable* parent = currentTable->getParent();
        currentTable->setParent(NULL);
        outfile<<"ScopeTable# "<<currentTable->getID()<< " removed"<<endl;
        delete currentTable;
        currentTable = parent;
    }

    return;  // first scope created by main so cannot delete

  }

  bool insert(string name,string type){
    SymbolInfo* symbol = new SymbolInfo(name, type);
    bool flag = currentTable->insert(symbol);
    if(!flag){
      delete symbol;
    }
    return flag;

  }

  bool remove(string name){
    bool flag = currentTable->deleteSymbol(name);
    return flag;

  }

  bool lookUp(string s,bool fromMain){
    ScopeTable* scope=currentTable;
    while(scope!=NULL){   // while(scope)
         SymbolInfo* current = scope->lookUp(s,fromMain);
         if(current!=NULL){
            return true;
         }
         else{
            scope = scope->getParent();
         }
    } 

    if(fromMain){
      outfile<< "'"<< s <<"' "<< "not found in any of the ScopeTables" <<endl;
    }
    return false;
  }

  void printCurrentScopeTable(){
    if(currentTable!=NULL){
      currentTable->print();
    }

  }

  void printAllScopeTable() {
    ScopeTable* temp = currentTable;
    int indentLevel = 0;

    while (temp != NULL) {
        temp->print(indentLevel);
        //outfile << endl;  // only after a complete scope
        temp = temp->getParent();
        indentLevel += 1;
    }
}


  void deleteAllScopeTable(){
    while(currentTable!=NULL){
      ScopeTable* parent = currentTable->getParent();
      outfile<<"\tScopeTable# "<<currentTable->getID()<<" removed"<<endl;
      delete currentTable;
      currentTable = parent;
    }
  }



  ~SymbolTable(){
    delete currentTable;
  }
};


