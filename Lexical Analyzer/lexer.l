%option noyywrap yylineno

%x STRING_STATE
%x SINGLE_COMMENT
%x MULTILINE_COMMENT

%{
#include<cassert>
#include <cctype>
#include"SymbolTable.h"
using namespace std;

ofstream tokenout("token.txt");
ofstream logout("log.txt");


SymbolTable symboltable(7);

int lineCount=1;
int storeLineCount;
int stringLine = 0;
int errorCount=0;
int forError;



string str = "";
string original_str = "";

char toASCII(char * ch)   {
		if(ch[1]  !=  '\\'){
			return ch[1];
		}
		else if(ch[1] == '\\'){
			 if(ch[2] == 'n'){
			 	return (char)10;
			 }
			 if(ch[2] == 't'){
			 	return (char)9;
			 }
			 if(ch[2] == 'f'){
			 	return (char)12;
			 }
			 if(ch[2] == 'v'){
			 	return (char)11;
			 }
			 if(ch[2] == 'r'){
			 	return (char)13;
			 }
			 if(ch[2] == 'a'){
			 	return (char)7;
			 }
			 if(ch[2] == 'b'){
			 	return (char)8;
			 }
			 if(ch[2] == '0'){
			 	return (char)0;
			 }
			 if(ch[2] == '\\'){
			 	return (char)92;
			 }
			 if(ch[2] == '\''){
			 	return (char)39;
			 }	
			 if(ch[2] == '\"'){
			 	return (char)34;
			 }	
	}
	return ' ';
}

char interpretEscape(char esc) {
	switch(esc) {
		case 'n': return '\n';
		case 't': return '\t';
		case 'a': return '\a';
		case 'b': return '\b';
		case 'r': return '\r';
		case 'f': return '\f';
		case 'v': return '\v';
		case '0': return '\0';
		case '\\': return '\\';
		case '\'': return '\'';
		case '\"': return '\"';
		default: return esc; // Unknown escapes returned as-is
	}
}



// char* toUppercase(char* str) {

//     for (int i = 0; str[i]; ++i) {
//         str[i] = std::toupper(static_cast<unsigned char>(str[i]));
//     }
//     return str;
// }

std::string toUppercase(const char* str) {
    std::string result;
    while (*str) {
        result += std::toupper(static_cast<unsigned char>(*str));
        ++str;
    }
    return result;
}


void resetStringBuffers() {
	str = "";
	original_str = "";
}


void printCurrentToken(const char* type, const char* symbol) {
	logout << "Line no " << lineCount<< ": Token <"<<type<<"> Lexeme " << symbol <<" found\n"<<endl;
}

void printKeyword(const char* keyword) {
	logout << "Line no " << lineCount<< ": Token <"<<keyword<<"> Lexeme found\n"<<endl;
}


%}



WHITESPACE [  \f\r\t\v]+
NEWLINE \r?\n
DIGIT [0-9]
DIGITS {DIGIT}+
KEYWORD if|else|for|while|do|break|int|char|float|double|void|return|switch|case|default|continue|goto|long|short|static|unsigned

ADDOP [+-]
MULOP [*/%]
INCOP ("++"|"--")
RELOP ("<"|"<="|">"|">="|"=="|"!=")
ASSIGNOP [=]
LOGICOP ("&&"|"||")
NOT [!]
LPAREN [(]
RPAREN [)]
LCURL [{]
RCURL [}]
LTHIRD ("[")
RTHIRD("]")
COMMA [,]
SEMICOLON [;]

IDENTIFIER [A-Za-z_][a-zA-Z0-9_]*

INTEGER_LITERAL {DIGITS}
FLOAT_LITERAL {DIGITS}?(\.{DIGITS})?([Ee][+-]?{DIGITS})?

CHAR '([ -~]{-}['\\])'
SPECIAL_CHAR '(\\[\\nfratbv0\"\'])'
CHARACTER_LITERAL {CHAR}|{SPECIAL_CHAR}


