parser grammar C2105095Parser;

options {
    tokenVocab = C2105095Lexer;
}

@parser::header {
    #include <iostream>
    #include <fstream>
    #include <string>
    #include <cctype>
    #include <cstdlib>
    #include <unordered_map>
    #include <stack>
    #include "C2105095Lexer.h"
    #include "table/SymbolTable.h"

    extern std::ofstream parserLogFile;
    extern std::ofstream errorFile;

    extern int syntaxErrorCount;
}

@parser::members {
    std::vector<string> pending;
    std::vector<pair<string,string>> pendingWithType;
    unordered_map<string,string> arraySize;
    unordered_map<string,int> stackOffsetFunction;

    std::vector<string> trueLabels;
    std::vector<string> falseLabels;
    std::vector<string> exitLabels;
    std::vector<string> loopLabels;
    std::vector<string> conditionsLabels;
    std::vector<string> returnLabels;

    int entry=0;
    int count=0;

    unordered_map<string,string> op_to_assembly {
    {">", "JG"},
    {"<", "JL"},
    {">=", "JGE"},
    {"<=", "JLE"},
    {"==", "JE"},
    {"!=", "JNE"}
};

    int labelCounter=0;
    int offset=0;
    int offsetForFunction=-2;
    std::stack<string> stk;


    std::map<string, string> variableTypes;
    
    SymbolTable* symbolTable = nullptr;
    
    void initializeSymbolTable() {
        try {
                symbolTable = new SymbolTable(7);
            } catch (const std::exception& e) {
                writeIntoparserLogFile("Error initializing symbol table: " + std::string(e.what()));
            }
    }


    void insertInSymbolTable(int lineNo) {
            //std::reverse(pendingWithType.begin(), pendingWithType.end());

            std::unordered_set<std::string> seen_symbols;
    
            while (!pendingWithType.empty()) {
                auto entry = pendingWithType.back();
                const string& symbol = entry.first;
                const string& type = entry.second;
                
                //duplicate in current batch
                if (seen_symbols.find(symbol) != seen_symbols.end()) {
                    pendingWithType.pop_back();
                    continue;
                }
                
                
                SymbolInfo* sym = new SymbolInfo(symbol,"ID");
                sym->setIDType(type);

                //parameter list handling iCG
                offsetForFunction -=2 ; 
                sym->setStackOffset(offsetForFunction);




                // Check for duplicate in symbol table
                if (!symbolTable->insert(sym)) {
                    //nothing
                    syntaxErrorCount++;
                } else {
                    
                    seen_symbols.insert(symbol);
                }
                
                pendingWithType.pop_back();
            }


            offsetForFunction = -2; // for another function re initializing
        }

    void insertInSymbolTable2(int lineNo,string t) {
        std::reverse(pendingWithType.begin(), pendingWithType.end());
        while (!pendingWithType.empty()) {
            pair<string,string> entry = pendingWithType.back();
            const string& symbol = entry.first;
            string type = entry.second;

            SymbolInfo* sym = new SymbolInfo(symbol,"ID");

            if(type == ""){
                type=t;
            }else if(type == "array"){
                sym->setArrType(t);
            }
            
            sym->setIDType(type);

            

            if(symbolTable->isGlobalScope()){
                if(type == "array"){
                    assemblyFile(symbol+" DW "+arraySize[symbol]+" DUP (0000H)");
                    //arraySize.erase(symbol);
                }else{
                    assemblyFile(symbol+" DW 1 DUP (0000H)");
                }
                sym->setGlobal(true);
                
            }else{

                if(type == "array"){
                    offset+=std::stoi(arraySize[symbol])*2;
                    //arraySize.erase(symbol);
                }else{
                    offset+=2;
                }
                
                
                sym->setStackOffset(offset);
                //writeIntoparserLogFile("LOCAL"+symbol);
            }
            
            if (!symbolTable->insert(sym)) {
                //error
            }
            pendingWithType.pop_back();
        }

    }

    void printPendingList() {
        for (const auto& p : pendingWithType) {
            writeIntoparserLogFile(p.first+" "+p.second);
        }
    }

    
    
    void checkTypeMatch(const string& varType, const string& exprType, int lineNo) {

        if(varType==" " || exprType==" "){
            return;
        }
                
        if (!(varType=="float" && exprType=="int") && (varType != "array") && (varType != exprType)) {
            
                assemblyFile("Error at line " + std::to_string(lineNo) + ": Type Mismatch"+"\n");
                writeIntoparserLogFile("Error at line " + std::to_string(lineNo) + ": Type Mismatch"+"\n");
                syntaxErrorCount++;       
            
        }
    }

    void checkTypeMatchForArray(const string& varType, const string& exprType, int lineNo,string arrayType) {

        if(varType==" " || exprType==" "){
            return;
        }
                
        if (exprType != arrayType) {
                assemblyFile("Error at line " + std::to_string(lineNo) + ": Type Mismatch"+"\n");
                writeIntoparserLogFile("Error at line " + std::to_string(lineNo) + ": Type Mismatch"+"\n");
                syntaxErrorCount++;       
            
        }
    }
    


    bool isInteger(const std::string& s) {
        if (s.empty()) return false;
        
        int i = 0;
        if (s[i] == '+' || s[i] == '-') {
            i++;
            if (i == s.length()) return false;
        }
        
        for (; i < s.length(); i++) {
            if (!isdigit(s[i])) {
                return false;
            }
        }
        return true;
    }

    bool containsIncrementOrDecrement(string input) {
        return input.find("++") != std::string::npos || input.find("--") != std::string::npos;
    }

    bool containsBrackets(const std::string& s) {
        return s.find('[') != std::string::npos || s.find(']') != std::string::npos;
    }

    string getArrayName(const string& buffer) {
    
            size_t start = 0;
            while (start < buffer.length() && isspace(buffer[start])) {
                ++start;
            }
            size_t bracketPos = buffer.find('[', start);
            if (bracketPos != string::npos) {
                return buffer.substr(start, bracketPos - start);
            }
            return buffer.substr(start);
    }

    int getArraySize(const std::string& s) {
        size_t start = s.find('[');
        size_t end = s.find(']', start);

        if (start != std::string::npos && end != std::string::npos && end > start + 1) {
            std::string numberStr = s.substr(start + 1, end - start - 1);
            size_t i = 0;
            while (i < numberStr.size() && isspace(numberStr[i])) ++i;
            size_t j = numberStr.size();
            while (j > 0 && isspace(numberStr[j - 1])) --j;

            numberStr = numberStr.substr(i, j - i);

            return std::stoi(numberStr);
        }
        return -1;
    }

    vector<string> splitString(const string &str, char delimiter) {
        vector<string> result;
        size_t start = 0;
        size_t end = str.find(delimiter);
        
        while (end != string::npos) {
            result.push_back(str.substr(start, end - start));
            start = end + 1;
            end = str.find(delimiter, start);
        }
        
        result.push_back(str.substr(start));
        
        return result;
    }

    std::string stripNewlines(const std::string &input) {
        if (!input.empty() && input.back() == '\n') {
            return input.substr(0, input.size() - 1);
        }
        return input;
    }




   
    void writeIntoparserLogFile(const std::string message) {
        if (!parserLogFile) {
            std::cout << "Error opening parserLogFile.txt" << std::endl;
            return;
        }

        parserLogFile << message << std::endl;
        parserLogFile.flush();
    }

    void assemblyFile(const std::string message) {
        if (!errorFile) {
            std::cout << "Error opening errorFile.txt" << std::endl;
            return;
        }
        errorFile << message << std::endl;
        errorFile.flush();
    }
}


    
start : { initializeSymbolTable();
            assemblyFile(".MODEL SMALL\n.STACK 1000H\n");
            assemblyFile(".DATA\nCR EQU 0DH\nLF EQU 0AH\nnumber DB \"00000$\"");
         } 
    program
    {
        int lineNo=$program.ctx->stop->getLine();
        writeIntoparserLogFile("Line " + std::to_string(lineNo) + ": start : program\n");
        symbolTable->printAllScopeTable();
        writeIntoparserLogFile("Total number of lines: " + std::to_string(lineNo));
        writeIntoparserLogFile("Total number of errors: " + std::to_string(syntaxErrorCount));
    }
    ; 
   

