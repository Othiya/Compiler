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
    #include "C2105095Lexer.h"
    #include "table/SymbolTable.h"

    extern std::ofstream parserLogFile;
    extern std::ofstream errorFile;

    extern int syntaxErrorCount;
}

@parser::members {
    std::vector<string> pending;
    std::vector<pair<string,string>> pendingWithType;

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
            std::reverse(pendingWithType.begin(), pendingWithType.end());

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
                // Check for duplicate in symbol table
                if (!symbolTable->insert(sym)) {
                    writeIntoErrorFile("Error at line " + std::to_string(lineNo) +": Multiple declaration of " + symbol+"\n");
                    writeIntoparserLogFile("Error at line " + std::to_string(lineNo) +": Multiple declaration of " + symbol+"\n");
                    syntaxErrorCount++;
                } else {
                    
                    seen_symbols.insert(symbol);
                }
                
                pendingWithType.pop_back();
            }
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
            
            if (!symbolTable->insert(sym)) {
                writeIntoErrorFile("Error at line " + std::to_string(lineNo) +": Multiple declaration of " + symbol+"\n");
                writeIntoparserLogFile("Error at line " + std::to_string(lineNo) +": Multiple declaration of " + symbol+"\n");
                syntaxErrorCount++;
            }
            pendingWithType.pop_back();
        }
    }

    
    
    void checkTypeMatch(const string& varType, const string& exprType, int lineNo) {

        if(varType==" " || exprType==" "){
            return;
        }
                
        if (!(varType=="float" && exprType=="int") && (varType != "array") && (varType != exprType)) {
            
                writeIntoErrorFile("Error at line " + std::to_string(lineNo) + ": Type Mismatch"+"\n");
                writeIntoparserLogFile("Error at line " + std::to_string(lineNo) + ": Type Mismatch"+"\n");
                syntaxErrorCount++;       
            
        }
    }

    void checkTypeMatchForArray(const string& varType, const string& exprType, int lineNo,string arrayType) {

        if(varType==" " || exprType==" "){
            return;
        }
                
        if (exprType != arrayType) {
                writeIntoErrorFile("Error at line " + std::to_string(lineNo) + ": Type Mismatch"+"\n");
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

    vector<string> splitString(const string &str, char delimiter) {
        vector<string> result;
        size_t start = 0;
        size_t end = str.find(delimiter);
        
        while (end != string::npos) {
            result.push_back(str.substr(start, end - start));
            start = end + 1;
            end = str.find(delimiter, start);
        }
        // Add the last part (or the only part if no delimiter found)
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

    void writeIntoErrorFile(const std::string message) {
        if (!errorFile) {
            std::cout << "Error opening errorFile.txt" << std::endl;
            return;
        }
        errorFile << message << std::endl;
        errorFile.flush();
    }
}



    
start : { initializeSymbolTable();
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
                  
            } 
          LPAREN p=parameter_list{
            std::string ty = $t.text;
            int line = $LPAREN->getLine();

            SymbolInfo* sy = symbolTable->lookUp($ID.text);
            
            if(sy!=NULL){
               if((sy->getIDType() !="function")){
                    writeIntoErrorFile("Error at line " + std::to_string(line) + ": Multiple declaration of "+$ID.text+"\n");
                    writeIntoparserLogFile("Error at line " + std::to_string(line) + ": Multiple declaration of "+$ID.text+"\n");
                    syntaxErrorCount++;
                
               } 
               else if((sy->getIDType() =="function") && (sy->getRet() != ty)){
                    writeIntoErrorFile("Error at line " + std::to_string(line) + ": Return type mismatch of "+$ID.text+"\n");
                    writeIntoparserLogFile("Error at line " + std::to_string(line) + ": Return type mismatch of "+$ID.text+"\n");
                    syntaxErrorCount++;

               }else if((sy->getIDType() =="function") && ($p.argumentNo != sy->getArgumentNo())){
                    writeIntoErrorFile("Error at line " + std::to_string(line) + ": Total number of arguments mismatch with declaration in function "+$ID.text+"\n");
                    writeIntoparserLogFile("Error at line " + std::to_string(line) + ": Total number of arguments mismatch with declaration in function "+$ID.text+"\n");
                    syntaxErrorCount++;

               }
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
            $format=$t.text+" "+$ID.text+$LPAREN.text+$p.format+$RPAREN.text+$c.format;
            std::string name = $format;
            int lineNo = $c.ctx->stop->getLine();
            

            if($c.isReturn && $t.text == "void"){
                writeIntoErrorFile("Error at line " + std::to_string(lineNo) + ": Cannot return value from function "+$ID.text+" with void return type \n");
                writeIntoparserLogFile("Error at line " + std::to_string(lineNo) + ": Cannot return value from function "+$ID.text+" with void return type \n");
                syntaxErrorCount++;

            }

            writeIntoparserLogFile("Line " + std::to_string(lineNo) + ": func_definition : type_specifier ID LPAREN parameter_list RPAREN compound_statement\n");
            writeIntoparserLogFile(name);

            

        }
		| t=type_specifier ID{
              SymbolInfo* sym = new SymbolInfo($ID.text,"ID");
              sym->setIDType("function");
              sym->setRet($t.text);
              symbolTable->insert(sym);
              
            }  
          LPAREN RPAREN c=compound_statement {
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
                writeIntoErrorFile("Error at line " + std::to_string(lineNo) + ": Multiple declaration of " + $i.text + " in parameter"+"\n");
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
                writeIntoErrorFile("Error at line " + std::to_string(lineNo) + ": Multiple declaration of " + $i.text + " in parameter"+"\n");
                writeIntoparserLogFile("Error at line " + std::to_string(lineNo) + ": Multiple declaration of " + $i.text + " in parameter"+"\n");
                syntaxErrorCount++;

            }else{
                pendingWithType.push_back(make_pair($i.text, $t.text));
                pending.push_back($i.text);
            
            } 

            
            //pendingWithType.push_back(make_pair($i.text, $t.text));
            //pending.push_back($i.text);

            
		}
        | t=type_specifier {
            $format=$t.text;	
            std::string name = $t.text;
            int lineNo = $t.start->getLine();
            writeIntoparserLogFile("Line " + std::to_string(lineNo) + ": parameter_list : type_specifier\n");
            writeIntoparserLogFile(name+"\n");
		}
		

        | ty=type_specifier ADDOP {
            $format=$ty.text;	
            std::string name = $ty.text;
            int lineNo = $ty.start->getLine();
            writeIntoparserLogFile("Line " + std::to_string(lineNo) + ": parameter_list : type_specifier\n");
            writeIntoparserLogFile(name+"\n");

            writeIntoErrorFile("Error at line " + std::to_string(lineNo) + ": syntax error, unexpected ADDOP, expecting RPAREN or COMMA"+"\n");
            writeIntoparserLogFile("Error at line " + std::to_string(lineNo) + ": syntax error, unexpected ADDOP, expecting RPAREN or COMMA"+"\n");
            syntaxErrorCount++;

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
            

            if($t.text == "void"){
                writeIntoErrorFile("Error at line " + std::to_string(lineNo) +": Variable type cannot be void"+"\n");
                writeIntoparserLogFile("Error at line " + std::to_string(lineNo) +": Variable type cannot be void"+"\n");
                syntaxErrorCount++;
            }

            insertInSymbolTable2(lineNo,$t.text);

            
            writeIntoparserLogFile(name);

        }

    | t=type_specifier de=declaration_list_err sm=SEMICOLON {
        $format=$de.error_name;
        writeIntoErrorFile(
            std::string("Line# ") + std::to_string($sm->getLine()) +
            " with error name: " + $de.error_name +
            " - Syntax error at declaration list of variable declaration"
        );

        syntaxErrorCount++;
      }
    ;

declaration_list_err returns [std::string error_name]: {
        $error_name = "Error in declaration list";
    };

 		 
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
            
            }
 		  | dl=declaration_list COMMA ID{pending.push_back($ID.text);} LTHIRD CONST_INT RTHIRD {

            std::string name = $dl.format+$COMMA.text+$ID.text+$LTHIRD.text+$CONST_INT.text+$RTHIRD.text;
            $format=name;
            int lineNo = $dl.start->getLine();
            writeIntoparserLogFile("Line " + std::to_string(lineNo) + ": declaration_list : declaration_list COMMA ID LTHIRD CONST_INT RTHIRD\n");
            writeIntoparserLogFile(name+"\n");

    
            pendingWithType.push_back(make_pair($ID.text, "array"));

            }
          |d=declaration_list ADDOP ID {
            $format=$d.format;
            int lineNo = $d.start->getLine();
            writeIntoErrorFile("Error at line " + std::to_string(lineNo) + ": syntax error, unexpected ADDOP, expecting COMMA or SEMICOLON"+"\n");
            writeIntoparserLogFile("Error at line " + std::to_string(lineNo) + ": syntax error, unexpected ADDOP, expecting COMMA or SEMICOLON"+"\n");
            syntaxErrorCount++;

          } 
 		  | ID {
        	std::string name = $ID.text;
            $format=name;
        	int lineNo = $ID->getLine();
        	writeIntoparserLogFile("Line " + std::to_string(lineNo) + ": declaration_list : ID\n");
        	writeIntoparserLogFile(name+"\n");

            pending.push_back($ID.text);
            pendingWithType.push_back(make_pair($ID.text, ""));


            } 

 		  | ID{pending.push_back($ID.text);} LTHIRD CONST_INT RTHIRD {

            std::string name = $ID.text+$LTHIRD.text+$CONST_INT.text+$RTHIRD.text;
            $format=name;
            int lineNo = $ID->getLine();
            writeIntoparserLogFile("Line " + std::to_string(lineNo) + ": declaration_list : ID LTHIRD CONST_INT RTHIRD\n");
            writeIntoparserLogFile(name+"\n");

            pendingWithType.push_back(make_pair($ID.text, "array"));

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
	  | FOR LPAREN ex1=expression_statement ex2=expression_statement ex=expression RPAREN s=statement {
            $isReturn=false;
            $format = $FOR.text+$LPAREN.text+$ex1.format+$ex2.format+$ex.text+$RPAREN.text+$s.format;
            std::string name = $format;
            int lineNo = $s.ctx->stop->getLine();
            writeIntoparserLogFile("Line " + std::to_string(lineNo) + ": statement : FOR LPAREN expression_statement expression_statement expression RPAREN statement\n");
            writeIntoparserLogFile(name+"\n");
      }
	  | IF LPAREN ex=expression RPAREN s=statement {
            $isReturn=false;
            $format = $IF.text+$LPAREN.text+$ex.text+$RPAREN.text+$s.format;
            std::string name = $format;
            int lineNo = $s.ctx->stop->getLine();
            writeIntoparserLogFile("Line " + std::to_string(lineNo) + ": statement : IF LPAREN expression RPAREN statement\n");
            writeIntoparserLogFile(name+"\n");
      }
	  | IF LPAREN ex=expression RPAREN s1=statement ELSE s2=statement  {
            $isReturn=false;
            std::string withoutNewline = stripNewlines($s1.format);
            $format = $IF.text+$LPAREN.text+$ex.text+$RPAREN.text+withoutNewline+$ELSE.text+" "+$s2.format;
            std::string name = $format;
            int lineNo = $s2.ctx->stop->getLine();
            writeIntoparserLogFile("Line " + std::to_string(lineNo) + ": statement : IF LPAREN expression RPAREN statement ELSE statement\n");
            writeIntoparserLogFile(name+"\n");
      }
	  | WHILE LPAREN ex=expression RPAREN s=statement {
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

            if(sym == NULL){
                writeIntoErrorFile("Error at line "+ std::to_string(lineNo) +": Undeclared variable "+$ID.text+"\n");
                writeIntoparserLogFile("Error at line "+ std::to_string(lineNo) +": Undeclared variable "+$ID.text+"\n");
                syntaxErrorCount++;   
            }

            writeIntoparserLogFile(name+"\n");

            
      }
	  | RETURN ex=expression SEMICOLON {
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

        if(sym == NULL){
            writeIntoErrorFile("Error at line "+ std::to_string(lineNo) +": Undeclared variable "+name+"\n");
            writeIntoparserLogFile("Error at line "+ std::to_string(lineNo) +": Undeclared variable "+name+"\n");
            syntaxErrorCount++;   
        }else{

            if(sym->getIDType() == "array"){
                writeIntoparserLogFile("Error at line " + std::to_string(lineNo) + ": Type mismatch, " + $ID.text + " is an array\n");
                writeIntoErrorFile("Error at line " + std::to_string(lineNo) + ": Type mismatch, " + $ID.text + " is an array\n");
                syntaxErrorCount++;

            }

        }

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
                writeIntoErrorFile("Error at line "+ std::to_string(lineNo) +": "+$ID.text+" not an array"+"\n");
                writeIntoparserLogFile("Error at line "+ std::to_string(lineNo) +": "+$ID.text+" not an array"+"\n");
                syntaxErrorCount++;

            }
        }
        
        if(!isInteger($e.text)){
            writeIntoErrorFile("Error at line "+ std::to_string(lineNo) +": Expression inside third brackets not an integer"+"\n");
            writeIntoparserLogFile("Error at line "+ std::to_string(lineNo) +": Expression inside third brackets not an integer"+"\n");
            syntaxErrorCount++;
        }

        
        writeIntoparserLogFile(name+"\n");
 
	} 
	 ;
	 