STRING_START \"
SPECIAL_STRING1 (\\[\\nfratbv0\"\'])

ILL_FORMED_NUMBER ({DIGIT}*([Ee][+-]?{DIGITS})+(\.{DIGITS})+)|({DIGITS}\.)+
TOO_MANY_DECIMAL_POINT {DIGITS}(\.{DIGITS}){2,}
MULTI_CHAR_CONST '(([ -~]{-}['\\])([ -~]{-}['\\])+)'


UNFINISHED_CHARACTER ('([ -~]{-}['\\])*)|('(\\[\\nfratbv0\"\'])*)

%%
{WHITESPACE}    {    }

{KEYWORD} {
    original_str = yytext;
    std::string upperStr = toUppercase(yytext);
    tokenout << "<" << upperStr << "> ";
    logout << "Line no " << lineCount << ": Token <" << upperStr << "> Lexeme " << original_str << " found\n" << std::endl;
}





			
{ADDOP}     {
			tokenout << "<ADDOP, "<< yytext << "> ";
			printCurrentToken("ADDOP",yytext);
}	
{MULOP}     {
			tokenout << "<MULOP, "<< yytext << "> ";
			printCurrentToken("MULOP",yytext);
}
{INCOP}     {
			tokenout << "<INCOP, "<< yytext << "> ";
			printCurrentToken("INCOP",yytext);
}
{RELOP}     {
			tokenout << "<RELOP, "<< yytext << "> ";
			printCurrentToken("RELOP",yytext);
}
{ASSIGNOP}     {
			tokenout << "<ASSIGNOP, "<< yytext << "> ";
			printCurrentToken("ASSIGNOP",yytext);
}
{LOGICOP}     {
			tokenout << "<LOGICOP, "<< yytext << "> ";
			printCurrentToken("LOGICOP",yytext);
}
{NOT}     {
			tokenout << "<NOT, "<< yytext << "> ";
			printCurrentToken("NOT",yytext);
}
{LPAREN}     {
			tokenout << "<LPAREN, "<< yytext << "> ";
			printCurrentToken("LPAREN",yytext);
}
{RPAREN}     {
			tokenout << "<RPAREN, "<< yytext << "> ";
			printCurrentToken("RPAREN",yytext);
}
{LCURL}     {
			tokenout << "<LCURL, "<< yytext << "> ";
			printCurrentToken("LCURL",yytext);
			symboltable.enterScope();	
}
{RCURL}     {
			tokenout << "<RCURL, "<< yytext << "> ";
			printCurrentToken("RCURL",yytext);
			symboltable.exitScope();	
}
{LTHIRD}     {
			tokenout << "<LTHIRD, "<< yytext << "> ";
			printCurrentToken("LTHIRD",yytext);
}
{RTHIRD}     {
			tokenout << "<RTHIRD, "<< yytext << "> ";
			printCurrentToken("RTHIRD",yytext);
}
{COMMA}     {
			tokenout << "<COMMA, "<< yytext << "> ";
			printCurrentToken("COMMA",yytext);
}
{SEMICOLON}     {
			tokenout << "<SEMICOLON, "<< yytext << "> ";
			printCurrentToken("SEMICOLON",yytext);
}

{IDENTIFIER}  {
			tokenout << "<ID, "<< yytext << "> ";
			printCurrentToken("ID",yytext);
			bool inserted = symboltable.insert(yytext,"ID");
			if(inserted){
				symboltable.printAllScopeTable();

			}
}	

{INTEGER_LITERAL}   {
			tokenout << "<CONST_INT, "<< yytext << "> ";
			printCurrentToken("CONST_INT",yytext);
			bool inserted = symboltable.insert(yytext,"CONST_INT");
			if(inserted){
				symboltable.printAllScopeTable();

			}
}

{FLOAT_LITERAL}  {
			tokenout << "<CONST_FLOAT, "<< yytext << "> ";
			printCurrentToken("CONST_FLOAT",yytext);
			bool inserted = symboltable.insert(yytext,"CONST_FLOAT");
			if(inserted){
				symboltable.printAllScopeTable();
			}		
}

{CHARACTER_LITERAL}  {
		tokenout << "<CONST_CHAR, "<< toASCII(yytext) << "> ";
		logout << "Line no " << lineCount<< ": Token <CONST_CHAR> Lexeme " << yytext <<" found --> " <<   "<CONST_CHAR, "<< toASCII(yytext) << ">"<<endl<<endl;
		bool inserted = symboltable.insert(yytext,"CONST_CHAR");
		if(inserted){
			symboltable.printAllScopeTable();
		}
}

{STRING_START} {
		BEGIN STRING_STATE;
		storeLineCount = lineCount;
		forError=lineCount;
		//stringLine++;
		//str.append(yytext);
		resetStringBuffers();
		original_str.append(yytext);
}

<STRING_STATE><<EOF>> {
    errorCount++;
    storeLineCount = lineCount;
    logout << "Error at line no " << forError << ": Unterminated string " << original_str << endl<<endl;
    resetStringBuffers();
    BEGIN INITIAL;
    return 0;
}

<STRING_STATE>{NEWLINE} {
    errorCount++;
    logout << "Error at line no " << forError << ": Unterminated string " << original_str << endl<<endl;
    lineCount++;
    resetStringBuffers();
    BEGIN INITIAL;
}


<STRING_STATE>\" {
		//str.append(yytext);
		original_str.append(yytext);
		tokenout << "<STRING, "<< str <<"> ";
		logout << "Line no " << storeLineCount << ": Token <STRING> Lexeme " << original_str <<" found --> " <<   "<STRING, "<< str << ">\n";
		logout << endl;
		resetStringBuffers();
		BEGIN INITIAL;
}