program returns [std::string format]
    : p=program u=unit {
            $format=$p.format+$u.format;	
            std::string name = $p.format+$u.format;
            int lineNo = $u.ctx->stop->getLine();
            writeIntoparserLogFile("Line " + std::to_string(lineNo) + ": program : program unit\n");
            writeIntoparserLogFile(name);
		}
	| u=unit {	
            $format=$u.format;
            std::string name = $u.format;
            int lineNo = $u.ctx->stop->getLine();
            writeIntoparserLogFile("Line " + std::to_string(lineNo) + ": program : unit\n");
            writeIntoparserLogFile(name);
		}
	;
	
unit returns [std::string format]
    : v=var_declaration {
            $format=$v.format;	
            std::string name = $v.format;
            int lineNo = $v.start->getLine();
            writeIntoparserLogFile("Line " + std::to_string(lineNo) + ": unit : var_declaration\n");
            writeIntoparserLogFile(name);
		}
     | f=func_declaration {	
            $format=$f.format;
            std::string name = $f.format;
            int lineNo = $f.start->getLine();
            writeIntoparserLogFile("Line " + std::to_string(lineNo) + ": unit : func_declaration\n");
            writeIntoparserLogFile(name);
		}
     | fd=func_definition {	
            $format=$fd.format;
            std::string name = $fd.format;
            int lineNo = $fd.ctx->stop->getLine();
            writeIntoparserLogFile("Line " + std::to_string(lineNo) + ": unit : func_definition\n");
            writeIntoparserLogFile(name);
		}
     ;
     
func_declaration returns [std::string format]
        : t=type_specifier ID LPAREN p=parameter_list RPAREN SEMICOLON{

            vector<string> list = splitString($p.format,',');
            

            SymbolInfo* sym = new SymbolInfo($ID.text,"ID");
            sym->setIDType("function");
            sym->setRet($t.text);
            //sym->setArgumentNo(list.size());
            sym->setArgumentNo($p.argumentNo);
            sym->setArgList(list);
            symbolTable->insert(sym);
            

            $format=$t.text+" "+$ID.text+$LPAREN.text+$p.format+$RPAREN.text+$SEMICOLON.text+"\n";
            std::string name = $format;
            int lineNo = $t.start->getLine();
            writeIntoparserLogFile("Line " + std::to_string(lineNo) + ": func_declaration : type_specifier ID LPAREN parameter_list RPAREN SEMICOLON\n");
            writeIntoparserLogFile(name);

            while(!pendingWithType.empty()){
                pendingWithType.pop_back();
            }

        }
		| t=type_specifier ID{
            SymbolInfo* sym = new SymbolInfo($ID.text,"ID");
            sym->setIDType("function");
            sym->setRet($t.text);
            symbolTable->insert(sym);
            
            
            } 
        
            LPAREN RPAREN SEMICOLON {
            $format=$t.text+" "+$ID.text+$LPAREN.text+$RPAREN.text+$SEMICOLON.text+"\n";
            std::string name = $format;
            int lineNo = $t.start->getLine();
            writeIntoparserLogFile("Line " + std::to_string(lineNo) + ": func_declaration : type_specifier ID LPAREN RPAREN SEMICOLON\n");
            writeIntoparserLogFile(name);

        }
		;
		 
func_definition returns [std::string format]
        : t=type_specifier ID{
            if(entry==0){
                assemblyFile("\n.CODE");
                entry=1;
               }
               

               //stack = 0, did not do
               if($ID.text == "main"){
                  assemblyFile("\n"+$ID.text+" PROC");
                  assemblyFile("MOV AX,@DATA\nMOV DS,AX");
               }else{
                assemblyFile("\n"+$ID.text+" PROC");
               }

               assemblyFile("PUSH BP\nMOV BP,SP");
               
            } 
          LPAREN p=parameter_list{
            std::string ty = $t.text;
            int line = $LPAREN->getLine();

            SymbolInfo* sy = symbolTable->lookUp($ID.text);
            
            if(sy!=NULL){
               // error
            }else{
                vector<string> list = splitString($p.format,',');
                SymbolInfo* sym = new SymbolInfo($ID.text,"ID");
                sym->setIDType("function");
                sym->setRet($t.text);
                //sym->setArgumentNo($p.argumentNo);
                sym->setArgumentNo(list.size());
                sym->setArgList(list);
                symbolTable->insert(sym);
            }


          } 
          RPAREN c=compound_statement {


            stackOffsetFunction[$ID.text]=offset;

            if($ID.text != "main"){
                //labelCounter++;
                //assemblyFile("\nL"+to_string(labelCounter)+":\n");

                assemblyFile("\n"+returnLabels.back()+":\n");
                returnLabels.pop_back();

                SymbolInfo* sy = symbolTable->lookUp($ID.text);
            
                if(sy!=NULL){
                    int args=sy->getArgumentNo();

                    assemblyFile("ADD SP,"+to_string(stackOffsetFunction[$ID.text]));
                    offset=0;

                    string label1="L_POP_LOOP"+to_string(count++);
                    string label2="DONE_POPPING"+to_string(count++);

                    assemblyFile("MOV SI, SP\n"+label1+":\nCMP SP, BP\nJE "+label2+"\nPOP BX\nJMP "+label1+"\n"+label2+":\n");

                    if(args != 0){
                        
                        assemblyFile("POP BP\nRET "+to_string(args*2)+"\n"+$ID.text+" ENDP");
                        
                        
                    }else{
                        assemblyFile("POP BP\nRET");
                        
                    }
                }
               
                

            }

            


            $format=$t.text+" "+$ID.text+$LPAREN.text+$p.format+$RPAREN.text+$c.format;
            std::string name = $format;
            int lineNo = $c.ctx->stop->getLine();
            

            if($c.isReturn && $t.text == "void"){
                assemblyFile("Error at line " + std::to_string(lineNo) + ": Cannot return value from function "+$ID.text+" with void return type \n");
                writeIntoparserLogFile("Error at line " + std::to_string(lineNo) + ": Cannot return value from function "+$ID.text+" with void return type \n");
                syntaxErrorCount++;

            }

            writeIntoparserLogFile("Line " + std::to_string(lineNo) + ": func_definition : type_specifier ID LPAREN parameter_list RPAREN compound_statement\n");
            writeIntoparserLogFile(name);

            

        }
		| t=type_specifier ID{
                if(entry==0){
                assemblyFile("\n.CODE");
                entry=1;
               }

                if($ID.text == "main"){
                  assemblyFile("\n"+$ID.text+" PROC");
                  assemblyFile("MOV AX,@DATA\nMOV DS,AX");
               }else{
                assemblyFile("\n"+$ID.text+" PROC");
               }

               assemblyFile("PUSH BP\nMOV BP,SP");
               

              SymbolInfo* sym = new SymbolInfo($ID.text,"ID");
              sym->setIDType("function");
              sym->setRet($t.text);
              symbolTable->insert(sym);
              
            }  
          LPAREN RPAREN c=compound_statement {

            if($ID.text != "main"){
                labelCounter++;
                assemblyFile("\nL"+to_string(labelCounter)+":\n");
                assemblyFile("POP BP\nRET");
                

            }


            $format=$t.text+" "+$ID.text+$LPAREN.text+$RPAREN.text+$c.format;
            std::string name = $format;
            int lineNo = $c.ctx->stop->getLine();
            writeIntoparserLogFile("Line " + std::to_string(lineNo) + ": func_definition : type_specifier ID LPAREN RPAREN compound_statement\n");
            writeIntoparserLogFile(name);

            

        }
 		;				


