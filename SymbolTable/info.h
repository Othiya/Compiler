#include<bits/stdc++.h>
using namespace std;
ofstream outfile("out.txt");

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
  
  
////////////////////////////////////////////////////////////////////   ScopeTable  


class ScopeTable{
  
  private:
     //string id;
     static int count;
     int id;
     ScopeTable* parent;
     SymbolInfo** hashTable;
     unsigned int buckets; //long long?
     int children;
     double collision;
     unsigned int (*hashFunction)(string, unsigned int);
  
  public:
  
    ScopeTable(ScopeTable* scopeParent,int n,unsigned int (*hf)(string, unsigned int)){
      hashFunction = hf;
      buckets=n;
      parent = scopeParent;
      children=0;
      id = ++count;
  
      hashTable = new SymbolInfo*[buckets];
      for(int i=0;i<buckets;i++){
          hashTable[i] = NULL;
      }
      //outfile<<"\tScopeTable# "<<id<<" created"<<endl;
      collision=0;
  
    }

    double getCollision(){
      return collision;
    }

    int getBucket(){
      return buckets;
    }

    double getCollisionRatio(){
      
        return collision/buckets;
    }
  
    int getChildren(){
      return children;
    }
  
    // string getID(){
    //   return id;
    // }

    int getID(){
        return id;
      }
  
    ScopeTable* getParent(){
      return parent;
    }
  
     void setParent(ScopeTable* p){
      parent=p;
    }
  
  
    void increaseChildren(){
      children++;
    }
  

    unsigned int SDBMHash ( string str , unsigned int num_buckets) {
       unsigned int hash = 0;
       unsigned int len = str . length () ;
      
       for ( unsigned int i = 0; i < len ; i ++)
       {
       hash = (( str [ i ]) + ( hash << 6) + ( hash << 16) - hash ) % num_buckets;
       }

       return hash;
      
     }


     void print(int indentLevel = 0) {
      string indent(indentLevel, '\t');  // 1 tab per level
      //outfile << indent << "\tScopeTable# " << id << endl;
  
      for (int i = 0; i < buckets; i++) {
          //outfile << indent <<"\t"<< i + 1 << "--> ";
          SymbolInfo* current = hashTable[i];
          while (current != NULL) {
              //outfile << "<" << current->getName() << "," << current->getType() << "> ";
              current = current->getNextSymbol();
          }
          //outfile << endl;
      }
  }
  
  
    SymbolInfo* lookUp(string s,bool fromMain){
          int index = hashFunction(s, buckets);
          SymbolInfo* current = hashTable[index];
          if(current==NULL){
              return NULL;
          }
  
          int position=0;
          while (current!=NULL){
                 if(current->getName()==s){
                  if(fromMain){
                    //outfile<<"'"<<s<<"'"<<" found in"<<" ScopeTable# "<<id<<" at position "<< index+1<< ", "<< position+1<<endl;
                  }
                  
                  return current;
                 }
  
                 current=current->getNextSymbol();
                 position++;
          }
          
          return NULL;    
         
      }
  
  
    bool insert(SymbolInfo* s){
      string name = s->getName();
      if(lookUp(name,false) != NULL){
          //outfile<<"'"<<name<<"' already exists in the current ScopeTable"<<endl;
          return false; // already exists
      }
  
      int index = SDBMHash(name,buckets);
      int position = 1;
      
  
      if(hashTable[index] == NULL){
          hashTable[index] = s;
          //outfile<<"Inserted in"<<" ScopeTable# "<<id<<" at position "<< index+1<< ", "<<position<<endl;
          return true; 
      } else {
          
          collision++;
          SymbolInfo* current = hashTable[index];
          while(current->getNextSymbol() != NULL){
              current = current->getNextSymbol();
              position++;
          }
          current->setNextSymbol(s);
          //outfile<<"Inserted in"<<" ScopeTable# "<<id<<" at position "<< index+1<< ", "<< position+1<<endl;
          return true;
      }
  
  }
  
  
  
  
    bool deleteSymbol(string s){
  
      SymbolInfo* entry = lookUp(s,false);
      if(entry == NULL){
        //outfile<<"Not found in the current ScopeTable"<<endl;
         return false;// does not exist so no delete
      }
      else{
          int index = hashFunction(s, buckets);
          int position=1;
          SymbolInfo* current = hashTable[index];
          if(current==entry && current->getNextSymbol()==NULL){
              //outfile<<"Deleted '"<< s <<"' from ScopeTable# "<<id<<" at position "<< index+1<< ", "<<position<<endl;
              delete current;
              hashTable[index] = NULL;
              return true;
          }
          else{
              SymbolInfo* parent;
              while(current!=entry && current->getNextSymbol()!=NULL){
                   parent=current;
                   current=current->getNextSymbol();
                   position+=1;
              }
              hashTable[index]=current->getNextSymbol();
              //outfile<<"Deleted '"<< s <<"' ScopeTable# "<<id<<" at position "<< index+1<< ", "<< position+1<<endl;
              delete current;
              return true;
          }
      }
  
  }
  
