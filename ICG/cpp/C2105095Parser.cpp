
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


#include "C2105095ParserListener.h"

#include "C2105095Parser.h"


using namespace antlrcpp;

using namespace antlr4;

namespace {

struct C2105095ParserStaticData final {
  C2105095ParserStaticData(std::vector<std::string> ruleNames,
                        std::vector<std::string> literalNames,
                        std::vector<std::string> symbolicNames)
      : ruleNames(std::move(ruleNames)), literalNames(std::move(literalNames)),
        symbolicNames(std::move(symbolicNames)),
        vocabulary(this->literalNames, this->symbolicNames) {}

  C2105095ParserStaticData(const C2105095ParserStaticData&) = delete;
  C2105095ParserStaticData(C2105095ParserStaticData&&) = delete;
  C2105095ParserStaticData& operator=(const C2105095ParserStaticData&) = delete;
  C2105095ParserStaticData& operator=(C2105095ParserStaticData&&) = delete;

  std::vector<antlr4::dfa::DFA> decisionToDFA;
  antlr4::atn::PredictionContextCache sharedContextCache;
  const std::vector<std::string> ruleNames;
  const std::vector<std::string> literalNames;
  const std::vector<std::string> symbolicNames;
  const antlr4::dfa::Vocabulary vocabulary;
  antlr4::atn::SerializedATNView serializedATN;
  std::unique_ptr<antlr4::atn::ATN> atn;
};

::antlr4::internal::OnceFlag c2105095parserParserOnceFlag;
#if ANTLR4_USE_THREAD_LOCAL_CACHE
static thread_local
#endif
std::unique_ptr<C2105095ParserStaticData> c2105095parserParserStaticData = nullptr;

void c2105095parserParserInitialize() {
#if ANTLR4_USE_THREAD_LOCAL_CACHE
  if (c2105095parserParserStaticData != nullptr) {
    return;
  }
#else
  assert(c2105095parserParserStaticData == nullptr);
#endif
  auto staticData = std::make_unique<C2105095ParserStaticData>(
    std::vector<std::string>{
      "start", "program", "unit", "func_declaration", "func_definition", 
      "parameter_list", "compound_statement", "var_declaration", "type_specifier", 
      "declaration_list", "statements", "statement", "expression_statement", 
      "variable", "expression", "logic_expression", "rel_expression", "simple_expression", 
      "term", "unary_expression", "factor", "argument_list", "arguments"
    },
    std::vector<std::string>{
      "", "", "", "", "", "'if'", "'else'", "'for'", "'while'", "'println'", 
      "'return'", "'int'", "'float'", "'void'", "'('", "')'", "'{'", "'}'", 
      "'['", "']'", "';'", "','", "", "", "", "'++'", "'--'", "'!'", "", 
      "", "'='"
    },
    std::vector<std::string>{
      "", "LINE_COMMENT", "BLOCK_COMMENT", "STRING", "WS", "IF", "ELSE", 
      "FOR", "WHILE", "PRINTLN", "RETURN", "INT", "FLOAT", "VOID", "LPAREN", 
      "RPAREN", "LCURL", "RCURL", "LTHIRD", "RTHIRD", "SEMICOLON", "COMMA", 
      "ADDOP", "SUBOP", "MULOP", "INCOP", "DECOP", "NOT", "RELOP", "LOGICOP", 
      "ASSIGNOP", "ID", "CONST_INT", "CONST_FLOAT", "UNRECOGNIZED"
    }
  );
  static const int32_t serializedATNSegment[] = {
  	4,1,34,405,2,0,7,0,2,1,7,1,2,2,7,2,2,3,7,3,2,4,7,4,2,5,7,5,2,6,7,6,2,
  	7,7,7,2,8,7,8,2,9,7,9,2,10,7,10,2,11,7,11,2,12,7,12,2,13,7,13,2,14,7,
  	14,2,15,7,15,2,16,7,16,2,17,7,17,2,18,7,18,2,19,7,19,2,20,7,20,2,21,7,
  	21,2,22,7,22,1,0,1,0,1,0,1,0,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,5,1,59,8,
  	1,10,1,12,1,62,9,1,1,2,1,2,1,2,1,2,1,2,1,2,1,2,1,2,1,2,3,2,73,8,2,1,3,
  	1,3,1,3,1,3,1,3,1,3,1,3,1,3,1,3,1,3,1,3,1,3,1,3,1,3,1,3,1,3,3,3,91,8,
  	3,1,4,1,4,1,4,1,4,1,4,1,4,1,4,1,4,1,4,1,4,1,4,1,4,1,4,1,4,1,4,1,4,1,4,
  	1,4,3,4,111,8,4,1,5,1,5,1,5,1,5,1,5,1,5,1,5,1,5,3,5,121,8,5,1,5,1,5,1,
  	5,1,5,1,5,1,5,1,5,1,5,1,5,1,5,1,5,5,5,134,8,5,10,5,12,5,137,9,5,1,6,1,
  	6,1,6,1,6,1,6,1,6,1,6,1,6,1,6,1,6,3,6,149,8,6,1,7,1,7,1,7,1,7,1,7,1,8,
  	1,8,1,8,1,8,1,8,1,8,3,8,162,8,8,1,9,1,9,1,9,1,9,1,9,1,9,1,9,1,9,1,9,3,
  	9,173,8,9,1,9,1,9,1,9,1,9,1,9,1,9,1,9,1,9,1,9,1,9,1,9,1,9,5,9,187,8,9,
  	10,9,12,9,190,9,9,1,10,1,10,1,10,1,10,1,10,1,10,1,10,1,10,5,10,200,8,
  	10,10,10,12,10,203,9,10,1,11,1,11,1,11,1,11,1,11,1,11,1,11,1,11,1,11,
  	1,11,1,11,1,11,1,11,1,11,1,11,1,11,1,11,1,11,1,11,1,11,1,11,1,11,1,11,
  	1,11,1,11,1,11,1,11,1,11,1,11,1,11,1,11,1,11,1,11,1,11,1,11,1,11,1,11,
  	1,11,1,11,1,11,1,11,1,11,1,11,1,11,1,11,1,11,1,11,1,11,1,11,1,11,1,11,
  	1,11,1,11,1,11,1,11,1,11,1,11,1,11,1,11,3,11,264,8,11,1,12,1,12,1,12,
  	1,12,1,12,1,12,3,12,272,8,12,1,13,1,13,1,13,1,13,1,13,1,13,1,13,1,13,
  	3,13,282,8,13,1,14,1,14,1,14,1,14,1,14,1,14,1,14,1,14,3,14,292,8,14,1,
  	15,1,15,1,15,1,15,1,15,1,15,1,15,1,15,1,15,1,15,3,15,304,8,15,1,16,1,
  	16,1,16,1,16,1,16,1,16,1,16,1,16,3,16,314,8,16,1,17,1,17,1,17,1,17,1,
  	17,1,17,1,17,1,17,1,17,5,17,325,8,17,10,17,12,17,328,9,17,1,18,1,18,1,
  	18,1,18,1,18,1,18,1,18,1,18,1,18,5,18,339,8,18,10,18,12,18,342,9,18,1,
  	19,1,19,1,19,1,19,1,19,1,19,1,19,1,19,1,19,1,19,1,19,3,19,355,8,19,1,
  	20,1,20,1,20,1,20,1,20,1,20,1,20,1,20,1,20,1,20,1,20,1,20,1,20,1,20,1,
  	20,1,20,1,20,1,20,1,20,1,20,1,20,1,20,1,20,1,20,1,20,1,20,3,20,383,8,
  	20,1,21,1,21,1,21,1,21,3,21,389,8,21,1,22,1,22,1,22,1,22,1,22,1,22,1,
  	22,1,22,1,22,5,22,400,8,22,10,22,12,22,403,9,22,1,22,0,7,2,10,18,20,34,
  	36,44,23,0,2,4,6,8,10,12,14,16,18,20,22,24,26,28,30,32,34,36,38,40,42,
  	44,0,0,421,0,46,1,0,0,0,2,50,1,0,0,0,4,72,1,0,0,0,6,90,1,0,0,0,8,110,
  	1,0,0,0,10,120,1,0,0,0,12,148,1,0,0,0,14,150,1,0,0,0,16,161,1,0,0,0,18,
  	172,1,0,0,0,20,191,1,0,0,0,22,263,1,0,0,0,24,271,1,0,0,0,26,281,1,0,0,
  	0,28,291,1,0,0,0,30,303,1,0,0,0,32,313,1,0,0,0,34,315,1,0,0,0,36,329,
  	1,0,0,0,38,354,1,0,0,0,40,382,1,0,0,0,42,388,1,0,0,0,44,390,1,0,0,0,46,
  	47,6,0,-1,0,47,48,3,2,1,0,48,49,6,0,-1,0,49,1,1,0,0,0,50,51,6,1,-1,0,
  	51,52,3,4,2,0,52,53,6,1,-1,0,53,60,1,0,0,0,54,55,10,2,0,0,55,56,3,4,2,
  	0,56,57,6,1,-1,0,57,59,1,0,0,0,58,54,1,0,0,0,59,62,1,0,0,0,60,58,1,0,
  	0,0,60,61,1,0,0,0,61,3,1,0,0,0,62,60,1,0,0,0,63,64,3,14,7,0,64,65,6,2,
  	-1,0,65,73,1,0,0,0,66,67,3,6,3,0,67,68,6,2,-1,0,68,73,1,0,0,0,69,70,3,
  	8,4,0,70,71,6,2,-1,0,71,73,1,0,0,0,72,63,1,0,0,0,72,66,1,0,0,0,72,69,
  	1,0,0,0,73,5,1,0,0,0,74,75,3,16,8,0,75,76,5,31,0,0,76,77,5,14,0,0,77,
  	78,3,10,5,0,78,79,5,15,0,0,79,80,5,20,0,0,80,81,6,3,-1,0,81,91,1,0,0,
  	0,82,83,3,16,8,0,83,84,5,31,0,0,84,85,6,3,-1,0,85,86,5,14,0,0,86,87,5,
  	15,0,0,87,88,5,20,0,0,88,89,6,3,-1,0,89,91,1,0,0,0,90,74,1,0,0,0,90,82,
  	1,0,0,0,91,7,1,0,0,0,92,93,3,16,8,0,93,94,5,31,0,0,94,95,6,4,-1,0,95,
  	96,5,14,0,0,96,97,3,10,5,0,97,98,6,4,-1,0,98,99,5,15,0,0,99,100,3,12,
  	6,0,100,101,6,4,-1,0,101,111,1,0,0,0,102,103,3,16,8,0,103,104,5,31,0,
  	0,104,105,6,4,-1,0,105,106,5,14,0,0,106,107,5,15,0,0,107,108,3,12,6,0,
  	108,109,6,4,-1,0,109,111,1,0,0,0,110,92,1,0,0,0,110,102,1,0,0,0,111,9,
  	1,0,0,0,112,113,6,5,-1,0,113,114,3,16,8,0,114,115,5,31,0,0,115,116,6,
  	5,-1,0,116,121,1,0,0,0,117,118,3,16,8,0,118,119,6,5,-1,0,119,121,1,0,
  	0,0,120,112,1,0,0,0,120,117,1,0,0,0,121,135,1,0,0,0,122,123,10,4,0,0,
  	123,124,5,21,0,0,124,125,3,16,8,0,125,126,5,31,0,0,126,127,6,5,-1,0,127,
  	134,1,0,0,0,128,129,10,3,0,0,129,130,5,21,0,0,130,131,3,16,8,0,131,132,
  	6,5,-1,0,132,134,1,0,0,0,133,122,1,0,0,0,133,128,1,0,0,0,134,137,1,0,
  	0,0,135,133,1,0,0,0,135,136,1,0,0,0,136,11,1,0,0,0,137,135,1,0,0,0,138,
  	139,5,16,0,0,139,140,6,6,-1,0,140,141,3,20,10,0,141,142,5,17,0,0,142,
  	143,6,6,-1,0,143,149,1,0,0,0,144,145,5,16,0,0,145,146,6,6,-1,0,146,147,
  	5,17,0,0,147,149,6,6,-1,0,148,138,1,0,0,0,148,144,1,0,0,0,149,13,1,0,
  	0,0,150,151,3,16,8,0,151,152,3,18,9,0,152,153,5,20,0,0,153,154,6,7,-1,
  	0,154,15,1,0,0,0,155,156,5,11,0,0,156,162,6,8,-1,0,157,158,5,12,0,0,158,
  	162,6,8,-1,0,159,160,5,13,0,0,160,162,6,8,-1,0,161,155,1,0,0,0,161,157,
  	1,0,0,0,161,159,1,0,0,0,162,17,1,0,0,0,163,164,6,9,-1,0,164,165,5,31,
  	0,0,165,173,6,9,-1,0,166,167,5,31,0,0,167,168,6,9,-1,0,168,169,5,18,0,
  	0,169,170,5,32,0,0,170,171,5,19,0,0,171,173,6,9,-1,0,172,163,1,0,0,0,
  	172,166,1,0,0,0,173,188,1,0,0,0,174,175,10,4,0,0,175,176,5,21,0,0,176,
  	177,5,31,0,0,177,187,6,9,-1,0,178,179,10,3,0,0,179,180,5,21,0,0,180,181,
  	5,31,0,0,181,182,6,9,-1,0,182,183,5,18,0,0,183,184,5,32,0,0,184,185,5,
  	19,0,0,185,187,6,9,-1,0,186,174,1,0,0,0,186,178,1,0,0,0,187,190,1,0,0,
  	0,188,186,1,0,0,0,188,189,1,0,0,0,189,19,1,0,0,0,190,188,1,0,0,0,191,
  	192,6,10,-1,0,192,193,3,22,11,0,193,194,6,10,-1,0,194,201,1,0,0,0,195,
  	196,10,1,0,0,196,197,3,22,11,0,197,198,6,10,-1,0,198,200,1,0,0,0,199,
  	195,1,0,0,0,200,203,1,0,0,0,201,199,1,0,0,0,201,202,1,0,0,0,202,21,1,
  	0,0,0,203,201,1,0,0,0,204,205,3,14,7,0,205,206,6,11,-1,0,206,264,1,0,
  	0,0,207,208,3,24,12,0,208,209,6,11,-1,0,209,264,1,0,0,0,210,211,3,12,
  	6,0,211,212,6,11,-1,0,212,264,1,0,0,0,213,214,5,7,0,0,214,215,5,14,0,
  	0,215,216,3,24,12,0,216,217,3,24,12,0,217,218,6,11,-1,0,218,219,3,28,
  	14,0,219,220,5,15,0,0,220,221,6,11,-1,0,221,222,3,22,11,0,222,223,6,11,
  	-1,0,223,264,1,0,0,0,224,225,5,5,0,0,225,226,5,14,0,0,226,227,3,28,14,
  	0,227,228,6,11,-1,0,228,229,5,15,0,0,229,230,3,22,11,0,230,231,6,11,-1,
  	0,231,264,1,0,0,0,232,233,5,5,0,0,233,234,5,14,0,0,234,235,3,28,14,0,
  	235,236,6,11,-1,0,236,237,5,15,0,0,237,238,3,22,11,0,238,239,6,11,-1,
  	0,239,240,5,6,0,0,240,241,3,22,11,0,241,242,6,11,-1,0,242,264,1,0,0,0,
  	243,244,5,8,0,0,244,245,5,14,0,0,245,246,6,11,-1,0,246,247,3,28,14,0,
  	247,248,6,11,-1,0,248,249,5,15,0,0,249,250,3,22,11,0,250,251,6,11,-1,
  	0,251,264,1,0,0,0,252,253,5,9,0,0,253,254,5,14,0,0,254,255,5,31,0,0,255,
  	256,5,15,0,0,256,257,5,20,0,0,257,264,6,11,-1,0,258,259,5,10,0,0,259,
  	260,3,28,14,0,260,261,5,20,0,0,261,262,6,11,-1,0,262,264,1,0,0,0,263,
  	204,1,0,0,0,263,207,1,0,0,0,263,210,1,0,0,0,263,213,1,0,0,0,263,224,1,
  	0,0,0,263,232,1,0,0,0,263,243,1,0,0,0,263,252,1,0,0,0,263,258,1,0,0,0,
  	264,23,1,0,0,0,265,266,5,20,0,0,266,272,6,12,-1,0,267,268,3,28,14,0,268,
  	269,5,20,0,0,269,270,6,12,-1,0,270,272,1,0,0,0,271,265,1,0,0,0,271,267,
  	1,0,0,0,272,25,1,0,0,0,273,274,5,31,0,0,274,282,6,13,-1,0,275,276,5,31,
  	0,0,276,277,5,18,0,0,277,278,3,28,14,0,278,279,5,19,0,0,279,280,6,13,
  	-1,0,280,282,1,0,0,0,281,273,1,0,0,0,281,275,1,0,0,0,282,27,1,0,0,0,283,
  	284,3,30,15,0,284,285,6,14,-1,0,285,292,1,0,0,0,286,287,3,26,13,0,287,
  	288,5,30,0,0,288,289,3,30,15,0,289,290,6,14,-1,0,290,292,1,0,0,0,291,
  	283,1,0,0,0,291,286,1,0,0,0,292,29,1,0,0,0,293,294,3,32,16,0,294,295,
  	6,15,-1,0,295,304,1,0,0,0,296,297,3,32,16,0,297,298,6,15,-1,0,298,299,
  	5,29,0,0,299,300,6,15,-1,0,300,301,3,32,16,0,301,302,6,15,-1,0,302,304,
  	1,0,0,0,303,293,1,0,0,0,303,296,1,0,0,0,304,31,1,0,0,0,305,306,3,34,17,
  	0,306,307,6,16,-1,0,307,314,1,0,0,0,308,309,3,34,17,0,309,310,5,28,0,
  	0,310,311,3,34,17,0,311,312,6,16,-1,0,312,314,1,0,0,0,313,305,1,0,0,0,
  	313,308,1,0,0,0,314,33,1,0,0,0,315,316,6,17,-1,0,316,317,3,36,18,0,317,
  	318,6,17,-1,0,318,326,1,0,0,0,319,320,10,1,0,0,320,321,5,22,0,0,321,322,
  	3,36,18,0,322,323,6,17,-1,0,323,325,1,0,0,0,324,319,1,0,0,0,325,328,1,
  	0,0,0,326,324,1,0,0,0,326,327,1,0,0,0,327,35,1,0,0,0,328,326,1,0,0,0,
  	329,330,6,18,-1,0,330,331,3,38,19,0,331,332,6,18,-1,0,332,340,1,0,0,0,
  	333,334,10,1,0,0,334,335,5,24,0,0,335,336,3,38,19,0,336,337,6,18,-1,0,
  	337,339,1,0,0,0,338,333,1,0,0,0,339,342,1,0,0,0,340,338,1,0,0,0,340,341,
  	1,0,0,0,341,37,1,0,0,0,342,340,1,0,0,0,343,344,5,22,0,0,344,345,3,38,
  	19,0,345,346,6,19,-1,0,346,355,1,0,0,0,347,348,5,27,0,0,348,349,3,38,
  	19,0,349,350,6,19,-1,0,350,355,1,0,0,0,351,352,3,40,20,0,352,353,6,19,
  	-1,0,353,355,1,0,0,0,354,343,1,0,0,0,354,347,1,0,0,0,354,351,1,0,0,0,
  	355,39,1,0,0,0,356,357,3,26,13,0,357,358,6,20,-1,0,358,383,1,0,0,0,359,
  	360,5,31,0,0,360,361,5,14,0,0,361,362,3,42,21,0,362,363,5,15,0,0,363,
  	364,6,20,-1,0,364,383,1,0,0,0,365,366,5,14,0,0,366,367,3,28,14,0,367,
  	368,5,15,0,0,368,369,6,20,-1,0,369,383,1,0,0,0,370,371,5,32,0,0,371,383,
  	6,20,-1,0,372,373,5,33,0,0,373,383,6,20,-1,0,374,375,3,26,13,0,375,376,
  	5,25,0,0,376,377,6,20,-1,0,377,383,1,0,0,0,378,379,3,26,13,0,379,380,
  	5,26,0,0,380,381,6,20,-1,0,381,383,1,0,0,0,382,356,1,0,0,0,382,359,1,
  	0,0,0,382,365,1,0,0,0,382,370,1,0,0,0,382,372,1,0,0,0,382,374,1,0,0,0,
  	382,378,1,0,0,0,383,41,1,0,0,0,384,385,3,44,22,0,385,386,6,21,-1,0,386,
  	389,1,0,0,0,387,389,1,0,0,0,388,384,1,0,0,0,388,387,1,0,0,0,389,43,1,
  	0,0,0,390,391,6,22,-1,0,391,392,3,30,15,0,392,393,6,22,-1,0,393,401,1,
  	0,0,0,394,395,10,2,0,0,395,396,5,21,0,0,396,397,3,30,15,0,397,398,6,22,
  	-1,0,398,400,1,0,0,0,399,394,1,0,0,0,400,403,1,0,0,0,401,399,1,0,0,0,
  	401,402,1,0,0,0,402,45,1,0,0,0,403,401,1,0,0,0,25,60,72,90,110,120,133,
  	135,148,161,172,186,188,201,263,271,281,291,303,313,326,340,354,382,388,
  	401
  };
  staticData->serializedATN = antlr4::atn::SerializedATNView(serializedATNSegment, sizeof(serializedATNSegment) / sizeof(serializedATNSegment[0]));

  antlr4::atn::ATNDeserializer deserializer;
  staticData->atn = deserializer.deserialize(staticData->serializedATN);

  const size_t count = staticData->atn->getNumberOfDecisions();
  staticData->decisionToDFA.reserve(count);
  for (size_t i = 0; i < count; i++) { 
    staticData->decisionToDFA.emplace_back(staticData->atn->getDecisionState(i), i);
  }
  c2105095parserParserStaticData = std::move(staticData);
}

}

C2105095Parser::C2105095Parser(TokenStream *input) : C2105095Parser(input, antlr4::atn::ParserATNSimulatorOptions()) {}

C2105095Parser::C2105095Parser(TokenStream *input, const antlr4::atn::ParserATNSimulatorOptions &options) : Parser(input) {
  C2105095Parser::initialize();
  _interpreter = new atn::ParserATNSimulator(this, *c2105095parserParserStaticData->atn, c2105095parserParserStaticData->decisionToDFA, c2105095parserParserStaticData->sharedContextCache, options);
}

C2105095Parser::~C2105095Parser() {
  delete _interpreter;
}

const atn::ATN& C2105095Parser::getATN() const {
  return *c2105095parserParserStaticData->atn;
}

std::string C2105095Parser::getGrammarFileName() const {
  return "C2105095Parser.g4";
}

const std::vector<std::string>& C2105095Parser::getRuleNames() const {
  return c2105095parserParserStaticData->ruleNames;
}

const dfa::Vocabulary& C2105095Parser::getVocabulary() const {
  return c2105095parserParserStaticData->vocabulary;
}

antlr4::atn::SerializedATNView C2105095Parser::getSerializedATN() const {
  return c2105095parserParserStaticData->serializedATN;
}


//----------------- StartContext ------------------------------------------------------------------

C2105095Parser::StartContext::StartContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

C2105095Parser::ProgramContext* C2105095Parser::StartContext::program() {
  return getRuleContext<C2105095Parser::ProgramContext>(0);
}


size_t C2105095Parser::StartContext::getRuleIndex() const {
  return C2105095Parser::RuleStart;
}

void C2105095Parser::StartContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<C2105095ParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterStart(this);
}

void C2105095Parser::StartContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<C2105095ParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitStart(this);
}

C2105095Parser::StartContext* C2105095Parser::start() {
  StartContext *_localctx = _tracker.createInstance<StartContext>(_ctx, getState());
  enterRule(_localctx, 0, C2105095Parser::RuleStart);

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
     initializeSymbolTable();
                assemblyFile(".MODEL SMALL\n.STACK 1000H\n");
                assemblyFile(".DATA\nCR EQU 0DH\nLF EQU 0AH\nnumber DB \"00000$\"");
             
    setState(47);
    antlrcpp::downCast<StartContext *>(_localctx)->programContext = program(0);

            int lineNo=antlrcpp::downCast<StartContext *>(_localctx)->programContext->stop->getLine();
            writeIntoparserLogFile("Line " + std::to_string(lineNo) + ": start : program\n");
            symbolTable->printAllScopeTable();
            writeIntoparserLogFile("Total number of lines: " + std::to_string(lineNo));
            writeIntoparserLogFile("Total number of errors: " + std::to_string(syntaxErrorCount));
        
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- ProgramContext ------------------------------------------------------------------

C2105095Parser::ProgramContext::ProgramContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

C2105095Parser::UnitContext* C2105095Parser::ProgramContext::unit() {
  return getRuleContext<C2105095Parser::UnitContext>(0);
}

C2105095Parser::ProgramContext* C2105095Parser::ProgramContext::program() {
  return getRuleContext<C2105095Parser::ProgramContext>(0);
}


size_t C2105095Parser::ProgramContext::getRuleIndex() const {
  return C2105095Parser::RuleProgram;
}

void C2105095Parser::ProgramContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<C2105095ParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterProgram(this);
}

void C2105095Parser::ProgramContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<C2105095ParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitProgram(this);
}


C2105095Parser::ProgramContext* C2105095Parser::program() {
   return program(0);
}