parameter_list  returns [std::string format,int argumentNo]
        : 
        p=parameter_list op=COMMA t=type_specifier i=ID {
            $argumentNo=$p.argumentNo+1;
            $format=$p.format+$op.text+$t.text+" "+$i.text;
			std::string name = $p.format+$op.text+$t.text+" "+$i.text;
            int lineNo = $p.start->getLine();
            

            bool seen = false;
            for (const auto& p : pendingWithType) {
                if (p.first == $i.text) {
                    seen = true;
                    break;
                }
            }
            if(seen){
                assemblyFile("Error at line " + std::to_string(lineNo) + ": Multiple declaration of " + $i.text + " in parameter"+"\n");
                writeIntoparserLogFile("Error at line " + std::to_string(lineNo) + ": Multiple declaration of " + $i.text + " in parameter"+"\n");
                syntaxErrorCount++;

            }else{
                pendingWithType.push_back(make_pair($i.text, $t.text));
                pending.push_back($i.text);
        
            } 

            writeIntoparserLogFile("Line " + std::to_string(lineNo) + ": parameter_list : parameter_list COMMA type_specifier ID\n");
            writeIntoparserLogFile(name+"\n");



		}

		| p=parameter_list op=COMMA t=type_specifier {
            //$argumentNo=$p.argumentNo+0;
            $format=$p.format+$op.text+$t.text;
			std::string name = $p.format+$op.text+$t.text;
            int lineNo = $p.start->getLine();
            writeIntoparserLogFile("Line " + std::to_string(lineNo) + ": parameter_list : parameter_list COMMA type_specifier\n");
            writeIntoparserLogFile(name+"\n");

		}
 		| t=type_specifier i=ID {
            $argumentNo=1;
            $format=$t.text+" "+$i.text;
			std::string name = $t.text+" "+$i.text;
            int lineNo = $t.start->getLine();
            writeIntoparserLogFile("Line " + std::to_string(lineNo) + ": parameter_list : type_specifier ID\n");
            writeIntoparserLogFile(name+"\n");

            bool seen = false;
            for (const auto& p : pendingWithType) {
                if (p.first == $i.text) {
                    seen = true;
                    break;
                }
            }


            if(seen){
                assemblyFile("Error at line " + std::to_string(lineNo) + ": Multiple declaration of " + $i.text + " in parameter"+"\n");
                writeIntoparserLogFile("Error at line " + std::to_string(lineNo) + ": Multiple declaration of " + $i.text + " in parameter"+"\n");
                syntaxErrorCount++;

            }else{
                pendingWithType.push_back(make_pair($i.text, $t.text));
                pending.push_back($i.text);
            
            } 

            

            
		}
        | t=type_specifier {
            $format=$t.text;	
            std::string name = $t.text;
            int lineNo = $t.start->getLine();
            writeIntoparserLogFile("Line " + std::to_string(lineNo) + ": parameter_list : type_specifier\n");
            writeIntoparserLogFile(name+"\n");
		}
		
        
 		;

 		
compound_statement returns [std::string format,bool isReturn]
          
            : l=LCURL{
                    symbolTable->enterScope();
                    insertInSymbolTable($l->getLine());

                }
                s=statements r=RCURL {

                $isReturn=$s.isReturn;
                $format=$l.text+"\n"+$s.format+"\n"+$r.text+"\n";
                std::string name = $format;
                int lineNo = $r->getLine();
                writeIntoparserLogFile("Line " + std::to_string(lineNo) + ": compound_statement : LCURL statements RCURL\n");
                writeIntoparserLogFile(name+"\n");

                insertInSymbolTable(lineNo);
                symbolTable->printAllScopeTable();
                symbolTable->exitScope();

            }
 		    | l=LCURL{
                symbolTable->enterScope();
                insertInSymbolTable($l->getLine());

                } 
                r=RCURL {
                $format=$l.text+$r.text+"\n";
                std::string name = $format;
                int lineNo = $r->getLine();
                writeIntoparserLogFile("Line " + std::to_string(lineNo) + ": compound_statement : LCURL RCURL\n");
                writeIntoparserLogFile(name+"\n");

                insertInSymbolTable(lineNo);
                symbolTable->printAllScopeTable();
                symbolTable->exitScope();

            }
 		    ;
 		    
var_declaration returns [std::string format]
    : t=type_specifier dl=declaration_list sm=SEMICOLON {
            $format=$t.text+" "+$dl.format+$sm.text+"\n";
            std::string name = $format;
            int lineNo = $t.start->getLine();
            writeIntoparserLogFile("Line " + std::to_string(lineNo) + ": var_declaration : type_specifier declaration_list SEMICOLON\n");
            
            insertInSymbolTable2(lineNo,$t.text);

            if(!symbolTable->isGlobalScope()){
                labelCounter++;
                assemblyFile("\nL"+to_string(labelCounter)+":\n");
            }
             
            writeIntoparserLogFile(name);

        }

    ;


 		 
type_specifier returns [std::string name_line]	
        : INT {
            std::string name = $INT.text;
            int lineNo = $INT->getLine();
            writeIntoparserLogFile("Line " + std::to_string(lineNo) + ": type_specifier : INT\n");
            writeIntoparserLogFile(name+"\n");
        }
 		| FLOAT {
            std::string name = $FLOAT.text;
            int lineNo = $FLOAT->getLine();
            writeIntoparserLogFile("Line " + std::to_string(lineNo) + ": type_specifier : FLOAT\n");
            writeIntoparserLogFile(name+"\n");
        }
 		| VOID {
            std::string name = $VOID.text;
            int lineNo = $VOID->getLine();
            writeIntoparserLogFile("Line " + std::to_string(lineNo) + ": type_specifier : VOID\n");
            writeIntoparserLogFile(name+"\n");
        }
 		;
 		
declaration_list returns [std::string format]
			:dl=declaration_list COMMA ID {
            
            std::string name = $dl.format+$COMMA.text+$ID.text;
            $format=name;
            int lineNo = $dl.start->getLine();
            writeIntoparserLogFile("Line " + std::to_string(lineNo) + ": declaration_list : declaration_list COMMA ID\n");
            writeIntoparserLogFile(name+"\n");

            pending.push_back($ID.text);
            pendingWithType.push_back(make_pair($ID.text, ""));

            
            if(!(symbolTable->isGlobalScope())){
                assemblyFile("SUB SP,2");
            }
            
            
            }
 		  | dl=declaration_list COMMA ID{pending.push_back($ID.text);} LTHIRD CONST_INT RTHIRD {

            std::string name = $dl.format+$COMMA.text+$ID.text+$LTHIRD.text+$CONST_INT.text+$RTHIRD.text;
            $format=name;
            int lineNo = $dl.start->getLine();
            writeIntoparserLogFile("Line " + std::to_string(lineNo) + ": declaration_list : declaration_list COMMA ID LTHIRD CONST_INT RTHIRD\n");
            writeIntoparserLogFile(name+"\n");

    
            pendingWithType.push_back(make_pair($ID.text, "array"));
            

            }
 		  | ID {
        	std::string name = $ID.text;
            $format=name;
        	int lineNo = $ID->getLine();
        	writeIntoparserLogFile("Line " + std::to_string(lineNo) + ": declaration_list : ID\n");
        	writeIntoparserLogFile(name+"\n");

            pending.push_back($ID.text);
            pendingWithType.push_back(make_pair($ID.text, ""));

            //stk.push($ID.text);
            if(!(symbolTable->isGlobalScope())){
                assemblyFile("SUB SP,2");
            }


            } 

 		  | ID{pending.push_back($ID.text);} LTHIRD CONST_INT RTHIRD {

            std::string name = $ID.text+$LTHIRD.text+$CONST_INT.text+$RTHIRD.text;
            $format=name;
            int lineNo = $ID->getLine();
            writeIntoparserLogFile("Line " + std::to_string(lineNo) + ": declaration_list : ID LTHIRD CONST_INT RTHIRD\n");
            writeIntoparserLogFile(name+"\n");

            pendingWithType.push_back(make_pair($ID.text, "array"));

            arraySize[$ID.text]=$CONST_INT.text;
            int size=2*stoi($CONST_INT.text);

            if(!(symbolTable->isGlobalScope())){
                assemblyFile("SUB SP,"+to_string(size));
            }
            

            }
 		  ;
 		  
