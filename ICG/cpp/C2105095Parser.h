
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


// Generated from C2105095Parser.g4 by ANTLR 4.13.2

#pragma once


#include "antlr4-runtime.h"




class  C2105095Parser : public antlr4::Parser {
public:
  enum {
    LINE_COMMENT = 1, BLOCK_COMMENT = 2, STRING = 3, WS = 4, IF = 5, ELSE = 6, 
    FOR = 7, WHILE = 8, PRINTLN = 9, RETURN = 10, INT = 11, FLOAT = 12, 
    VOID = 13, LPAREN = 14, RPAREN = 15, LCURL = 16, RCURL = 17, LTHIRD = 18, 
    RTHIRD = 19, SEMICOLON = 20, COMMA = 21, ADDOP = 22, SUBOP = 23, MULOP = 24, 
    INCOP = 25, DECOP = 26, NOT = 27, RELOP = 28, LOGICOP = 29, ASSIGNOP = 30, 
    ID = 31, CONST_INT = 32, CONST_FLOAT = 33, UNRECOGNIZED = 34
  };

  enum {
    RuleStart = 0, RuleProgram = 1, RuleUnit = 2, RuleFunc_declaration = 3, 
    RuleFunc_definition = 4, RuleParameter_list = 5, RuleCompound_statement = 6, 
    RuleVar_declaration = 7, RuleType_specifier = 8, RuleDeclaration_list = 9, 
    RuleStatements = 10, RuleStatement = 11, RuleExpression_statement = 12, 
    RuleVariable = 13, RuleExpression = 14, RuleLogic_expression = 15, RuleRel_expression = 16, 
    RuleSimple_expression = 17, RuleTerm = 18, RuleUnary_expression = 19, 
    RuleFactor = 20, RuleArgument_list = 21, RuleArguments = 22
  };

  explicit C2105095Parser(antlr4::TokenStream *input);

  C2105095Parser(antlr4::TokenStream *input, const antlr4::atn::ParserATNSimulatorOptions &options);

  ~C2105095Parser() override;

  std::string getGrammarFileName() const override;

  const antlr4::atn::ATN& getATN() const override;

  const std::vector<std::string>& getRuleNames() const override;

  const antlr4::dfa::Vocabulary& getVocabulary() const override;

  antlr4::atn::SerializedATNView getSerializedATN() const override;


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

      void assemblyFile(const std::string message) {
          if (!errorFile) {
              std::cout << "Error opening errorFile.txt" << std::endl;
              return;
          }
          errorFile << message << std::endl;
          errorFile.flush();
      }


  class StartContext;
  class ProgramContext;
  class UnitContext;
  class Func_declarationContext;
  class Func_definitionContext;
  class Parameter_listContext;
  class Compound_statementContext;
  class Var_declarationContext;
  class Type_specifierContext;
  class Declaration_listContext;
  class StatementsContext;
  class StatementContext;
  class Expression_statementContext;
  class VariableContext;
  class ExpressionContext;
  class Logic_expressionContext;
  class Rel_expressionContext;
  class Simple_expressionContext;
  class TermContext;
  class Unary_expressionContext;
  class FactorContext;
  class Argument_listContext;
  class ArgumentsContext; 

  class  StartContext : public antlr4::ParserRuleContext {
  public:
    C2105095Parser::ProgramContext *programContext = nullptr;
    StartContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    ProgramContext *program();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;
   
  };

  StartContext* start();

  class  ProgramContext : public antlr4::ParserRuleContext {
  public:
    std::string format;
    C2105095Parser::ProgramContext *p = nullptr;
    C2105095Parser::UnitContext *u = nullptr;
    ProgramContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    UnitContext *unit();
    ProgramContext *program();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;
   
  };

  ProgramContext* program();
  ProgramContext* program(int precedence);
  class  UnitContext : public antlr4::ParserRuleContext {
  public:
    std::string format;
    C2105095Parser::Var_declarationContext *v = nullptr;
    C2105095Parser::Func_declarationContext *f = nullptr;
    C2105095Parser::Func_definitionContext *fd = nullptr;
    UnitContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Var_declarationContext *var_declaration();
    Func_declarationContext *func_declaration();
    Func_definitionContext *func_definition();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;
   
  };

  UnitContext* unit();

  class  Func_declarationContext : public antlr4::ParserRuleContext {
  public:
    std::string format;
    C2105095Parser::Type_specifierContext *t = nullptr;
    antlr4::Token *idToken = nullptr;
    antlr4::Token *lparenToken = nullptr;
    C2105095Parser::Parameter_listContext *p = nullptr;
    antlr4::Token *rparenToken = nullptr;
    antlr4::Token *semicolonToken = nullptr;
    Func_declarationContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *ID();
    antlr4::tree::TerminalNode *LPAREN();
    antlr4::tree::TerminalNode *RPAREN();
    antlr4::tree::TerminalNode *SEMICOLON();
    Type_specifierContext *type_specifier();
    Parameter_listContext *parameter_list();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;
   
  };

