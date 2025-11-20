#include<bits/stdc++.h>
using namespace std;
//ofstream outfile("log.txt");

extern std::ofstream logout;


class SymbolInfo{
  private:
     string name;
     string type;
     SymbolInfo* nextSymbol;
  
  public:
    SymbolInfo(string Name,string Type,SymbolInfo* Next=NULL){
      name=Name;
      type=Type;
      nextSymbol=Next;
    }
    string getName(){
        return name;
    }
    string getType(){
        return type;
    }
    SymbolInfo* getNextSymbol(){
        return nextSymbol;
    }
    void setName(string Name){
        name=Name;
    }
    void setType(string Type){
        type=Type;
    }
    void setNextSymbol(SymbolInfo* next){
        nextSymbol=next;
    }

       
  
  };