statements returns [std::string format,bool isReturn]
       : s=statement {
            $isReturn=$s.isReturn;
            $format=$s.format;
            std::string name = $s.format;
            int lineNo = $s.start->getLine();
            writeIntoparserLogFile("Line " + std::to_string(lineNo) + ": statements : statement\n");
            writeIntoparserLogFile(name+"\n");

       }
	   | left=statements right=statement {
            $isReturn=$right.isReturn;
            $format= $left.format+$right.format;
            std::string name = $format;
            int lineNo = $right.ctx->stop->getLine();
            if($right.format!= "" ){
                writeIntoparserLogFile("Line " + std::to_string(lineNo) + ": statements : statements statement\n");
                writeIntoparserLogFile(name+"\n");
            }     

        }	
	   ;
	   
statement returns [std::string format,bool isReturn]
      : v=var_declaration {
            $isReturn=false;
            $format = $v.format;
            std::string name = $v.format;
            int lineNo = $v.start->getLine();
            writeIntoparserLogFile("Line " + std::to_string(lineNo) + ": statement : var_declaration\n");
            writeIntoparserLogFile(name+"\n");
       }
	  | e=expression_statement  {
            $isReturn=false;
            $format = $e.format+"\n";
            std::string name = $format;
            int lineNo = $e.ctx->start->getLine();
            if($e.format!=""){
                writeIntoparserLogFile("Line " + std::to_string(lineNo) + ": statement : expression_statement\n");
                writeIntoparserLogFile(name);
            }else{
                $format="";
            }
            
       }
	  | c=compound_statement {
            $isReturn=false;
            $format = $c.format;
            std::string name = $c.format;
            int lineNo = $c.ctx->stop->getLine();
            writeIntoparserLogFile("Line " + std::to_string(lineNo) + ": statement : compound_statement\n");
            writeIntoparserLogFile(name+"\n");
       }
	  | FOR LPAREN ex1=expression_statement ex2=expression_statement{
            labelCounter++;
            int elseL=labelCounter;
            falseLabels.push_back("L"+std::to_string(elseL));
            assemblyFile("POP AX\nCMP AX,0\nJE L"+std::to_string(elseL));
            

            

            labelCounter++;
            conditionsLabels.push_back("L"+std::to_string(labelCounter));
            labelCounter++;
            trueLabels.push_back("L"+std::to_string(labelCounter));

            assemblyFile("JMP "+trueLabels.back());
           

            assemblyFile("\n"+conditionsLabels.back()+":\n");// label for inc
            

        } ex=expression RPAREN{

            assemblyFile("JMP "+loopLabels.back());
            assemblyFile("\n"+trueLabels.back()+":\n");
            trueLabels.pop_back();
            
        } s=statement {
            assemblyFile("JMP "+conditionsLabels.back());
            conditionsLabels.pop_back();

            assemblyFile("\n"+falseLabels.back()+":\n");
            falseLabels.pop_back();

            $isReturn=false;
            $format = $FOR.text+$LPAREN.text+$ex1.format+$ex2.format+$ex.text+$RPAREN.text+$s.format;
            std::string name = $format;
            int lineNo = $s.ctx->stop->getLine();
            writeIntoparserLogFile("Line " + std::to_string(lineNo) + ": statement : FOR LPAREN expression_statement expression_statement expression RPAREN statement\n");
            writeIntoparserLogFile(name+"\n");
        }
	  | IF LPAREN ex=expression{
            labelCounter++;
            int elseL=labelCounter;
            falseLabels.push_back("L"+std::to_string(elseL));
            assemblyFile("POP AX\nCMP AX,0\nJE L"+std::to_string(elseL));
            

        } RPAREN s=statement {

            assemblyFile("\n"+falseLabels.back()+":\n");
            falseLabels.pop_back();
            
            $isReturn=false;
            $format = $IF.text+$LPAREN.text+$ex.text+$RPAREN.text+$s.format;
            std::string name = $format;
            int lineNo = $s.ctx->stop->getLine();
            writeIntoparserLogFile("Line " + std::to_string(lineNo) + ": statement : IF LPAREN expression RPAREN statement\n");
            writeIntoparserLogFile(name+"\n");
      }
	  | IF LPAREN ex=expression{
            labelCounter++;
            int elseL=labelCounter;
            falseLabels.push_back("L"+std::to_string(elseL));
            assemblyFile("POP AX\nCMP AX,0\nJE L"+std::to_string(elseL));
            

        } RPAREN s1=statement{
            labelCounter++;
            int exitL=labelCounter;
            exitLabels.push_back("L"+std::to_string(exitL));
            assemblyFile("JMP L"+std::to_string(exitL));
            assemblyFile("\n"+falseLabels.back()+":\n");
            falseLabels.pop_back();

        } ELSE s2=statement  {
            assemblyFile("\n"+exitLabels.back()+":\n");
            exitLabels.pop_back();

            $isReturn=false;
            std::string withoutNewline = stripNewlines($s1.format);
            $format = $IF.text+$LPAREN.text+$ex.text+$RPAREN.text+withoutNewline+$ELSE.text+" "+$s2.format;
            std::string name = $format;
            int lineNo = $s2.ctx->stop->getLine();
            writeIntoparserLogFile("Line " + std::to_string(lineNo) + ": statement : IF LPAREN expression RPAREN statement ELSE statement\n");
            writeIntoparserLogFile(name+"\n");
      }
	  | WHILE LPAREN{
            labelCounter++;
            loopLabels.push_back("L"+std::to_string(labelCounter));
            assemblyFile("\n"+loopLabels.back()+":\n"); 

        } ex=expression{

            if(containsIncrementOrDecrement($ex.text)){
                labelCounter++;
                int elseL=labelCounter;
                falseLabels.push_back("L"+std::to_string(elseL));
                assemblyFile("CMP AX,0\nJL "+falseLabels.back()+"\nPUSH AX");
                
            }else{
                labelCounter++;
                int elseL=labelCounter;
                falseLabels.push_back("L"+std::to_string(elseL));
                assemblyFile("POP AX\nCMP AX,0\nJE L"+std::to_string(elseL));
                
            }
                          

        } RPAREN s=statement {
            
            if(containsIncrementOrDecrement($ex.text)){
                
                assemblyFile("POP AX\nCMP AX,0\nJL "+falseLabels.back());
                
            }

            assemblyFile("JMP "+loopLabels.back());
            loopLabels.pop_back();

            assemblyFile("\n"+falseLabels.back()+":\n");
            falseLabels.pop_back();

            $isReturn=false;
            $format = $WHILE.text+$LPAREN.text+$ex.text+$RPAREN.text+$s.format;
            std::string name = $format;
            int lineNo = $s.ctx->stop->getLine();
            writeIntoparserLogFile("Line " + std::to_string(lineNo) + ": statement : WHILE LPAREN expression RPAREN statement\n");
            writeIntoparserLogFile(name+"\n");
      }
	  | PRINTLN LPAREN ID RPAREN SEMICOLON {
            
            $isReturn=false;
            $format = $PRINTLN.text+$LPAREN.text+$ID.text+$RPAREN.text+$SEMICOLON.text+"\n";
            std::string name = $format;
            int lineNo = $PRINTLN->getLine();
            writeIntoparserLogFile("Line " + std::to_string(lineNo) + ": statement : PRINTLN LPAREN ID RPAREN SEMICOLON\n");
            

            SymbolInfo* sym = symbolTable->lookUp($ID.text);

            if(sym != NULL){
                //labelCounter++;
                //assemblyFile("\nL"+to_string(labelCounter)+"\n");
                if(sym->getGlobal()){
                    assemblyFile("MOV AX,"+$ID.text);
                }else{
                    assemblyFile("MOV AX,[BP-"+std::to_string(sym->getStackOffset())+"]");
                }
                
                assemblyFile("CALL print_output");
                assemblyFile("CALL new_line");
            }

            //labelCounter++;
            //assemblyFile("\nL"+to_string(labelCounter)+":\n");

            writeIntoparserLogFile(name+"\n");

            
      }
	  | RETURN ex=expression SEMICOLON {

            
            labelCounter++;
            returnLabels.push_back("L"+to_string(labelCounter));

            //assemblyFile("\nL"+std::to_string(labelCounter)+":\n");

            // returning from main
            if($ex.text == "0"){

                assemblyFile("\n"+returnLabels.back()+":\n");
                returnLabels.pop_back();

                assemblyFile("ADD SP,"+std::to_string(offset));
                assemblyFile("POP BP\nMOV AH, 01h\nINT 21h\nMOV AX,4CH\nINT 21H\nmain ENDP\nEND main");
                
            }else{
                SymbolInfo* sym1=symbolTable->lookUp($ex.text);
                if(sym1!=NULL){

                    if(sym1->getGlobal()){
                        assemblyFile("MOV AX,"+$ex.text);

                    }else{
                    
                        if(sym1->getStackOffset()<0){
                            assemblyFile("MOV AX,[BP+"+std::to_string(-(sym1->getStackOffset()))+"]");
                        }else{
                            assemblyFile("MOV AX,[BP-"+std::to_string(sym1->getStackOffset())+"]");
                        }
                    }    
                    
                }else{ // ex is sth with calculation
                    assemblyFile("POP AX");  //input5
                    assemblyFile("JMP "+returnLabels.back());  //input5
                    
            
                }

            }

            $isReturn=true;
            $format = $RETURN.text+" "+$ex.text+$SEMICOLON.text+"\n";
            std::string name = $format;
            int lineNo = $RETURN->getLine();
            writeIntoparserLogFile("Line " + std::to_string(lineNo) + ": statement : RETURN expression SEMICOLON\n");
            writeIntoparserLogFile(name+"\n");
      }
	  ;
	  