  Func_declarationContext* func_declaration();

  class  Func_definitionContext : public antlr4::ParserRuleContext {
  public:
    std::string format;
    C2105095Parser::Type_specifierContext *t = nullptr;
    antlr4::Token *idToken = nullptr;
    antlr4::Token *lparenToken = nullptr;
    C2105095Parser::Parameter_listContext *p = nullptr;
    antlr4::Token *rparenToken = nullptr;
    C2105095Parser::Compound_statementContext *c = nullptr;
    Func_definitionContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *ID();
    antlr4::tree::TerminalNode *LPAREN();
    antlr4::tree::TerminalNode *RPAREN();
    Type_specifierContext *type_specifier();
    Parameter_listContext *parameter_list();
    Compound_statementContext *compound_statement();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;
   
  };

  Func_definitionContext* func_definition();

  class  Parameter_listContext : public antlr4::ParserRuleContext {
  public:
    std::string format;
    int argumentNo;
    C2105095Parser::Parameter_listContext *p = nullptr;
    C2105095Parser::Type_specifierContext *t = nullptr;
    antlr4::Token *i = nullptr;
    antlr4::Token *op = nullptr;
    Parameter_listContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Type_specifierContext *type_specifier();
    antlr4::tree::TerminalNode *ID();
    Parameter_listContext *parameter_list();
    antlr4::tree::TerminalNode *COMMA();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;
   
  };

  Parameter_listContext* parameter_list();
  Parameter_listContext* parameter_list(int precedence);
  class  Compound_statementContext : public antlr4::ParserRuleContext {
  public:
    std::string format;
    bool isReturn;
    antlr4::Token *l = nullptr;
    C2105095Parser::StatementsContext *s = nullptr;
    antlr4::Token *r = nullptr;
    Compound_statementContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *LCURL();
    StatementsContext *statements();
    antlr4::tree::TerminalNode *RCURL();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;
   
  };

  Compound_statementContext* compound_statement();

  class  Var_declarationContext : public antlr4::ParserRuleContext {
  public:
    std::string format;
    C2105095Parser::Type_specifierContext *t = nullptr;
    C2105095Parser::Declaration_listContext *dl = nullptr;
    antlr4::Token *sm = nullptr;
    Var_declarationContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Type_specifierContext *type_specifier();
    Declaration_listContext *declaration_list();
    antlr4::tree::TerminalNode *SEMICOLON();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;
   
  };

  Var_declarationContext* var_declaration();

  class  Type_specifierContext : public antlr4::ParserRuleContext {
  public:
    std::string name_line;
    antlr4::Token *intToken = nullptr;
    antlr4::Token *floatToken = nullptr;
    antlr4::Token *voidToken = nullptr;
    Type_specifierContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *INT();
    antlr4::tree::TerminalNode *FLOAT();
    antlr4::tree::TerminalNode *VOID();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;
   
  };

  Type_specifierContext* type_specifier();

  class  Declaration_listContext : public antlr4::ParserRuleContext {
  public:
    std::string format;
    C2105095Parser::Declaration_listContext *dl = nullptr;
    antlr4::Token *idToken = nullptr;
    antlr4::Token *lthirdToken = nullptr;
    antlr4::Token *const_intToken = nullptr;
    antlr4::Token *rthirdToken = nullptr;
    antlr4::Token *commaToken = nullptr;
    Declaration_listContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *ID();
    antlr4::tree::TerminalNode *LTHIRD();
    antlr4::tree::TerminalNode *CONST_INT();
    antlr4::tree::TerminalNode *RTHIRD();
    antlr4::tree::TerminalNode *COMMA();
    Declaration_listContext *declaration_list();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;
   
  };

  Declaration_listContext* declaration_list();
  Declaration_listContext* declaration_list(int precedence);
  class  StatementsContext : public antlr4::ParserRuleContext {
  public:
    std::string format;
    bool isReturn;
    C2105095Parser::StatementsContext *left = nullptr;
    C2105095Parser::StatementContext *s = nullptr;
    C2105095Parser::StatementContext *right = nullptr;
    StatementsContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    StatementContext *statement();
    StatementsContext *statements();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;
   
  };