C2105095Parser::ProgramContext* C2105095Parser::program(int precedence) {
  ParserRuleContext *parentContext = _ctx;
  size_t parentState = getState();
  C2105095Parser::ProgramContext *_localctx = _tracker.createInstance<ProgramContext>(_ctx, parentState);
  C2105095Parser::ProgramContext *previousContext = _localctx;
  (void)previousContext; // Silence compiler, in case the context is not used by generated code.
  size_t startState = 2;
  enterRecursionRule(_localctx, 2, C2105095Parser::RuleProgram, precedence);

    

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    unrollRecursionContexts(parentContext);
  });
  try {
    size_t alt;
    enterOuterAlt(_localctx, 1);
    setState(51);
    antlrcpp::downCast<ProgramContext *>(_localctx)->u = unit();
    	
                antlrcpp::downCast<ProgramContext *>(_localctx)->format = antlrcpp::downCast<ProgramContext *>(_localctx)->u->format;
                std::string name = antlrcpp::downCast<ProgramContext *>(_localctx)->u->format;
                int lineNo = antlrcpp::downCast<ProgramContext *>(_localctx)->u->stop->getLine();
                writeIntoparserLogFile("Line " + std::to_string(lineNo) + ": program : unit\n");
                writeIntoparserLogFile(name);
    		
    _ctx->stop = _input->LT(-1);
    setState(60);
    _errHandler->sync(this);
    alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 0, _ctx);
    while (alt != 2 && alt != atn::ATN::INVALID_ALT_NUMBER) {
      if (alt == 1) {
        if (!_parseListeners.empty())
          triggerExitRuleEvent();
        previousContext = _localctx;
        _localctx = _tracker.createInstance<ProgramContext>(parentContext, parentState);
        _localctx->p = previousContext;
        pushNewRecursionContext(_localctx, startState, RuleProgram);
        setState(54);

        if (!(precpred(_ctx, 2))) throw FailedPredicateException(this, "precpred(_ctx, 2)");
        setState(55);
        antlrcpp::downCast<ProgramContext *>(_localctx)->u = unit();

                              antlrcpp::downCast<ProgramContext *>(_localctx)->format = antlrcpp::downCast<ProgramContext *>(_localctx)->p->format+antlrcpp::downCast<ProgramContext *>(_localctx)->u->format;	
                              std::string name = antlrcpp::downCast<ProgramContext *>(_localctx)->p->format+antlrcpp::downCast<ProgramContext *>(_localctx)->u->format;
                              int lineNo = antlrcpp::downCast<ProgramContext *>(_localctx)->u->stop->getLine();
                              writeIntoparserLogFile("Line " + std::to_string(lineNo) + ": program : program unit\n");
                              writeIntoparserLogFile(name);
                  		 
      }
      setState(62);
      _errHandler->sync(this);
      alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 0, _ctx);
    }
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }
  return _localctx;
}

//----------------- UnitContext ------------------------------------------------------------------

C2105095Parser::UnitContext::UnitContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

C2105095Parser::Var_declarationContext* C2105095Parser::UnitContext::var_declaration() {
  return getRuleContext<C2105095Parser::Var_declarationContext>(0);
}

C2105095Parser::Func_declarationContext* C2105095Parser::UnitContext::func_declaration() {
  return getRuleContext<C2105095Parser::Func_declarationContext>(0);
}

C2105095Parser::Func_definitionContext* C2105095Parser::UnitContext::func_definition() {
  return getRuleContext<C2105095Parser::Func_definitionContext>(0);
}


size_t C2105095Parser::UnitContext::getRuleIndex() const {
  return C2105095Parser::RuleUnit;
}

void C2105095Parser::UnitContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<C2105095ParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterUnit(this);
}

void C2105095Parser::UnitContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<C2105095ParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitUnit(this);
}

C2105095Parser::UnitContext* C2105095Parser::unit() {
  UnitContext *_localctx = _tracker.createInstance<UnitContext>(_ctx, getState());
  enterRule(_localctx, 4, C2105095Parser::RuleUnit);

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    setState(72);
    _errHandler->sync(this);
    switch (getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 1, _ctx)) {
    case 1: {
      enterOuterAlt(_localctx, 1);
      setState(63);
      antlrcpp::downCast<UnitContext *>(_localctx)->v = var_declaration();

                  antlrcpp::downCast<UnitContext *>(_localctx)->format = antlrcpp::downCast<UnitContext *>(_localctx)->v->format;	
                  std::string name = antlrcpp::downCast<UnitContext *>(_localctx)->v->format;
                  int lineNo = (antlrcpp::downCast<UnitContext *>(_localctx)->v != nullptr ? (antlrcpp::downCast<UnitContext *>(_localctx)->v->start) : nullptr)->getLine();
                  writeIntoparserLogFile("Line " + std::to_string(lineNo) + ": unit : var_declaration\n");
                  writeIntoparserLogFile(name);
      		
      break;
    }

    case 2: {
      enterOuterAlt(_localctx, 2);
      setState(66);
      antlrcpp::downCast<UnitContext *>(_localctx)->f = func_declaration();
      	
                  antlrcpp::downCast<UnitContext *>(_localctx)->format = antlrcpp::downCast<UnitContext *>(_localctx)->f->format;
                  std::string name = antlrcpp::downCast<UnitContext *>(_localctx)->f->format;
                  int lineNo = (antlrcpp::downCast<UnitContext *>(_localctx)->f != nullptr ? (antlrcpp::downCast<UnitContext *>(_localctx)->f->start) : nullptr)->getLine();
                  writeIntoparserLogFile("Line " + std::to_string(lineNo) + ": unit : func_declaration\n");
                  writeIntoparserLogFile(name);
      		
      break;
    }

    case 3: {
      enterOuterAlt(_localctx, 3);
      setState(69);
      antlrcpp::downCast<UnitContext *>(_localctx)->fd = func_definition();
      	
                  antlrcpp::downCast<UnitContext *>(_localctx)->format = antlrcpp::downCast<UnitContext *>(_localctx)->fd->format;
                  std::string name = antlrcpp::downCast<UnitContext *>(_localctx)->fd->format;
                  int lineNo = antlrcpp::downCast<UnitContext *>(_localctx)->fd->stop->getLine();
                  writeIntoparserLogFile("Line " + std::to_string(lineNo) + ": unit : func_definition\n");
                  writeIntoparserLogFile(name);
      		
      break;
    }

    default:
      break;
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- Func_declarationContext ------------------------------------------------------------------

C2105095Parser::Func_declarationContext::Func_declarationContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* C2105095Parser::Func_declarationContext::ID() {
  return getToken(C2105095Parser::ID, 0);
}

tree::TerminalNode* C2105095Parser::Func_declarationContext::LPAREN() {
  return getToken(C2105095Parser::LPAREN, 0);
}

tree::TerminalNode* C2105095Parser::Func_declarationContext::RPAREN() {
  return getToken(C2105095Parser::RPAREN, 0);
}

tree::TerminalNode* C2105095Parser::Func_declarationContext::SEMICOLON() {
  return getToken(C2105095Parser::SEMICOLON, 0);
}

C2105095Parser::Type_specifierContext* C2105095Parser::Func_declarationContext::type_specifier() {
  return getRuleContext<C2105095Parser::Type_specifierContext>(0);
}

C2105095Parser::Parameter_listContext* C2105095Parser::Func_declarationContext::parameter_list() {
  return getRuleContext<C2105095Parser::Parameter_listContext>(0);
}


size_t C2105095Parser::Func_declarationContext::getRuleIndex() const {
  return C2105095Parser::RuleFunc_declaration;
}

void C2105095Parser::Func_declarationContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<C2105095ParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterFunc_declaration(this);
}

void C2105095Parser::Func_declarationContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<C2105095ParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitFunc_declaration(this);
}

C2105095Parser::Func_declarationContext* C2105095Parser::func_declaration() {
  Func_declarationContext *_localctx = _tracker.createInstance<Func_declarationContext>(_ctx, getState());
  enterRule(_localctx, 6, C2105095Parser::RuleFunc_declaration);

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    setState(90);
    _errHandler->sync(this);
    switch (getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 2, _ctx)) {
    case 1: {
      enterOuterAlt(_localctx, 1);
      setState(74);
      antlrcpp::downCast<Func_declarationContext *>(_localctx)->t = type_specifier();
      setState(75);
      antlrcpp::downCast<Func_declarationContext *>(_localctx)->idToken = match(C2105095Parser::ID);
      setState(76);
      antlrcpp::downCast<Func_declarationContext *>(_localctx)->lparenToken = match(C2105095Parser::LPAREN);
      setState(77);
      antlrcpp::downCast<Func_declarationContext *>(_localctx)->p = parameter_list(0);
      setState(78);
      antlrcpp::downCast<Func_declarationContext *>(_localctx)->rparenToken = match(C2105095Parser::RPAREN);
      setState(79);
      antlrcpp::downCast<Func_declarationContext *>(_localctx)->semicolonToken = match(C2105095Parser::SEMICOLON);


                  vector<string> list = splitString(antlrcpp::downCast<Func_declarationContext *>(_localctx)->p->format,',');
                  

                  SymbolInfo* sym = new SymbolInfo((antlrcpp::downCast<Func_declarationContext *>(_localctx)->idToken != nullptr ? antlrcpp::downCast<Func_declarationContext *>(_localctx)->idToken->getText() : ""),"ID");
                  sym->setIDType("function");
                  sym->setRet((antlrcpp::downCast<Func_declarationContext *>(_localctx)->t != nullptr ? _input->getText(antlrcpp::downCast<Func_declarationContext *>(_localctx)->t->start, antlrcpp::downCast<Func_declarationContext *>(_localctx)->t->stop) : nullptr));
                  //sym->setArgumentNo(list.size());
                  sym->setArgumentNo(antlrcpp::downCast<Func_declarationContext *>(_localctx)->p->argumentNo);
                  sym->setArgList(list);
                  symbolTable->insert(sym);
                  

                  antlrcpp::downCast<Func_declarationContext *>(_localctx)->format = (antlrcpp::downCast<Func_declarationContext *>(_localctx)->t != nullptr ? _input->getText(antlrcpp::downCast<Func_declarationContext *>(_localctx)->t->start, antlrcpp::downCast<Func_declarationContext *>(_localctx)->t->stop) : nullptr)+" "+(antlrcpp::downCast<Func_declarationContext *>(_localctx)->idToken != nullptr ? antlrcpp::downCast<Func_declarationContext *>(_localctx)->idToken->getText() : "")+(antlrcpp::downCast<Func_declarationContext *>(_localctx)->lparenToken != nullptr ? antlrcpp::downCast<Func_declarationContext *>(_localctx)->lparenToken->getText() : "")+antlrcpp::downCast<Func_declarationContext *>(_localctx)->p->format+(antlrcpp::downCast<Func_declarationContext *>(_localctx)->rparenToken != nullptr ? antlrcpp::downCast<Func_declarationContext *>(_localctx)->rparenToken->getText() : "")+(antlrcpp::downCast<Func_declarationContext *>(_localctx)->semicolonToken != nullptr ? antlrcpp::downCast<Func_declarationContext *>(_localctx)->semicolonToken->getText() : "")+"\n";
                  std::string name = _localctx->format;
                  int lineNo = (antlrcpp::downCast<Func_declarationContext *>(_localctx)->t != nullptr ? (antlrcpp::downCast<Func_declarationContext *>(_localctx)->t->start) : nullptr)->getLine();
                  writeIntoparserLogFile("Line " + std::to_string(lineNo) + ": func_declaration : type_specifier ID LPAREN parameter_list RPAREN SEMICOLON\n");
                  writeIntoparserLogFile(name);

                  while(!pendingWithType.empty()){
                      pendingWithType.pop_back();
                  }

              
      break;
    }

    case 2: {
      enterOuterAlt(_localctx, 2);
      setState(82);
      antlrcpp::downCast<Func_declarationContext *>(_localctx)->t = type_specifier();
      setState(83);
      antlrcpp::downCast<Func_declarationContext *>(_localctx)->idToken = match(C2105095Parser::ID);

                  SymbolInfo* sym = new SymbolInfo((antlrcpp::downCast<Func_declarationContext *>(_localctx)->idToken != nullptr ? antlrcpp::downCast<Func_declarationContext *>(_localctx)->idToken->getText() : ""),"ID");
                  sym->setIDType("function");
                  sym->setRet((antlrcpp::downCast<Func_declarationContext *>(_localctx)->t != nullptr ? _input->getText(antlrcpp::downCast<Func_declarationContext *>(_localctx)->t->start, antlrcpp::downCast<Func_declarationContext *>(_localctx)->t->stop) : nullptr));
                  symbolTable->insert(sym);
                  
                  
                  
      setState(85);
      antlrcpp::downCast<Func_declarationContext *>(_localctx)->lparenToken = match(C2105095Parser::LPAREN);
      setState(86);
      antlrcpp::downCast<Func_declarationContext *>(_localctx)->rparenToken = match(C2105095Parser::RPAREN);
      setState(87);
      antlrcpp::downCast<Func_declarationContext *>(_localctx)->semicolonToken = match(C2105095Parser::SEMICOLON);

                  antlrcpp::downCast<Func_declarationContext *>(_localctx)->format = (antlrcpp::downCast<Func_declarationContext *>(_localctx)->t != nullptr ? _input->getText(antlrcpp::downCast<Func_declarationContext *>(_localctx)->t->start, antlrcpp::downCast<Func_declarationContext *>(_localctx)->t->stop) : nullptr)+" "+(antlrcpp::downCast<Func_declarationContext *>(_localctx)->idToken != nullptr ? antlrcpp::downCast<Func_declarationContext *>(_localctx)->idToken->getText() : "")+(antlrcpp::downCast<Func_declarationContext *>(_localctx)->lparenToken != nullptr ? antlrcpp::downCast<Func_declarationContext *>(_localctx)->lparenToken->getText() : "")+(antlrcpp::downCast<Func_declarationContext *>(_localctx)->rparenToken != nullptr ? antlrcpp::downCast<Func_declarationContext *>(_localctx)->rparenToken->getText() : "")+(antlrcpp::downCast<Func_declarationContext *>(_localctx)->semicolonToken != nullptr ? antlrcpp::downCast<Func_declarationContext *>(_localctx)->semicolonToken->getText() : "")+"\n";
                  std::string name = _localctx->format;
                  int lineNo = (antlrcpp::downCast<Func_declarationContext *>(_localctx)->t != nullptr ? (antlrcpp::downCast<Func_declarationContext *>(_localctx)->t->start) : nullptr)->getLine();
                  writeIntoparserLogFile("Line " + std::to_string(lineNo) + ": func_declaration : type_specifier ID LPAREN RPAREN SEMICOLON\n");
                  writeIntoparserLogFile(name);

              
      break;
    }

    default:
      break;
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- Func_definitionContext ------------------------------------------------------------------

C2105095Parser::Func_definitionContext::Func_definitionContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* C2105095Parser::Func_definitionContext::ID() {
  return getToken(C2105095Parser::ID, 0);
}

tree::TerminalNode* C2105095Parser::Func_definitionContext::LPAREN() {
  return getToken(C2105095Parser::LPAREN, 0);
}

tree::TerminalNode* C2105095Parser::Func_definitionContext::RPAREN() {
  return getToken(C2105095Parser::RPAREN, 0);
}

C2105095Parser::Type_specifierContext* C2105095Parser::Func_definitionContext::type_specifier() {
  return getRuleContext<C2105095Parser::Type_specifierContext>(0);
}

C2105095Parser::Parameter_listContext* C2105095Parser::Func_definitionContext::parameter_list() {
  return getRuleContext<C2105095Parser::Parameter_listContext>(0);
}

C2105095Parser::Compound_statementContext* C2105095Parser::Func_definitionContext::compound_statement() {
  return getRuleContext<C2105095Parser::Compound_statementContext>(0);
}


size_t C2105095Parser::Func_definitionContext::getRuleIndex() const {
  return C2105095Parser::RuleFunc_definition;
}

void C2105095Parser::Func_definitionContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<C2105095ParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterFunc_definition(this);
}

void C2105095Parser::Func_definitionContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<C2105095ParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitFunc_definition(this);
}

C2105095Parser::Func_definitionContext* C2105095Parser::func_definition() {
  Func_definitionContext *_localctx = _tracker.createInstance<Func_definitionContext>(_ctx, getState());
  enterRule(_localctx, 8, C2105095Parser::RuleFunc_definition);

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    setState(110);
    _errHandler->sync(this);
    switch (getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 3, _ctx)) {
    case 1: {
      enterOuterAlt(_localctx, 1);
      setState(92);
      antlrcpp::downCast<Func_definitionContext *>(_localctx)->t = type_specifier();
      setState(93);
      antlrcpp::downCast<Func_definitionContext *>(_localctx)->idToken = match(C2105095Parser::ID);

                  if(entry==0){
                      assemblyFile("\n.CODE");
                      entry=1;
                     }
                     

                     //stack = 0, did not do
                     if((antlrcpp::downCast<Func_definitionContext *>(_localctx)->idToken != nullptr ? antlrcpp::downCast<Func_definitionContext *>(_localctx)->idToken->getText() : "") == "main"){
                        assemblyFile("\n"+(antlrcpp::downCast<Func_definitionContext *>(_localctx)->idToken != nullptr ? antlrcpp::downCast<Func_definitionContext *>(_localctx)->idToken->getText() : "")+" PROC");
                        assemblyFile("MOV AX,@DATA\nMOV DS,AX");
                     }else{
                      assemblyFile("\n"+(antlrcpp::downCast<Func_definitionContext *>(_localctx)->idToken != nullptr ? antlrcpp::downCast<Func_definitionContext *>(_localctx)->idToken->getText() : "")+" PROC");
                     }

                     assemblyFile("PUSH BP\nMOV BP,SP");
                     
                  
      setState(95);
      antlrcpp::downCast<Func_definitionContext *>(_localctx)->lparenToken = match(C2105095Parser::LPAREN);
      setState(96);
      antlrcpp::downCast<Func_definitionContext *>(_localctx)->p = parameter_list(0);

                  std::string ty = (antlrcpp::downCast<Func_definitionContext *>(_localctx)->t != nullptr ? _input->getText(antlrcpp::downCast<Func_definitionContext *>(_localctx)->t->start, antlrcpp::downCast<Func_definitionContext *>(_localctx)->t->stop) : nullptr);
                  int line = antlrcpp::downCast<Func_definitionContext *>(_localctx)->lparenToken->getLine();

                  SymbolInfo* sy = symbolTable->lookUp((antlrcpp::downCast<Func_definitionContext *>(_localctx)->idToken != nullptr ? antlrcpp::downCast<Func_definitionContext *>(_localctx)->idToken->getText() : ""));
                  
                  if(sy!=NULL){
                     // error
                  }else{
                      vector<string> list = splitString(antlrcpp::downCast<Func_definitionContext *>(_localctx)->p->format,',');
                      SymbolInfo* sym = new SymbolInfo((antlrcpp::downCast<Func_definitionContext *>(_localctx)->idToken != nullptr ? antlrcpp::downCast<Func_definitionContext *>(_localctx)->idToken->getText() : ""),"ID");
                      sym->setIDType("function");
                      sym->setRet((antlrcpp::downCast<Func_definitionContext *>(_localctx)->t != nullptr ? _input->getText(antlrcpp::downCast<Func_definitionContext *>(_localctx)->t->start, antlrcpp::downCast<Func_definitionContext *>(_localctx)->t->stop) : nullptr));
                      //sym->setArgumentNo(antlrcpp::downCast<Func_definitionContext *>(_localctx)->p->argumentNo);
                      sym->setArgumentNo(list.size());
                      sym->setArgList(list);
                      symbolTable->insert(sym);
                  }


                
      setState(98);
      antlrcpp::downCast<Func_definitionContext *>(_localctx)->rparenToken = match(C2105095Parser::RPAREN);
      setState(99);
      antlrcpp::downCast<Func_definitionContext *>(_localctx)->c = compound_statement();



                  stackOffsetFunction[(antlrcpp::downCast<Func_definitionContext *>(_localctx)->idToken != nullptr ? antlrcpp::downCast<Func_definitionContext *>(_localctx)->idToken->getText() : "")]=offset;

                  if((antlrcpp::downCast<Func_definitionContext *>(_localctx)->idToken != nullptr ? antlrcpp::downCast<Func_definitionContext *>(_localctx)->idToken->getText() : "") != "main"){
                      //labelCounter++;
                      //assemblyFile("\nL"+to_string(labelCounter)+":\n");

                      assemblyFile("\n"+returnLabels.back()+":\n");
                      returnLabels.pop_back();

                      SymbolInfo* sy = symbolTable->lookUp((antlrcpp::downCast<Func_definitionContext *>(_localctx)->idToken != nullptr ? antlrcpp::downCast<Func_definitionContext *>(_localctx)->idToken->getText() : ""));
                  
                      if(sy!=NULL){
                          int args=sy->getArgumentNo();

                          assemblyFile("ADD SP,"+to_string(stackOffsetFunction[(antlrcpp::downCast<Func_definitionContext *>(_localctx)->idToken != nullptr ? antlrcpp::downCast<Func_definitionContext *>(_localctx)->idToken->getText() : "")]));
                          offset=0;

                          string label1="L_POP_LOOP"+to_string(count++);
                          string label2="DONE_POPPING"+to_string(count++);

                          assemblyFile("MOV SI, SP\n"+label1+":\nCMP SP, BP\nJE "+label2+"\nPOP BX\nJMP "+label1+"\n"+label2+":\n");

                          if(args != 0){
                              
                              assemblyFile("POP BP\nRET "+to_string(args*2)+"\n"+(antlrcpp::downCast<Func_definitionContext *>(_localctx)->idToken != nullptr ? antlrcpp::downCast<Func_definitionContext *>(_localctx)->idToken->getText() : "")+" ENDP");
                              
                              
                          }else{
                              assemblyFile("POP BP\nRET");
                              
                          }
                      }
                     
                      

                  }

                  


                  antlrcpp::downCast<Func_definitionContext *>(_localctx)->format = (antlrcpp::downCast<Func_definitionContext *>(_localctx)->t != nullptr ? _input->getText(antlrcpp::downCast<Func_definitionContext *>(_localctx)->t->start, antlrcpp::downCast<Func_definitionContext *>(_localctx)->t->stop) : nullptr)+" "+(antlrcpp::downCast<Func_definitionContext *>(_localctx)->idToken != nullptr ? antlrcpp::downCast<Func_definitionContext *>(_localctx)->idToken->getText() : "")+(antlrcpp::downCast<Func_definitionContext *>(_localctx)->lparenToken != nullptr ? antlrcpp::downCast<Func_definitionContext *>(_localctx)->lparenToken->getText() : "")+antlrcpp::downCast<Func_definitionContext *>(_localctx)->p->format+(antlrcpp::downCast<Func_definitionContext *>(_localctx)->rparenToken != nullptr ? antlrcpp::downCast<Func_definitionContext *>(_localctx)->rparenToken->getText() : "")+antlrcpp::downCast<Func_definitionContext *>(_localctx)->c->format;
                  std::string name = _localctx->format;
                  int lineNo = antlrcpp::downCast<Func_definitionContext *>(_localctx)->c->stop->getLine();
                  

                  if(antlrcpp::downCast<Func_definitionContext *>(_localctx)->c->isReturn && (antlrcpp::downCast<Func_definitionContext *>(_localctx)->t != nullptr ? _input->getText(antlrcpp::downCast<Func_definitionContext *>(_localctx)->t->start, antlrcpp::downCast<Func_definitionContext *>(_localctx)->t->stop) : nullptr) == "void"){
                      assemblyFile("Error at line " + std::to_string(lineNo) + ": Cannot return value from function "+(antlrcpp::downCast<Func_definitionContext *>(_localctx)->idToken != nullptr ? antlrcpp::downCast<Func_definitionContext *>(_localctx)->idToken->getText() : "")+" with void return type \n");
                      writeIntoparserLogFile("Error at line " + std::to_string(lineNo) + ": Cannot return value from function "+(antlrcpp::downCast<Func_definitionContext *>(_localctx)->idToken != nullptr ? antlrcpp::downCast<Func_definitionContext *>(_localctx)->idToken->getText() : "")+" with void return type \n");
                      syntaxErrorCount++;

                  }

                  writeIntoparserLogFile("Line " + std::to_string(lineNo) + ": func_definition : type_specifier ID LPAREN parameter_list RPAREN compound_statement\n");
                  writeIntoparserLogFile(name);

                  

              
      break;
    }

    case 2: {
      enterOuterAlt(_localctx, 2);
      setState(102);
      antlrcpp::downCast<Func_definitionContext *>(_localctx)->t = type_specifier();
      setState(103);
      antlrcpp::downCast<Func_definitionContext *>(_localctx)->idToken = match(C2105095Parser::ID);

                      if(entry==0){
                      assemblyFile("\n.CODE");
                      entry=1;
                     }

                      if((antlrcpp::downCast<Func_definitionContext *>(_localctx)->idToken != nullptr ? antlrcpp::downCast<Func_definitionContext *>(_localctx)->idToken->getText() : "") == "main"){
                        assemblyFile("\n"+(antlrcpp::downCast<Func_definitionContext *>(_localctx)->idToken != nullptr ? antlrcpp::downCast<Func_definitionContext *>(_localctx)->idToken->getText() : "")+" PROC");
                        assemblyFile("MOV AX,@DATA\nMOV DS,AX");
                     }else{
                      assemblyFile("\n"+(antlrcpp::downCast<Func_definitionContext *>(_localctx)->idToken != nullptr ? antlrcpp::downCast<Func_definitionContext *>(_localctx)->idToken->getText() : "")+" PROC");
                     }

                     assemblyFile("PUSH BP\nMOV BP,SP");
                     

                    SymbolInfo* sym = new SymbolInfo((antlrcpp::downCast<Func_definitionContext *>(_localctx)->idToken != nullptr ? antlrcpp::downCast<Func_definitionContext *>(_localctx)->idToken->getText() : ""),"ID");
                    sym->setIDType("function");
                    sym->setRet((antlrcpp::downCast<Func_definitionContext *>(_localctx)->t != nullptr ? _input->getText(antlrcpp::downCast<Func_definitionContext *>(_localctx)->t->start, antlrcpp::downCast<Func_definitionContext *>(_localctx)->t->stop) : nullptr));
                    symbolTable->insert(sym);
                    
                  
      setState(105);
      antlrcpp::downCast<Func_definitionContext *>(_localctx)->lparenToken = match(C2105095Parser::LPAREN);
      setState(106);
      antlrcpp::downCast<Func_definitionContext *>(_localctx)->rparenToken = match(C2105095Parser::RPAREN);
      setState(107);
      antlrcpp::downCast<Func_definitionContext *>(_localctx)->c = compound_statement();


                  if((antlrcpp::downCast<Func_definitionContext *>(_localctx)->idToken != nullptr ? antlrcpp::downCast<Func_definitionContext *>(_localctx)->idToken->getText() : "") != "main"){
                      labelCounter++;
                      assemblyFile("\nL"+to_string(labelCounter)+":\n");
                      assemblyFile("POP BP\nRET");
                      

                  }


                  antlrcpp::downCast<Func_definitionContext *>(_localctx)->format = (antlrcpp::downCast<Func_definitionContext *>(_localctx)->t != nullptr ? _input->getText(antlrcpp::downCast<Func_definitionContext *>(_localctx)->t->start, antlrcpp::downCast<Func_definitionContext *>(_localctx)->t->stop) : nullptr)+" "+(antlrcpp::downCast<Func_definitionContext *>(_localctx)->idToken != nullptr ? antlrcpp::downCast<Func_definitionContext *>(_localctx)->idToken->getText() : "")+(antlrcpp::downCast<Func_definitionContext *>(_localctx)->lparenToken != nullptr ? antlrcpp::downCast<Func_definitionContext *>(_localctx)->lparenToken->getText() : "")+(antlrcpp::downCast<Func_definitionContext *>(_localctx)->rparenToken != nullptr ? antlrcpp::downCast<Func_definitionContext *>(_localctx)->rparenToken->getText() : "")+antlrcpp::downCast<Func_definitionContext *>(_localctx)->c->format;
                  std::string name = _localctx->format;
                  int lineNo = antlrcpp::downCast<Func_definitionContext *>(_localctx)->c->stop->getLine();
                  writeIntoparserLogFile("Line " + std::to_string(lineNo) + ": func_definition : type_specifier ID LPAREN RPAREN compound_statement\n");
                  writeIntoparserLogFile(name);

                  

              
      break;
    }

    default:
      break;
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- Parameter_listContext ------------------------------------------------------------------

C2105095Parser::Parameter_listContext::Parameter_listContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

C2105095Parser::Type_specifierContext* C2105095Parser::Parameter_listContext::type_specifier() {
  return getRuleContext<C2105095Parser::Type_specifierContext>(0);
}

tree::TerminalNode* C2105095Parser::Parameter_listContext::ID() {
  return getToken(C2105095Parser::ID, 0);
}

C2105095Parser::Parameter_listContext* C2105095Parser::Parameter_listContext::parameter_list() {
  return getRuleContext<C2105095Parser::Parameter_listContext>(0);
}

tree::TerminalNode* C2105095Parser::Parameter_listContext::COMMA() {
  return getToken(C2105095Parser::COMMA, 0);
}


size_t C2105095Parser::Parameter_listContext::getRuleIndex() const {
  return C2105095Parser::RuleParameter_list;
}

void C2105095Parser::Parameter_listContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<C2105095ParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterParameter_list(this);
}