expression_statement returns [std::string format]
	  : op=SEMICOLON {
        $format=$op.text+"\n";
        std::string name = $format;
        int lineNo = $op->getLine();
        writeIntoparserLogFile("Line " + std::to_string(lineNo) + ": expression_statement : SEMICOLON\n");
        writeIntoparserLogFile(name);
    }
    | e=expression op=SEMICOLON {
        //labelCounter++;
        //assemblyFile("\nL"+to_string(labelCounter)+":\n");
        $format=$e.text+ $op.text;
        std::string name = $format;
        int lineNo = $e.start->getLine();
        if($e.format!=""){
            writeIntoparserLogFile("Line " + std::to_string(lineNo) + ": expression_statement : expression SEMICOLON\n");
            writeIntoparserLogFile(name);

        }else{
            $format="";
        }
        
    }
    ;

	  
variable returns [std::string format]
     : ID {
        
        $format = $ID.text;
        std::string name = $ID.text;
        int lineNo = $ID->getLine();
        writeIntoparserLogFile("Line " + std::to_string(lineNo) + ": variable : ID\n");
        

        SymbolInfo* sym = symbolTable->lookUp($ID.text);


        writeIntoparserLogFile(name+"\n");
        
        
        
    }


		
	 | ID LTHIRD e=expression RTHIRD {

        $format = $ID.text;
        std::string name = $ID.text+$LTHIRD.text+$e.text+ $RTHIRD.text;
        int lineNo = $ID->getLine();
        writeIntoparserLogFile("Line " + std::to_string(lineNo) + ": variable : ID LTHIRD expression RTHIRD\n");
        

        SymbolInfo* sym = symbolTable->lookUp($ID.text);
        if(sym != NULL){
            if(sym->getIDType() != "array"){
                assemblyFile("Error at line "+ std::to_string(lineNo) +": "+$ID.text+" not an array"+"\n");
                writeIntoparserLogFile("Error at line "+ std::to_string(lineNo) +": "+$ID.text+" not an array"+"\n");
                syntaxErrorCount++;

            }
        }
        
        if(!isInteger($e.text)){
            assemblyFile("Error at line "+ std::to_string(lineNo) +": Expression inside third brackets not an integer"+"\n");
            writeIntoparserLogFile("Error at line "+ std::to_string(lineNo) +": Expression inside third brackets not an integer"+"\n");
            syntaxErrorCount++;
        }

        
        writeIntoparserLogFile(name+"\n");
 
	} 
	 ;
	 
