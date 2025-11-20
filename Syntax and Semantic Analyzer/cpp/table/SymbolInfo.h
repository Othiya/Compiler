#include<bits/stdc++.h>
using namespace std;
//ofstream outfile("log.txt");

extern std::ofstream parserLogFile;


class SymbolInfo{
  private:
     string name;
     string type;
     SymbolInfo* nextSymbol;
     string IDtype;
     string ret;
     int argumentNo;
     vector<string> argList;
     string arrType;
  
  public:
    SymbolInfo(string Name,string Type,SymbolInfo* Next=NULL,string idtype=""){
      name=Name;
      type=Type;
      nextSymbol=Next;
      IDtype=idtype;
    }

    vector<string>  getArgList(){
        return argList;
    }
    void setArgList(vector<string> arg){
        argList=arg;
    }


    int getArgumentNo(){
        return argumentNo;
    }
    void setArgumentNo(int arg){
        argumentNo=arg;
    }

    string getArrType(){
        return arrType;
    }
    void setArrType(string type){
        arrType=type;
    }

    string getRet(){
        return ret;
    }
    void setRet(string type){
        ret=type;
    }

    string getIDType(){
        return IDtype;
    }
    void setIDType(string type){
        IDtype=type;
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