void C2105095Parser::Parameter_listContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<C2105095ParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitParameter_list(this);
}


C2105095Parser::Parameter_listContext* C2105095Parser::parameter_list() {
   return parameter_list(0);
}

C2105095Parser::Parameter_listContext* C2105095Parser::parameter_list(int precedence) {
  ParserRuleContext *parentContext = _ctx;
  size_t parentState = getState();
  C2105095Parser::Parameter_listContext *_localctx = _tracker.createInstance<Parameter_listContext>(_ctx, parentState);
  C2105095Parser::Parameter_listContext *previousContext = _localctx;
  (void)previousContext; // Silence compiler, in case the context is not used by generated code.
  size_t startState = 10;
  enterRecursionRule(_localctx, 10, C2105095Parser::RuleParameter_list, precedence);

    

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    unrollRecursionContexts(parentContext);
  });
  try {
    size_t alt;
    enterOuterAlt(_localctx, 1);
    setState(120);
    _errHandler->sync(this);
    switch (getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 4, _ctx)) {
    case 1: {
      setState(113);
      antlrcpp::downCast<Parameter_listContext *>(_localctx)->t = type_specifier();
      setState(114);
      antlrcpp::downCast<Parameter_listContext *>(_localctx)->i = match(C2105095Parser::ID);

                  antlrcpp::downCast<Parameter_listContext *>(_localctx)->argumentNo = 1;
                  antlrcpp::downCast<Parameter_listContext *>(_localctx)->format = (antlrcpp::downCast<Parameter_listContext *>(_localctx)->t != nullptr ? _input->getText(antlrcpp::downCast<Parameter_listContext *>(_localctx)->t->start, antlrcpp::downCast<Parameter_listContext *>(_localctx)->t->stop) : nullptr)+" "+(antlrcpp::downCast<Parameter_listContext *>(_localctx)->i != nullptr ? antlrcpp::downCast<Parameter_listContext *>(_localctx)->i->getText() : "");
      			std::string name = (antlrcpp::downCast<Parameter_listContext *>(_localctx)->t != nullptr ? _input->getText(antlrcpp::downCast<Parameter_listContext *>(_localctx)->t->start, antlrcpp::downCast<Parameter_listContext *>(_localctx)->t->stop) : nullptr)+" "+(antlrcpp::downCast<Parameter_listContext *>(_localctx)->i != nullptr ? antlrcpp::downCast<Parameter_listContext *>(_localctx)->i->getText() : "");
                  int lineNo = (antlrcpp::downCast<Parameter_listContext *>(_localctx)->t != nullptr ? (antlrcpp::downCast<Parameter_listContext *>(_localctx)->t->start) : nullptr)->getLine();
                  writeIntoparserLogFile("Line " + std::to_string(lineNo) + ": parameter_list : type_specifier ID\n");
                  writeIntoparserLogFile(name+"\n");

                  bool seen = false;
                  for (const auto& p : pendingWithType) {
                      if (p.first == (antlrcpp::downCast<Parameter_listContext *>(_localctx)->i != nullptr ? antlrcpp::downCast<Parameter_listContext *>(_localctx)->i->getText() : "")) {
                          seen = true;
                          break;
                      }
                  }


                  if(seen){
                      assemblyFile("Error at line " + std::to_string(lineNo) + ": Multiple declaration of " + (antlrcpp::downCast<Parameter_listContext *>(_localctx)->i != nullptr ? antlrcpp::downCast<Parameter_listContext *>(_localctx)->i->getText() : "") + " in parameter"+"\n");
                      writeIntoparserLogFile("Error at line " + std::to_string(lineNo) + ": Multiple declaration of " + (antlrcpp::downCast<Parameter_listContext *>(_localctx)->i != nullptr ? antlrcpp::downCast<Parameter_listContext *>(_localctx)->i->getText() : "") + " in parameter"+"\n");
                      syntaxErrorCount++;

                  }else{
                      pendingWithType.push_back(make_pair((antlrcpp::downCast<Parameter_listContext *>(_localctx)->i != nullptr ? antlrcpp::downCast<Parameter_listContext *>(_localctx)->i->getText() : ""), (antlrcpp::downCast<Parameter_listContext *>(_localctx)->t != nullptr ? _input->getText(antlrcpp::downCast<Parameter_listContext *>(_localctx)->t->start, antlrcpp::downCast<Parameter_listContext *>(_localctx)->t->stop) : nullptr)));
                      pending.push_back((antlrcpp::downCast<Parameter_listContext *>(_localctx)->i != nullptr ? antlrcpp::downCast<Parameter_listContext *>(_localctx)->i->getText() : ""));
                  
                  } 

                  

                  
      		
      break;
    }

    case 2: {
      setState(117);
      antlrcpp::downCast<Parameter_listContext *>(_localctx)->t = type_specifier();

                  antlrcpp::downCast<Parameter_listContext *>(_localctx)->format = (antlrcpp::downCast<Parameter_listContext *>(_localctx)->t != nullptr ? _input->getText(antlrcpp::downCast<Parameter_listContext *>(_localctx)->t->start, antlrcpp::downCast<Parameter_listContext *>(_localctx)->t->stop) : nullptr);	
                  std::string name = (antlrcpp::downCast<Parameter_listContext *>(_localctx)->t != nullptr ? _input->getText(antlrcpp::downCast<Parameter_listContext *>(_localctx)->t->start, antlrcpp::downCast<Parameter_listContext *>(_localctx)->t->stop) : nullptr);
                  int lineNo = (antlrcpp::downCast<Parameter_listContext *>(_localctx)->t != nullptr ? (antlrcpp::downCast<Parameter_listContext *>(_localctx)->t->start) : nullptr)->getLine();
                  writeIntoparserLogFile("Line " + std::to_string(lineNo) + ": parameter_list : type_specifier\n");
                  writeIntoparserLogFile(name+"\n");
      		
      break;
    }

    default:
      break;
    }
    _ctx->stop = _input->LT(-1);
    setState(135);
    _errHandler->sync(this);
    alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 6, _ctx);
    while (alt != 2 && alt != atn::ATN::INVALID_ALT_NUMBER) {
      if (alt == 1) {
        if (!_parseListeners.empty())
          triggerExitRuleEvent();
        previousContext = _localctx;
        setState(133);
        _errHandler->sync(this);
        switch (getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 5, _ctx)) {
        case 1: {
          _localctx = _tracker.createInstance<Parameter_listContext>(parentContext, parentState);
          _localctx->p = previousContext;
          pushNewRecursionContext(_localctx, startState, RuleParameter_list);
          setState(122);

          if (!(precpred(_ctx, 4))) throw FailedPredicateException(this, "precpred(_ctx, 4)");
          setState(123);
          antlrcpp::downCast<Parameter_listContext *>(_localctx)->op = match(C2105095Parser::COMMA);
          setState(124);
          antlrcpp::downCast<Parameter_listContext *>(_localctx)->t = type_specifier();
          setState(125);
          antlrcpp::downCast<Parameter_listContext *>(_localctx)->i = match(C2105095Parser::ID);

                                antlrcpp::downCast<Parameter_listContext *>(_localctx)->argumentNo = antlrcpp::downCast<Parameter_listContext *>(_localctx)->p->argumentNo+1;
                                antlrcpp::downCast<Parameter_listContext *>(_localctx)->format = antlrcpp::downCast<Parameter_listContext *>(_localctx)->p->format+(antlrcpp::downCast<Parameter_listContext *>(_localctx)->op != nullptr ? antlrcpp::downCast<Parameter_listContext *>(_localctx)->op->getText() : "")+(antlrcpp::downCast<Parameter_listContext *>(_localctx)->t != nullptr ? _input->getText(antlrcpp::downCast<Parameter_listContext *>(_localctx)->t->start, antlrcpp::downCast<Parameter_listContext *>(_localctx)->t->stop) : nullptr)+" "+(antlrcpp::downCast<Parameter_listContext *>(_localctx)->i != nullptr ? antlrcpp::downCast<Parameter_listContext *>(_localctx)->i->getText() : "");
                    			std::string name = antlrcpp::downCast<Parameter_listContext *>(_localctx)->p->format+(antlrcpp::downCast<Parameter_listContext *>(_localctx)->op != nullptr ? antlrcpp::downCast<Parameter_listContext *>(_localctx)->op->getText() : "")+(antlrcpp::downCast<Parameter_listContext *>(_localctx)->t != nullptr ? _input->getText(antlrcpp::downCast<Parameter_listContext *>(_localctx)->t->start, antlrcpp::downCast<Parameter_listContext *>(_localctx)->t->stop) : nullptr)+" "+(antlrcpp::downCast<Parameter_listContext *>(_localctx)->i != nullptr ? antlrcpp::downCast<Parameter_listContext *>(_localctx)->i->getText() : "");
                                int lineNo = (antlrcpp::downCast<Parameter_listContext *>(_localctx)->p != nullptr ? (antlrcpp::downCast<Parameter_listContext *>(_localctx)->p->start) : nullptr)->getLine();
                                

                                bool seen = false;
                                for (const auto& p : pendingWithType) {
                                    if (p.first == (antlrcpp::downCast<Parameter_listContext *>(_localctx)->i != nullptr ? antlrcpp::downCast<Parameter_listContext *>(_localctx)->i->getText() : "")) {
                                        seen = true;
                                        break;
                                    }
                                }
                                if(seen){
                                    assemblyFile("Error at line " + std::to_string(lineNo) + ": Multiple declaration of " + (antlrcpp::downCast<Parameter_listContext *>(_localctx)->i != nullptr ? antlrcpp::downCast<Parameter_listContext *>(_localctx)->i->getText() : "") + " in parameter"+"\n");
                                    writeIntoparserLogFile("Error at line " + std::to_string(lineNo) + ": Multiple declaration of " + (antlrcpp::downCast<Parameter_listContext *>(_localctx)->i != nullptr ? antlrcpp::downCast<Parameter_listContext *>(_localctx)->i->getText() : "") + " in parameter"+"\n");
                                    syntaxErrorCount++;

                                }else{
                                    pendingWithType.push_back(make_pair((antlrcpp::downCast<Parameter_listContext *>(_localctx)->i != nullptr ? antlrcpp::downCast<Parameter_listContext *>(_localctx)->i->getText() : ""), (antlrcpp::downCast<Parameter_listContext *>(_localctx)->t != nullptr ? _input->getText(antlrcpp::downCast<Parameter_listContext *>(_localctx)->t->start, antlrcpp::downCast<Parameter_listContext *>(_localctx)->t->stop) : nullptr)));
                                    pending.push_back((antlrcpp::downCast<Parameter_listContext *>(_localctx)->i != nullptr ? antlrcpp::downCast<Parameter_listContext *>(_localctx)->i->getText() : ""));
                            
                                } 

                                writeIntoparserLogFile("Line " + std::to_string(lineNo) + ": parameter_list : parameter_list COMMA type_specifier ID\n");
                                writeIntoparserLogFile(name+"\n");



                    		
          break;
        }

        case 2: {
          _localctx = _tracker.createInstance<Parameter_listContext>(parentContext, parentState);
          _localctx->p = previousContext;
          pushNewRecursionContext(_localctx, startState, RuleParameter_list);
          setState(128);

          if (!(precpred(_ctx, 3))) throw FailedPredicateException(this, "precpred(_ctx, 3)");
          setState(129);
          antlrcpp::downCast<Parameter_listContext *>(_localctx)->op = match(C2105095Parser::COMMA);
          setState(130);
          antlrcpp::downCast<Parameter_listContext *>(_localctx)->t = type_specifier();

                                //antlrcpp::downCast<Parameter_listContext *>(_localctx)->argumentNo = antlrcpp::downCast<Parameter_listContext *>(_localctx)->p->argumentNo+0;
                                antlrcpp::downCast<Parameter_listContext *>(_localctx)->format = antlrcpp::downCast<Parameter_listContext *>(_localctx)->p->format+(antlrcpp::downCast<Parameter_listContext *>(_localctx)->op != nullptr ? antlrcpp::downCast<Parameter_listContext *>(_localctx)->op->getText() : "")+(antlrcpp::downCast<Parameter_listContext *>(_localctx)->t != nullptr ? _input->getText(antlrcpp::downCast<Parameter_listContext *>(_localctx)->t->start, antlrcpp::downCast<Parameter_listContext *>(_localctx)->t->stop) : nullptr);
                    			std::string name = antlrcpp::downCast<Parameter_listContext *>(_localctx)->p->format+(antlrcpp::downCast<Parameter_listContext *>(_localctx)->op != nullptr ? antlrcpp::downCast<Parameter_listContext *>(_localctx)->op->getText() : "")+(antlrcpp::downCast<Parameter_listContext *>(_localctx)->t != nullptr ? _input->getText(antlrcpp::downCast<Parameter_listContext *>(_localctx)->t->start, antlrcpp::downCast<Parameter_listContext *>(_localctx)->t->stop) : nullptr);
                                int lineNo = (antlrcpp::downCast<Parameter_listContext *>(_localctx)->p != nullptr ? (antlrcpp::downCast<Parameter_listContext *>(_localctx)->p->start) : nullptr)->getLine();
                                writeIntoparserLogFile("Line " + std::to_string(lineNo) + ": parameter_list : parameter_list COMMA type_specifier\n");
                                writeIntoparserLogFile(name+"\n");

                    		
          break;
        }

        default:
          break;
        } 
      }
      setState(137);
      _errHandler->sync(this);
      alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 6, _ctx);
    }
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }
  return _localctx;
}

//----------------- Compound_statementContext ------------------------------------------------------------------

C2105095Parser::Compound_statementContext::Compound_statementContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* C2105095Parser::Compound_statementContext::LCURL() {
  return getToken(C2105095Parser::LCURL, 0);
}

C2105095Parser::StatementsContext* C2105095Parser::Compound_statementContext::statements() {
  return getRuleContext<C2105095Parser::StatementsContext>(0);
}

tree::TerminalNode* C2105095Parser::Compound_statementContext::RCURL() {
  return getToken(C2105095Parser::RCURL, 0);
}


size_t C2105095Parser::Compound_statementContext::getRuleIndex() const {
  return C2105095Parser::RuleCompound_statement;
}

void C2105095Parser::Compound_statementContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<C2105095ParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterCompound_statement(this);
}

void C2105095Parser::Compound_statementContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<C2105095ParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitCompound_statement(this);
}

C2105095Parser::Compound_statementContext* C2105095Parser::compound_statement() {
  Compound_statementContext *_localctx = _tracker.createInstance<Compound_statementContext>(_ctx, getState());
  enterRule(_localctx, 12, C2105095Parser::RuleCompound_statement);

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    setState(148);
    _errHandler->sync(this);
    switch (getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 7, _ctx)) {
    case 1: {
      enterOuterAlt(_localctx, 1);
      setState(138);
      antlrcpp::downCast<Compound_statementContext *>(_localctx)->l = match(C2105095Parser::LCURL);

                          symbolTable->enterScope();
                          insertInSymbolTable(antlrcpp::downCast<Compound_statementContext *>(_localctx)->l->getLine());

                      
      setState(140);
      antlrcpp::downCast<Compound_statementContext *>(_localctx)->s = statements(0);
      setState(141);
      antlrcpp::downCast<Compound_statementContext *>(_localctx)->r = match(C2105095Parser::RCURL);


                      antlrcpp::downCast<Compound_statementContext *>(_localctx)->isReturn = antlrcpp::downCast<Compound_statementContext *>(_localctx)->s->isReturn;
                      antlrcpp::downCast<Compound_statementContext *>(_localctx)->format = (antlrcpp::downCast<Compound_statementContext *>(_localctx)->l != nullptr ? antlrcpp::downCast<Compound_statementContext *>(_localctx)->l->getText() : "")+"\n"+antlrcpp::downCast<Compound_statementContext *>(_localctx)->s->format+"\n"+(antlrcpp::downCast<Compound_statementContext *>(_localctx)->r != nullptr ? antlrcpp::downCast<Compound_statementContext *>(_localctx)->r->getText() : "")+"\n";
                      std::string name = _localctx->format;
                      int lineNo = antlrcpp::downCast<Compound_statementContext *>(_localctx)->r->getLine();
                      writeIntoparserLogFile("Line " + std::to_string(lineNo) + ": compound_statement : LCURL statements RCURL\n");
                      writeIntoparserLogFile(name+"\n");

                      insertInSymbolTable(lineNo);
                      symbolTable->printAllScopeTable();
                      symbolTable->exitScope();

                  
      break;
    }

    case 2: {
      enterOuterAlt(_localctx, 2);
      setState(144);
      antlrcpp::downCast<Compound_statementContext *>(_localctx)->l = match(C2105095Parser::LCURL);

                      symbolTable->enterScope();
                      insertInSymbolTable(antlrcpp::downCast<Compound_statementContext *>(_localctx)->l->getLine());

                      
      setState(146);
      antlrcpp::downCast<Compound_statementContext *>(_localctx)->r = match(C2105095Parser::RCURL);

                      antlrcpp::downCast<Compound_statementContext *>(_localctx)->format = (antlrcpp::downCast<Compound_statementContext *>(_localctx)->l != nullptr ? antlrcpp::downCast<Compound_statementContext *>(_localctx)->l->getText() : "")+(antlrcpp::downCast<Compound_statementContext *>(_localctx)->r != nullptr ? antlrcpp::downCast<Compound_statementContext *>(_localctx)->r->getText() : "")+"\n";
                      std::string name = _localctx->format;
                      int lineNo = antlrcpp::downCast<Compound_statementContext *>(_localctx)->r->getLine();
                      writeIntoparserLogFile("Line " + std::to_string(lineNo) + ": compound_statement : LCURL RCURL\n");
                      writeIntoparserLogFile(name+"\n");

                      insertInSymbolTable(lineNo);
                      symbolTable->printAllScopeTable();
                      symbolTable->exitScope();

                  
      break;
    }

    default:
      break;
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- Var_declarationContext ------------------------------------------------------------------

C2105095Parser::Var_declarationContext::Var_declarationContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

C2105095Parser::Type_specifierContext* C2105095Parser::Var_declarationContext::type_specifier() {
  return getRuleContext<C2105095Parser::Type_specifierContext>(0);
}

C2105095Parser::Declaration_listContext* C2105095Parser::Var_declarationContext::declaration_list() {
  return getRuleContext<C2105095Parser::Declaration_listContext>(0);
}

tree::TerminalNode* C2105095Parser::Var_declarationContext::SEMICOLON() {
  return getToken(C2105095Parser::SEMICOLON, 0);
}


size_t C2105095Parser::Var_declarationContext::getRuleIndex() const {
  return C2105095Parser::RuleVar_declaration;
}

void C2105095Parser::Var_declarationContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<C2105095ParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterVar_declaration(this);
}

void C2105095Parser::Var_declarationContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<C2105095ParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitVar_declaration(this);
}

C2105095Parser::Var_declarationContext* C2105095Parser::var_declaration() {
  Var_declarationContext *_localctx = _tracker.createInstance<Var_declarationContext>(_ctx, getState());
  enterRule(_localctx, 14, C2105095Parser::RuleVar_declaration);

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(150);
    antlrcpp::downCast<Var_declarationContext *>(_localctx)->t = type_specifier();
    setState(151);
    antlrcpp::downCast<Var_declarationContext *>(_localctx)->dl = declaration_list(0);
    setState(152);
    antlrcpp::downCast<Var_declarationContext *>(_localctx)->sm = match(C2105095Parser::SEMICOLON);

                antlrcpp::downCast<Var_declarationContext *>(_localctx)->format = (antlrcpp::downCast<Var_declarationContext *>(_localctx)->t != nullptr ? _input->getText(antlrcpp::downCast<Var_declarationContext *>(_localctx)->t->start, antlrcpp::downCast<Var_declarationContext *>(_localctx)->t->stop) : nullptr)+" "+antlrcpp::downCast<Var_declarationContext *>(_localctx)->dl->format+(antlrcpp::downCast<Var_declarationContext *>(_localctx)->sm != nullptr ? antlrcpp::downCast<Var_declarationContext *>(_localctx)->sm->getText() : "")+"\n";
                std::string name = _localctx->format;
                int lineNo = (antlrcpp::downCast<Var_declarationContext *>(_localctx)->t != nullptr ? (antlrcpp::downCast<Var_declarationContext *>(_localctx)->t->start) : nullptr)->getLine();
                writeIntoparserLogFile("Line " + std::to_string(lineNo) + ": var_declaration : type_specifier declaration_list SEMICOLON\n");
                
                insertInSymbolTable2(lineNo,(antlrcpp::downCast<Var_declarationContext *>(_localctx)->t != nullptr ? _input->getText(antlrcpp::downCast<Var_declarationContext *>(_localctx)->t->start, antlrcpp::downCast<Var_declarationContext *>(_localctx)->t->stop) : nullptr));

                if(!symbolTable->isGlobalScope()){
                    labelCounter++;
                    assemblyFile("\nL"+to_string(labelCounter)+":\n");
                }
                 
                writeIntoparserLogFile(name);

            
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- Type_specifierContext ------------------------------------------------------------------

C2105095Parser::Type_specifierContext::Type_specifierContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* C2105095Parser::Type_specifierContext::INT() {
  return getToken(C2105095Parser::INT, 0);
}

tree::TerminalNode* C2105095Parser::Type_specifierContext::FLOAT() {
  return getToken(C2105095Parser::FLOAT, 0);
}

tree::TerminalNode* C2105095Parser::Type_specifierContext::VOID() {
  return getToken(C2105095Parser::VOID, 0);
}


size_t C2105095Parser::Type_specifierContext::getRuleIndex() const {
  return C2105095Parser::RuleType_specifier;
}

void C2105095Parser::Type_specifierContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<C2105095ParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterType_specifier(this);
}

void C2105095Parser::Type_specifierContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<C2105095ParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitType_specifier(this);
}

C2105095Parser::Type_specifierContext* C2105095Parser::type_specifier() {
  Type_specifierContext *_localctx = _tracker.createInstance<Type_specifierContext>(_ctx, getState());
  enterRule(_localctx, 16, C2105095Parser::RuleType_specifier);

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    setState(161);
    _errHandler->sync(this);
    switch (_input->LA(1)) {
      case C2105095Parser::INT: {
        enterOuterAlt(_localctx, 1);
        setState(155);
        antlrcpp::downCast<Type_specifierContext *>(_localctx)->intToken = match(C2105095Parser::INT);

                    std::string name = (antlrcpp::downCast<Type_specifierContext *>(_localctx)->intToken != nullptr ? antlrcpp::downCast<Type_specifierContext *>(_localctx)->intToken->getText() : "");
                    int lineNo = antlrcpp::downCast<Type_specifierContext *>(_localctx)->intToken->getLine();
                    writeIntoparserLogFile("Line " + std::to_string(lineNo) + ": type_specifier : INT\n");
                    writeIntoparserLogFile(name+"\n");
                
        break;
      }

      case C2105095Parser::FLOAT: {
        enterOuterAlt(_localctx, 2);
        setState(157);
        antlrcpp::downCast<Type_specifierContext *>(_localctx)->floatToken = match(C2105095Parser::FLOAT);

                    std::string name = (antlrcpp::downCast<Type_specifierContext *>(_localctx)->floatToken != nullptr ? antlrcpp::downCast<Type_specifierContext *>(_localctx)->floatToken->getText() : "");
                    int lineNo = antlrcpp::downCast<Type_specifierContext *>(_localctx)->floatToken->getLine();
                    writeIntoparserLogFile("Line " + std::to_string(lineNo) + ": type_specifier : FLOAT\n");
                    writeIntoparserLogFile(name+"\n");
                
        break;
      }

      case C2105095Parser::VOID: {
        enterOuterAlt(_localctx, 3);
        setState(159);
        antlrcpp::downCast<Type_specifierContext *>(_localctx)->voidToken = match(C2105095Parser::VOID);

                    std::string name = (antlrcpp::downCast<Type_specifierContext *>(_localctx)->voidToken != nullptr ? antlrcpp::downCast<Type_specifierContext *>(_localctx)->voidToken->getText() : "");
                    int lineNo = antlrcpp::downCast<Type_specifierContext *>(_localctx)->voidToken->getLine();
                    writeIntoparserLogFile("Line " + std::to_string(lineNo) + ": type_specifier : VOID\n");
                    writeIntoparserLogFile(name+"\n");
                
        break;
      }

    default:
      throw NoViableAltException(this);
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- Declaration_listContext ------------------------------------------------------------------

C2105095Parser::Declaration_listContext::Declaration_listContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* C2105095Parser::Declaration_listContext::ID() {
  return getToken(C2105095Parser::ID, 0);
}

tree::TerminalNode* C2105095Parser::Declaration_listContext::LTHIRD() {
  return getToken(C2105095Parser::LTHIRD, 0);
}

tree::TerminalNode* C2105095Parser::Declaration_listContext::CONST_INT() {
  return getToken(C2105095Parser::CONST_INT, 0);
}

tree::TerminalNode* C2105095Parser::Declaration_listContext::RTHIRD() {
  return getToken(C2105095Parser::RTHIRD, 0);
}

tree::TerminalNode* C2105095Parser::Declaration_listContext::COMMA() {
  return getToken(C2105095Parser::COMMA, 0);
}

C2105095Parser::Declaration_listContext* C2105095Parser::Declaration_listContext::declaration_list() {
  return getRuleContext<C2105095Parser::Declaration_listContext>(0);
}


size_t C2105095Parser::Declaration_listContext::getRuleIndex() const {
  return C2105095Parser::RuleDeclaration_list;
}

void C2105095Parser::Declaration_listContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<C2105095ParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterDeclaration_list(this);
}

void C2105095Parser::Declaration_listContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<C2105095ParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitDeclaration_list(this);
}