  StatementsContext* statements();
  StatementsContext* statements(int precedence);
  class  StatementContext : public antlr4::ParserRuleContext {
  public:
    std::string format;
    bool isReturn;
    C2105095Parser::Var_declarationContext *v = nullptr;
    C2105095Parser::Expression_statementContext *e = nullptr;
    C2105095Parser::Compound_statementContext *c = nullptr;
    antlr4::Token *forToken = nullptr;
    antlr4::Token *lparenToken = nullptr;
    C2105095Parser::Expression_statementContext *ex1 = nullptr;
    C2105095Parser::Expression_statementContext *ex2 = nullptr;
    C2105095Parser::ExpressionContext *ex = nullptr;
    antlr4::Token *rparenToken = nullptr;
    C2105095Parser::StatementContext *s = nullptr;
    antlr4::Token *ifToken = nullptr;
    C2105095Parser::StatementContext *s1 = nullptr;
    antlr4::Token *elseToken = nullptr;
    C2105095Parser::StatementContext *s2 = nullptr;
    antlr4::Token *whileToken = nullptr;
    antlr4::Token *printlnToken = nullptr;
    antlr4::Token *idToken = nullptr;
    antlr4::Token *semicolonToken = nullptr;
    antlr4::Token *returnToken = nullptr;
    StatementContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Var_declarationContext *var_declaration();
    std::vector<Expression_statementContext *> expression_statement();
    Expression_statementContext* expression_statement(size_t i);
    Compound_statementContext *compound_statement();
    antlr4::tree::TerminalNode *FOR();
    antlr4::tree::TerminalNode *LPAREN();
    antlr4::tree::TerminalNode *RPAREN();
    ExpressionContext *expression();
    std::vector<StatementContext *> statement();
    StatementContext* statement(size_t i);
    antlr4::tree::TerminalNode *IF();
    antlr4::tree::TerminalNode *ELSE();
    antlr4::tree::TerminalNode *WHILE();
    antlr4::tree::TerminalNode *PRINTLN();
    antlr4::tree::TerminalNode *ID();
    antlr4::tree::TerminalNode *SEMICOLON();
    antlr4::tree::TerminalNode *RETURN();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;
   
  };

  StatementContext* statement();

  class  Expression_statementContext : public antlr4::ParserRuleContext {
  public:
    std::string format;
    antlr4::Token *op = nullptr;
    C2105095Parser::ExpressionContext *e = nullptr;
    Expression_statementContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *SEMICOLON();
    ExpressionContext *expression();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;
   
  };

  Expression_statementContext* expression_statement();

  class  VariableContext : public antlr4::ParserRuleContext {
  public:
    std::string format;
    antlr4::Token *idToken = nullptr;
    antlr4::Token *lthirdToken = nullptr;
    C2105095Parser::ExpressionContext *e = nullptr;
    antlr4::Token *rthirdToken = nullptr;
    VariableContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *ID();
    antlr4::tree::TerminalNode *LTHIRD();
    antlr4::tree::TerminalNode *RTHIRD();
    ExpressionContext *expression();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;
   
  };

  VariableContext* variable();

  class  ExpressionContext : public antlr4::ParserRuleContext {
  public:
    std::string format;
    std::string trueLabel;
    std::string falseLabel;
    std::string normalLabel;
    std::string sign;
    C2105095Parser::Logic_expressionContext *l = nullptr;
    C2105095Parser::VariableContext *v = nullptr;
    antlr4::Token *op = nullptr;
    ExpressionContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Logic_expressionContext *logic_expression();
    VariableContext *variable();
    antlr4::tree::TerminalNode *ASSIGNOP();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;
   
  };

  ExpressionContext* expression();

  class  Logic_expressionContext : public antlr4::ParserRuleContext {
  public:
    std::string type;
    std::string format;
    std::string trueLabel;
    std::string falseLabel;
    std::string normalLabel;
    std::string sign;
    C2105095Parser::Rel_expressionContext *r = nullptr;
    C2105095Parser::Rel_expressionContext *left = nullptr;
    antlr4::Token *logicopToken = nullptr;
    C2105095Parser::Rel_expressionContext *right = nullptr;
    Logic_expressionContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    std::vector<Rel_expressionContext *> rel_expression();
    Rel_expressionContext* rel_expression(size_t i);
    antlr4::tree::TerminalNode *LOGICOP();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;
   
  };

  Logic_expressionContext* logic_expression();

  class  Rel_expressionContext : public antlr4::ParserRuleContext {
  public:
    std::string type;
    std::string format;
    std::string trueLabel;
    std::string falseLabel;
    std::string normalLabel;
    std::string sign;
    C2105095Parser::Simple_expressionContext *s = nullptr;
    C2105095Parser::Simple_expressionContext *left = nullptr;
    antlr4::Token *relopToken = nullptr;
    C2105095Parser::Simple_expressionContext *right = nullptr;
    Rel_expressionContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    std::vector<Simple_expressionContext *> simple_expression();
    Simple_expressionContext* simple_expression(size_t i);
    antlr4::tree::TerminalNode *RELOP();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;
   
  };

