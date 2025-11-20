//#include<bits/stdc++.h>
using namespace std;
#include"SymbolInfo.h"
//ofstream parserLogFile("output.txt");
///////////////////////////////////////////////////////////////////   ScopeTable  


class ScopeTable{
  
    private:
       //string id;
       static int count;
       string id;
       ScopeTable* parent;
       SymbolInfo** hashTable;
       unsigned int buckets; //long long?
       int children;
    
    public:
    
      ScopeTable(ScopeTable* scopeParent,int n){
        buckets=n;
        parent = scopeParent;
        children=0;
        //id = ++count;
        if(parent==NULL)
            id="1";
        else
            id=parent->getID() + "." + to_string(parent->getChildren());
    
        hashTable = new SymbolInfo*[buckets];
        for(int i=0;i<buckets;i++){
            hashTable[i] = NULL;
        }
        //parserLogFile<<"\tScopeTable# "<<id<<" created"<<endl;
    
      }
    
      int getChildren(){
        return children;
      }
    
      string getID(){
        return id;
      }
  
      // int getID(){
      //     return id;
      //   }
    
      ScopeTable* getParent(){
        return parent;
      }
    
       void setParent(ScopeTable* p){
        parent=p;
      }
    
    
      void increaseChildren(){
        children++;
      }
    
  
      // unsigned int SDBMHash ( string str , unsigned int num_buckets) {
      //    unsigned int hash = 0;
      //    unsigned int len = str . length () ;
        
      //    for ( unsigned int i = 0; i < len ; i ++)
      //    {
      //    hash = (( str [ i ]) + ( hash << 6) + ( hash << 16) - hash ) % num_buckets;
      //    }
  
      //    return hash;
        
      //  }

      unsigned int SDBMHash(const char *p,unsigned int num_buckets) {
        unsigned int hash = 0;
        auto *str = (unsigned char *) p;
        int c{};
        while ((c = *str++)) {
        hash = c + (hash << 6) + (hash << 16) - hash;
        }
        return hash % num_buckets;
        }
  
       void print() {

        parserLogFile << "ScopeTable # " << id << endl;
    
        for (int i = 0; i < buckets; i++) {
          SymbolInfo* current = hashTable[i];
            if(current != NULL){
              parserLogFile << i  << " --> ";
            
              while (current != NULL) {
                parserLogFile << "< " << current->getName() << " : " << current->getType() << " >";
                current = current->getNextSymbol();
              }
              parserLogFile << endl;

            }
            
        }
    }
    
    
      SymbolInfo* lookUp(string s,bool fromMain){
            int index = SDBMHash(s.c_str(),buckets);
            SymbolInfo* current = hashTable[index];
            if(current==NULL){
                return NULL;
            }
    
            int position=0;
            while (current!=NULL){
                   if(current->getName()==s){
                    if(fromMain){
                      //parserLogFile<<"< "<<s<<" : "<<current->getType()<<" > already exists in"<<" ScopeTable# "<<id<<" at position "<< index<< ", "<< position<<endl;
                      //parserLogFile<<endl;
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
        if(lookUp(name,true) != NULL){
            //parserLogFile<<"'"<<name<<"' already exists in the current ScopeTable"<<endl;
            return false; // already exists
        }
    
        int index = SDBMHash(name.c_str(),buckets);
        int position = 1;
        
    
        if(hashTable[index] == NULL){
            hashTable[index] = s;
            //parserLogFile<<"Inserted in"<<" ScopeTable# "<<id<<" at position "<< index+1<< ", "<<position<<endl;
            return true; 
        } else {
  
            SymbolInfo* current = hashTable[index];
            while(current->getNextSymbol() != NULL){
                current = current->getNextSymbol();
                position++;
            }
            current->setNextSymbol(s);
            //parserLogFile<<"Inserted in"<<" ScopeTable# "<<id<<" at position "<< index+1<< ", "<< position+1<<endl;
            return true;
        }
    
    }
    
    
    
    
      bool deleteSymbol(string s){
    
        SymbolInfo* entry = lookUp(s,false);
        if(entry == NULL){
          //parserLogFile<<"Not found in the current ScopeTable"<<endl;
           return false;// does not exist so no delete
        }
        else{
            int index = SDBMHash(s.c_str(),buckets);
            int position=1;
            SymbolInfo* current = hashTable[index];
            if(current==entry && current->getNextSymbol()==NULL){
                //parserLogFile<<"Deleted '"<< s <<"' from ScopeTable# "<<id<<" at position "<< index+1<< ", "<<position<<endl;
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
                //parserLogFile<<"Deleted '"<< s <<"' ScopeTable# "<<id<<" at position "<< index+1<< ", "<< position+1<<endl;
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