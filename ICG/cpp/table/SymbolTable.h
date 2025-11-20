#pragma once
//#include<bits/stdc++.h>
using namespace std;
#include"ScopeTable.h"
extern ofstream parserLogFile;



///////////////////////////////////////////////////////////////////   SymbolTable


//int ScopeTable::count = 0; // needed for scopetabe id


class SymbolTable{
  static inline int count = 0;

private:
  int tableCount;
  ScopeTable* currentTable;
  
public:
  SymbolTable(int count){
    tableCount=count;
    currentTable = new ScopeTable(NULL,tableCount);
  }

  bool isGlobalScope(){
    return currentTable->getID() == "1";
  }
  
  void enterScope(){
    currentTable->increaseChildren();
    currentTable=new ScopeTable(currentTable,tableCount);
    //parserLogFile<<"Scope Table "<<currentTable->getID()<<" created"<<endl;
  }

  void exitScope(){
    if(currentTable->getParent()!=NULL){

        ScopeTable* parent = currentTable->getParent();
        currentTable->setParent(NULL);
        //parserLogFile<<"ScopeTable# "<<currentTable->getID()<< " removed"<<endl;
        delete currentTable;
        currentTable = parent;
    }

    return;  // first scope created by main so cannot delete

  }

  // bool insert(string name,string type,string idtype){
  //   SymbolInfo* symbol = new SymbolInfo(name, type);
  //   symbol->setIDType(idtype);
  //   bool flag = currentTable->insert(symbol);
  //   if(!flag){
  //     delete symbol;
  //   }
  //   return flag;

  // }

  bool insert(SymbolInfo* symbol){
    // SymbolInfo* symbol = new SymbolInfo(name, type);
    // symbol->setIDType(idtype);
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

  //bool lookUp(string s,bool fromMain=false){
    SymbolInfo* lookUp(string s,bool fromMain=false){  
    ScopeTable* scope=currentTable;
    while(scope!=NULL){   // while(scope)
         SymbolInfo* current = scope->lookUp(s,fromMain);
         if(current!=NULL){
            //return true;
            return current;
         }
         else{
            scope = scope->getParent();
         }
    } 

    if(fromMain){
      parserLogFile<< "'"<< s <<"' "<< "not found in any of the ScopeTables" <<endl;
    }

    return NULL;
    //return false;
  }

  void printCurrentScopeTable(){
    if(currentTable!=NULL){
      currentTable->print();
    }

  }

  void printAllScopeTable() {
    ScopeTable* temp = currentTable;

    while (temp != NULL) {
        temp->print();
        //parserLogFile << endl;  // only after a complete scope
        temp = temp->getParent();
    }

    parserLogFile<<endl;
}


  void deleteAllScopeTable(){
    while(currentTable!=NULL){
      ScopeTable* parent = currentTable->getParent();
      //parserLogFile<<"\tScopeTable# "<<currentTable->getID()<<" removed"<<endl;
      delete currentTable;
      currentTable = parent;
    }
  }



  ~SymbolTable(){
    delete currentTable;
  }
};


