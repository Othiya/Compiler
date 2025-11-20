#include "SymbolTable.h"
#include <iostream>
#include <fstream>
#include <string>
using namespace std;

int main(int argc, char *argv[]) {
    int number_of_buckets;
    if (argc < 2 || argc >=3) {
        cerr << "Usage: " << argv[0] << " <input_filename.txt> (output.txt will be auto generated)" << endl;
        return EXIT_FAILURE;
    }

    string input_filename = argv[1];
    ifstream infile(input_filename);
    //ofstream outfile("output.txt";

    if (!infile.is_open()) {
        cerr << "Could not open input file";
        return EXIT_FAILURE;
    }

    infile >> number_of_buckets;
    SymbolTable symbolTableobject(number_of_buckets);

    char token;
    string extraWord;
    int i = 0;
    while (infile >> token) {
        outfile << "Cmd " << i + 1 << ": ";
        switch (token) {
            case 'I': {
                string symbolName, symbolType;
                infile >> symbolName;
                if (infile.peek() == '\n' || infile.peek() == EOF) {
                    outfile << "I " << symbolName << endl;
                    outfile << "\tNumber of parameters mismatch for the command I" << endl;
                } else {
                    infile >> symbolType;
                    if (infile.peek() == '\n' || infile.peek() == EOF) {
                        outfile << "I " << symbolName << " " << symbolType << endl;
                        outfile << "\t";
                        symbolTableobject.insert(symbolName, symbolType);
                    } else if (symbolType == "FUNCTION") {
                        string returnType;
                        infile >> returnType;

                        vector<string> paramTypes;
                        string param;
                        while (true) {
                            infile >> param;
                            paramTypes.push_back(param);
                            char nextChar = infile.peek();
                            if (nextChar == '\n' || nextChar == EOF)
                                break;
                        }

                        string fullType = "FUNCTION," + returnType + "<==(";
                        for (int i = 0; i < paramTypes.size(); i++) {
                            fullType += paramTypes[i];
                            if (i != paramTypes.size() - 1) fullType += ",";
                        }
                        fullType += ")";

                        outfile << "I " << symbolName << " " << symbolType << " " << returnType << " ";
                        for (int i = 0; i < paramTypes.size();i++) {
                            outfile << paramTypes[i];
                            if (i != paramTypes.size() - 1) outfile << " ";
                        }
                        outfile << endl << "\t";
                        symbolTableobject.insert(symbolName, fullType);
                    } else if (symbolType == "STRUCT" || symbolType == "UNION") {
                        vector<string> paramTokens;
                        string param;
                        while (true) {
                            infile >> param;
                            paramTokens.push_back(param);
                            char nextChar = infile.peek();
                            if (nextChar == '\n' || nextChar == EOF)
                                break;
                        }

                        string fullType = symbolType + ",{";
                        for (int i = 0; i < paramTokens.size(); i += 2) {
                            if (i + 1 >= paramTokens.size()) {
                                outfile << "\tError: STRUCT/UNION type missing field name after type " << paramTokens[i] << endl;
                                break;
                            }
                            fullType += "(" + paramTokens[i] + "," + paramTokens[i + 1] + ")";
                            if (i + 2 < paramTokens.size())
                                fullType += ",";
                        }
                        fullType += "}";

                        outfile << "I " << symbolName << " " << symbolType << " ";
                        for (int i = 0; i < paramTokens.size();i++) {
                            outfile << paramTokens[i];
                            if (i != paramTokens.size() - 1) outfile << " ";
                        }
                        
                        outfile << endl << "\t";
                        symbolTableobject.insert(symbolName, fullType);
                    }else{
                       infile>>extraWord;
                       outfile<<"I "<<symbolName<<" "<<symbolType<<" "<<extraWord<<endl;
                       outfile<<"\tNumber of parameters mismatch for the command I"<<endl;
                    }
                }
                i++;
                break;
            }

            case 'L': {
                string symbolName;
                infile >> symbolName;
                if (infile.peek() == '\n' || infile.peek() == EOF) {
                    outfile << "L " << symbolName << endl;
                    outfile << "\t";
                    symbolTableobject.lookUp(symbolName, true);
                } else {
                    infile >> extraWord;
                    outfile << "L " << symbolName << " " << extraWord << endl;
                    outfile << "\tNumber of parameters mismatch for the command L" << endl;
                }
                i++;
                break;
            }

            case 'D': {
                if (infile.peek() == '\n' || infile.peek() == EOF) {
                    outfile << "D" << endl;
                    outfile << "\tNumber of parameters mismatch for the command D" << endl;
                } else {
                    string symbolName;
                    infile >> symbolName;
                    if (infile.peek() == '\n' || infile.peek() == EOF) {
                        outfile << "D " << symbolName << endl;
                        outfile << "\t";
                        symbolTableobject.remove(symbolName);
                    } else {
                        infile >> extraWord;
                        outfile << "D " << symbolName << " " << extraWord << endl;
                        outfile << "\tNumber of parameters mismatch for the command D" << endl;
                    }
                }
                i++;
                break;
            }

            case 'P': {
                string printtoken;
                infile >> printtoken;
                if (infile.peek() == '\n' || infile.peek() == EOF) {
                    outfile << "P " << printtoken << endl;
                    if (printtoken == "A") {
                        symbolTableobject.printAllScopeTable();
                    } else if (printtoken == "C") {
                        symbolTableobject.printCurrentScopeTable();
                    } else {
                        outfile << "\tInvalid argument for the command P" << endl;
                    }
                } else {
                    infile >> extraWord;
                    outfile << "P " << printtoken << " " << extraWord << endl;
                    outfile << "\tNumber of parameters mismatch for the command P" << endl;
                }
                i++;
                break;
            }

            case 'S': {
                if (infile.peek() == '\n' || infile.peek() == EOF) {
                    outfile << "S" << endl;
                    symbolTableobject.enterScope();
                } else {
                    infile >> extraWord;
                    outfile << "S " << extraWord << endl;
                    outfile << "\tNumber of parameters mismatch for the command S" << endl;
                }
                i++;
                break;
            }

            case 'E': {
                if (infile.peek() == '\n' || infile.peek() == EOF) {
                    outfile << "E" << endl;
                    outfile << "\t";
                    symbolTableobject.exitScope();
                }
                i++;
                break;
            }

            case 'Q': {
                if (infile.peek() == '\n' || infile.peek() == EOF) {
                    outfile << "Q" << endl;
                    symbolTableobject.deleteAllScopeTable();
                } else {
                    infile >> extraWord;
                    outfile << "Q " << extraWord << endl;
                    outfile << "\tNumber of parameters mismatch for the command Q" << endl;
                }
                break;
            }
        }
    }

    infile.close();
    outfile.close();
    return 0;
}