<STRING_STATE>((\\){NEWLINE}) {
		original_str.append(yytext);
        lineCount++;
		storeLineCount = lineCount;
}

<STRING_STATE>{SPECIAL_STRING1} {
	original_str.append(yytext);
	str.append(1u, interpretEscape(yytext[1]));
}

<STRING_STATE>. {
		str.append(yytext);
		original_str.append(yytext);
}



"//" {
    storeLineCount = lineCount;  
    resetStringBuffers();
    str.append(yytext);
    BEGIN SINGLE_COMMENT;
}

<SINGLE_COMMENT>\\{NEWLINE} {
    str.append(yytext);
    lineCount++; 
    storeLineCount = lineCount;  
}

<SINGLE_COMMENT>. {
    str.append(yytext);
}

<SINGLE_COMMENT>{NEWLINE} {
    lineCount++;
    logout << "Line no " << storeLineCount << ": Token <COMMENT> Lexeme " << str << " found\n"<<endl;
    resetStringBuffers();
    BEGIN INITIAL;
}

<SINGLE_COMMENT><<EOF>> {
    logout << "Line no " << storeLineCount << ": Token <COMMENT> Lexeme " << str << " found\n";
    resetStringBuffers();
    BEGIN INITIAL;
}




"/*" {
	forError =  lineCount;
    storeLineCount = lineCount; 
    resetStringBuffers();
    str.append(yytext);          
    BEGIN MULTILINE_COMMENT;     
}

<MULTILINE_COMMENT>\r?\n {
    str.append(yytext);         
    lineCount++; 
	storeLineCount=lineCount;               
}

<MULTILINE_COMMENT>"*/" {
    str.append(yytext);         
    logout << "Line no " << storeLineCount << ": Token <COMMENT> Lexeme " << str << " found\n"<<endl;
    resetStringBuffers();       
    BEGIN INITIAL;              
}

<MULTILINE_COMMENT>. {
    str.append(yytext);         
}

<MULTILINE_COMMENT><<EOF>> {
    logout << "Error at line no " << forError << ": Unterminated comment " << str << endl<<endl;
    errorCount++;
    BEGIN INITIAL;
}




		
{NEWLINE}    {
			lineCount++;
}



{UNFINISHED_CHARACTER} {
		logout << "Error at line no " << lineCount << ": " << "Unterminated character " <<  yytext << endl;
		logout << endl<<endl;
		errorCount++;
}

{ILL_FORMED_NUMBER} {
		logout << "Error at line no "  << lineCount << ": " << "Ill formed number " <<  yytext << endl;
		logout << endl<<endl;
		errorCount++;
}

{TOO_MANY_DECIMAL_POINT} {
		logout << "Error at line no " << lineCount << ": " << "Too many decimal points " <<  yytext << endl;
		logout << endl<<endl;
		errorCount++;
}

([0-9]+[a-zA-Z_]+)|([a-zA-Z_]+[0-9]+) {
		logout << "Error at line no " << lineCount << ": " << "Invalid prefix on ID or invalid suffix on Number " <<  yytext << endl<<endl;
		errorCount++;
}

{MULTI_CHAR_CONST} {
		logout << "Error at line no " << lineCount << ": " << "Multi character constant error " <<  yytext << endl;
		logout << endl<<endl;
		errorCount++;
}



'' {
		logout << "Error at line no " << lineCount << ": " << "Empty character constant error " <<  yytext << endl;
		logout << endl<<endl;
		errorCount++;
}

. {
		logout << "Error at line no " << lineCount << ": " << "Unrecognized character " <<  yytext << endl;
		logout << endl;
		errorCount++;
}

<<EOF>> {
	//lineCount--;
	symboltable.printAllScopeTable();
	logout << "Total lines: " << lineCount << endl;
	logout << "Total errors: " << errorCount << endl;
	return 0;
}

	
%%


int main(int argc,char *argv[]){
	
	if(argc!=2){
		cout << "Please provide input file name and try again\n";
		return 0;
	}
	
	FILE *file=fopen(argv[1],"r");
	if(file==NULL){
		cout << "Cannot open specified file\n";
		return 0;
	}
	
	
	yyin= file;
	yylex();
	fclose(yyin);
	logout.close();
	tokenout.close();
	return 0;
}