expression returns [std::string format,std::string trueLabel,std::string falseLabel,std::string normalLabel,std::string sign]
	  : l=logic_expression {
            $trueLabel=$l.trueLabel;
            $falseLabel=$l.falseLabel;
            $normalLabel=$l.normalLabel;
            $sign=$l.sign;

            std::string name = $l.text;
            $format=name;
            int lineNo = $l.start->getLine();
            writeIntoparserLogFile("Line " + std::to_string(lineNo) + ": expression : logic_expression\n");
            writeIntoparserLogFile(name+"\n");
       }
	   | v=variable op=ASSIGNOP l=logic_expression {

            /*if(isInteger($l.text)){
                assemblyFile("MOV AX,"+$l.text);
            }else if($l.sign !=""){ 
                assemblyFile("POP AX");
            }*/


            if(isInteger($l.text) && stoi($l.text)>=0){
                assemblyFile("MOV AX,"+$l.text);
                
            }else if(containsBrackets($l.text) && (!containsIncrementOrDecrement($l.text))){ // l is array
                
                labelCounter++;
                assemblyFile("\nL"+to_string(labelCounter)+":\n");

                int size = getArraySize($l.text);
                assemblyFile("MOV BX,"+to_string(size));
                assemblyFile("MOV AX,2");
                assemblyFile("MUL BX");
                assemblyFile("MOV BX,AX"); // bx=index*2
   

                SymbolInfo* sym3=symbolTable->lookUp(getArrayName($l.text));
                if(sym3!=NULL){
                    if(sym3->getGlobal()){
                        assemblyFile("MOV AX,"+getArrayName($l.text)+"[BX]");  // global
                        assemblyFile("PUSH AX");
                        
                    }else{
                        assemblyFile("MOV AX,"+to_string(offset)+"\nSUB AX,BX\nMOV BX,AX\nMOV SI,BX\nNEG SI\nMOV AX,[BP+SI]");
                        assemblyFile("PUSH AX");
                        
                    }
                }

            }else{
                SymbolInfo* sym2=symbolTable->lookUp($v.text); // why v.text? not l.text?
                if(sym2!=NULL){
                    assemblyFile("POP AX");
                    
                }

            }

            


            SymbolInfo* sym1=symbolTable->lookUp($v.text);
            if(sym1!=NULL){
                if(sym1->getGlobal()){
                    assemblyFile("MOV "+$v.text+",AX");
                }else{
                    string reg="";
                    if(containsBrackets($l.text)){ // LHS is array so result in bx
                        assemblyFile("POP BX");
                        
                        reg="BX";
                    }else{
                        reg="AX";
                    }

                    if(sym1->getStackOffset()<0){
                        assemblyFile("MOV [BP+"+std::to_string(-(sym1->getStackOffset()))+"],"+reg);
                    }else{
                        assemblyFile("MOV [BP-"+std::to_string(sym1->getStackOffset())+"],"+reg);
                    }
                }
                
            }else{  // v is an array
                labelCounter++;
                assemblyFile("\nL"+to_string(labelCounter)+":\n");

                int size = getArraySize($v.text);
                assemblyFile("MOV BX,"+to_string(size));
                assemblyFile("MOV AX,2");
                assemblyFile("MUL BX");
                assemblyFile("MOV BX,AX"); // bx=index*2 

                

                if(isInteger($l.text)){ //w[0]=-2;
                    if(stoi($l.text)<0){
                        assemblyFile("POP AX"); // negative result in stack
                        
                    }
                }

                SymbolInfo* sym2=symbolTable->lookUp(getArrayName($v.text));
                if(sym2!=NULL){
                    if(sym2->getGlobal()){
                         assemblyFile("MOV "+getArrayName($v.text)+"[BX],AX");  // global
                    }else{
                         assemblyFile("MOV AX,"+to_string(offset)+"\nSUB AX,BX\nMOV BX,AX\nPOP AX\nMOV SI,BX\nNEG SI\nMOV [BP+SI],AX");
                          
                    }
                   
                }
               

            }

            

            std::string name = $v.text+$op.text+$l.text;
            $format=name;
            int lineNo = $v.start->getLine();
            if($l.format !=""){
                writeIntoparserLogFile("Line " + std::to_string(lineNo) + ": expression : variable ASSIGNOP logic_expression\n");
                
            }else{
                $format="";
            }
            bool error=false;


            if($l.type != " "){
                if($l.type == "void"){
                    assemblyFile("Error at line "+ std::to_string(lineNo) +": Void function used in expression"+"\n");
                    writeIntoparserLogFile("Error at line "+ std::to_string(lineNo) +": Void function used in expression"+"\n");
                    syntaxErrorCount++;
                    error=true;
                }
            }
            
            

            SymbolInfo* sym = symbolTable->lookUp($v.format);
            if(sym != NULL){
                if(!error){
                    string vartype = sym->getIDType();
                    if(vartype == "array"){
                        //assemblyFile("EXPR:"+$l.text+" exp type:"+$l.type+" varName:"+$v.format+" type:"+vartype+" array "+sym->getArrType());
                        checkTypeMatchForArray(vartype, $l.type,lineNo,sym->getArrType());
                    }else{
                        //assemblyFile("EXPR:"+$l.text+" exp type:"+$l.type+" varName:"+$v.format+" type:"+vartype);
                        checkTypeMatch(vartype, $l.type,lineNo);
                    }
                    
                    

                }
                
                
            }

            if($l.format !=""){
                writeIntoparserLogFile(name+"\n");

            }
 

        }	
	   ;
			
logic_expression returns [std::string type,std::string format,std::string trueLabel,std::string falseLabel,std::string normalLabel,std::string sign]
		: r=rel_expression {
            $trueLabel=$r.trueLabel;
            $falseLabel=$r.falseLabel;
            $normalLabel=$r.normalLabel;
            $sign=$r.sign;
            
            $type=$r.type;
            std::string name = $r.text;
            $format=name;
            int lineNo = $r.start->getLine();
                if($r.format!=""){
                    writeIntoparserLogFile("Line " + std::to_string(lineNo) + ": logic_expression : rel_expression\n");
                    writeIntoparserLogFile(name+"\n");
                }else{
                    $format="";
                }
            

            }
		 | left=rel_expression{
                SymbolInfo* sym1=symbolTable->lookUp($left.text);
                if(sym1!=NULL){
                    if(sym1->getGlobal()){
                        assemblyFile("MOV AX,"+$left.text);
                    }else{
                        if(sym1->getStackOffset()<0){
                            assemblyFile("MOV AX,[BP+"+std::to_string(-(sym1->getStackOffset()))+"]"); //input5
                        }else{
                            assemblyFile("MOV AX,[BP-"+std::to_string(sym1->getStackOffset())+"]");
                        }
                        
                    }  
                }else{
                    assemblyFile("POP AX");//input7
                    
                }

                assemblyFile("CMP AX,0");

                labelCounter++;
                int second=labelCounter;
                labelCounter++;
                int ltrue=labelCounter;
                labelCounter++;
                int lfalse=labelCounter;
                labelCounter++;
                int normal=labelCounter;

                
            } 
            
            LOGICOP{
                if($LOGICOP.text=="&&"){
                    assemblyFile("JE L"+std::to_string(lfalse));
                    
                }else{
                    assemblyFile("JNE L"+std::to_string(ltrue));
                }

            } 
            
            right=rel_expression {

            assemblyFile("\nL"+std::to_string(second)+":\n");

            SymbolInfo* sym2=symbolTable->lookUp($right.text);
            if(sym2!=NULL){
                if(sym1->getGlobal()){
                    assemblyFile("MOV AX,"+$right.text);
                }else{
                    assemblyFile("MOV AX,[BP-"+std::to_string(sym2->getStackOffset())+"]");
                }
                
            }else{
                assemblyFile("POP AX");//input7
                
            }

            
            assemblyFile("CMP AX, 0");
            
            assemblyFile("JNE L"+std::to_string(ltrue));
            assemblyFile("JMP L"+std::to_string(lfalse));

            assemblyFile("\nL"+std::to_string(ltrue)+":\n");
            assemblyFile("PUSH 1\nJMP L"+std::to_string(normal));
            
            

            assemblyFile("\nL"+std::to_string(lfalse)+":\n");
            assemblyFile("PUSH 0\n");

            
            assemblyFile("\nL"+std::to_string(normal)+":\n");
            

            $type=$left.type;
            std::string name = $left.text+$LOGICOP.text+$right.text;
            $format=name;
            int lineNo = $left.start->getLine();
            writeIntoparserLogFile("Line " + std::to_string(lineNo) + ": logic_expression : rel_expression LOGICOP rel_expression\n");
            writeIntoparserLogFile(name+"\n");

        }	
		 ;
			
rel_expression returns [std::string type,std::string format,std::string trueLabel,std::string falseLabel,std::string normalLabel,std::string sign]
		: s=simple_expression {
            $sign="";
            $type=$s.type;
            std::string name = $s.text;
            $format=name;
            int lineNo = $s.start->getLine();
            writeIntoparserLogFile("Line " + std::to_string(lineNo) + ": rel_expression : simple_expression\n");
            writeIntoparserLogFile(name+"\n");
            }
		| left=simple_expression RELOP right=simple_expression	{
            labelCounter++;
            assemblyFile("\nL"+to_string(labelCounter)+":\n");
            loopLabels.push_back("L"+std::to_string(labelCounter));

            SymbolInfo* sym1=symbolTable->lookUp($left.text);
            if(sym1!=NULL){
                if(sym1->getGlobal()){
                    assemblyFile("MOV AX,"+$left.text);
                }else{
                    assemblyFile("MOV AX,[BP-"+std::to_string(sym1->getStackOffset())+"]");
                }
                
            }
            assemblyFile("MOV DX, AX");

            if(isInteger($right.text)){
                assemblyFile("MOV AX,"+$right.text);
            }else{
                SymbolInfo* sym2=symbolTable->lookUp($right.text);
                if(sym2!=NULL){
                    if(sym1->getGlobal()){
                        assemblyFile("MOV AX,"+$right.text);
                    }else{
                        assemblyFile("MOV AX,[BP-"+std::to_string(sym2->getStackOffset())+"]");
                    }
                }
            }

            
            assemblyFile("CMP DX, AX");
            $sign = $RELOP.text;


            labelCounter++;
            int trueL=labelCounter;
            labelCounter++;
            int falseL=labelCounter;

            assemblyFile(op_to_assembly[$RELOP.text]+" L"+std::to_string(trueL));
            assemblyFile("PUSH 0\nJMP L"+std::to_string(falseL)+"\n");
            

            
            assemblyFile("L"+std::to_string(trueL)+":\n\nPUSH 1");
            assemblyFile("\nL"+std::to_string(falseL)+":\n");

            


            $type=$left.type;
            std::string name = $left.text+$RELOP.text+$right.text;
            $format=name;
            int lineNo = $left.start->getLine();
            writeIntoparserLogFile("Line " + std::to_string(lineNo) + ": rel_expression : simple_expression RELOP simple_expression\n");
            writeIntoparserLogFile(name+"\n");

        }
		;
				