C2105095Parser::Declaration_listContext* C2105095Parser::declaration_list() {
   return declaration_list(0);
}

C2105095Parser::Declaration_listContext* C2105095Parser::declaration_list(int precedence) {
  ParserRuleContext *parentContext = _ctx;
  size_t parentState = getState();
  C2105095Parser::Declaration_listContext *_localctx = _tracker.createInstance<Declaration_listContext>(_ctx, parentState);
  C2105095Parser::Declaration_listContext *previousContext = _localctx;
  (void)previousContext; // Silence compiler, in case the context is not used by generated code.
  size_t startState = 18;
  enterRecursionRule(_localctx, 18, C2105095Parser::RuleDeclaration_list, precedence);

    

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    unrollRecursionContexts(parentContext);
  });
  try {
    size_t alt;
    enterOuterAlt(_localctx, 1);
    setState(172);
    _errHandler->sync(this);
    switch (getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 9, _ctx)) {
    case 1: {
      setState(164);
      antlrcpp::downCast<Declaration_listContext *>(_localctx)->idToken = match(C2105095Parser::ID);

              	std::string name = (antlrcpp::downCast<Declaration_listContext *>(_localctx)->idToken != nullptr ? antlrcpp::downCast<Declaration_listContext *>(_localctx)->idToken->getText() : "");
                  antlrcpp::downCast<Declaration_listContext *>(_localctx)->format = name;
              	int lineNo = antlrcpp::downCast<Declaration_listContext *>(_localctx)->idToken->getLine();
              	writeIntoparserLogFile("Line " + std::to_string(lineNo) + ": declaration_list : ID\n");
              	writeIntoparserLogFile(name+"\n");

                  pending.push_back((antlrcpp::downCast<Declaration_listContext *>(_localctx)->idToken != nullptr ? antlrcpp::downCast<Declaration_listContext *>(_localctx)->idToken->getText() : ""));
                  pendingWithType.push_back(make_pair((antlrcpp::downCast<Declaration_listContext *>(_localctx)->idToken != nullptr ? antlrcpp::downCast<Declaration_listContext *>(_localctx)->idToken->getText() : ""), ""));

                  //stk.push((antlrcpp::downCast<Declaration_listContext *>(_localctx)->idToken != nullptr ? antlrcpp::downCast<Declaration_listContext *>(_localctx)->idToken->getText() : ""));
                  if(!(symbolTable->isGlobalScope())){
                      assemblyFile("SUB SP,2");
                  }


                  
      break;
    }

    case 2: {
      setState(166);
      antlrcpp::downCast<Declaration_listContext *>(_localctx)->idToken = match(C2105095Parser::ID);
      pending.push_back((antlrcpp::downCast<Declaration_listContext *>(_localctx)->idToken != nullptr ? antlrcpp::downCast<Declaration_listContext *>(_localctx)->idToken->getText() : ""));
      setState(168);
      antlrcpp::downCast<Declaration_listContext *>(_localctx)->lthirdToken = match(C2105095Parser::LTHIRD);
      setState(169);
      antlrcpp::downCast<Declaration_listContext *>(_localctx)->const_intToken = match(C2105095Parser::CONST_INT);
      setState(170);
      antlrcpp::downCast<Declaration_listContext *>(_localctx)->rthirdToken = match(C2105095Parser::RTHIRD);


                  std::string name = (antlrcpp::downCast<Declaration_listContext *>(_localctx)->idToken != nullptr ? antlrcpp::downCast<Declaration_listContext *>(_localctx)->idToken->getText() : "")+(antlrcpp::downCast<Declaration_listContext *>(_localctx)->lthirdToken != nullptr ? antlrcpp::downCast<Declaration_listContext *>(_localctx)->lthirdToken->getText() : "")+(antlrcpp::downCast<Declaration_listContext *>(_localctx)->const_intToken != nullptr ? antlrcpp::downCast<Declaration_listContext *>(_localctx)->const_intToken->getText() : "")+(antlrcpp::downCast<Declaration_listContext *>(_localctx)->rthirdToken != nullptr ? antlrcpp::downCast<Declaration_listContext *>(_localctx)->rthirdToken->getText() : "");
                  antlrcpp::downCast<Declaration_listContext *>(_localctx)->format = name;
                  int lineNo = antlrcpp::downCast<Declaration_listContext *>(_localctx)->idToken->getLine();
                  writeIntoparserLogFile("Line " + std::to_string(lineNo) + ": declaration_list : ID LTHIRD CONST_INT RTHIRD\n");
                  writeIntoparserLogFile(name+"\n");

                  pendingWithType.push_back(make_pair((antlrcpp::downCast<Declaration_listContext *>(_localctx)->idToken != nullptr ? antlrcpp::downCast<Declaration_listContext *>(_localctx)->idToken->getText() : ""), "array"));

                  arraySize[(antlrcpp::downCast<Declaration_listContext *>(_localctx)->idToken != nullptr ? antlrcpp::downCast<Declaration_listContext *>(_localctx)->idToken->getText() : "")]=(antlrcpp::downCast<Declaration_listContext *>(_localctx)->const_intToken != nullptr ? antlrcpp::downCast<Declaration_listContext *>(_localctx)->const_intToken->getText() : "");
                  int size=2*stoi((antlrcpp::downCast<Declaration_listContext *>(_localctx)->const_intToken != nullptr ? antlrcpp::downCast<Declaration_listContext *>(_localctx)->const_intToken->getText() : ""));

                  if(!(symbolTable->isGlobalScope())){
                      assemblyFile("SUB SP,"+to_string(size));
                  }
                  

                  
      break;
    }

    default:
      break;
    }
    _ctx->stop = _input->LT(-1);
    setState(188);
    _errHandler->sync(this);
    alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 11, _ctx);
    while (alt != 2 && alt != atn::ATN::INVALID_ALT_NUMBER) {
      if (alt == 1) {
        if (!_parseListeners.empty())
          triggerExitRuleEvent();
        previousContext = _localctx;
        setState(186);
        _errHandler->sync(this);
        switch (getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 10, _ctx)) {
        case 1: {
          _localctx = _tracker.createInstance<Declaration_listContext>(parentContext, parentState);
          _localctx->dl = previousContext;
          pushNewRecursionContext(_localctx, startState, RuleDeclaration_list);
          setState(174);

          if (!(precpred(_ctx, 4))) throw FailedPredicateException(this, "precpred(_ctx, 4)");
          setState(175);
          antlrcpp::downCast<Declaration_listContext *>(_localctx)->commaToken = match(C2105095Parser::COMMA);
          setState(176);
          antlrcpp::downCast<Declaration_listContext *>(_localctx)->idToken = match(C2105095Parser::ID);

                                
                                std::string name = antlrcpp::downCast<Declaration_listContext *>(_localctx)->dl->format+(antlrcpp::downCast<Declaration_listContext *>(_localctx)->commaToken != nullptr ? antlrcpp::downCast<Declaration_listContext *>(_localctx)->commaToken->getText() : "")+(antlrcpp::downCast<Declaration_listContext *>(_localctx)->idToken != nullptr ? antlrcpp::downCast<Declaration_listContext *>(_localctx)->idToken->getText() : "");
                                antlrcpp::downCast<Declaration_listContext *>(_localctx)->format = name;
                                int lineNo = (antlrcpp::downCast<Declaration_listContext *>(_localctx)->dl != nullptr ? (antlrcpp::downCast<Declaration_listContext *>(_localctx)->dl->start) : nullptr)->getLine();
                                writeIntoparserLogFile("Line " + std::to_string(lineNo) + ": declaration_list : declaration_list COMMA ID\n");
                                writeIntoparserLogFile(name+"\n");

                                pending.push_back((antlrcpp::downCast<Declaration_listContext *>(_localctx)->idToken != nullptr ? antlrcpp::downCast<Declaration_listContext *>(_localctx)->idToken->getText() : ""));
                                pendingWithType.push_back(make_pair((antlrcpp::downCast<Declaration_listContext *>(_localctx)->idToken != nullptr ? antlrcpp::downCast<Declaration_listContext *>(_localctx)->idToken->getText() : ""), ""));

                                
                                if(!(symbolTable->isGlobalScope())){
                                    assemblyFile("SUB SP,2");
                                }
                                
                                
                                
          break;
        }

        case 2: {
          _localctx = _tracker.createInstance<Declaration_listContext>(parentContext, parentState);
          _localctx->dl = previousContext;
          pushNewRecursionContext(_localctx, startState, RuleDeclaration_list);
          setState(178);

          if (!(precpred(_ctx, 3))) throw FailedPredicateException(this, "precpred(_ctx, 3)");
          setState(179);
          antlrcpp::downCast<Declaration_listContext *>(_localctx)->commaToken = match(C2105095Parser::COMMA);
          setState(180);
          antlrcpp::downCast<Declaration_listContext *>(_localctx)->idToken = match(C2105095Parser::ID);
          pending.push_back((antlrcpp::downCast<Declaration_listContext *>(_localctx)->idToken != nullptr ? antlrcpp::downCast<Declaration_listContext *>(_localctx)->idToken->getText() : ""));
          setState(182);
          antlrcpp::downCast<Declaration_listContext *>(_localctx)->lthirdToken = match(C2105095Parser::LTHIRD);
          setState(183);
          antlrcpp::downCast<Declaration_listContext *>(_localctx)->const_intToken = match(C2105095Parser::CONST_INT);
          setState(184);
          antlrcpp::downCast<Declaration_listContext *>(_localctx)->rthirdToken = match(C2105095Parser::RTHIRD);


                                std::string name = antlrcpp::downCast<Declaration_listContext *>(_localctx)->dl->format+(antlrcpp::downCast<Declaration_listContext *>(_localctx)->commaToken != nullptr ? antlrcpp::downCast<Declaration_listContext *>(_localctx)->commaToken->getText() : "")+(antlrcpp::downCast<Declaration_listContext *>(_localctx)->idToken != nullptr ? antlrcpp::downCast<Declaration_listContext *>(_localctx)->idToken->getText() : "")+(antlrcpp::downCast<Declaration_listContext *>(_localctx)->lthirdToken != nullptr ? antlrcpp::downCast<Declaration_listContext *>(_localctx)->lthirdToken->getText() : "")+(antlrcpp::downCast<Declaration_listContext *>(_localctx)->const_intToken != nullptr ? antlrcpp::downCast<Declaration_listContext *>(_localctx)->const_intToken->getText() : "")+(antlrcpp::downCast<Declaration_listContext *>(_localctx)->rthirdToken != nullptr ? antlrcpp::downCast<Declaration_listContext *>(_localctx)->rthirdToken->getText() : "");
                                antlrcpp::downCast<Declaration_listContext *>(_localctx)->format = name;
                                int lineNo = (antlrcpp::downCast<Declaration_listContext *>(_localctx)->dl != nullptr ? (antlrcpp::downCast<Declaration_listContext *>(_localctx)->dl->start) : nullptr)->getLine();
                                writeIntoparserLogFile("Line " + std::to_string(lineNo) + ": declaration_list : declaration_list COMMA ID LTHIRD CONST_INT RTHIRD\n");
                                writeIntoparserLogFile(name+"\n");

                        
                                pendingWithType.push_back(make_pair((antlrcpp::downCast<Declaration_listContext *>(_localctx)->idToken != nullptr ? antlrcpp::downCast<Declaration_listContext *>(_localctx)->idToken->getText() : ""), "array"));
                                

                                
          break;
        }

        default:
          break;
        } 
      }
      setState(190);
      _errHandler->sync(this);
      alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 11, _ctx);
    }
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }
  return _localctx;
}

//----------------- StatementsContext ------------------------------------------------------------------

C2105095Parser::StatementsContext::StatementsContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

C2105095Parser::StatementContext* C2105095Parser::StatementsContext::statement() {
  return getRuleContext<C2105095Parser::StatementContext>(0);
}

C2105095Parser::StatementsContext* C2105095Parser::StatementsContext::statements() {
  return getRuleContext<C2105095Parser::StatementsContext>(0);
}


size_t C2105095Parser::StatementsContext::getRuleIndex() const {
  return C2105095Parser::RuleStatements;
}

void C2105095Parser::StatementsContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<C2105095ParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterStatements(this);
}

void C2105095Parser::StatementsContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<C2105095ParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitStatements(this);
}


C2105095Parser::StatementsContext* C2105095Parser::statements() {
   return statements(0);
}

C2105095Parser::StatementsContext* C2105095Parser::statements(int precedence) {
  ParserRuleContext *parentContext = _ctx;
  size_t parentState = getState();
  C2105095Parser::StatementsContext *_localctx = _tracker.createInstance<StatementsContext>(_ctx, parentState);
  C2105095Parser::StatementsContext *previousContext = _localctx;
  (void)previousContext; // Silence compiler, in case the context is not used by generated code.
  size_t startState = 20;
  enterRecursionRule(_localctx, 20, C2105095Parser::RuleStatements, precedence);

    

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    unrollRecursionContexts(parentContext);
  });
  try {
    size_t alt;
    enterOuterAlt(_localctx, 1);
    setState(192);
    antlrcpp::downCast<StatementsContext *>(_localctx)->s = statement();

                antlrcpp::downCast<StatementsContext *>(_localctx)->isReturn = antlrcpp::downCast<StatementsContext *>(_localctx)->s->isReturn;
                antlrcpp::downCast<StatementsContext *>(_localctx)->format = antlrcpp::downCast<StatementsContext *>(_localctx)->s->format;
                std::string name = antlrcpp::downCast<StatementsContext *>(_localctx)->s->format;
                int lineNo = (antlrcpp::downCast<StatementsContext *>(_localctx)->s != nullptr ? (antlrcpp::downCast<StatementsContext *>(_localctx)->s->start) : nullptr)->getLine();
                writeIntoparserLogFile("Line " + std::to_string(lineNo) + ": statements : statement\n");
                writeIntoparserLogFile(name+"\n");

           
    _ctx->stop = _input->LT(-1);
    setState(201);
    _errHandler->sync(this);
    alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 12, _ctx);
    while (alt != 2 && alt != atn::ATN::INVALID_ALT_NUMBER) {
      if (alt == 1) {
        if (!_parseListeners.empty())
          triggerExitRuleEvent();
        previousContext = _localctx;
        _localctx = _tracker.createInstance<StatementsContext>(parentContext, parentState);
        _localctx->left = previousContext;
        pushNewRecursionContext(_localctx, startState, RuleStatements);
        setState(195);

        if (!(precpred(_ctx, 1))) throw FailedPredicateException(this, "precpred(_ctx, 1)");
        setState(196);
        antlrcpp::downCast<StatementsContext *>(_localctx)->right = statement();

                              antlrcpp::downCast<StatementsContext *>(_localctx)->isReturn = antlrcpp::downCast<StatementsContext *>(_localctx)->right->isReturn;
                              antlrcpp::downCast<StatementsContext *>(_localctx)->format =  antlrcpp::downCast<StatementsContext *>(_localctx)->left->format+antlrcpp::downCast<StatementsContext *>(_localctx)->right->format;
                              std::string name = _localctx->format;
                              int lineNo = antlrcpp::downCast<StatementsContext *>(_localctx)->right->stop->getLine();
                              if(antlrcpp::downCast<StatementsContext *>(_localctx)->right->format!= "" ){
                                  writeIntoparserLogFile("Line " + std::to_string(lineNo) + ": statements : statements statement\n");
                                  writeIntoparserLogFile(name+"\n");
                              }     

                           
      }
      setState(203);
      _errHandler->sync(this);
      alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 12, _ctx);
    }
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }
  return _localctx;
}

//----------------- StatementContext ------------------------------------------------------------------

C2105095Parser::StatementContext::StatementContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

C2105095Parser::Var_declarationContext* C2105095Parser::StatementContext::var_declaration() {
  return getRuleContext<C2105095Parser::Var_declarationContext>(0);
}

std::vector<C2105095Parser::Expression_statementContext *> C2105095Parser::StatementContext::expression_statement() {
  return getRuleContexts<C2105095Parser::Expression_statementContext>();
}

C2105095Parser::Expression_statementContext* C2105095Parser::StatementContext::expression_statement(size_t i) {
  return getRuleContext<C2105095Parser::Expression_statementContext>(i);
}

C2105095Parser::Compound_statementContext* C2105095Parser::StatementContext::compound_statement() {
  return getRuleContext<C2105095Parser::Compound_statementContext>(0);
}

tree::TerminalNode* C2105095Parser::StatementContext::FOR() {
  return getToken(C2105095Parser::FOR, 0);
}

tree::TerminalNode* C2105095Parser::StatementContext::LPAREN() {
  return getToken(C2105095Parser::LPAREN, 0);
}

tree::TerminalNode* C2105095Parser::StatementContext::RPAREN() {
  return getToken(C2105095Parser::RPAREN, 0);
}

C2105095Parser::ExpressionContext* C2105095Parser::StatementContext::expression() {
  return getRuleContext<C2105095Parser::ExpressionContext>(0);
}

std::vector<C2105095Parser::StatementContext *> C2105095Parser::StatementContext::statement() {
  return getRuleContexts<C2105095Parser::StatementContext>();
}

C2105095Parser::StatementContext* C2105095Parser::StatementContext::statement(size_t i) {
  return getRuleContext<C2105095Parser::StatementContext>(i);
}

tree::TerminalNode* C2105095Parser::StatementContext::IF() {
  return getToken(C2105095Parser::IF, 0);
}

tree::TerminalNode* C2105095Parser::StatementContext::ELSE() {
  return getToken(C2105095Parser::ELSE, 0);
}

tree::TerminalNode* C2105095Parser::StatementContext::WHILE() {
  return getToken(C2105095Parser::WHILE, 0);
}

tree::TerminalNode* C2105095Parser::StatementContext::PRINTLN() {
  return getToken(C2105095Parser::PRINTLN, 0);
}

tree::TerminalNode* C2105095Parser::StatementContext::ID() {
  return getToken(C2105095Parser::ID, 0);
}

tree::TerminalNode* C2105095Parser::StatementContext::SEMICOLON() {
  return getToken(C2105095Parser::SEMICOLON, 0);
}

tree::TerminalNode* C2105095Parser::StatementContext::RETURN() {
  return getToken(C2105095Parser::RETURN, 0);
}


size_t C2105095Parser::StatementContext::getRuleIndex() const {
  return C2105095Parser::RuleStatement;
}

void C2105095Parser::StatementContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<C2105095ParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterStatement(this);
}

void C2105095Parser::StatementContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<C2105095ParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitStatement(this);
}