    ~ScopeTable(){
      for(int i = 0; i < buckets; i++){
          SymbolInfo* curr = hashTable[i];
          while(curr != nullptr){
              SymbolInfo* temp = curr;
              curr = curr->getNextSymbol();
              delete temp;
          }
      }
      delete[] hashTable;
  }
   
  
  };







///////////////////////////////////////////////////////////////////   SymbolTable


int ScopeTable::count = 0; // needed for scopetabe id


class SymbolTable{

private:
  int tableCount;
  ScopeTable* currentTable;
  unsigned int (*hashFunction)(string, unsigned int);
  
public:
  SymbolTable(int count,unsigned int (*hf)(string, unsigned int)){
    hashFunction = hf;
    tableCount=count;
    currentTable = new ScopeTable(NULL,tableCount,hashFunction);
  }
  
  void enterScope(){
    currentTable->increaseChildren();
    currentTable=new ScopeTable(currentTable,tableCount,hashFunction);
    ////outfile<<"Scope Table "<<currentTable->getID()<<" created"<<endl;
  }

  void exitScope(){
    if(currentTable->getParent()!=NULL){

        ScopeTable* parent = currentTable->getParent();
        currentTable->setParent(NULL);
        //outfile<<"ScopeTable# "<<currentTable->getID()<< " removed"<<endl;
        delete currentTable;
        currentTable = parent;
    }

    return;  // first scope created by main so cannot delete

  }

  bool insert(string name,string type){
    SymbolInfo* symbol = new SymbolInfo(name, type);
    bool flag = currentTable->insert(symbol);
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
      //outfile<< "'"<< s <<"' "<< "not found in any of the ScopeTables" <<endl;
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
        ////outfile << endl;  // only after a complete scope
        temp = temp->getParent();
        indentLevel += 1;
    }
}

double getMeanCollisionRatio() {
    double totalRatio = 0.0;
    int count = 0;
    ScopeTable* current = currentTable;

   
    while (current != nullptr) {
        totalRatio += current->getCollisionRatio();  
        count++;
        outfile<<endl;
        outfile << "ScopeTable ID: " << current->getID() << endl;
        outfile << "Collisions: " << current->getCollision() << endl;
        outfile << "Buckets: " << current->getBucket() << endl;
        outfile << "Collision Ratio: " << current->getCollisionRatio() << endl;


        current = current->getParent();
    }


    if (count == 0) return 0.0;

    return totalRatio / count;
}



  void deleteAllScopeTable(){
    while(currentTable!=NULL){
      ScopeTable* parent = currentTable->getParent();
      //outfile<<"\tScopeTable# "<<currentTable->getID()<<" removed"<<endl;
      delete currentTable;
      currentTable = parent;
    }
  }



  ~SymbolTable(){
    delete currentTable;
  }
};