simple_expression returns [std::string type]
		: t=term {
            
            $type=$t.type;
            std::string name = $t.text;
            int lineNo = $t.start->getLine();
            writeIntoparserLogFile("Line " + std::to_string(lineNo) + ": simple_expression : term\n");
       		writeIntoparserLogFile(name+"\n");
          }
		  | s=simple_expression op=ADDOP t=term {
        
            
            if(isInteger($t.text)){
                assemblyFile("MOV AX,"+$t.text);
                assemblyFile("MOV DX,AX");
            }else{
                SymbolInfo* sym=symbolTable->lookUp($t.text);
                if(sym!=NULL){
                    if(sym->getStackOffset()<0){
                        assemblyFile("MOV AX,[BP+"+to_string(-(sym->getStackOffset()))+"]");
                    }else{
                        assemblyFile("MOV AX,[BP-"+to_string(sym->getStackOffset())+"]");
                    }

                    assemblyFile("MOV DX,AX");
                    
                }else{
                    assemblyFile("POP AX"); // mul result in stack
                    assemblyFile("MOV DX,AX"); // result of mul automatic in AX
                    

                }
                
            }

            
            if(isInteger($s.text)){
                assemblyFile("MOV AX,"+$s.text);
            }else{
                SymbolInfo* sym = symbolTable->lookUp($s.text);
                if(sym!=NULL){
                    if(sym->getGlobal()){
                        assemblyFile("MOV AX,"+$s.text);
                    }else{
                        if(sym->getStackOffset()<0){
                            assemblyFile("MOV AX,[BP+"+std::to_string(-(sym->getStackOffset()))+"]");
                        }else{
                            assemblyFile("MOV AX,[BP-"+std::to_string(sym->getStackOffset())+"]");
                        }
                        
                    }
                    
                }else{
                    assemblyFile("POP AX"); // mul result in stack
                    
                }

            }
            
                
            if($op.text == "+"){
                assemblyFile("ADD AX,DX");
            }else{
                assemblyFile("SUB AX,DX");
            }

            assemblyFile("PUSH AX"); // input4 last line
            

             
            
            

            $type=$s.type;
            std::string name = $s.text+ $op.text+ $t.text;
            int lineNo = $s.start->getLine();
            writeIntoparserLogFile("Line " + std::to_string(lineNo) + ": simple_expression : simple_expression ADDOP term\n");
            writeIntoparserLogFile(name+"\n");
          }
		  ;
					
term returns [std::string type]
	:u=unary_expression {
             
             $type=$u.type;
             std::string name = $u.text;
             int lineNo = $u.start->getLine();
       		 writeIntoparserLogFile("Line " + std::to_string(lineNo) + ": term : unary_expression\n");
       		 writeIntoparserLogFile(name+"\n");
     	 }
     |  t=term op=MULOP u=unary_expression {
            $type=$t.type;
            std::string name =  $t.text + $op.text + $u.text;
            int lineNo = $t.start->getLine();
            writeIntoparserLogFile("Line " + std::to_string(lineNo) + ": term : term MULOP unary_expression\n");

            if(isInteger($u.text)){
                assemblyFile("MOV AX,"+$u.text);
            }else{
                SymbolInfo* sym=symbolTable->lookUp($u.text);
                if(sym!=NULL){
                    if(sym->getGlobal()){
                        assemblyFile("MOV AX,"+$u.text);
                    }else{
                        if(sym->getStackOffset()<0){
                            assemblyFile("MOV AX,[BP+"+std::to_string(-(sym->getStackOffset()))+"]");
                        }else{
                            assemblyFile("MOV AX,[BP-"+std::to_string(sym->getStackOffset())+"]");
                        }
                        
                    }
                    
                }else{
                    assemblyFile("POP AX");//assuming function
                    
                }

            }

            
            assemblyFile("MOV CX,AX");



            if(isInteger($t.text)){
                assemblyFile("MOV AX,"+$t.text);
            }else{
                SymbolInfo* sym1=symbolTable->lookUp($t.text);
                if(sym1!=NULL){
                    if(sym1->getGlobal()){
                        assemblyFile("MOV AX,"+$t.text);
                    }else{
                        assemblyFile("MOV AX,[BP-"+std::to_string(sym1->getStackOffset())+"]");
                    }
                    
                }

            }

            assemblyFile("CWD");
            
            if($op.text=="*"){
                assemblyFile("MUL CX");
                assemblyFile("PUSH AX"); // for input4
                
            }else{
               assemblyFile("MOV DX,0"); 
                assemblyFile("DIV CX");
                assemblyFile("PUSH DX"); // for input1
                
            }


            

            writeIntoparserLogFile(name+"\n");

     }
     ;



unary_expression returns [std::string type]
		: op=ADDOP u=unary_expression {
             SymbolInfo* sym1=symbolTable->lookUp($u.text);
                if(sym1!=NULL){
                    if(sym1->getGlobal()){
                        assemblyFile("MOV AX"+$u.text);
                    }else{
                        assemblyFile("MOV AX,[BP-"+std::to_string(sym1->getStackOffset())+"]");
                    }
                    
                }

            if(isInteger($u.text)){
                assemblyFile("MOV AX,"+$u.text);
            }    

            assemblyFile("NEG AX");
            assemblyFile("PUSH AX");
            
            
            $type=" ";
            std::string name =  $op.text + $u.text;
            int lineNo = $op->getLine();
            writeIntoparserLogFile("Line " + std::to_string(lineNo) + ": unary_expression : ADDOP unary_expression\n");
            writeIntoparserLogFile(name+"\n");
         } 
		 | op=NOT u=unary_expression {
            $type=" ";
            std::string name =  $op.text + $u.text;
            int lineNo = $op->getLine();
            writeIntoparserLogFile("Line " + std::to_string(lineNo) + ": unary_expression : NOT unary_expression\n");
            writeIntoparserLogFile(name+"\n");
          
         }
		 | f=factor {
             $type=$f.type;
             std::string name = $f.text;
             int lineNo = $f.start->getLine();
       		 writeIntoparserLogFile("Line " + std::to_string(lineNo) + ": unary_expression : factor\n");
       		 writeIntoparserLogFile(name+"\n");
     	 }
		 ;

	