C2105095Parser::StatementContext* C2105095Parser::statement() {
  StatementContext *_localctx = _tracker.createInstance<StatementContext>(_ctx, getState());
  enterRule(_localctx, 22, C2105095Parser::RuleStatement);

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    setState(263);
    _errHandler->sync(this);
    switch (getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 13, _ctx)) {
    case 1: {
      enterOuterAlt(_localctx, 1);
      setState(204);
      antlrcpp::downCast<StatementContext *>(_localctx)->v = var_declaration();

                  antlrcpp::downCast<StatementContext *>(_localctx)->isReturn = false;
                  antlrcpp::downCast<StatementContext *>(_localctx)->format =  antlrcpp::downCast<StatementContext *>(_localctx)->v->format;
                  std::string name = antlrcpp::downCast<StatementContext *>(_localctx)->v->format;
                  int lineNo = (antlrcpp::downCast<StatementContext *>(_localctx)->v != nullptr ? (antlrcpp::downCast<StatementContext *>(_localctx)->v->start) : nullptr)->getLine();
                  writeIntoparserLogFile("Line " + std::to_string(lineNo) + ": statement : var_declaration\n");
                  writeIntoparserLogFile(name+"\n");
             
      break;
    }

    case 2: {
      enterOuterAlt(_localctx, 2);
      setState(207);
      antlrcpp::downCast<StatementContext *>(_localctx)->e = expression_statement();

                  antlrcpp::downCast<StatementContext *>(_localctx)->isReturn = false;
                  antlrcpp::downCast<StatementContext *>(_localctx)->format =  antlrcpp::downCast<StatementContext *>(_localctx)->e->format+"\n";
                  std::string name = _localctx->format;
                  int lineNo = antlrcpp::downCast<StatementContext *>(_localctx)->e->start->getLine();
                  if(antlrcpp::downCast<StatementContext *>(_localctx)->e->format!=""){
                      writeIntoparserLogFile("Line " + std::to_string(lineNo) + ": statement : expression_statement\n");
                      writeIntoparserLogFile(name);
                  }else{
                      antlrcpp::downCast<StatementContext *>(_localctx)->format = "";
                  }
                  
             
      break;
    }

    case 3: {
      enterOuterAlt(_localctx, 3);
      setState(210);
      antlrcpp::downCast<StatementContext *>(_localctx)->c = compound_statement();

                  antlrcpp::downCast<StatementContext *>(_localctx)->isReturn = false;
                  antlrcpp::downCast<StatementContext *>(_localctx)->format =  antlrcpp::downCast<StatementContext *>(_localctx)->c->format;
                  std::string name = antlrcpp::downCast<StatementContext *>(_localctx)->c->format;
                  int lineNo = antlrcpp::downCast<StatementContext *>(_localctx)->c->stop->getLine();
                  writeIntoparserLogFile("Line " + std::to_string(lineNo) + ": statement : compound_statement\n");
                  writeIntoparserLogFile(name+"\n");
             
      break;
    }

    case 4: {
      enterOuterAlt(_localctx, 4);
      setState(213);
      antlrcpp::downCast<StatementContext *>(_localctx)->forToken = match(C2105095Parser::FOR);
      setState(214);
      antlrcpp::downCast<StatementContext *>(_localctx)->lparenToken = match(C2105095Parser::LPAREN);
      setState(215);
      antlrcpp::downCast<StatementContext *>(_localctx)->ex1 = expression_statement();
      setState(216);
      antlrcpp::downCast<StatementContext *>(_localctx)->ex2 = expression_statement();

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
                  

              
      setState(218);
      antlrcpp::downCast<StatementContext *>(_localctx)->ex = expression();
      setState(219);
      antlrcpp::downCast<StatementContext *>(_localctx)->rparenToken = match(C2105095Parser::RPAREN);


                  assemblyFile("JMP "+loopLabels.back());
                  assemblyFile("\n"+trueLabels.back()+":\n");
                  trueLabels.pop_back();
                  
              
      setState(221);
      antlrcpp::downCast<StatementContext *>(_localctx)->s = statement();

                  assemblyFile("JMP "+conditionsLabels.back());
                  conditionsLabels.pop_back();

                  assemblyFile("\n"+falseLabels.back()+":\n");
                  falseLabels.pop_back();

                  antlrcpp::downCast<StatementContext *>(_localctx)->isReturn = false;
                  antlrcpp::downCast<StatementContext *>(_localctx)->format =  (antlrcpp::downCast<StatementContext *>(_localctx)->forToken != nullptr ? antlrcpp::downCast<StatementContext *>(_localctx)->forToken->getText() : "")+(antlrcpp::downCast<StatementContext *>(_localctx)->lparenToken != nullptr ? antlrcpp::downCast<StatementContext *>(_localctx)->lparenToken->getText() : "")+antlrcpp::downCast<StatementContext *>(_localctx)->ex1->format+antlrcpp::downCast<StatementContext *>(_localctx)->ex2->format+(antlrcpp::downCast<StatementContext *>(_localctx)->ex != nullptr ? _input->getText(antlrcpp::downCast<StatementContext *>(_localctx)->ex->start, antlrcpp::downCast<StatementContext *>(_localctx)->ex->stop) : nullptr)+(antlrcpp::downCast<StatementContext *>(_localctx)->rparenToken != nullptr ? antlrcpp::downCast<StatementContext *>(_localctx)->rparenToken->getText() : "")+antlrcpp::downCast<StatementContext *>(_localctx)->s->format;
                  std::string name = _localctx->format;
                  int lineNo = antlrcpp::downCast<StatementContext *>(_localctx)->s->stop->getLine();
                  writeIntoparserLogFile("Line " + std::to_string(lineNo) + ": statement : FOR LPAREN expression_statement expression_statement expression RPAREN statement\n");
                  writeIntoparserLogFile(name+"\n");
              
      break;
    }

    case 5: {
      enterOuterAlt(_localctx, 5);
      setState(224);
      antlrcpp::downCast<StatementContext *>(_localctx)->ifToken = match(C2105095Parser::IF);
      setState(225);
      antlrcpp::downCast<StatementContext *>(_localctx)->lparenToken = match(C2105095Parser::LPAREN);
      setState(226);
      antlrcpp::downCast<StatementContext *>(_localctx)->ex = expression();

                  labelCounter++;
                  int elseL=labelCounter;
                  falseLabels.push_back("L"+std::to_string(elseL));
                  assemblyFile("POP AX\nCMP AX,0\nJE L"+std::to_string(elseL));
                  

              
      setState(228);
      antlrcpp::downCast<StatementContext *>(_localctx)->rparenToken = match(C2105095Parser::RPAREN);
      setState(229);
      antlrcpp::downCast<StatementContext *>(_localctx)->s = statement();


                  assemblyFile("\n"+falseLabels.back()+":\n");
                  falseLabels.pop_back();
                  
                  antlrcpp::downCast<StatementContext *>(_localctx)->isReturn = false;
                  antlrcpp::downCast<StatementContext *>(_localctx)->format =  (antlrcpp::downCast<StatementContext *>(_localctx)->ifToken != nullptr ? antlrcpp::downCast<StatementContext *>(_localctx)->ifToken->getText() : "")+(antlrcpp::downCast<StatementContext *>(_localctx)->lparenToken != nullptr ? antlrcpp::downCast<StatementContext *>(_localctx)->lparenToken->getText() : "")+(antlrcpp::downCast<StatementContext *>(_localctx)->ex != nullptr ? _input->getText(antlrcpp::downCast<StatementContext *>(_localctx)->ex->start, antlrcpp::downCast<StatementContext *>(_localctx)->ex->stop) : nullptr)+(antlrcpp::downCast<StatementContext *>(_localctx)->rparenToken != nullptr ? antlrcpp::downCast<StatementContext *>(_localctx)->rparenToken->getText() : "")+antlrcpp::downCast<StatementContext *>(_localctx)->s->format;
                  std::string name = _localctx->format;
                  int lineNo = antlrcpp::downCast<StatementContext *>(_localctx)->s->stop->getLine();
                  writeIntoparserLogFile("Line " + std::to_string(lineNo) + ": statement : IF LPAREN expression RPAREN statement\n");
                  writeIntoparserLogFile(name+"\n");
            
      break;
    }

    case 6: {
      enterOuterAlt(_localctx, 6);
      setState(232);
      antlrcpp::downCast<StatementContext *>(_localctx)->ifToken = match(C2105095Parser::IF);
      setState(233);
      antlrcpp::downCast<StatementContext *>(_localctx)->lparenToken = match(C2105095Parser::LPAREN);
      setState(234);
      antlrcpp::downCast<StatementContext *>(_localctx)->ex = expression();

                  labelCounter++;
                  int elseL=labelCounter;
                  falseLabels.push_back("L"+std::to_string(elseL));
                  assemblyFile("POP AX\nCMP AX,0\nJE L"+std::to_string(elseL));
                  

              
      setState(236);
      antlrcpp::downCast<StatementContext *>(_localctx)->rparenToken = match(C2105095Parser::RPAREN);
      setState(237);
      antlrcpp::downCast<StatementContext *>(_localctx)->s1 = statement();

                  labelCounter++;
                  int exitL=labelCounter;
                  exitLabels.push_back("L"+std::to_string(exitL));
                  assemblyFile("JMP L"+std::to_string(exitL));
                  assemblyFile("\n"+falseLabels.back()+":\n");
                  falseLabels.pop_back();

              
      setState(239);
      antlrcpp::downCast<StatementContext *>(_localctx)->elseToken = match(C2105095Parser::ELSE);
      setState(240);
      antlrcpp::downCast<StatementContext *>(_localctx)->s2 = statement();

                  assemblyFile("\n"+exitLabels.back()+":\n");
                  exitLabels.pop_back();

                  antlrcpp::downCast<StatementContext *>(_localctx)->isReturn = false;
                  std::string withoutNewline = stripNewlines(antlrcpp::downCast<StatementContext *>(_localctx)->s1->format);
                  antlrcpp::downCast<StatementContext *>(_localctx)->format =  (antlrcpp::downCast<StatementContext *>(_localctx)->ifToken != nullptr ? antlrcpp::downCast<StatementContext *>(_localctx)->ifToken->getText() : "")+(antlrcpp::downCast<StatementContext *>(_localctx)->lparenToken != nullptr ? antlrcpp::downCast<StatementContext *>(_localctx)->lparenToken->getText() : "")+(antlrcpp::downCast<StatementContext *>(_localctx)->ex != nullptr ? _input->getText(antlrcpp::downCast<StatementContext *>(_localctx)->ex->start, antlrcpp::downCast<StatementContext *>(_localctx)->ex->stop) : nullptr)+(antlrcpp::downCast<StatementContext *>(_localctx)->rparenToken != nullptr ? antlrcpp::downCast<StatementContext *>(_localctx)->rparenToken->getText() : "")+withoutNewline+(antlrcpp::downCast<StatementContext *>(_localctx)->elseToken != nullptr ? antlrcpp::downCast<StatementContext *>(_localctx)->elseToken->getText() : "")+" "+antlrcpp::downCast<StatementContext *>(_localctx)->s2->format;
                  std::string name = _localctx->format;
                  int lineNo = antlrcpp::downCast<StatementContext *>(_localctx)->s2->stop->getLine();
                  writeIntoparserLogFile("Line " + std::to_string(lineNo) + ": statement : IF LPAREN expression RPAREN statement ELSE statement\n");
                  writeIntoparserLogFile(name+"\n");
            
      break;
    }

    case 7: {
      enterOuterAlt(_localctx, 7);
      setState(243);
      antlrcpp::downCast<StatementContext *>(_localctx)->whileToken = match(C2105095Parser::WHILE);
      setState(244);
      antlrcpp::downCast<StatementContext *>(_localctx)->lparenToken = match(C2105095Parser::LPAREN);

                  labelCounter++;
                  loopLabels.push_back("L"+std::to_string(labelCounter));
                  assemblyFile("\n"+loopLabels.back()+":\n"); 

              
      setState(246);
      antlrcpp::downCast<StatementContext *>(_localctx)->ex = expression();


                  if(containsIncrementOrDecrement((antlrcpp::downCast<StatementContext *>(_localctx)->ex != nullptr ? _input->getText(antlrcpp::downCast<StatementContext *>(_localctx)->ex->start, antlrcpp::downCast<StatementContext *>(_localctx)->ex->stop) : nullptr))){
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
                                

              
      setState(248);
      antlrcpp::downCast<StatementContext *>(_localctx)->rparenToken = match(C2105095Parser::RPAREN);
      setState(249);
      antlrcpp::downCast<StatementContext *>(_localctx)->s = statement();

                  
                  if(containsIncrementOrDecrement((antlrcpp::downCast<StatementContext *>(_localctx)->ex != nullptr ? _input->getText(antlrcpp::downCast<StatementContext *>(_localctx)->ex->start, antlrcpp::downCast<StatementContext *>(_localctx)->ex->stop) : nullptr))){
                      
                      assemblyFile("POP AX\nCMP AX,0\nJL "+falseLabels.back());
                      
                  }

                  assemblyFile("JMP "+loopLabels.back());
                  loopLabels.pop_back();

                  assemblyFile("\n"+falseLabels.back()+":\n");
                  falseLabels.pop_back();

                  antlrcpp::downCast<StatementContext *>(_localctx)->isReturn = false;
                  antlrcpp::downCast<StatementContext *>(_localctx)->format =  (antlrcpp::downCast<StatementContext *>(_localctx)->whileToken != nullptr ? antlrcpp::downCast<StatementContext *>(_localctx)->whileToken->getText() : "")+(antlrcpp::downCast<StatementContext *>(_localctx)->lparenToken != nullptr ? antlrcpp::downCast<StatementContext *>(_localctx)->lparenToken->getText() : "")+(antlrcpp::downCast<StatementContext *>(_localctx)->ex != nullptr ? _input->getText(antlrcpp::downCast<StatementContext *>(_localctx)->ex->start, antlrcpp::downCast<StatementContext *>(_localctx)->ex->stop) : nullptr)+(antlrcpp::downCast<StatementContext *>(_localctx)->rparenToken != nullptr ? antlrcpp::downCast<StatementContext *>(_localctx)->rparenToken->getText() : "")+antlrcpp::downCast<StatementContext *>(_localctx)->s->format;
                  std::string name = _localctx->format;
                  int lineNo = antlrcpp::downCast<StatementContext *>(_localctx)->s->stop->getLine();
                  writeIntoparserLogFile("Line " + std::to_string(lineNo) + ": statement : WHILE LPAREN expression RPAREN statement\n");
                  writeIntoparserLogFile(name+"\n");
            
      break;
    }

    case 8: {
      enterOuterAlt(_localctx, 8);
      setState(252);
      antlrcpp::downCast<StatementContext *>(_localctx)->printlnToken = match(C2105095Parser::PRINTLN);
      setState(253);
      antlrcpp::downCast<StatementContext *>(_localctx)->lparenToken = match(C2105095Parser::LPAREN);
      setState(254);
      antlrcpp::downCast<StatementContext *>(_localctx)->idToken = match(C2105095Parser::ID);
      setState(255);
      antlrcpp::downCast<StatementContext *>(_localctx)->rparenToken = match(C2105095Parser::RPAREN);
      setState(256);
      antlrcpp::downCast<StatementContext *>(_localctx)->semicolonToken = match(C2105095Parser::SEMICOLON);

                  
                  antlrcpp::downCast<StatementContext *>(_localctx)->isReturn = false;
                  antlrcpp::downCast<StatementContext *>(_localctx)->format =  (antlrcpp::downCast<StatementContext *>(_localctx)->printlnToken != nullptr ? antlrcpp::downCast<StatementContext *>(_localctx)->printlnToken->getText() : "")+(antlrcpp::downCast<StatementContext *>(_localctx)->lparenToken != nullptr ? antlrcpp::downCast<StatementContext *>(_localctx)->lparenToken->getText() : "")+(antlrcpp::downCast<StatementContext *>(_localctx)->idToken != nullptr ? antlrcpp::downCast<StatementContext *>(_localctx)->idToken->getText() : "")+(antlrcpp::downCast<StatementContext *>(_localctx)->rparenToken != nullptr ? antlrcpp::downCast<StatementContext *>(_localctx)->rparenToken->getText() : "")+(antlrcpp::downCast<StatementContext *>(_localctx)->semicolonToken != nullptr ? antlrcpp::downCast<StatementContext *>(_localctx)->semicolonToken->getText() : "")+"\n";
                  std::string name = _localctx->format;
                  int lineNo = antlrcpp::downCast<StatementContext *>(_localctx)->printlnToken->getLine();
                  writeIntoparserLogFile("Line " + std::to_string(lineNo) + ": statement : PRINTLN LPAREN ID RPAREN SEMICOLON\n");
                  

                  SymbolInfo* sym = symbolTable->lookUp((antlrcpp::downCast<StatementContext *>(_localctx)->idToken != nullptr ? antlrcpp::downCast<StatementContext *>(_localctx)->idToken->getText() : ""));

                  if(sym != NULL){
                      //labelCounter++;
                      //assemblyFile("\nL"+to_string(labelCounter)+"\n");
                      if(sym->getGlobal()){
                          assemblyFile("MOV AX,"+(antlrcpp::downCast<StatementContext *>(_localctx)->idToken != nullptr ? antlrcpp::downCast<StatementContext *>(_localctx)->idToken->getText() : ""));
                      }else{
                          assemblyFile("MOV AX,[BP-"+std::to_string(sym->getStackOffset())+"]");
                      }
                      
                      assemblyFile("CALL print_output");
                      assemblyFile("CALL new_line");
                  }

                  //labelCounter++;
                  //assemblyFile("\nL"+to_string(labelCounter)+":\n");

                  writeIntoparserLogFile(name+"\n");

                  
            
      break;
    }

    case 9: {
      enterOuterAlt(_localctx, 9);
      setState(258);
      antlrcpp::downCast<StatementContext *>(_localctx)->returnToken = match(C2105095Parser::RETURN);
      setState(259);
      antlrcpp::downCast<StatementContext *>(_localctx)->ex = expression();
      setState(260);
      antlrcpp::downCast<StatementContext *>(_localctx)->semicolonToken = match(C2105095Parser::SEMICOLON);


                  
                  labelCounter++;
                  returnLabels.push_back("L"+to_string(labelCounter));

                  //assemblyFile("\nL"+std::to_string(labelCounter)+":\n");

                  // returning from main
                  if((antlrcpp::downCast<StatementContext *>(_localctx)->ex != nullptr ? _input->getText(antlrcpp::downCast<StatementContext *>(_localctx)->ex->start, antlrcpp::downCast<StatementContext *>(_localctx)->ex->stop) : nullptr) == "0"){

                      assemblyFile("\n"+returnLabels.back()+":\n");
                      returnLabels.pop_back();

                      assemblyFile("ADD SP,"+std::to_string(offset));
                      assemblyFile("POP BP\nMOV AH, 01h\nINT 21h\nMOV AX,4CH\nINT 21H\nmain ENDP\nEND main");
                      
                  }else{
                      SymbolInfo* sym1=symbolTable->lookUp((antlrcpp::downCast<StatementContext *>(_localctx)->ex != nullptr ? _input->getText(antlrcpp::downCast<StatementContext *>(_localctx)->ex->start, antlrcpp::downCast<StatementContext *>(_localctx)->ex->stop) : nullptr));
                      if(sym1!=NULL){

                          if(sym1->getGlobal()){
                              assemblyFile("MOV AX,"+(antlrcpp::downCast<StatementContext *>(_localctx)->ex != nullptr ? _input->getText(antlrcpp::downCast<StatementContext *>(_localctx)->ex->start, antlrcpp::downCast<StatementContext *>(_localctx)->ex->stop) : nullptr));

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

                  antlrcpp::downCast<StatementContext *>(_localctx)->isReturn = true;
                  antlrcpp::downCast<StatementContext *>(_localctx)->format =  (antlrcpp::downCast<StatementContext *>(_localctx)->returnToken != nullptr ? antlrcpp::downCast<StatementContext *>(_localctx)->returnToken->getText() : "")+" "+(antlrcpp::downCast<StatementContext *>(_localctx)->ex != nullptr ? _input->getText(antlrcpp::downCast<StatementContext *>(_localctx)->ex->start, antlrcpp::downCast<StatementContext *>(_localctx)->ex->stop) : nullptr)+(antlrcpp::downCast<StatementContext *>(_localctx)->semicolonToken != nullptr ? antlrcpp::downCast<StatementContext *>(_localctx)->semicolonToken->getText() : "")+"\n";
                  std::string name = _localctx->format;
                  int lineNo = antlrcpp::downCast<StatementContext *>(_localctx)->returnToken->getLine();
                  writeIntoparserLogFile("Line " + std::to_string(lineNo) + ": statement : RETURN expression SEMICOLON\n");
                  writeIntoparserLogFile(name+"\n");
            
      break;
    }

    default:
      break;
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- Expression_statementContext ------------------------------------------------------------------

C2105095Parser::Expression_statementContext::Expression_statementContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* C2105095Parser::Expression_statementContext::SEMICOLON() {
  return getToken(C2105095Parser::SEMICOLON, 0);
}

C2105095Parser::ExpressionContext* C2105095Parser::Expression_statementContext::expression() {
  return getRuleContext<C2105095Parser::ExpressionContext>(0);
}


size_t C2105095Parser::Expression_statementContext::getRuleIndex() const {
  return C2105095Parser::RuleExpression_statement;
}

void C2105095Parser::Expression_statementContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<C2105095ParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterExpression_statement(this);
}

void C2105095Parser::Expression_statementContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<C2105095ParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitExpression_statement(this);
}

C2105095Parser::Expression_statementContext* C2105095Parser::expression_statement() {
  Expression_statementContext *_localctx = _tracker.createInstance<Expression_statementContext>(_ctx, getState());
  enterRule(_localctx, 24, C2105095Parser::RuleExpression_statement);

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    setState(271);
    _errHandler->sync(this);
    switch (_input->LA(1)) {
      case C2105095Parser::SEMICOLON: {
        enterOuterAlt(_localctx, 1);
        setState(265);
        antlrcpp::downCast<Expression_statementContext *>(_localctx)->op = match(C2105095Parser::SEMICOLON);

                antlrcpp::downCast<Expression_statementContext *>(_localctx)->format = (antlrcpp::downCast<Expression_statementContext *>(_localctx)->op != nullptr ? antlrcpp::downCast<Expression_statementContext *>(_localctx)->op->getText() : "")+"\n";
                std::string name = _localctx->format;
                int lineNo = antlrcpp::downCast<Expression_statementContext *>(_localctx)->op->getLine();
                writeIntoparserLogFile("Line " + std::to_string(lineNo) + ": expression_statement : SEMICOLON\n");
                writeIntoparserLogFile(name);
            
        break;
      }

      case C2105095Parser::LPAREN:
      case C2105095Parser::ADDOP:
      case C2105095Parser::NOT:
      case C2105095Parser::ID:
      case C2105095Parser::CONST_INT:
      case C2105095Parser::CONST_FLOAT: {
        enterOuterAlt(_localctx, 2);
        setState(267);
        antlrcpp::downCast<Expression_statementContext *>(_localctx)->e = expression();
        setState(268);
        antlrcpp::downCast<Expression_statementContext *>(_localctx)->op = match(C2105095Parser::SEMICOLON);

                //labelCounter++;
                //assemblyFile("\nL"+to_string(labelCounter)+":\n");
                antlrcpp::downCast<Expression_statementContext *>(_localctx)->format = (antlrcpp::downCast<Expression_statementContext *>(_localctx)->e != nullptr ? _input->getText(antlrcpp::downCast<Expression_statementContext *>(_localctx)->e->start, antlrcpp::downCast<Expression_statementContext *>(_localctx)->e->stop) : nullptr)+ (antlrcpp::downCast<Expression_statementContext *>(_localctx)->op != nullptr ? antlrcpp::downCast<Expression_statementContext *>(_localctx)->op->getText() : "");
                std::string name = _localctx->format;
                int lineNo = (antlrcpp::downCast<Expression_statementContext *>(_localctx)->e != nullptr ? (antlrcpp::downCast<Expression_statementContext *>(_localctx)->e->start) : nullptr)->getLine();
                if(antlrcpp::downCast<Expression_statementContext *>(_localctx)->e->format!=""){
                    writeIntoparserLogFile("Line " + std::to_string(lineNo) + ": expression_statement : expression SEMICOLON\n");
                    writeIntoparserLogFile(name);

                }else{
                    antlrcpp::downCast<Expression_statementContext *>(_localctx)->format = "";
                }
                
            
        break;
      }

    default:
      throw NoViableAltException(this);
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- VariableContext ------------------------------------------------------------------

C2105095Parser::VariableContext::VariableContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* C2105095Parser::VariableContext::ID() {
  return getToken(C2105095Parser::ID, 0);
}

tree::TerminalNode* C2105095Parser::VariableContext::LTHIRD() {
  return getToken(C2105095Parser::LTHIRD, 0);
}

tree::TerminalNode* C2105095Parser::VariableContext::RTHIRD() {
  return getToken(C2105095Parser::RTHIRD, 0);
}

C2105095Parser::ExpressionContext* C2105095Parser::VariableContext::expression() {
  return getRuleContext<C2105095Parser::ExpressionContext>(0);
}


size_t C2105095Parser::VariableContext::getRuleIndex() const {
  return C2105095Parser::RuleVariable;
}

void C2105095Parser::VariableContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<C2105095ParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterVariable(this);
}

void C2105095Parser::VariableContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<C2105095ParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitVariable(this);
}

C2105095Parser::VariableContext* C2105095Parser::variable() {
  VariableContext *_localctx = _tracker.createInstance<VariableContext>(_ctx, getState());
  enterRule(_localctx, 26, C2105095Parser::RuleVariable);

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    setState(281);
    _errHandler->sync(this);
    switch (getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 15, _ctx)) {
    case 1: {
      enterOuterAlt(_localctx, 1);
      setState(273);
      antlrcpp::downCast<VariableContext *>(_localctx)->idToken = match(C2105095Parser::ID);

              
              antlrcpp::downCast<VariableContext *>(_localctx)->format =  (antlrcpp::downCast<VariableContext *>(_localctx)->idToken != nullptr ? antlrcpp::downCast<VariableContext *>(_localctx)->idToken->getText() : "");
              std::string name = (antlrcpp::downCast<VariableContext *>(_localctx)->idToken != nullptr ? antlrcpp::downCast<VariableContext *>(_localctx)->idToken->getText() : "");
              int lineNo = antlrcpp::downCast<VariableContext *>(_localctx)->idToken->getLine();
              writeIntoparserLogFile("Line " + std::to_string(lineNo) + ": variable : ID\n");
              

              SymbolInfo* sym = symbolTable->lookUp((antlrcpp::downCast<VariableContext *>(_localctx)->idToken != nullptr ? antlrcpp::downCast<VariableContext *>(_localctx)->idToken->getText() : ""));


              writeIntoparserLogFile(name+"\n");
              
              
              
          
      break;
    }

    case 2: {
      enterOuterAlt(_localctx, 2);
      setState(275);
      antlrcpp::downCast<VariableContext *>(_localctx)->idToken = match(C2105095Parser::ID);
      setState(276);
      antlrcpp::downCast<VariableContext *>(_localctx)->lthirdToken = match(C2105095Parser::LTHIRD);
      setState(277);
      antlrcpp::downCast<VariableContext *>(_localctx)->e = expression();
      setState(278);
      antlrcpp::downCast<VariableContext *>(_localctx)->rthirdToken = match(C2105095Parser::RTHIRD);


              antlrcpp::downCast<VariableContext *>(_localctx)->format =  (antlrcpp::downCast<VariableContext *>(_localctx)->idToken != nullptr ? antlrcpp::downCast<VariableContext *>(_localctx)->idToken->getText() : "");
              std::string name = (antlrcpp::downCast<VariableContext *>(_localctx)->idToken != nullptr ? antlrcpp::downCast<VariableContext *>(_localctx)->idToken->getText() : "")+(antlrcpp::downCast<VariableContext *>(_localctx)->lthirdToken != nullptr ? antlrcpp::downCast<VariableContext *>(_localctx)->lthirdToken->getText() : "")+(antlrcpp::downCast<VariableContext *>(_localctx)->e != nullptr ? _input->getText(antlrcpp::downCast<VariableContext *>(_localctx)->e->start, antlrcpp::downCast<VariableContext *>(_localctx)->e->stop) : nullptr)+ (antlrcpp::downCast<VariableContext *>(_localctx)->rthirdToken != nullptr ? antlrcpp::downCast<VariableContext *>(_localctx)->rthirdToken->getText() : "");
              int lineNo = antlrcpp::downCast<VariableContext *>(_localctx)->idToken->getLine();
              writeIntoparserLogFile("Line " + std::to_string(lineNo) + ": variable : ID LTHIRD expression RTHIRD\n");
              

              SymbolInfo* sym = symbolTable->lookUp((antlrcpp::downCast<VariableContext *>(_localctx)->idToken != nullptr ? antlrcpp::downCast<VariableContext *>(_localctx)->idToken->getText() : ""));
              if(sym != NULL){
                  if(sym->getIDType() != "array"){
                      assemblyFile("Error at line "+ std::to_string(lineNo) +": "+(antlrcpp::downCast<VariableContext *>(_localctx)->idToken != nullptr ? antlrcpp::downCast<VariableContext *>(_localctx)->idToken->getText() : "")+" not an array"+"\n");
                      writeIntoparserLogFile("Error at line "+ std::to_string(lineNo) +": "+(antlrcpp::downCast<VariableContext *>(_localctx)->idToken != nullptr ? antlrcpp::downCast<VariableContext *>(_localctx)->idToken->getText() : "")+" not an array"+"\n");
                      syntaxErrorCount++;

                  }
              }
              
              if(!isInteger((antlrcpp::downCast<VariableContext *>(_localctx)->e != nullptr ? _input->getText(antlrcpp::downCast<VariableContext *>(_localctx)->e->start, antlrcpp::downCast<VariableContext *>(_localctx)->e->stop) : nullptr))){
                  assemblyFile("Error at line "+ std::to_string(lineNo) +": Expression inside third brackets not an integer"+"\n");
                  writeIntoparserLogFile("Error at line "+ std::to_string(lineNo) +": Expression inside third brackets not an integer"+"\n");
                  syntaxErrorCount++;
              }

              
              writeIntoparserLogFile(name+"\n");
       
      	
      break;
    }

    default:
      break;
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- ExpressionContext ------------------------------------------------------------------

C2105095Parser::ExpressionContext::ExpressionContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

C2105095Parser::Logic_expressionContext* C2105095Parser::ExpressionContext::logic_expression() {
  return getRuleContext<C2105095Parser::Logic_expressionContext>(0);
}

C2105095Parser::VariableContext* C2105095Parser::ExpressionContext::variable() {
  return getRuleContext<C2105095Parser::VariableContext>(0);
}

tree::TerminalNode* C2105095Parser::ExpressionContext::ASSIGNOP() {
  return getToken(C2105095Parser::ASSIGNOP, 0);
}


size_t C2105095Parser::ExpressionContext::getRuleIndex() const {
  return C2105095Parser::RuleExpression;
}

void C2105095Parser::ExpressionContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<C2105095ParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterExpression(this);
}

void C2105095Parser::ExpressionContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<C2105095ParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitExpression(this);
}

C2105095Parser::ExpressionContext* C2105095Parser::expression() {
  ExpressionContext *_localctx = _tracker.createInstance<ExpressionContext>(_ctx, getState());
  enterRule(_localctx, 28, C2105095Parser::RuleExpression);

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    setState(291);
    _errHandler->sync(this);
    switch (getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 16, _ctx)) {
    case 1: {
      enterOuterAlt(_localctx, 1);
      setState(283);
      antlrcpp::downCast<ExpressionContext *>(_localctx)->l = logic_expression();

                  antlrcpp::downCast<ExpressionContext *>(_localctx)->trueLabel = antlrcpp::downCast<ExpressionContext *>(_localctx)->l->trueLabel;
                  antlrcpp::downCast<ExpressionContext *>(_localctx)->falseLabel = antlrcpp::downCast<ExpressionContext *>(_localctx)->l->falseLabel;
                  antlrcpp::downCast<ExpressionContext *>(_localctx)->normalLabel = antlrcpp::downCast<ExpressionContext *>(_localctx)->l->normalLabel;
                  antlrcpp::downCast<ExpressionContext *>(_localctx)->sign = antlrcpp::downCast<ExpressionContext *>(_localctx)->l->sign;

                  std::string name = (antlrcpp::downCast<ExpressionContext *>(_localctx)->l != nullptr ? _input->getText(antlrcpp::downCast<ExpressionContext *>(_localctx)->l->start, antlrcpp::downCast<ExpressionContext *>(_localctx)->l->stop) : nullptr);
                  antlrcpp::downCast<ExpressionContext *>(_localctx)->format = name;
                  int lineNo = (antlrcpp::downCast<ExpressionContext *>(_localctx)->l != nullptr ? (antlrcpp::downCast<ExpressionContext *>(_localctx)->l->start) : nullptr)->getLine();
                  writeIntoparserLogFile("Line " + std::to_string(lineNo) + ": expression : logic_expression\n");
                  writeIntoparserLogFile(name+"\n");
             
      break;
    }

    case 2: {
      enterOuterAlt(_localctx, 2);
      setState(286);
      antlrcpp::downCast<ExpressionContext *>(_localctx)->v = variable();
      setState(287);
      antlrcpp::downCast<ExpressionContext *>(_localctx)->op = match(C2105095Parser::ASSIGNOP);
      setState(288);
      antlrcpp::downCast<ExpressionContext *>(_localctx)->l = logic_expression();


                  /*if(isInteger((antlrcpp::downCast<ExpressionContext *>(_localctx)->l != nullptr ? _input->getText(antlrcpp::downCast<ExpressionContext *>(_localctx)->l->start, antlrcpp::downCast<ExpressionContext *>(_localctx)->l->stop) : nullptr))){
                      assemblyFile("MOV AX,"+(antlrcpp::downCast<ExpressionContext *>(_localctx)->l != nullptr ? _input->getText(antlrcpp::downCast<ExpressionContext *>(_localctx)->l->start, antlrcpp::downCast<ExpressionContext *>(_localctx)->l->stop) : nullptr));
                  }else if(antlrcpp::downCast<ExpressionContext *>(_localctx)->l->sign !=""){ 
                      assemblyFile("POP AX");
                  }*/


                  if(isInteger((antlrcpp::downCast<ExpressionContext *>(_localctx)->l != nullptr ? _input->getText(antlrcpp::downCast<ExpressionContext *>(_localctx)->l->start, antlrcpp::downCast<ExpressionContext *>(_localctx)->l->stop) : nullptr)) && stoi((antlrcpp::downCast<ExpressionContext *>(_localctx)->l != nullptr ? _input->getText(antlrcpp::downCast<ExpressionContext *>(_localctx)->l->start, antlrcpp::downCast<ExpressionContext *>(_localctx)->l->stop) : nullptr))>=0){
                      assemblyFile("MOV AX,"+(antlrcpp::downCast<ExpressionContext *>(_localctx)->l != nullptr ? _input->getText(antlrcpp::downCast<ExpressionContext *>(_localctx)->l->start, antlrcpp::downCast<ExpressionContext *>(_localctx)->l->stop) : nullptr));
                      
                  }else if(containsBrackets((antlrcpp::downCast<ExpressionContext *>(_localctx)->l != nullptr ? _input->getText(antlrcpp::downCast<ExpressionContext *>(_localctx)->l->start, antlrcpp::downCast<ExpressionContext *>(_localctx)->l->stop) : nullptr)) && (!containsIncrementOrDecrement((antlrcpp::downCast<ExpressionContext *>(_localctx)->l != nullptr ? _input->getText(antlrcpp::downCast<ExpressionContext *>(_localctx)->l->start, antlrcpp::downCast<ExpressionContext *>(_localctx)->l->stop) : nullptr)))){ // l is array
                      
                      labelCounter++;
                      assemblyFile("\nL"+to_string(labelCounter)+":\n");

                      int size = getArraySize((antlrcpp::downCast<ExpressionContext *>(_localctx)->l != nullptr ? _input->getText(antlrcpp::downCast<ExpressionContext *>(_localctx)->l->start, antlrcpp::downCast<ExpressionContext *>(_localctx)->l->stop) : nullptr));
                      assemblyFile("MOV BX,"+to_string(size));
                      assemblyFile("MOV AX,2");
                      assemblyFile("MUL BX");
                      assemblyFile("MOV BX,AX"); // bx=index*2
         

                      SymbolInfo* sym3=symbolTable->lookUp(getArrayName((antlrcpp::downCast<ExpressionContext *>(_localctx)->l != nullptr ? _input->getText(antlrcpp::downCast<ExpressionContext *>(_localctx)->l->start, antlrcpp::downCast<ExpressionContext *>(_localctx)->l->stop) : nullptr)));
                      if(sym3!=NULL){
                          if(sym3->getGlobal()){
                              assemblyFile("MOV AX,"+getArrayName((antlrcpp::downCast<ExpressionContext *>(_localctx)->l != nullptr ? _input->getText(antlrcpp::downCast<ExpressionContext *>(_localctx)->l->start, antlrcpp::downCast<ExpressionContext *>(_localctx)->l->stop) : nullptr))+"[BX]");  // global
                              assemblyFile("PUSH AX");
                              
                          }else{
                              assemblyFile("MOV AX,"+to_string(offset)+"\nSUB AX,BX\nMOV BX,AX\nMOV SI,BX\nNEG SI\nMOV AX,[BP+SI]");
                              assemblyFile("PUSH AX");
                              
                          }
                      }

                  }else{
                      SymbolInfo* sym2=symbolTable->lookUp((antlrcpp::downCast<ExpressionContext *>(_localctx)->v != nullptr ? _input->getText(antlrcpp::downCast<ExpressionContext *>(_localctx)->v->start, antlrcpp::downCast<ExpressionContext *>(_localctx)->v->stop) : nullptr)); // why v.text? not l.text?
                      if(sym2!=NULL){
                          assemblyFile("POP AX");
                          
                      }

                  }

                  


                  SymbolInfo* sym1=symbolTable->lookUp((antlrcpp::downCast<ExpressionContext *>(_localctx)->v != nullptr ? _input->getText(antlrcpp::downCast<ExpressionContext *>(_localctx)->v->start, antlrcpp::downCast<ExpressionContext *>(_localctx)->v->stop) : nullptr));
                  if(sym1!=NULL){
                      if(sym1->getGlobal()){
                          assemblyFile("MOV "+(antlrcpp::downCast<ExpressionContext *>(_localctx)->v != nullptr ? _input->getText(antlrcpp::downCast<ExpressionContext *>(_localctx)->v->start, antlrcpp::downCast<ExpressionContext *>(_localctx)->v->stop) : nullptr)+",AX");
                      }else{
                          string reg="";
                          if(containsBrackets((antlrcpp::downCast<ExpressionContext *>(_localctx)->l != nullptr ? _input->getText(antlrcpp::downCast<ExpressionContext *>(_localctx)->l->start, antlrcpp::downCast<ExpressionContext *>(_localctx)->l->stop) : nullptr))){ // LHS is array so result in bx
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

                      int size = getArraySize((antlrcpp::downCast<ExpressionContext *>(_localctx)->v != nullptr ? _input->getText(antlrcpp::downCast<ExpressionContext *>(_localctx)->v->start, antlrcpp::downCast<ExpressionContext *>(_localctx)->v->stop) : nullptr));
                      assemblyFile("MOV BX,"+to_string(size));
                      assemblyFile("MOV AX,2");
                      assemblyFile("MUL BX");
                      assemblyFile("MOV BX,AX"); // bx=index*2 

                      

                      if(isInteger((antlrcpp::downCast<ExpressionContext *>(_localctx)->l != nullptr ? _input->getText(antlrcpp::downCast<ExpressionContext *>(_localctx)->l->start, antlrcpp::downCast<ExpressionContext *>(_localctx)->l->stop) : nullptr))){ //w[0]=-2;
                          if(stoi((antlrcpp::downCast<ExpressionContext *>(_localctx)->l != nullptr ? _input->getText(antlrcpp::downCast<ExpressionContext *>(_localctx)->l->start, antlrcpp::downCast<ExpressionContext *>(_localctx)->l->stop) : nullptr))<0){
                              assemblyFile("POP AX"); // negative result in stack
                              
                          }
                      }

                      SymbolInfo* sym2=symbolTable->lookUp(getArrayName((antlrcpp::downCast<ExpressionContext *>(_localctx)->v != nullptr ? _input->getText(antlrcpp::downCast<ExpressionContext *>(_localctx)->v->start, antlrcpp::downCast<ExpressionContext *>(_localctx)->v->stop) : nullptr)));
                      if(sym2!=NULL){
                          if(sym2->getGlobal()){
                               assemblyFile("MOV "+getArrayName((antlrcpp::downCast<ExpressionContext *>(_localctx)->v != nullptr ? _input->getText(antlrcpp::downCast<ExpressionContext *>(_localctx)->v->start, antlrcpp::downCast<ExpressionContext *>(_localctx)->v->stop) : nullptr))+"[BX],AX");  // global
                          }else{
                               assemblyFile("MOV AX,"+to_string(offset)+"\nSUB AX,BX\nMOV BX,AX\nPOP AX\nMOV SI,BX\nNEG SI\nMOV [BP+SI],AX");
                                
                          }
                         
                      }
                     

                  }

                  

                  std::string name = (antlrcpp::downCast<ExpressionContext *>(_localctx)->v != nullptr ? _input->getText(antlrcpp::downCast<ExpressionContext *>(_localctx)->v->start, antlrcpp::downCast<ExpressionContext *>(_localctx)->v->stop) : nullptr)+(antlrcpp::downCast<ExpressionContext *>(_localctx)->op != nullptr ? antlrcpp::downCast<ExpressionContext *>(_localctx)->op->getText() : "")+(antlrcpp::downCast<ExpressionContext *>(_localctx)->l != nullptr ? _input->getText(antlrcpp::downCast<ExpressionContext *>(_localctx)->l->start, antlrcpp::downCast<ExpressionContext *>(_localctx)->l->stop) : nullptr);
                  antlrcpp::downCast<ExpressionContext *>(_localctx)->format = name;
                  int lineNo = (antlrcpp::downCast<ExpressionContext *>(_localctx)->v != nullptr ? (antlrcpp::downCast<ExpressionContext *>(_localctx)->v->start) : nullptr)->getLine();
                  if(antlrcpp::downCast<ExpressionContext *>(_localctx)->l->format !=""){
                      writeIntoparserLogFile("Line " + std::to_string(lineNo) + ": expression : variable ASSIGNOP logic_expression\n");
                      
                  }else{
                      antlrcpp::downCast<ExpressionContext *>(_localctx)->format = "";
                  }
                  bool error=false;


                  if(antlrcpp::downCast<ExpressionContext *>(_localctx)->l->type != " "){
                      if(antlrcpp::downCast<ExpressionContext *>(_localctx)->l->type == "void"){
                          assemblyFile("Error at line "+ std::to_string(lineNo) +": Void function used in expression"+"\n");
                          writeIntoparserLogFile("Error at line "+ std::to_string(lineNo) +": Void function used in expression"+"\n");
                          syntaxErrorCount++;
                          error=true;
                      }
                  }
                  
                  

                  SymbolInfo* sym = symbolTable->lookUp(antlrcpp::downCast<ExpressionContext *>(_localctx)->v->format);
                  if(sym != NULL){
                      if(!error){
                          string vartype = sym->getIDType();
                          if(vartype == "array"){
                              //assemblyFile("EXPR:"+(antlrcpp::downCast<ExpressionContext *>(_localctx)->l != nullptr ? _input->getText(antlrcpp::downCast<ExpressionContext *>(_localctx)->l->start, antlrcpp::downCast<ExpressionContext *>(_localctx)->l->stop) : nullptr)+" exp type:"+antlrcpp::downCast<ExpressionContext *>(_localctx)->l->type+" varName:"+antlrcpp::downCast<ExpressionContext *>(_localctx)->v->format+" type:"+vartype+" array "+sym->getArrType());
                              checkTypeMatchForArray(vartype, antlrcpp::downCast<ExpressionContext *>(_localctx)->l->type,lineNo,sym->getArrType());
                          }else{
                              //assemblyFile("EXPR:"+(antlrcpp::downCast<ExpressionContext *>(_localctx)->l != nullptr ? _input->getText(antlrcpp::downCast<ExpressionContext *>(_localctx)->l->start, antlrcpp::downCast<ExpressionContext *>(_localctx)->l->stop) : nullptr)+" exp type:"+antlrcpp::downCast<ExpressionContext *>(_localctx)->l->type+" varName:"+antlrcpp::downCast<ExpressionContext *>(_localctx)->v->format+" type:"+vartype);
                              checkTypeMatch(vartype, antlrcpp::downCast<ExpressionContext *>(_localctx)->l->type,lineNo);
                          }
                          
                          

                      }
                      
                      
                  }

                  if(antlrcpp::downCast<ExpressionContext *>(_localctx)->l->format !=""){
                      writeIntoparserLogFile(name+"\n");

                  }
       

              
      break;
    }

    default:
      break;
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- Logic_expressionContext ------------------------------------------------------------------

C2105095Parser::Logic_expressionContext::Logic_expressionContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

std::vector<C2105095Parser::Rel_expressionContext *> C2105095Parser::Logic_expressionContext::rel_expression() {
  return getRuleContexts<C2105095Parser::Rel_expressionContext>();
}

C2105095Parser::Rel_expressionContext* C2105095Parser::Logic_expressionContext::rel_expression(size_t i) {
  return getRuleContext<C2105095Parser::Rel_expressionContext>(i);
}

tree::TerminalNode* C2105095Parser::Logic_expressionContext::LOGICOP() {
  return getToken(C2105095Parser::LOGICOP, 0);
}


size_t C2105095Parser::Logic_expressionContext::getRuleIndex() const {
  return C2105095Parser::RuleLogic_expression;
}

void C2105095Parser::Logic_expressionContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<C2105095ParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterLogic_expression(this);
}

void C2105095Parser::Logic_expressionContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<C2105095ParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitLogic_expression(this);
}

C2105095Parser::Logic_expressionContext* C2105095Parser::logic_expression() {
  Logic_expressionContext *_localctx = _tracker.createInstance<Logic_expressionContext>(_ctx, getState());
  enterRule(_localctx, 30, C2105095Parser::RuleLogic_expression);

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    setState(303);
    _errHandler->sync(this);
    switch (getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 17, _ctx)) {
    case 1: {
      enterOuterAlt(_localctx, 1);
      setState(293);
      antlrcpp::downCast<Logic_expressionContext *>(_localctx)->r = rel_expression();

                  antlrcpp::downCast<Logic_expressionContext *>(_localctx)->trueLabel = antlrcpp::downCast<Logic_expressionContext *>(_localctx)->r->trueLabel;
                  antlrcpp::downCast<Logic_expressionContext *>(_localctx)->falseLabel = antlrcpp::downCast<Logic_expressionContext *>(_localctx)->r->falseLabel;
                  antlrcpp::downCast<Logic_expressionContext *>(_localctx)->normalLabel = antlrcpp::downCast<Logic_expressionContext *>(_localctx)->r->normalLabel;
                  antlrcpp::downCast<Logic_expressionContext *>(_localctx)->sign = antlrcpp::downCast<Logic_expressionContext *>(_localctx)->r->sign;
                  
                  antlrcpp::downCast<Logic_expressionContext *>(_localctx)->type = antlrcpp::downCast<Logic_expressionContext *>(_localctx)->r->type;
                  std::string name = (antlrcpp::downCast<Logic_expressionContext *>(_localctx)->r != nullptr ? _input->getText(antlrcpp::downCast<Logic_expressionContext *>(_localctx)->r->start, antlrcpp::downCast<Logic_expressionContext *>(_localctx)->r->stop) : nullptr);
                  antlrcpp::downCast<Logic_expressionContext *>(_localctx)->format = name;
                  int lineNo = (antlrcpp::downCast<Logic_expressionContext *>(_localctx)->r != nullptr ? (antlrcpp::downCast<Logic_expressionContext *>(_localctx)->r->start) : nullptr)->getLine();
                      if(antlrcpp::downCast<Logic_expressionContext *>(_localctx)->r->format!=""){
                          writeIntoparserLogFile("Line " + std::to_string(lineNo) + ": logic_expression : rel_expression\n");
                          writeIntoparserLogFile(name+"\n");
                      }else{
                          antlrcpp::downCast<Logic_expressionContext *>(_localctx)->format = "";
                      }
                  

                  
      break;
    }

    case 2: {
      enterOuterAlt(_localctx, 2);
      setState(296);
      antlrcpp::downCast<Logic_expressionContext *>(_localctx)->left = rel_expression();

                      SymbolInfo* sym1=symbolTable->lookUp((antlrcpp::downCast<Logic_expressionContext *>(_localctx)->left != nullptr ? _input->getText(antlrcpp::downCast<Logic_expressionContext *>(_localctx)->left->start, antlrcpp::downCast<Logic_expressionContext *>(_localctx)->left->stop) : nullptr));
                      if(sym1!=NULL){
                          if(sym1->getGlobal()){
                              assemblyFile("MOV AX,"+(antlrcpp::downCast<Logic_expressionContext *>(_localctx)->left != nullptr ? _input->getText(antlrcpp::downCast<Logic_expressionContext *>(_localctx)->left->start, antlrcpp::downCast<Logic_expressionContext *>(_localctx)->left->stop) : nullptr));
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

                      
                  
      setState(298);
      antlrcpp::downCast<Logic_expressionContext *>(_localctx)->logicopToken = match(C2105095Parser::LOGICOP);

                      if((antlrcpp::downCast<Logic_expressionContext *>(_localctx)->logicopToken != nullptr ? antlrcpp::downCast<Logic_expressionContext *>(_localctx)->logicopToken->getText() : "")=="&&"){
                          assemblyFile("JE L"+std::to_string(lfalse));
                          
                      }else{
                          assemblyFile("JNE L"+std::to_string(ltrue));
                      }

                  
      setState(300);
      antlrcpp::downCast<Logic_expressionContext *>(_localctx)->right = rel_expression();


                  assemblyFile("\nL"+std::to_string(second)+":\n");

                  SymbolInfo* sym2=symbolTable->lookUp((antlrcpp::downCast<Logic_expressionContext *>(_localctx)->right != nullptr ? _input->getText(antlrcpp::downCast<Logic_expressionContext *>(_localctx)->right->start, antlrcpp::downCast<Logic_expressionContext *>(_localctx)->right->stop) : nullptr));
                  if(sym2!=NULL){
                      if(sym1->getGlobal()){
                          assemblyFile("MOV AX,"+(antlrcpp::downCast<Logic_expressionContext *>(_localctx)->right != nullptr ? _input->getText(antlrcpp::downCast<Logic_expressionContext *>(_localctx)->right->start, antlrcpp::downCast<Logic_expressionContext *>(_localctx)->right->stop) : nullptr));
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
                  

                  antlrcpp::downCast<Logic_expressionContext *>(_localctx)->type = antlrcpp::downCast<Logic_expressionContext *>(_localctx)->left->type;
                  std::string name = (antlrcpp::downCast<Logic_expressionContext *>(_localctx)->left != nullptr ? _input->getText(antlrcpp::downCast<Logic_expressionContext *>(_localctx)->left->start, antlrcpp::downCast<Logic_expressionContext *>(_localctx)->left->stop) : nullptr)+(antlrcpp::downCast<Logic_expressionContext *>(_localctx)->logicopToken != nullptr ? antlrcpp::downCast<Logic_expressionContext *>(_localctx)->logicopToken->getText() : "")+(antlrcpp::downCast<Logic_expressionContext *>(_localctx)->right != nullptr ? _input->getText(antlrcpp::downCast<Logic_expressionContext *>(_localctx)->right->start, antlrcpp::downCast<Logic_expressionContext *>(_localctx)->right->stop) : nullptr);
                  antlrcpp::downCast<Logic_expressionContext *>(_localctx)->format = name;
                  int lineNo = (antlrcpp::downCast<Logic_expressionContext *>(_localctx)->left != nullptr ? (antlrcpp::downCast<Logic_expressionContext *>(_localctx)->left->start) : nullptr)->getLine();
                  writeIntoparserLogFile("Line " + std::to_string(lineNo) + ": logic_expression : rel_expression LOGICOP rel_expression\n");
                  writeIntoparserLogFile(name+"\n");

              
      break;
    }

    default:
      break;
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- Rel_expressionContext ------------------------------------------------------------------

C2105095Parser::Rel_expressionContext::Rel_expressionContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

std::vector<C2105095Parser::Simple_expressionContext *> C2105095Parser::Rel_expressionContext::simple_expression() {
  return getRuleContexts<C2105095Parser::Simple_expressionContext>();
}

C2105095Parser::Simple_expressionContext* C2105095Parser::Rel_expressionContext::simple_expression(size_t i) {
  return getRuleContext<C2105095Parser::Simple_expressionContext>(i);
}

tree::TerminalNode* C2105095Parser::Rel_expressionContext::RELOP() {
  return getToken(C2105095Parser::RELOP, 0);
}


size_t C2105095Parser::Rel_expressionContext::getRuleIndex() const {
  return C2105095Parser::RuleRel_expression;
}

void C2105095Parser::Rel_expressionContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<C2105095ParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterRel_expression(this);
}

void C2105095Parser::Rel_expressionContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<C2105095ParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitRel_expression(this);
}

C2105095Parser::Rel_expressionContext* C2105095Parser::rel_expression() {
  Rel_expressionContext *_localctx = _tracker.createInstance<Rel_expressionContext>(_ctx, getState());
  enterRule(_localctx, 32, C2105095Parser::RuleRel_expression);

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    setState(313);
    _errHandler->sync(this);
    switch (getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 18, _ctx)) {
    case 1: {
      enterOuterAlt(_localctx, 1);
      setState(305);
      antlrcpp::downCast<Rel_expressionContext *>(_localctx)->s = simple_expression(0);

                  antlrcpp::downCast<Rel_expressionContext *>(_localctx)->sign = "";
                  antlrcpp::downCast<Rel_expressionContext *>(_localctx)->type = antlrcpp::downCast<Rel_expressionContext *>(_localctx)->s->type;
                  std::string name = (antlrcpp::downCast<Rel_expressionContext *>(_localctx)->s != nullptr ? _input->getText(antlrcpp::downCast<Rel_expressionContext *>(_localctx)->s->start, antlrcpp::downCast<Rel_expressionContext *>(_localctx)->s->stop) : nullptr);
                  antlrcpp::downCast<Rel_expressionContext *>(_localctx)->format = name;
                  int lineNo = (antlrcpp::downCast<Rel_expressionContext *>(_localctx)->s != nullptr ? (antlrcpp::downCast<Rel_expressionContext *>(_localctx)->s->start) : nullptr)->getLine();
                  writeIntoparserLogFile("Line " + std::to_string(lineNo) + ": rel_expression : simple_expression\n");
                  writeIntoparserLogFile(name+"\n");
                  
      break;
    }

    case 2: {
      enterOuterAlt(_localctx, 2);
      setState(308);
      antlrcpp::downCast<Rel_expressionContext *>(_localctx)->left = simple_expression(0);
      setState(309);
      antlrcpp::downCast<Rel_expressionContext *>(_localctx)->relopToken = match(C2105095Parser::RELOP);
      setState(310);
      antlrcpp::downCast<Rel_expressionContext *>(_localctx)->right = simple_expression(0);

                  labelCounter++;
                  assemblyFile("\nL"+to_string(labelCounter)+":\n");
                  loopLabels.push_back("L"+std::to_string(labelCounter));

                  SymbolInfo* sym1=symbolTable->lookUp((antlrcpp::downCast<Rel_expressionContext *>(_localctx)->left != nullptr ? _input->getText(antlrcpp::downCast<Rel_expressionContext *>(_localctx)->left->start, antlrcpp::downCast<Rel_expressionContext *>(_localctx)->left->stop) : nullptr));
                  if(sym1!=NULL){
                      if(sym1->getGlobal()){
                          assemblyFile("MOV AX,"+(antlrcpp::downCast<Rel_expressionContext *>(_localctx)->left != nullptr ? _input->getText(antlrcpp::downCast<Rel_expressionContext *>(_localctx)->left->start, antlrcpp::downCast<Rel_expressionContext *>(_localctx)->left->stop) : nullptr));
                      }else{
                          assemblyFile("MOV AX,[BP-"+std::to_string(sym1->getStackOffset())+"]");
                      }
                      
                  }
                  assemblyFile("MOV DX, AX");

                  if(isInteger((antlrcpp::downCast<Rel_expressionContext *>(_localctx)->right != nullptr ? _input->getText(antlrcpp::downCast<Rel_expressionContext *>(_localctx)->right->start, antlrcpp::downCast<Rel_expressionContext *>(_localctx)->right->stop) : nullptr))){
                      assemblyFile("MOV AX,"+(antlrcpp::downCast<Rel_expressionContext *>(_localctx)->right != nullptr ? _input->getText(antlrcpp::downCast<Rel_expressionContext *>(_localctx)->right->start, antlrcpp::downCast<Rel_expressionContext *>(_localctx)->right->stop) : nullptr));
                  }else{
                      SymbolInfo* sym2=symbolTable->lookUp((antlrcpp::downCast<Rel_expressionContext *>(_localctx)->right != nullptr ? _input->getText(antlrcpp::downCast<Rel_expressionContext *>(_localctx)->right->start, antlrcpp::downCast<Rel_expressionContext *>(_localctx)->right->stop) : nullptr));
                      if(sym2!=NULL){
                          if(sym1->getGlobal()){
                              assemblyFile("MOV AX,"+(antlrcpp::downCast<Rel_expressionContext *>(_localctx)->right != nullptr ? _input->getText(antlrcpp::downCast<Rel_expressionContext *>(_localctx)->right->start, antlrcpp::downCast<Rel_expressionContext *>(_localctx)->right->stop) : nullptr));
                          }else{
                              assemblyFile("MOV AX,[BP-"+std::to_string(sym2->getStackOffset())+"]");
                          }
                      }
                  }

                  
                  assemblyFile("CMP DX, AX");
                  antlrcpp::downCast<Rel_expressionContext *>(_localctx)->sign =  (antlrcpp::downCast<Rel_expressionContext *>(_localctx)->relopToken != nullptr ? antlrcpp::downCast<Rel_expressionContext *>(_localctx)->relopToken->getText() : "");


                  labelCounter++;
                  int trueL=labelCounter;
                  labelCounter++;
                  int falseL=labelCounter;

                  assemblyFile(op_to_assembly[(antlrcpp::downCast<Rel_expressionContext *>(_localctx)->relopToken != nullptr ? antlrcpp::downCast<Rel_expressionContext *>(_localctx)->relopToken->getText() : "")]+" L"+std::to_string(trueL));
                  assemblyFile("PUSH 0\nJMP L"+std::to_string(falseL)+"\n");
                  

                  
                  assemblyFile("L"+std::to_string(trueL)+":\n\nPUSH 1");
                  assemblyFile("\nL"+std::to_string(falseL)+":\n");

                  


                  antlrcpp::downCast<Rel_expressionContext *>(_localctx)->type = antlrcpp::downCast<Rel_expressionContext *>(_localctx)->left->type;
                  std::string name = (antlrcpp::downCast<Rel_expressionContext *>(_localctx)->left != nullptr ? _input->getText(antlrcpp::downCast<Rel_expressionContext *>(_localctx)->left->start, antlrcpp::downCast<Rel_expressionContext *>(_localctx)->left->stop) : nullptr)+(antlrcpp::downCast<Rel_expressionContext *>(_localctx)->relopToken != nullptr ? antlrcpp::downCast<Rel_expressionContext *>(_localctx)->relopToken->getText() : "")+(antlrcpp::downCast<Rel_expressionContext *>(_localctx)->right != nullptr ? _input->getText(antlrcpp::downCast<Rel_expressionContext *>(_localctx)->right->start, antlrcpp::downCast<Rel_expressionContext *>(_localctx)->right->stop) : nullptr);
                  antlrcpp::downCast<Rel_expressionContext *>(_localctx)->format = name;
                  int lineNo = (antlrcpp::downCast<Rel_expressionContext *>(_localctx)->left != nullptr ? (antlrcpp::downCast<Rel_expressionContext *>(_localctx)->left->start) : nullptr)->getLine();
                  writeIntoparserLogFile("Line " + std::to_string(lineNo) + ": rel_expression : simple_expression RELOP simple_expression\n");
                  writeIntoparserLogFile(name+"\n");

              
      break;
    }

    default:
      break;
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- Simple_expressionContext ------------------------------------------------------------------

C2105095Parser::Simple_expressionContext::Simple_expressionContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

C2105095Parser::TermContext* C2105095Parser::Simple_expressionContext::term() {
  return getRuleContext<C2105095Parser::TermContext>(0);
}

C2105095Parser::Simple_expressionContext* C2105095Parser::Simple_expressionContext::simple_expression() {
  return getRuleContext<C2105095Parser::Simple_expressionContext>(0);
}

tree::TerminalNode* C2105095Parser::Simple_expressionContext::ADDOP() {
  return getToken(C2105095Parser::ADDOP, 0);
}


size_t C2105095Parser::Simple_expressionContext::getRuleIndex() const {
  return C2105095Parser::RuleSimple_expression;
}

void C2105095Parser::Simple_expressionContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<C2105095ParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterSimple_expression(this);
}

void C2105095Parser::Simple_expressionContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<C2105095ParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitSimple_expression(this);
}


C2105095Parser::Simple_expressionContext* C2105095Parser::simple_expression() {
   return simple_expression(0);
}

C2105095Parser::Simple_expressionContext* C2105095Parser::simple_expression(int precedence) {
  ParserRuleContext *parentContext = _ctx;
  size_t parentState = getState();
  C2105095Parser::Simple_expressionContext *_localctx = _tracker.createInstance<Simple_expressionContext>(_ctx, parentState);
  C2105095Parser::Simple_expressionContext *previousContext = _localctx;
  (void)previousContext; // Silence compiler, in case the context is not used by generated code.
  size_t startState = 34;
  enterRecursionRule(_localctx, 34, C2105095Parser::RuleSimple_expression, precedence);

    

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    unrollRecursionContexts(parentContext);
  });
  try {
    size_t alt;
    enterOuterAlt(_localctx, 1);
    setState(316);
    antlrcpp::downCast<Simple_expressionContext *>(_localctx)->t = term(0);

                
                antlrcpp::downCast<Simple_expressionContext *>(_localctx)->type = antlrcpp::downCast<Simple_expressionContext *>(_localctx)->t->type;
                std::string name = (antlrcpp::downCast<Simple_expressionContext *>(_localctx)->t != nullptr ? _input->getText(antlrcpp::downCast<Simple_expressionContext *>(_localctx)->t->start, antlrcpp::downCast<Simple_expressionContext *>(_localctx)->t->stop) : nullptr);
                int lineNo = (antlrcpp::downCast<Simple_expressionContext *>(_localctx)->t != nullptr ? (antlrcpp::downCast<Simple_expressionContext *>(_localctx)->t->start) : nullptr)->getLine();
                writeIntoparserLogFile("Line " + std::to_string(lineNo) + ": simple_expression : term\n");
           		writeIntoparserLogFile(name+"\n");
              
    _ctx->stop = _input->LT(-1);
    setState(326);
    _errHandler->sync(this);
    alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 19, _ctx);
    while (alt != 2 && alt != atn::ATN::INVALID_ALT_NUMBER) {
      if (alt == 1) {
        if (!_parseListeners.empty())
          triggerExitRuleEvent();
        previousContext = _localctx;
        _localctx = _tracker.createInstance<Simple_expressionContext>(parentContext, parentState);
        _localctx->s = previousContext;
        pushNewRecursionContext(_localctx, startState, RuleSimple_expression);
        setState(319);

        if (!(precpred(_ctx, 1))) throw FailedPredicateException(this, "precpred(_ctx, 1)");
        setState(320);
        antlrcpp::downCast<Simple_expressionContext *>(_localctx)->op = match(C2105095Parser::ADDOP);
        setState(321);
        antlrcpp::downCast<Simple_expressionContext *>(_localctx)->t = term(0);

                          
                              
                              if(isInteger((antlrcpp::downCast<Simple_expressionContext *>(_localctx)->t != nullptr ? _input->getText(antlrcpp::downCast<Simple_expressionContext *>(_localctx)->t->start, antlrcpp::downCast<Simple_expressionContext *>(_localctx)->t->stop) : nullptr))){
                                  assemblyFile("MOV AX,"+(antlrcpp::downCast<Simple_expressionContext *>(_localctx)->t != nullptr ? _input->getText(antlrcpp::downCast<Simple_expressionContext *>(_localctx)->t->start, antlrcpp::downCast<Simple_expressionContext *>(_localctx)->t->stop) : nullptr));
                                  assemblyFile("MOV DX,AX");
                              }else{
                                  SymbolInfo* sym=symbolTable->lookUp((antlrcpp::downCast<Simple_expressionContext *>(_localctx)->t != nullptr ? _input->getText(antlrcpp::downCast<Simple_expressionContext *>(_localctx)->t->start, antlrcpp::downCast<Simple_expressionContext *>(_localctx)->t->stop) : nullptr));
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

                              
                              if(isInteger((antlrcpp::downCast<Simple_expressionContext *>(_localctx)->s != nullptr ? _input->getText(antlrcpp::downCast<Simple_expressionContext *>(_localctx)->s->start, antlrcpp::downCast<Simple_expressionContext *>(_localctx)->s->stop) : nullptr))){
                                  assemblyFile("MOV AX,"+(antlrcpp::downCast<Simple_expressionContext *>(_localctx)->s != nullptr ? _input->getText(antlrcpp::downCast<Simple_expressionContext *>(_localctx)->s->start, antlrcpp::downCast<Simple_expressionContext *>(_localctx)->s->stop) : nullptr));
                              }else{
                                  SymbolInfo* sym = symbolTable->lookUp((antlrcpp::downCast<Simple_expressionContext *>(_localctx)->s != nullptr ? _input->getText(antlrcpp::downCast<Simple_expressionContext *>(_localctx)->s->start, antlrcpp::downCast<Simple_expressionContext *>(_localctx)->s->stop) : nullptr));
                                  if(sym!=NULL){
                                      if(sym->getGlobal()){
                                          assemblyFile("MOV AX,"+(antlrcpp::downCast<Simple_expressionContext *>(_localctx)->s != nullptr ? _input->getText(antlrcpp::downCast<Simple_expressionContext *>(_localctx)->s->start, antlrcpp::downCast<Simple_expressionContext *>(_localctx)->s->stop) : nullptr));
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
                              
                                  
                              if((antlrcpp::downCast<Simple_expressionContext *>(_localctx)->op != nullptr ? antlrcpp::downCast<Simple_expressionContext *>(_localctx)->op->getText() : "") == "+"){
                                  assemblyFile("ADD AX,DX");
                              }else{
                                  assemblyFile("SUB AX,DX");
                              }

                              assemblyFile("PUSH AX"); // input4 last line
                              

                               
                              
                              

                              antlrcpp::downCast<Simple_expressionContext *>(_localctx)->type = antlrcpp::downCast<Simple_expressionContext *>(_localctx)->s->type;
                              std::string name = (antlrcpp::downCast<Simple_expressionContext *>(_localctx)->s != nullptr ? _input->getText(antlrcpp::downCast<Simple_expressionContext *>(_localctx)->s->start, antlrcpp::downCast<Simple_expressionContext *>(_localctx)->s->stop) : nullptr)+ (antlrcpp::downCast<Simple_expressionContext *>(_localctx)->op != nullptr ? antlrcpp::downCast<Simple_expressionContext *>(_localctx)->op->getText() : "")+ (antlrcpp::downCast<Simple_expressionContext *>(_localctx)->t != nullptr ? _input->getText(antlrcpp::downCast<Simple_expressionContext *>(_localctx)->t->start, antlrcpp::downCast<Simple_expressionContext *>(_localctx)->t->stop) : nullptr);
                              int lineNo = (antlrcpp::downCast<Simple_expressionContext *>(_localctx)->s != nullptr ? (antlrcpp::downCast<Simple_expressionContext *>(_localctx)->s->start) : nullptr)->getLine();
                              writeIntoparserLogFile("Line " + std::to_string(lineNo) + ": simple_expression : simple_expression ADDOP term\n");
                              writeIntoparserLogFile(name+"\n");
                             
      }
      setState(328);
      _errHandler->sync(this);
      alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 19, _ctx);
    }
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }
  return _localctx;
}

//----------------- TermContext ------------------------------------------------------------------

C2105095Parser::TermContext::TermContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

C2105095Parser::Unary_expressionContext* C2105095Parser::TermContext::unary_expression() {
  return getRuleContext<C2105095Parser::Unary_expressionContext>(0);
}

C2105095Parser::TermContext* C2105095Parser::TermContext::term() {
  return getRuleContext<C2105095Parser::TermContext>(0);
}

tree::TerminalNode* C2105095Parser::TermContext::MULOP() {
  return getToken(C2105095Parser::MULOP, 0);
}


size_t C2105095Parser::TermContext::getRuleIndex() const {
  return C2105095Parser::RuleTerm;
}

void C2105095Parser::TermContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<C2105095ParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterTerm(this);
}

void C2105095Parser::TermContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<C2105095ParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitTerm(this);
}


C2105095Parser::TermContext* C2105095Parser::term() {
   return term(0);
}

C2105095Parser::TermContext* C2105095Parser::term(int precedence) {
  ParserRuleContext *parentContext = _ctx;
  size_t parentState = getState();
  C2105095Parser::TermContext *_localctx = _tracker.createInstance<TermContext>(_ctx, parentState);
  C2105095Parser::TermContext *previousContext = _localctx;
  (void)previousContext; // Silence compiler, in case the context is not used by generated code.
  size_t startState = 36;
  enterRecursionRule(_localctx, 36, C2105095Parser::RuleTerm, precedence);

    

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    unrollRecursionContexts(parentContext);
  });
  try {
    size_t alt;
    enterOuterAlt(_localctx, 1);
    setState(330);
    antlrcpp::downCast<TermContext *>(_localctx)->u = unary_expression();

                 
                 antlrcpp::downCast<TermContext *>(_localctx)->type = antlrcpp::downCast<TermContext *>(_localctx)->u->type;
                 std::string name = (antlrcpp::downCast<TermContext *>(_localctx)->u != nullptr ? _input->getText(antlrcpp::downCast<TermContext *>(_localctx)->u->start, antlrcpp::downCast<TermContext *>(_localctx)->u->stop) : nullptr);
                 int lineNo = (antlrcpp::downCast<TermContext *>(_localctx)->u != nullptr ? (antlrcpp::downCast<TermContext *>(_localctx)->u->start) : nullptr)->getLine();
           		 writeIntoparserLogFile("Line " + std::to_string(lineNo) + ": term : unary_expression\n");
           		 writeIntoparserLogFile(name+"\n");
         	 
    _ctx->stop = _input->LT(-1);
    setState(340);
    _errHandler->sync(this);
    alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 20, _ctx);
    while (alt != 2 && alt != atn::ATN::INVALID_ALT_NUMBER) {
      if (alt == 1) {
        if (!_parseListeners.empty())
          triggerExitRuleEvent();
        previousContext = _localctx;
        _localctx = _tracker.createInstance<TermContext>(parentContext, parentState);
        _localctx->t = previousContext;
        pushNewRecursionContext(_localctx, startState, RuleTerm);
        setState(333);

        if (!(precpred(_ctx, 1))) throw FailedPredicateException(this, "precpred(_ctx, 1)");
        setState(334);
        antlrcpp::downCast<TermContext *>(_localctx)->op = match(C2105095Parser::MULOP);
        setState(335);
        antlrcpp::downCast<TermContext *>(_localctx)->u = unary_expression();

                              antlrcpp::downCast<TermContext *>(_localctx)->type = antlrcpp::downCast<TermContext *>(_localctx)->t->type;
                              std::string name =  (antlrcpp::downCast<TermContext *>(_localctx)->t != nullptr ? _input->getText(antlrcpp::downCast<TermContext *>(_localctx)->t->start, antlrcpp::downCast<TermContext *>(_localctx)->t->stop) : nullptr) + (antlrcpp::downCast<TermContext *>(_localctx)->op != nullptr ? antlrcpp::downCast<TermContext *>(_localctx)->op->getText() : "") + (antlrcpp::downCast<TermContext *>(_localctx)->u != nullptr ? _input->getText(antlrcpp::downCast<TermContext *>(_localctx)->u->start, antlrcpp::downCast<TermContext *>(_localctx)->u->stop) : nullptr);
                              int lineNo = (antlrcpp::downCast<TermContext *>(_localctx)->t != nullptr ? (antlrcpp::downCast<TermContext *>(_localctx)->t->start) : nullptr)->getLine();
                              writeIntoparserLogFile("Line " + std::to_string(lineNo) + ": term : term MULOP unary_expression\n");

                              if(isInteger((antlrcpp::downCast<TermContext *>(_localctx)->u != nullptr ? _input->getText(antlrcpp::downCast<TermContext *>(_localctx)->u->start, antlrcpp::downCast<TermContext *>(_localctx)->u->stop) : nullptr))){
                                  assemblyFile("MOV AX,"+(antlrcpp::downCast<TermContext *>(_localctx)->u != nullptr ? _input->getText(antlrcpp::downCast<TermContext *>(_localctx)->u->start, antlrcpp::downCast<TermContext *>(_localctx)->u->stop) : nullptr));
                              }else{
                                  SymbolInfo* sym=symbolTable->lookUp((antlrcpp::downCast<TermContext *>(_localctx)->u != nullptr ? _input->getText(antlrcpp::downCast<TermContext *>(_localctx)->u->start, antlrcpp::downCast<TermContext *>(_localctx)->u->stop) : nullptr));
                                  if(sym!=NULL){
                                      if(sym->getGlobal()){
                                          assemblyFile("MOV AX,"+(antlrcpp::downCast<TermContext *>(_localctx)->u != nullptr ? _input->getText(antlrcpp::downCast<TermContext *>(_localctx)->u->start, antlrcpp::downCast<TermContext *>(_localctx)->u->stop) : nullptr));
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



                              if(isInteger((antlrcpp::downCast<TermContext *>(_localctx)->t != nullptr ? _input->getText(antlrcpp::downCast<TermContext *>(_localctx)->t->start, antlrcpp::downCast<TermContext *>(_localctx)->t->stop) : nullptr))){
                                  assemblyFile("MOV AX,"+(antlrcpp::downCast<TermContext *>(_localctx)->t != nullptr ? _input->getText(antlrcpp::downCast<TermContext *>(_localctx)->t->start, antlrcpp::downCast<TermContext *>(_localctx)->t->stop) : nullptr));
                              }else{
                                  SymbolInfo* sym1=symbolTable->lookUp((antlrcpp::downCast<TermContext *>(_localctx)->t != nullptr ? _input->getText(antlrcpp::downCast<TermContext *>(_localctx)->t->start, antlrcpp::downCast<TermContext *>(_localctx)->t->stop) : nullptr));
                                  if(sym1!=NULL){
                                      if(sym1->getGlobal()){
                                          assemblyFile("MOV AX,"+(antlrcpp::downCast<TermContext *>(_localctx)->t != nullptr ? _input->getText(antlrcpp::downCast<TermContext *>(_localctx)->t->start, antlrcpp::downCast<TermContext *>(_localctx)->t->stop) : nullptr));
                                      }else{
                                          assemblyFile("MOV AX,[BP-"+std::to_string(sym1->getStackOffset())+"]");
                                      }
                                      
                                  }

                              }

                              assemblyFile("CWD");
                              
                              if((antlrcpp::downCast<TermContext *>(_localctx)->op != nullptr ? antlrcpp::downCast<TermContext *>(_localctx)->op->getText() : "")=="*"){
                                  assemblyFile("MUL CX");
                                  assemblyFile("PUSH AX"); // for input4
                                  
                              }else{
                                 assemblyFile("MOV DX,0"); 
                                  assemblyFile("DIV CX");
                                  assemblyFile("PUSH DX"); // for input1
                                  
                              }


                              

                              writeIntoparserLogFile(name+"\n");

                        
      }
      setState(342);
      _errHandler->sync(this);
      alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 20, _ctx);
    }
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }
  return _localctx;
}

//----------------- Unary_expressionContext ------------------------------------------------------------------

C2105095Parser::Unary_expressionContext::Unary_expressionContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* C2105095Parser::Unary_expressionContext::ADDOP() {
  return getToken(C2105095Parser::ADDOP, 0);
}

C2105095Parser::Unary_expressionContext* C2105095Parser::Unary_expressionContext::unary_expression() {
  return getRuleContext<C2105095Parser::Unary_expressionContext>(0);
}

tree::TerminalNode* C2105095Parser::Unary_expressionContext::NOT() {
  return getToken(C2105095Parser::NOT, 0);
}

C2105095Parser::FactorContext* C2105095Parser::Unary_expressionContext::factor() {
  return getRuleContext<C2105095Parser::FactorContext>(0);
}


size_t C2105095Parser::Unary_expressionContext::getRuleIndex() const {
  return C2105095Parser::RuleUnary_expression;
}

void C2105095Parser::Unary_expressionContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<C2105095ParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterUnary_expression(this);
}

void C2105095Parser::Unary_expressionContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<C2105095ParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitUnary_expression(this);
}

