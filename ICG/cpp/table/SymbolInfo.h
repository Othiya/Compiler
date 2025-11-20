#include<bits/stdc++.h>
using namespace std;
//ofstream outfile("log.txt");

extern std::ofstream parseLogFile;
//extern std::ofstream errorLogFile;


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
     int stackOffset;
     bool isGlobal;
     int arraySize;
  
  public:
    SymbolInfo(string Name,string Type,SymbolInfo* Next=NULL,string idtype=""){
      name=Name;
      type=Type;
      nextSymbol=Next;
      IDtype=idtype;
      isGlobal=false; // for local variable default
      stackOffset=0; // for global variable default
      arraySize=0;  //not for normal variable
    }

    vector<string>  getArgList(){
        return argList;
    }
    void setArgList(vector<string> arg){
        argList=arg;
    }

    int getArraySize(){
        return arraySize;
    }
    void setArraySize(int arg){
        arraySize=arg;
    }

    int getStackOffset(){
        return stackOffset;
    }
    void setStackOffset(int arg){
        stackOffset=arg;
    }

    int getGlobal(){
        return isGlobal;
    }
    void setGlobal(int arg){
        isGlobal=arg;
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


class Label{

    int count=0;
    string label;

public:
    Label(){
        count++;
        label="L"+to_string(count);

    }

    string getName(){
        return label;
    }
  };