expression returns [std::string format]
	  : l=logic_expression {
            std::string name = $l.text;
            $format=name;
            int lineNo = $l.start->getLine();
            writeIntoparserLogFile("Line " + std::to_string(lineNo) + ": expression : logic_expression\n");
            writeIntoparserLogFile(name+"\n");
       }
	   | v=variable op=ASSIGNOP l=logic_expression {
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
                    writeIntoErrorFile("Error at line "+ std::to_string(lineNo) +": Void function used in expression"+"\n");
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
                        //writeIntoErrorFile("EXPR:"+$l.text+" exp type:"+$l.type+" varName:"+$v.format+" type:"+vartype+" array "+sym->getArrType());
                        checkTypeMatchForArray(vartype, $l.type,lineNo,sym->getArrType());
                    }else{
                        //writeIntoErrorFile("EXPR:"+$l.text+" exp type:"+$l.type+" varName:"+$v.format+" type:"+vartype);
                        checkTypeMatch(vartype, $l.type,lineNo);
                    }
                    
                    

                }
                
                
            }

            if($l.format !=""){
                writeIntoparserLogFile(name+"\n");

            }
 

        }	
	   ;
			
logic_expression returns [std::string type,std::string format]
		: r=rel_expression {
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
		 | left=rel_expression LOGICOP right=rel_expression {
            $type=$left.type;
            std::string name = $left.text+$LOGICOP.text+$right.text;
            $format=name;
            int lineNo = $left.start->getLine();
            writeIntoparserLogFile("Line " + std::to_string(lineNo) + ": logic_expression : rel_expression LOGICOP rel_expression\n");
            writeIntoparserLogFile(name+"\n");

        }	
		 ;
			
rel_expression returns [std::string type,std::string format]
		: s=simple_expression {
            $type=$s.type;
            std::string name = $s.text;
            $format=name;
            int lineNo = $s.start->getLine();
            writeIntoparserLogFile("Line " + std::to_string(lineNo) + ": rel_expression : simple_expression\n");
            writeIntoparserLogFile(name+"\n");
            }
		| left=simple_expression RELOP right=simple_expression	{
            $type=$left.type;
            std::string name = $left.text+$RELOP.text+$right.text;
            $format=name;
            int lineNo = $left.start->getLine();
            writeIntoparserLogFile("Line " + std::to_string(lineNo) + ": rel_expression : simple_expression RELOP simple_expression\n");
            writeIntoparserLogFile(name+"\n");

        }
        |s=simple_expression ADDOP ASSIGNOP {
            $format="";
            $type=$s.type;
            int lineNo = $s.start->getLine();
            writeIntoErrorFile("Error at line " + std::to_string(lineNo) + ": syntax error, unexpected ASSIGNOP"+"\n");
            writeIntoparserLogFile("Error at line " + std::to_string(lineNo) + ": syntax error, unexpected ASSIGNOP"+"\n");
            syntaxErrorCount++;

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
            

            if($op.text == "%" && !isInteger($u.text)){
                writeIntoErrorFile("Error at line "+ std::to_string(lineNo) +": Non-Integer operand on modulus operator"+"\n");
                writeIntoparserLogFile("Error at line "+ std::to_string(lineNo) +": Non-Integer operand on modulus operator"+"\n");
                syntaxErrorCount++;

            }else if($u.type != " " && $u.type == "void"){
                writeIntoErrorFile("Error at line "+ std::to_string(lineNo) +": Void function used in expression"+"\n");
                writeIntoparserLogFile("Error at line "+ std::to_string(lineNo) +": Void function used in expression"+"\n");
                syntaxErrorCount++;

            }else if($op.text == "%" && $u.text == "0"){
                writeIntoErrorFile("Error at line " + std::to_string(lineNo) + ": Modulus by Zero"+"\n");
                writeIntoparserLogFile("Error at line " + std::to_string(lineNo) + ": Modulus by Zero"+"\n");
                syntaxErrorCount++;

            }

            writeIntoparserLogFile(name+"\n");

     }
     ;



unary_expression returns [std::string type]
		: op=ADDOP u=unary_expression {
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
        
        std::string name = $ID.text+$LPAREN.text+$al.text+ $RPAREN.text;
        int lineNo = $ID->getLine();
        writeIntoparserLogFile("Line " + std::to_string(lineNo) + ": factor : ID LPAREN argument_list RPAREN\n");
        

        SymbolInfo* sym = symbolTable->lookUp($ID.text);
        if(sym==NULL){
            writeIntoErrorFile("Error at line "+ std::to_string(lineNo) +": Undefined function "+$ID.text+"\n");
            writeIntoparserLogFile("Error at line "+ std::to_string(lineNo) +": Undefined function "+$ID.text+"\n");
            syntaxErrorCount++;
            $type=" ";

        }else if(sym->getIDType() == "function"){

            $type=sym->getRet();

            vector<string> args = splitString($al.text,',');
            vector<string> original_args = sym->getArgList();

            
            if(args.size() != sym->getArgumentNo()){
                
                writeIntoErrorFile("Error at line "+ std::to_string(lineNo) +": Total number of arguments mismatch with declaration in function "+$ID.text+"\n");
                writeIntoparserLogFile("Error at line "+ std::to_string(lineNo) +": Total number of arguments mismatch with declaration in function "+$ID.text+"\n");
                syntaxErrorCount++;

            }else{
                for(int i=0;i<args.size();i++){
                        if(isInteger(args[i])){
                            if(original_args[0].find("int") == std::string::npos){
                                
                                writeIntoErrorFile("Error at line "+ std::to_string(lineNo) +": "+std::to_string(i+1)+"th argument mismatch in function "+$ID.text+"\n");
                                writeIntoparserLogFile("Error at line "+ std::to_string(lineNo) +": "+std::to_string(i+1)+"th argument mismatch in function "+$ID.text+"\n");
                                syntaxErrorCount++;
                                break;

                            }   
                        }else if(args[0].find(".") != std::string::npos){
                            if(original_args[0].find("float") == std::string::npos){

                                writeIntoErrorFile("Error at line "+ std::to_string(lineNo) +": "+std::to_string(i+1)+"th argument mismatch in function "+$ID.text+"\n");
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
        $type=" ";
        std::string name = $v.text+$INCOP.text;
        int lineNo = $v.start->getLine();
        writeIntoparserLogFile("Line " + std::to_string(lineNo) + ": factor : variable INCOP\n");
        writeIntoparserLogFile(name+"\n");

    } 
	| v=variable DECOP {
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
            std::string name = $left.text+$op.text+$right.text;
            int lineNo = $left.start->getLine();
            writeIntoparserLogFile("Line " + std::to_string(lineNo) + ": arguments : arguments COMMA logic_expression\n");
            writeIntoparserLogFile(name+"\n");

        }
		
		  | l=logic_expression {
            std::string name = $l.text;
            int lineNo = $l.start->getLine();
            writeIntoparserLogFile("Line " + std::to_string(lineNo) + ": arguments : logic_expression\n");
            writeIntoparserLogFile(name+"\n");
            }
	      ;  


               