C2105095Parser::Unary_expressionContext* C2105095Parser::unary_expression() {
  Unary_expressionContext *_localctx = _tracker.createInstance<Unary_expressionContext>(_ctx, getState());
  enterRule(_localctx, 38, C2105095Parser::RuleUnary_expression);

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    setState(354);
    _errHandler->sync(this);
    switch (_input->LA(1)) {
      case C2105095Parser::ADDOP: {
        enterOuterAlt(_localctx, 1);
        setState(343);
        antlrcpp::downCast<Unary_expressionContext *>(_localctx)->op = match(C2105095Parser::ADDOP);
        setState(344);
        antlrcpp::downCast<Unary_expressionContext *>(_localctx)->u = unary_expression();

                     SymbolInfo* sym1=symbolTable->lookUp((antlrcpp::downCast<Unary_expressionContext *>(_localctx)->u != nullptr ? _input->getText(antlrcpp::downCast<Unary_expressionContext *>(_localctx)->u->start, antlrcpp::downCast<Unary_expressionContext *>(_localctx)->u->stop) : nullptr));
                        if(sym1!=NULL){
                            if(sym1->getGlobal()){
                                assemblyFile("MOV AX"+(antlrcpp::downCast<Unary_expressionContext *>(_localctx)->u != nullptr ? _input->getText(antlrcpp::downCast<Unary_expressionContext *>(_localctx)->u->start, antlrcpp::downCast<Unary_expressionContext *>(_localctx)->u->stop) : nullptr));
                            }else{
                                assemblyFile("MOV AX,[BP-"+std::to_string(sym1->getStackOffset())+"]");
                            }
                            
                        }

                    if(isInteger((antlrcpp::downCast<Unary_expressionContext *>(_localctx)->u != nullptr ? _input->getText(antlrcpp::downCast<Unary_expressionContext *>(_localctx)->u->start, antlrcpp::downCast<Unary_expressionContext *>(_localctx)->u->stop) : nullptr))){
                        assemblyFile("MOV AX,"+(antlrcpp::downCast<Unary_expressionContext *>(_localctx)->u != nullptr ? _input->getText(antlrcpp::downCast<Unary_expressionContext *>(_localctx)->u->start, antlrcpp::downCast<Unary_expressionContext *>(_localctx)->u->stop) : nullptr));
                    }    

                    assemblyFile("NEG AX");
                    assemblyFile("PUSH AX");
                    
                    
                    antlrcpp::downCast<Unary_expressionContext *>(_localctx)->type = " ";
                    std::string name =  (antlrcpp::downCast<Unary_expressionContext *>(_localctx)->op != nullptr ? antlrcpp::downCast<Unary_expressionContext *>(_localctx)->op->getText() : "") + (antlrcpp::downCast<Unary_expressionContext *>(_localctx)->u != nullptr ? _input->getText(antlrcpp::downCast<Unary_expressionContext *>(_localctx)->u->start, antlrcpp::downCast<Unary_expressionContext *>(_localctx)->u->stop) : nullptr);
                    int lineNo = antlrcpp::downCast<Unary_expressionContext *>(_localctx)->op->getLine();
                    writeIntoparserLogFile("Line " + std::to_string(lineNo) + ": unary_expression : ADDOP unary_expression\n");
                    writeIntoparserLogFile(name+"\n");
                 
        break;
      }

      case C2105095Parser::NOT: {
        enterOuterAlt(_localctx, 2);
        setState(347);
        antlrcpp::downCast<Unary_expressionContext *>(_localctx)->op = match(C2105095Parser::NOT);
        setState(348);
        antlrcpp::downCast<Unary_expressionContext *>(_localctx)->u = unary_expression();

                    antlrcpp::downCast<Unary_expressionContext *>(_localctx)->type = " ";
                    std::string name =  (antlrcpp::downCast<Unary_expressionContext *>(_localctx)->op != nullptr ? antlrcpp::downCast<Unary_expressionContext *>(_localctx)->op->getText() : "") + (antlrcpp::downCast<Unary_expressionContext *>(_localctx)->u != nullptr ? _input->getText(antlrcpp::downCast<Unary_expressionContext *>(_localctx)->u->start, antlrcpp::downCast<Unary_expressionContext *>(_localctx)->u->stop) : nullptr);
                    int lineNo = antlrcpp::downCast<Unary_expressionContext *>(_localctx)->op->getLine();
                    writeIntoparserLogFile("Line " + std::to_string(lineNo) + ": unary_expression : NOT unary_expression\n");
                    writeIntoparserLogFile(name+"\n");
                  
                 
        break;
      }

      case C2105095Parser::LPAREN:
      case C2105095Parser::ID:
      case C2105095Parser::CONST_INT:
      case C2105095Parser::CONST_FLOAT: {
        enterOuterAlt(_localctx, 3);
        setState(351);
        antlrcpp::downCast<Unary_expressionContext *>(_localctx)->f = factor();

                     antlrcpp::downCast<Unary_expressionContext *>(_localctx)->type = antlrcpp::downCast<Unary_expressionContext *>(_localctx)->f->type;
                     std::string name = (antlrcpp::downCast<Unary_expressionContext *>(_localctx)->f != nullptr ? _input->getText(antlrcpp::downCast<Unary_expressionContext *>(_localctx)->f->start, antlrcpp::downCast<Unary_expressionContext *>(_localctx)->f->stop) : nullptr);
                     int lineNo = (antlrcpp::downCast<Unary_expressionContext *>(_localctx)->f != nullptr ? (antlrcpp::downCast<Unary_expressionContext *>(_localctx)->f->start) : nullptr)->getLine();
               		 writeIntoparserLogFile("Line " + std::to_string(lineNo) + ": unary_expression : factor\n");
               		 writeIntoparserLogFile(name+"\n");
             	 
        break;
      }

    default:
      throw NoViableAltException(this);
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- FactorContext ------------------------------------------------------------------

C2105095Parser::FactorContext::FactorContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

C2105095Parser::VariableContext* C2105095Parser::FactorContext::variable() {
  return getRuleContext<C2105095Parser::VariableContext>(0);
}

tree::TerminalNode* C2105095Parser::FactorContext::ID() {
  return getToken(C2105095Parser::ID, 0);
}

tree::TerminalNode* C2105095Parser::FactorContext::LPAREN() {
  return getToken(C2105095Parser::LPAREN, 0);
}

tree::TerminalNode* C2105095Parser::FactorContext::RPAREN() {
  return getToken(C2105095Parser::RPAREN, 0);
}

C2105095Parser::Argument_listContext* C2105095Parser::FactorContext::argument_list() {
  return getRuleContext<C2105095Parser::Argument_listContext>(0);
}

C2105095Parser::ExpressionContext* C2105095Parser::FactorContext::expression() {
  return getRuleContext<C2105095Parser::ExpressionContext>(0);
}

tree::TerminalNode* C2105095Parser::FactorContext::CONST_INT() {
  return getToken(C2105095Parser::CONST_INT, 0);
}

tree::TerminalNode* C2105095Parser::FactorContext::CONST_FLOAT() {
  return getToken(C2105095Parser::CONST_FLOAT, 0);
}

tree::TerminalNode* C2105095Parser::FactorContext::INCOP() {
  return getToken(C2105095Parser::INCOP, 0);
}

tree::TerminalNode* C2105095Parser::FactorContext::DECOP() {
  return getToken(C2105095Parser::DECOP, 0);
}


size_t C2105095Parser::FactorContext::getRuleIndex() const {
  return C2105095Parser::RuleFactor;
}

void C2105095Parser::FactorContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<C2105095ParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterFactor(this);
}

void C2105095Parser::FactorContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<C2105095ParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitFactor(this);
}