factor returns [std::string type]
		: v=variable 
      {
        $type=" ";
		std::string name = $v.text;
        int lineNo = $v.start->getLine();
        writeIntoparserLogFile("Line " + std::to_string(lineNo) + ": factor : variable\n");
        writeIntoparserLogFile(name+"\n");
      }
	| ID LPAREN al=argument_list RPAREN {

        assemblyFile("CALL "+$ID.text);
        assemblyFile("PUSH AX"); //input4
        
        
        std::string name = $ID.text+$LPAREN.text+$al.text+ $RPAREN.text;
        int lineNo = $ID->getLine();
        writeIntoparserLogFile("Line " + std::to_string(lineNo) + ": factor : ID LPAREN argument_list RPAREN\n");
        

        SymbolInfo* sym = symbolTable->lookUp($ID.text);
        if(sym==NULL){
            assemblyFile("Error at line "+ std::to_string(lineNo) +": Undefined function "+$ID.text+"\n");
            writeIntoparserLogFile("Error at line "+ std::to_string(lineNo) +": Undefined function "+$ID.text+"\n");
            syntaxErrorCount++;
            $type=" ";

        }else if(sym->getIDType() == "function"){

            $type=sym->getRet();

            vector<string> args = splitString($al.text,',');
            vector<string> original_args = sym->getArgList();

            
            if(args.size() != sym->getArgumentNo()){
                
                //assemblyFile("Error at line "+ std::to_string(lineNo) +": Total number of arguments mismatch with declaration in function "+$ID.text+"\n");
                //writeIntoparserLogFile("Error at line "+ std::to_string(lineNo) +": Total number of arguments mismatch with declaration in function "+$ID.text+"\n");
                //syntaxErrorCount++;

            }else{
                for(int i=0;i<args.size();i++){
                        if(isInteger(args[i])){
                            if(original_args[0].find("int") == std::string::npos){
                                
                                assemblyFile("Error at line "+ std::to_string(lineNo) +": "+std::to_string(i+1)+"th argument mismatch in function "+$ID.text+"\n");
                                writeIntoparserLogFile("Error at line "+ std::to_string(lineNo) +": "+std::to_string(i+1)+"th argument mismatch in function "+$ID.text+"\n");
                                syntaxErrorCount++;
                                break;

                            }   
                        }else if(args[0].find(".") != std::string::npos){
                            if(original_args[0].find("float") == std::string::npos){

                                assemblyFile("Error at line "+ std::to_string(lineNo) +": "+std::to_string(i+1)+"th argument mismatch in function "+$ID.text+"\n");
                                writeIntoparserLogFile("Error at line "+ std::to_string(lineNo) +": "+std::to_string(i+1)+"th argument mismatch in function "+$ID.text+"\n");
                                syntaxErrorCount++;
                                break;
                            } 

                        }
                }
            }

        }

        writeIntoparserLogFile(name+"\n");      

    }
	| LPAREN e=expression RPAREN {
        $type=" ";
        std::string name =  $LPAREN.text+$e.text+ $RPAREN.text;
        int lineNo = $LPAREN->getLine();
        writeIntoparserLogFile("Line " + std::to_string(lineNo) + ": factor : LPAREN expression RPAREN\n");
        writeIntoparserLogFile(name+"\n");

    }
	| CONST_INT {
        $type="int";
        std::string name = $CONST_INT.text;
        int lineNo = $CONST_INT->getLine();
        writeIntoparserLogFile("Line " + std::to_string(lineNo) + ": factor : CONST_INT\n");
        writeIntoparserLogFile(name+"\n");

        

    }
	| CONST_FLOAT {
        $type="float";
        std::string name = $CONST_FLOAT.text;
        int lineNo = $CONST_FLOAT->getLine();
        writeIntoparserLogFile("Line " + std::to_string(lineNo) + ": factor : CONST_FLOAT\n");
        writeIntoparserLogFile(name+"\n");
        
    }
	| v=variable INCOP {
        SymbolInfo* sym1=symbolTable->lookUp($v.text);
            if(sym1!=NULL){
                if(sym1->getGlobal()){
                    assemblyFile("MOV AX"+$v.text);
                }else{
                    if(sym1->getStackOffset()<0){
                        assemblyFile("MOV AX,[BP+"+std::to_string(-(sym1->getStackOffset()))+"]"); //input5
                    }else{
                        assemblyFile("MOV AX,[BP-"+std::to_string(sym1->getStackOffset())+"]");
                    }
                    
                }
                
            }else{ // v is an array
                int size = getArraySize($v.text);
                assemblyFile("MOV BX,"+to_string(size));
                assemblyFile("MOV AX,2");
                assemblyFile("MUL BX");
                assemblyFile("MOV BX,AX"); // bx=index*2
   

                SymbolInfo* sym3=symbolTable->lookUp(getArrayName($v.text));
                if(sym3!=NULL){
                    if(sym3->getGlobal()){
                        assemblyFile("MOV AX,"+getArrayName($v.text)+"[BX]");  // global
                    }
                }
            }

            //assemblyFile("INC AX");  //input6


            if(sym1!=NULL){

                assemblyFile("INC AX");
                if(sym1->getGlobal()){
                    assemblyFile("MOV "+$v.text+",AX");
                }else{
                    if(sym1->getStackOffset()<0){
                        assemblyFile("MOV [BP+"+std::to_string(-(sym1->getStackOffset()))+"],AX"); //input5
                    }else{
                        assemblyFile("MOV [BP-"+std::to_string(sym1->getStackOffset())+"],AX");
                    }
                }

            }else{
                assemblyFile("PUSH AX");
                
                assemblyFile("INC AX");
                assemblyFile("MOV "+getArrayName($v.text)+"[BX],AX"); //w[0] = ax
                     
            }
            

            
        $type=" ";
        std::string name = $v.text+$INCOP.text;
        int lineNo = $v.start->getLine();
        writeIntoparserLogFile("Line " + std::to_string(lineNo) + ": factor : variable INCOP\n");
        writeIntoparserLogFile(name+"\n");

    } 
	| v=variable DECOP {
        SymbolInfo* sym1=symbolTable->lookUp($v.text);
            if(sym1!=NULL){
                if(sym1->getGlobal()){
                    assemblyFile("MOV AX"+$v.text);
                }else{
                    assemblyFile("MOV AX,[BP-"+std::to_string(sym1->getStackOffset())+"]");
                }
                
            }
            

            assemblyFile("DEC AX");

            if(sym1->getGlobal()){
                    assemblyFile("MOV "+$v.text+",AX");
                }else{
                    assemblyFile("MOV [BP-"+std::to_string(sym1->getStackOffset())+"],AX");
                }   


        $type=" ";
        std::string name = $v.text+$DECOP.text;
        int lineNo = $v.start->getLine();
        writeIntoparserLogFile("Line " + std::to_string(lineNo) + ": factor : variable DECOP\n");
        writeIntoparserLogFile(name+"\n");

    } 
	;
	
argument_list : a=arguments {

       
            std::string name = $a.text;
            int lineNo = $a.start->getLine();
            writeIntoparserLogFile("Line " + std::to_string(lineNo) + ": argument_list : arguments\n");
            writeIntoparserLogFile(name+"\n");
            }
			|
			;
	
arguments 
		: left=arguments op=COMMA right=logic_expression {
            SymbolInfo* sym=symbolTable->lookUp($right.text);
            if(sym!=NULL){
                 assemblyFile("PUSH [BP-"+to_string(sym->getStackOffset())+"]");
                 
            }

            std::string name = $left.text+$op.text+$right.text;
            int lineNo = $left.start->getLine();
            writeIntoparserLogFile("Line " + std::to_string(lineNo) + ": arguments : arguments COMMA logic_expression\n");
            writeIntoparserLogFile(name+"\n");

        }
		
		  | l=logic_expression {

            SymbolInfo* sym=symbolTable->lookUp($l.text);
            if(sym!=NULL){
                if(sym->getStackOffset()<0){
                    assemblyFile("PUSH [BP+"+to_string(-(sym->getStackOffset()))+"]");
                    
                }else{
                    assemblyFile("PUSH [BP-"+to_string(sym->getStackOffset())+"]");
                    
                }
                 
            }

            std::string name = $l.text;
            int lineNo = $l.start->getLine();
            writeIntoparserLogFile("Line " + std::to_string(lineNo) + ": arguments : logic_expression\n");
            writeIntoparserLogFile(name+"\n");
            }
	      ;  


               