  Rel_expressionContext* rel_expression();

  class  Simple_expressionContext : public antlr4::ParserRuleContext {
  public:
    std::string type;
    C2105095Parser::Simple_expressionContext *s = nullptr;
    C2105095Parser::TermContext *t = nullptr;
    antlr4::Token *op = nullptr;
    Simple_expressionContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    TermContext *term();
    Simple_expressionContext *simple_expression();
    antlr4::tree::TerminalNode *ADDOP();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;
   
  };

  Simple_expressionContext* simple_expression();
  Simple_expressionContext* simple_expression(int precedence);
  class  TermContext : public antlr4::ParserRuleContext {
  public:
    std::string type;
    C2105095Parser::TermContext *t = nullptr;
    C2105095Parser::Unary_expressionContext *u = nullptr;
    antlr4::Token *op = nullptr;
    TermContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Unary_expressionContext *unary_expression();
    TermContext *term();
    antlr4::tree::TerminalNode *MULOP();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;
   
  };

  TermContext* term();
  TermContext* term(int precedence);
  class  Unary_expressionContext : public antlr4::ParserRuleContext {
  public:
    std::string type;
    antlr4::Token *op = nullptr;
    C2105095Parser::Unary_expressionContext *u = nullptr;
    C2105095Parser::FactorContext *f = nullptr;
    Unary_expressionContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *ADDOP();
    Unary_expressionContext *unary_expression();
    antlr4::tree::TerminalNode *NOT();
    FactorContext *factor();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;
   
  };

  Unary_expressionContext* unary_expression();

  class  FactorContext : public antlr4::ParserRuleContext {
  public:
    std::string type;
    C2105095Parser::VariableContext *v = nullptr;
    antlr4::Token *idToken = nullptr;
    antlr4::Token *lparenToken = nullptr;
    C2105095Parser::Argument_listContext *al = nullptr;
    antlr4::Token *rparenToken = nullptr;
    C2105095Parser::ExpressionContext *e = nullptr;
    antlr4::Token *const_intToken = nullptr;
    antlr4::Token *const_floatToken = nullptr;
    antlr4::Token *incopToken = nullptr;
    antlr4::Token *decopToken = nullptr;
    FactorContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    VariableContext *variable();
    antlr4::tree::TerminalNode *ID();
    antlr4::tree::TerminalNode *LPAREN();
    antlr4::tree::TerminalNode *RPAREN();
    Argument_listContext *argument_list();
    ExpressionContext *expression();
    antlr4::tree::TerminalNode *CONST_INT();
    antlr4::tree::TerminalNode *CONST_FLOAT();
    antlr4::tree::TerminalNode *INCOP();
    antlr4::tree::TerminalNode *DECOP();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;
   
  };

  FactorContext* factor();

  class  Argument_listContext : public antlr4::ParserRuleContext {
  public:
    C2105095Parser::ArgumentsContext *a = nullptr;
    Argument_listContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    ArgumentsContext *arguments();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;
   
  };

  Argument_listContext* argument_list();

  class  ArgumentsContext : public antlr4::ParserRuleContext {
  public:
    C2105095Parser::ArgumentsContext *left = nullptr;
    C2105095Parser::Logic_expressionContext *l = nullptr;
    antlr4::Token *op = nullptr;
    C2105095Parser::Logic_expressionContext *right = nullptr;
    ArgumentsContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Logic_expressionContext *logic_expression();
    ArgumentsContext *arguments();
    antlr4::tree::TerminalNode *COMMA();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;
   
  };

  ArgumentsContext* arguments();
  ArgumentsContext* arguments(int precedence);

  bool sempred(antlr4::RuleContext *_localctx, size_t ruleIndex, size_t predicateIndex) override;

  bool programSempred(ProgramContext *_localctx, size_t predicateIndex);
  bool parameter_listSempred(Parameter_listContext *_localctx, size_t predicateIndex);
  bool declaration_listSempred(Declaration_listContext *_localctx, size_t predicateIndex);
  bool statementsSempred(StatementsContext *_localctx, size_t predicateIndex);
  bool simple_expressionSempred(Simple_expressionContext *_localctx, size_t predicateIndex);
  bool termSempred(TermContext *_localctx, size_t predicateIndex);
  bool argumentsSempred(ArgumentsContext *_localctx, size_t predicateIndex);

  // By default the static state used to implement the parser is lazily initialized during the first
  // call to the constructor. You can call this function if you wish to initialize the static state
  // ahead of time.
  static void initialize();

private:
};