C2105095Parser::FactorContext* C2105095Parser::factor() {
  FactorContext *_localctx = _tracker.createInstance<FactorContext>(_ctx, getState());
  enterRule(_localctx, 40, C2105095Parser::RuleFactor);

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    setState(382);
    _errHandler->sync(this);
    switch (getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 22, _ctx)) {
    case 1: {
      enterOuterAlt(_localctx, 1);
      setState(356);
      antlrcpp::downCast<FactorContext *>(_localctx)->v = variable();

              antlrcpp::downCast<FactorContext *>(_localctx)->type = " ";
      		std::string name = (antlrcpp::downCast<FactorContext *>(_localctx)->v != nullptr ? _input->getText(antlrcpp::downCast<FactorContext *>(_localctx)->v->start, antlrcpp::downCast<FactorContext *>(_localctx)->v->stop) : nullptr);
              int lineNo = (antlrcpp::downCast<FactorContext *>(_localctx)->v != nullptr ? (antlrcpp::downCast<FactorContext *>(_localctx)->v->start) : nullptr)->getLine();
              writeIntoparserLogFile("Line " + std::to_string(lineNo) + ": factor : variable\n");
              writeIntoparserLogFile(name+"\n");
            
      break;
    }

    case 2: {
      enterOuterAlt(_localctx, 2);
      setState(359);
      antlrcpp::downCast<FactorContext *>(_localctx)->idToken = match(C2105095Parser::ID);
      setState(360);
      antlrcpp::downCast<FactorContext *>(_localctx)->lparenToken = match(C2105095Parser::LPAREN);
      setState(361);
      antlrcpp::downCast<FactorContext *>(_localctx)->al = argument_list();
      setState(362);
      antlrcpp::downCast<FactorContext *>(_localctx)->rparenToken = match(C2105095Parser::RPAREN);


              assemblyFile("CALL "+(antlrcpp::downCast<FactorContext *>(_localctx)->idToken != nullptr ? antlrcpp::downCast<FactorContext *>(_localctx)->idToken->getText() : ""));
              assemblyFile("PUSH AX"); //input4
              
              
              std::string name = (antlrcpp::downCast<FactorContext *>(_localctx)->idToken != nullptr ? antlrcpp::downCast<FactorContext *>(_localctx)->idToken->getText() : "")+(antlrcpp::downCast<FactorContext *>(_localctx)->lparenToken != nullptr ? antlrcpp::downCast<FactorContext *>(_localctx)->lparenToken->getText() : "")+(antlrcpp::downCast<FactorContext *>(_localctx)->al != nullptr ? _input->getText(antlrcpp::downCast<FactorContext *>(_localctx)->al->start, antlrcpp::downCast<FactorContext *>(_localctx)->al->stop) : nullptr)+ (antlrcpp::downCast<FactorContext *>(_localctx)->rparenToken != nullptr ? antlrcpp::downCast<FactorContext *>(_localctx)->rparenToken->getText() : "");
              int lineNo = antlrcpp::downCast<FactorContext *>(_localctx)->idToken->getLine();
              writeIntoparserLogFile("Line " + std::to_string(lineNo) + ": factor : ID LPAREN argument_list RPAREN\n");
              

              SymbolInfo* sym = symbolTable->lookUp((antlrcpp::downCast<FactorContext *>(_localctx)->idToken != nullptr ? antlrcpp::downCast<FactorContext *>(_localctx)->idToken->getText() : ""));
              if(sym==NULL){
                  assemblyFile("Error at line "+ std::to_string(lineNo) +": Undefined function "+(antlrcpp::downCast<FactorContext *>(_localctx)->idToken != nullptr ? antlrcpp::downCast<FactorContext *>(_localctx)->idToken->getText() : "")+"\n");
                  writeIntoparserLogFile("Error at line "+ std::to_string(lineNo) +": Undefined function "+(antlrcpp::downCast<FactorContext *>(_localctx)->idToken != nullptr ? antlrcpp::downCast<FactorContext *>(_localctx)->idToken->getText() : "")+"\n");
                  syntaxErrorCount++;
                  antlrcpp::downCast<FactorContext *>(_localctx)->type = " ";

              }else if(sym->getIDType() == "function"){

                  antlrcpp::downCast<FactorContext *>(_localctx)->type = sym->getRet();

                  vector<string> args = splitString((antlrcpp::downCast<FactorContext *>(_localctx)->al != nullptr ? _input->getText(antlrcpp::downCast<FactorContext *>(_localctx)->al->start, antlrcpp::downCast<FactorContext *>(_localctx)->al->stop) : nullptr),',');
                  vector<string> original_args = sym->getArgList();

                  
                  if(args.size() != sym->getArgumentNo()){
                      
                      //assemblyFile("Error at line "+ std::to_string(lineNo) +": Total number of arguments mismatch with declaration in function "+(antlrcpp::downCast<FactorContext *>(_localctx)->idToken != nullptr ? antlrcpp::downCast<FactorContext *>(_localctx)->idToken->getText() : "")+"\n");
                      //writeIntoparserLogFile("Error at line "+ std::to_string(lineNo) +": Total number of arguments mismatch with declaration in function "+(antlrcpp::downCast<FactorContext *>(_localctx)->idToken != nullptr ? antlrcpp::downCast<FactorContext *>(_localctx)->idToken->getText() : "")+"\n");
                      //syntaxErrorCount++;

                  }else{
                      for(int i=0;i<args.size();i++){
                              if(isInteger(args[i])){
                                  if(original_args[0].find("int") == std::string::npos){
                                      
                                      assemblyFile("Error at line "+ std::to_string(lineNo) +": "+std::to_string(i+1)+"th argument mismatch in function "+(antlrcpp::downCast<FactorContext *>(_localctx)->idToken != nullptr ? antlrcpp::downCast<FactorContext *>(_localctx)->idToken->getText() : "")+"\n");
                                      writeIntoparserLogFile("Error at line "+ std::to_string(lineNo) +": "+std::to_string(i+1)+"th argument mismatch in function "+(antlrcpp::downCast<FactorContext *>(_localctx)->idToken != nullptr ? antlrcpp::downCast<FactorContext *>(_localctx)->idToken->getText() : "")+"\n");
                                      syntaxErrorCount++;
                                      break;

                                  }   
                              }else if(args[0].find(".") != std::string::npos){
                                  if(original_args[0].find("float") == std::string::npos){

                                      assemblyFile("Error at line "+ std::to_string(lineNo) +": "+std::to_string(i+1)+"th argument mismatch in function "+(antlrcpp::downCast<FactorContext *>(_localctx)->idToken != nullptr ? antlrcpp::downCast<FactorContext *>(_localctx)->idToken->getText() : "")+"\n");
                                      writeIntoparserLogFile("Error at line "+ std::to_string(lineNo) +": "+std::to_string(i+1)+"th argument mismatch in function "+(antlrcpp::downCast<FactorContext *>(_localctx)->idToken != nullptr ? antlrcpp::downCast<FactorContext *>(_localctx)->idToken->getText() : "")+"\n");
                                      syntaxErrorCount++;
                                      break;
                                  } 

                              }
                      }
                  }

              }

              writeIntoparserLogFile(name+"\n");      

          
      break;
    }

    case 3: {
      enterOuterAlt(_localctx, 3);
      setState(365);
      antlrcpp::downCast<FactorContext *>(_localctx)->lparenToken = match(C2105095Parser::LPAREN);
      setState(366);
      antlrcpp::downCast<FactorContext *>(_localctx)->e = expression();
      setState(367);
      antlrcpp::downCast<FactorContext *>(_localctx)->rparenToken = match(C2105095Parser::RPAREN);

              antlrcpp::downCast<FactorContext *>(_localctx)->type = " ";
              std::string name =  (antlrcpp::downCast<FactorContext *>(_localctx)->lparenToken != nullptr ? antlrcpp::downCast<FactorContext *>(_localctx)->lparenToken->getText() : "")+(antlrcpp::downCast<FactorContext *>(_localctx)->e != nullptr ? _input->getText(antlrcpp::downCast<FactorContext *>(_localctx)->e->start, antlrcpp::downCast<FactorContext *>(_localctx)->e->stop) : nullptr)+ (antlrcpp::downCast<FactorContext *>(_localctx)->rparenToken != nullptr ? antlrcpp::downCast<FactorContext *>(_localctx)->rparenToken->getText() : "");
              int lineNo = antlrcpp::downCast<FactorContext *>(_localctx)->lparenToken->getLine();
              writeIntoparserLogFile("Line " + std::to_string(lineNo) + ": factor : LPAREN expression RPAREN\n");
              writeIntoparserLogFile(name+"\n");

          
      break;
    }

    case 4: {
      enterOuterAlt(_localctx, 4);
      setState(370);
      antlrcpp::downCast<FactorContext *>(_localctx)->const_intToken = match(C2105095Parser::CONST_INT);

              antlrcpp::downCast<FactorContext *>(_localctx)->type = "int";
              std::string name = (antlrcpp::downCast<FactorContext *>(_localctx)->const_intToken != nullptr ? antlrcpp::downCast<FactorContext *>(_localctx)->const_intToken->getText() : "");
              int lineNo = antlrcpp::downCast<FactorContext *>(_localctx)->const_intToken->getLine();
              writeIntoparserLogFile("Line " + std::to_string(lineNo) + ": factor : CONST_INT\n");
              writeIntoparserLogFile(name+"\n");

              

          
      break;
    }

    case 5: {
      enterOuterAlt(_localctx, 5);
      setState(372);
      antlrcpp::downCast<FactorContext *>(_localctx)->const_floatToken = match(C2105095Parser::CONST_FLOAT);

              antlrcpp::downCast<FactorContext *>(_localctx)->type = "float";
              std::string name = (antlrcpp::downCast<FactorContext *>(_localctx)->const_floatToken != nullptr ? antlrcpp::downCast<FactorContext *>(_localctx)->const_floatToken->getText() : "");
              int lineNo = antlrcpp::downCast<FactorContext *>(_localctx)->const_floatToken->getLine();
              writeIntoparserLogFile("Line " + std::to_string(lineNo) + ": factor : CONST_FLOAT\n");
              writeIntoparserLogFile(name+"\n");
              
          
      break;
    }

    case 6: {
      enterOuterAlt(_localctx, 6);
      setState(374);
      antlrcpp::downCast<FactorContext *>(_localctx)->v = variable();
      setState(375);
      antlrcpp::downCast<FactorContext *>(_localctx)->incopToken = match(C2105095Parser::INCOP);

              SymbolInfo* sym1=symbolTable->lookUp((antlrcpp::downCast<FactorContext *>(_localctx)->v != nullptr ? _input->getText(antlrcpp::downCast<FactorContext *>(_localctx)->v->start, antlrcpp::downCast<FactorContext *>(_localctx)->v->stop) : nullptr));
                  if(sym1!=NULL){
                      if(sym1->getGlobal()){
                          assemblyFile("MOV AX"+(antlrcpp::downCast<FactorContext *>(_localctx)->v != nullptr ? _input->getText(antlrcpp::downCast<FactorContext *>(_localctx)->v->start, antlrcpp::downCast<FactorContext *>(_localctx)->v->stop) : nullptr));
                      }else{
                          if(sym1->getStackOffset()<0){
                              assemblyFile("MOV AX,[BP+"+std::to_string(-(sym1->getStackOffset()))+"]"); //input5
                          }else{
                              assemblyFile("MOV AX,[BP-"+std::to_string(sym1->getStackOffset())+"]");
                          }
                          
                      }
                      
                  }else{ // v is an array
                      int size = getArraySize((antlrcpp::downCast<FactorContext *>(_localctx)->v != nullptr ? _input->getText(antlrcpp::downCast<FactorContext *>(_localctx)->v->start, antlrcpp::downCast<FactorContext *>(_localctx)->v->stop) : nullptr));
                      assemblyFile("MOV BX,"+to_string(size));
                      assemblyFile("MOV AX,2");
                      assemblyFile("MUL BX");
                      assemblyFile("MOV BX,AX"); // bx=index*2
         

                      SymbolInfo* sym3=symbolTable->lookUp(getArrayName((antlrcpp::downCast<FactorContext *>(_localctx)->v != nullptr ? _input->getText(antlrcpp::downCast<FactorContext *>(_localctx)->v->start, antlrcpp::downCast<FactorContext *>(_localctx)->v->stop) : nullptr)));
                      if(sym3!=NULL){
                          if(sym3->getGlobal()){
                              assemblyFile("MOV AX,"+getArrayName((antlrcpp::downCast<FactorContext *>(_localctx)->v != nullptr ? _input->getText(antlrcpp::downCast<FactorContext *>(_localctx)->v->start, antlrcpp::downCast<FactorContext *>(_localctx)->v->stop) : nullptr))+"[BX]");  // global
                          }
                      }
                  }

                  //assemblyFile("INC AX");  //input6


                  if(sym1!=NULL){

                      assemblyFile("INC AX");
                      if(sym1->getGlobal()){
                          assemblyFile("MOV "+(antlrcpp::downCast<FactorContext *>(_localctx)->v != nullptr ? _input->getText(antlrcpp::downCast<FactorContext *>(_localctx)->v->start, antlrcpp::downCast<FactorContext *>(_localctx)->v->stop) : nullptr)+",AX");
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
                      assemblyFile("MOV "+getArrayName((antlrcpp::downCast<FactorContext *>(_localctx)->v != nullptr ? _input->getText(antlrcpp::downCast<FactorContext *>(_localctx)->v->start, antlrcpp::downCast<FactorContext *>(_localctx)->v->stop) : nullptr))+"[BX],AX"); //w[0] = ax
                           
                  }
                  

                  
              antlrcpp::downCast<FactorContext *>(_localctx)->type = " ";
              std::string name = (antlrcpp::downCast<FactorContext *>(_localctx)->v != nullptr ? _input->getText(antlrcpp::downCast<FactorContext *>(_localctx)->v->start, antlrcpp::downCast<FactorContext *>(_localctx)->v->stop) : nullptr)+(antlrcpp::downCast<FactorContext *>(_localctx)->incopToken != nullptr ? antlrcpp::downCast<FactorContext *>(_localctx)->incopToken->getText() : "");
              int lineNo = (antlrcpp::downCast<FactorContext *>(_localctx)->v != nullptr ? (antlrcpp::downCast<FactorContext *>(_localctx)->v->start) : nullptr)->getLine();
              writeIntoparserLogFile("Line " + std::to_string(lineNo) + ": factor : variable INCOP\n");
              writeIntoparserLogFile(name+"\n");

          
      break;
    }

    case 7: {
      enterOuterAlt(_localctx, 7);
      setState(378);
      antlrcpp::downCast<FactorContext *>(_localctx)->v = variable();
      setState(379);
      antlrcpp::downCast<FactorContext *>(_localctx)->decopToken = match(C2105095Parser::DECOP);

              SymbolInfo* sym1=symbolTable->lookUp((antlrcpp::downCast<FactorContext *>(_localctx)->v != nullptr ? _input->getText(antlrcpp::downCast<FactorContext *>(_localctx)->v->start, antlrcpp::downCast<FactorContext *>(_localctx)->v->stop) : nullptr));
                  if(sym1!=NULL){
                      if(sym1->getGlobal()){
                          assemblyFile("MOV AX"+(antlrcpp::downCast<FactorContext *>(_localctx)->v != nullptr ? _input->getText(antlrcpp::downCast<FactorContext *>(_localctx)->v->start, antlrcpp::downCast<FactorContext *>(_localctx)->v->stop) : nullptr));
                      }else{
                          assemblyFile("MOV AX,[BP-"+std::to_string(sym1->getStackOffset())+"]");
                      }
                      
                  }
                  

                  assemblyFile("DEC AX");

                  if(sym1->getGlobal()){
                          assemblyFile("MOV "+(antlrcpp::downCast<FactorContext *>(_localctx)->v != nullptr ? _input->getText(antlrcpp::downCast<FactorContext *>(_localctx)->v->start, antlrcpp::downCast<FactorContext *>(_localctx)->v->stop) : nullptr)+",AX");
                      }else{
                          assemblyFile("MOV [BP-"+std::to_string(sym1->getStackOffset())+"],AX");
                      }   


              antlrcpp::downCast<FactorContext *>(_localctx)->type = " ";
              std::string name = (antlrcpp::downCast<FactorContext *>(_localctx)->v != nullptr ? _input->getText(antlrcpp::downCast<FactorContext *>(_localctx)->v->start, antlrcpp::downCast<FactorContext *>(_localctx)->v->stop) : nullptr)+(antlrcpp::downCast<FactorContext *>(_localctx)->decopToken != nullptr ? antlrcpp::downCast<FactorContext *>(_localctx)->decopToken->getText() : "");
              int lineNo = (antlrcpp::downCast<FactorContext *>(_localctx)->v != nullptr ? (antlrcpp::downCast<FactorContext *>(_localctx)->v->start) : nullptr)->getLine();
              writeIntoparserLogFile("Line " + std::to_string(lineNo) + ": factor : variable DECOP\n");
              writeIntoparserLogFile(name+"\n");

          
      break;
    }

    default:
      break;
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- Argument_listContext ------------------------------------------------------------------

C2105095Parser::Argument_listContext::Argument_listContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

C2105095Parser::ArgumentsContext* C2105095Parser::Argument_listContext::arguments() {
  return getRuleContext<C2105095Parser::ArgumentsContext>(0);
}


size_t C2105095Parser::Argument_listContext::getRuleIndex() const {
  return C2105095Parser::RuleArgument_list;
}

void C2105095Parser::Argument_listContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<C2105095ParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterArgument_list(this);
}

void C2105095Parser::Argument_listContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<C2105095ParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitArgument_list(this);
}

C2105095Parser::Argument_listContext* C2105095Parser::argument_list() {
  Argument_listContext *_localctx = _tracker.createInstance<Argument_listContext>(_ctx, getState());
  enterRule(_localctx, 42, C2105095Parser::RuleArgument_list);

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    setState(388);
    _errHandler->sync(this);
    switch (_input->LA(1)) {
      case C2105095Parser::LPAREN:
      case C2105095Parser::ADDOP:
      case C2105095Parser::NOT:
      case C2105095Parser::ID:
      case C2105095Parser::CONST_INT:
      case C2105095Parser::CONST_FLOAT: {
        enterOuterAlt(_localctx, 1);
        setState(384);
        antlrcpp::downCast<Argument_listContext *>(_localctx)->a = arguments(0);


               
                    std::string name = (antlrcpp::downCast<Argument_listContext *>(_localctx)->a != nullptr ? _input->getText(antlrcpp::downCast<Argument_listContext *>(_localctx)->a->start, antlrcpp::downCast<Argument_listContext *>(_localctx)->a->stop) : nullptr);
                    int lineNo = (antlrcpp::downCast<Argument_listContext *>(_localctx)->a != nullptr ? (antlrcpp::downCast<Argument_listContext *>(_localctx)->a->start) : nullptr)->getLine();
                    writeIntoparserLogFile("Line " + std::to_string(lineNo) + ": argument_list : arguments\n");
                    writeIntoparserLogFile(name+"\n");
                    
        break;
      }

      case C2105095Parser::RPAREN: {
        enterOuterAlt(_localctx, 2);

        break;
      }

    default:
      throw NoViableAltException(this);
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- ArgumentsContext ------------------------------------------------------------------

C2105095Parser::ArgumentsContext::ArgumentsContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

C2105095Parser::Logic_expressionContext* C2105095Parser::ArgumentsContext::logic_expression() {
  return getRuleContext<C2105095Parser::Logic_expressionContext>(0);
}

C2105095Parser::ArgumentsContext* C2105095Parser::ArgumentsContext::arguments() {
  return getRuleContext<C2105095Parser::ArgumentsContext>(0);
}

tree::TerminalNode* C2105095Parser::ArgumentsContext::COMMA() {
  return getToken(C2105095Parser::COMMA, 0);
}


size_t C2105095Parser::ArgumentsContext::getRuleIndex() const {
  return C2105095Parser::RuleArguments;
}

void C2105095Parser::ArgumentsContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<C2105095ParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterArguments(this);
}

void C2105095Parser::ArgumentsContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<C2105095ParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitArguments(this);
}


C2105095Parser::ArgumentsContext* C2105095Parser::arguments() {
   return arguments(0);
}

C2105095Parser::ArgumentsContext* C2105095Parser::arguments(int precedence) {
  ParserRuleContext *parentContext = _ctx;
  size_t parentState = getState();
  C2105095Parser::ArgumentsContext *_localctx = _tracker.createInstance<ArgumentsContext>(_ctx, parentState);
  C2105095Parser::ArgumentsContext *previousContext = _localctx;
  (void)previousContext; // Silence compiler, in case the context is not used by generated code.
  size_t startState = 44;
  enterRecursionRule(_localctx, 44, C2105095Parser::RuleArguments, precedence);

    

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    unrollRecursionContexts(parentContext);
  });
  try {
    size_t alt;
    enterOuterAlt(_localctx, 1);
    setState(391);
    antlrcpp::downCast<ArgumentsContext *>(_localctx)->l = logic_expression();


                SymbolInfo* sym=symbolTable->lookUp((antlrcpp::downCast<ArgumentsContext *>(_localctx)->l != nullptr ? _input->getText(antlrcpp::downCast<ArgumentsContext *>(_localctx)->l->start, antlrcpp::downCast<ArgumentsContext *>(_localctx)->l->stop) : nullptr));
                if(sym!=NULL){
                    if(sym->getStackOffset()<0){
                        assemblyFile("PUSH [BP+"+to_string(-(sym->getStackOffset()))+"]");
                        
                    }else{
                        assemblyFile("PUSH [BP-"+to_string(sym->getStackOffset())+"]");
                        
                    }
                     
                }

                std::string name = (antlrcpp::downCast<ArgumentsContext *>(_localctx)->l != nullptr ? _input->getText(antlrcpp::downCast<ArgumentsContext *>(_localctx)->l->start, antlrcpp::downCast<ArgumentsContext *>(_localctx)->l->stop) : nullptr);
                int lineNo = (antlrcpp::downCast<ArgumentsContext *>(_localctx)->l != nullptr ? (antlrcpp::downCast<ArgumentsContext *>(_localctx)->l->start) : nullptr)->getLine();
                writeIntoparserLogFile("Line " + std::to_string(lineNo) + ": arguments : logic_expression\n");
                writeIntoparserLogFile(name+"\n");
                
    _ctx->stop = _input->LT(-1);
    setState(401);
    _errHandler->sync(this);
    alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 24, _ctx);
    while (alt != 2 && alt != atn::ATN::INVALID_ALT_NUMBER) {
      if (alt == 1) {
        if (!_parseListeners.empty())
          triggerExitRuleEvent();
        previousContext = _localctx;
        _localctx = _tracker.createInstance<ArgumentsContext>(parentContext, parentState);
        _localctx->left = previousContext;
        pushNewRecursionContext(_localctx, startState, RuleArguments);
        setState(394);

        if (!(precpred(_ctx, 2))) throw FailedPredicateException(this, "precpred(_ctx, 2)");
        setState(395);
        antlrcpp::downCast<ArgumentsContext *>(_localctx)->op = match(C2105095Parser::COMMA);
        setState(396);
        antlrcpp::downCast<ArgumentsContext *>(_localctx)->right = logic_expression();

                              SymbolInfo* sym=symbolTable->lookUp((antlrcpp::downCast<ArgumentsContext *>(_localctx)->right != nullptr ? _input->getText(antlrcpp::downCast<ArgumentsContext *>(_localctx)->right->start, antlrcpp::downCast<ArgumentsContext *>(_localctx)->right->stop) : nullptr));
                              if(sym!=NULL){
                                   assemblyFile("PUSH [BP-"+to_string(sym->getStackOffset())+"]");
                                   
                              }

                              std::string name = (antlrcpp::downCast<ArgumentsContext *>(_localctx)->left != nullptr ? _input->getText(antlrcpp::downCast<ArgumentsContext *>(_localctx)->left->start, antlrcpp::downCast<ArgumentsContext *>(_localctx)->left->stop) : nullptr)+(antlrcpp::downCast<ArgumentsContext *>(_localctx)->op != nullptr ? antlrcpp::downCast<ArgumentsContext *>(_localctx)->op->getText() : "")+(antlrcpp::downCast<ArgumentsContext *>(_localctx)->right != nullptr ? _input->getText(antlrcpp::downCast<ArgumentsContext *>(_localctx)->right->start, antlrcpp::downCast<ArgumentsContext *>(_localctx)->right->stop) : nullptr);
                              int lineNo = (antlrcpp::downCast<ArgumentsContext *>(_localctx)->left != nullptr ? (antlrcpp::downCast<ArgumentsContext *>(_localctx)->left->start) : nullptr)->getLine();
                              writeIntoparserLogFile("Line " + std::to_string(lineNo) + ": arguments : arguments COMMA logic_expression\n");
                              writeIntoparserLogFile(name+"\n");

                           
      }
      setState(403);
      _errHandler->sync(this);
      alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 24, _ctx);
    }
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }
  return _localctx;
}

bool C2105095Parser::sempred(RuleContext *context, size_t ruleIndex, size_t predicateIndex) {
  switch (ruleIndex) {
    case 1: return programSempred(antlrcpp::downCast<ProgramContext *>(context), predicateIndex);
    case 5: return parameter_listSempred(antlrcpp::downCast<Parameter_listContext *>(context), predicateIndex);
    case 9: return declaration_listSempred(antlrcpp::downCast<Declaration_listContext *>(context), predicateIndex);
    case 10: return statementsSempred(antlrcpp::downCast<StatementsContext *>(context), predicateIndex);
    case 17: return simple_expressionSempred(antlrcpp::downCast<Simple_expressionContext *>(context), predicateIndex);
    case 18: return termSempred(antlrcpp::downCast<TermContext *>(context), predicateIndex);
    case 22: return argumentsSempred(antlrcpp::downCast<ArgumentsContext *>(context), predicateIndex);

  default:
    break;
  }
  return true;
}

bool C2105095Parser::programSempred(ProgramContext *_localctx, size_t predicateIndex) {
  switch (predicateIndex) {
    case 0: return precpred(_ctx, 2);

  default:
    break;
  }
  return true;
}

bool C2105095Parser::parameter_listSempred(Parameter_listContext *_localctx, size_t predicateIndex) {
  switch (predicateIndex) {
    case 1: return precpred(_ctx, 4);
    case 2: return precpred(_ctx, 3);

  default:
    break;
  }
  return true;
}

bool C2105095Parser::declaration_listSempred(Declaration_listContext *_localctx, size_t predicateIndex) {
  switch (predicateIndex) {
    case 3: return precpred(_ctx, 4);
    case 4: return precpred(_ctx, 3);

  default:
    break;
  }
  return true;
}

bool C2105095Parser::statementsSempred(StatementsContext *_localctx, size_t predicateIndex) {
  switch (predicateIndex) {
    case 5: return precpred(_ctx, 1);

  default:
    break;
  }
  return true;
}

bool C2105095Parser::simple_expressionSempred(Simple_expressionContext *_localctx, size_t predicateIndex) {
  switch (predicateIndex) {
    case 6: return precpred(_ctx, 1);

  default:
    break;
  }
  return true;
}

bool C2105095Parser::termSempred(TermContext *_localctx, size_t predicateIndex) {
  switch (predicateIndex) {
    case 7: return precpred(_ctx, 1);

  default:
    break;
  }
  return true;
}

bool C2105095Parser::argumentsSempred(ArgumentsContext *_localctx, size_t predicateIndex) {
  switch (predicateIndex) {
    case 8: return precpred(_ctx, 2);

  default:
    break;
  }
  return true;
}

void C2105095Parser::initialize() {
#if ANTLR4_USE_THREAD_LOCAL_CACHE
  c2105095parserParserInitialize();
#else
  ::antlr4::internal::call_once(c2105095parserParserOnceFlag, c2105095parserParserInitialize);
#endif
}
