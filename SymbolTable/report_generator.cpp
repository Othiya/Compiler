#include "info.h"
#include <iostream>
#include <fstream>
#include <string>
using namespace std;


unsigned int SDBMHash ( string str , unsigned int num_buckets) {
    unsigned int hash = 0;
    unsigned int len = str . length () ;
   
    for ( unsigned int i = 0; i < len ; i ++)
    {
    hash = (( str [ i ]) + ( hash << 6) + ( hash << 16) - hash ) % num_buckets;
    }

    return hash;
   
  }

//FNV-1a  
unsigned int hash1(std::string str, unsigned int num_buckets) {
    const unsigned int FNV_prime = 16777619u;
    const unsigned int offset_basis = 2166136261u;
    unsigned int hash = offset_basis;

    size_t i = 0;
    while (i < str.length()) {
        hash ^= static_cast<unsigned int>(str[i]);
        hash *= FNV_prime;
        i++;
    }
     
    cout<<"h1 :"<< hash % num_buckets<<endl;
    return hash % num_buckets;
}

unsigned int hash2(std::string str, unsigned int num_buckets) {
    unsigned int hash = 0xABCDEF;  
    const unsigned int prime = 37;  // A prime multiplier

    for (size_t i = 0; i < str.length(); i++) {
        hash = (hash * prime) + static_cast<unsigned int>(str[i]);
        hash ^= (hash >> 21);  
        hash ^= (hash << 4);
    }
     
    cout<<"h2 :"<< hash % num_buckets<<endl;
    return hash % num_buckets;
}
 

int main(int argc, char* argv[]) {

    if (argc < 3) {
        cerr << "Usage: ./a.out <hash_function> <input_file>" << endl;
        return 1;
    }

    string hashFuncName = argv[1];
    ifstream infile(argv[2]);

    unsigned int (*selectedHash)(string, unsigned int) = nullptr;

    if (hashFuncName == "0") selectedHash = SDBMHash;
    else if (hashFuncName == "1") selectedHash = hash1;
    else if (hashFuncName == "2") selectedHash = hash2;
    else {
        cerr << "Invalid hash function name" << endl;
        return 1;
    }
    
    outfile << "Selected hash function: ";
if (hashFuncName == "0") outfile << "SDBMHash" << endl;
else if (hashFuncName == "1") outfile << "hash1" << endl;
else if (hashFuncName == "2") outfile << "hash2" << endl;


    int number_of_buckets;

    if (!infile.is_open()) {
        cerr << "Could not open input file";
        return EXIT_FAILURE;
    }

    infile >> number_of_buckets;
    SymbolTable symbolTableobject(number_of_buckets,selectedHash);

    char token;
    string extraWord;
    int i = 0;
    while (infile >> token) {
        //outfile << "Cmd " << i + 1 << ": ";
        switch (token) {
            case 'I': {
                string symbolName, symbolType;
                infile >> symbolName;
                if (infile.peek() == '\n' || infile.peek() == EOF) {
                    //outfile << "I " << symbolName << endl;
                    //outfile << "\tNumber of parameters mismatch for the command I" << endl;
                } else {
                    infile >> symbolType;
                    if (infile.peek() == '\n' || infile.peek() == EOF) {
                        //outfile << "I " << symbolName << " " << symbolType << endl;
                        //outfile << "\t";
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

                        //outfile << "I " << symbolName << " " << symbolType << " " << returnType << " ";
                        // for (int i = 0; i < paramTypes.size();i++) {
                        //     outfile << paramTypes[i];
                        //     if (i != paramTypes.size() - 1) outfile << " ";
                        // }
                        //outfile << endl << "\t";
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
                                //outfile << "\tError: STRUCT/UNION type missing field name after type " << paramTokens[i] << endl;
                                break;
                            }
                            fullType += "(" + paramTokens[i] + "," + paramTokens[i + 1] + ")";
                            if (i + 2 < paramTokens.size())
                                fullType += ",";
                        }
                        fullType += "}";

                        // outfile << "I " << symbolName << " " << symbolType << " ";
                        // for (int i = 0; i < paramTokens.size();i++) {
                        //     outfile << paramTokens[i];
                        //     if (i != paramTokens.size() - 1) outfile << " ";
                        // }
                        
                        //outfile << endl << "\t";
                        symbolTableobject.insert(symbolName, fullType);
                    }
                }
                i++;
                break;
            }

            case 'L': {
                string symbolName;
                infile >> symbolName;
                if (infile.peek() == '\n' || infile.peek() == EOF) {
                    //outfile << "L " << symbolName << endl;
                    //outfile << "\t";
                    symbolTableobject.lookUp(symbolName, true);
                } else {
                    infile >> extraWord;
                    //outfile << "L " << symbolName << " " << extraWord << endl;
                    //outfile << "\tNumber of parameters mismatch for the command L" << endl;
                }
                i++;
                break;
            }

            case 'D': {
                if (infile.peek() == '\n' || infile.peek() == EOF) {
                    //outfile << "D" << endl;
                    //outfile << "\tNumber of parameters mismatch for the command D" << endl;
                } else {
                    string symbolName;
                    infile >> symbolName;
                    if (infile.peek() == '\n' || infile.peek() == EOF) {
                        //outfile << "D " << symbolName << endl;
                        //outfile << "\t";
                        symbolTableobject.remove(symbolName);
                    } else {
                        infile >> extraWord;
                        //outfile << "D " << symbolName << " " << extraWord << endl;
                        //outfile << "\tNumber of parameters mismatch for the command D" << endl;
                    }
                }
                i++;
                break;
            }

            case 'P': {
                string printtoken;
                infile >> printtoken;
                if (infile.peek() == '\n' || infile.peek() == EOF) {
                    //outfile << "P " << printtoken << endl;
                    if (printtoken == "A") {
                        symbolTableobject.printAllScopeTable();
                    } else if (printtoken == "C") {
                        symbolTableobject.printCurrentScopeTable();
                    } else {
                        //outfile << "\tInvalid argument for the command P" << endl;
                    }
                } else {
                    infile >> extraWord;
                    //outfile << "P " << printtoken << " " << extraWord << endl;
                    //outfile << "\tNumber of parameters mismatch for the command P" << endl;
                }
                i++;
                break;
            }

            case 'S': {
                if (infile.peek() == '\n' || infile.peek() == EOF) {
                    //outfile << "S" << endl;
                    symbolTableobject.enterScope();
                } else {
                    infile >> extraWord;
                    //outfile << "S " << extraWord << endl;
                    //outfile << "\tNumber of parameters mismatch for the command S" << endl;
                }
                i++;
                break;
            }

            case 'E': {
                if (infile.peek() == '\n' || infile.peek() == EOF) {
                    //outfile << "E" << endl;
                    //outfile << "\t";
                    symbolTableobject.exitScope();
                }
                i++;
                break;
            }

            case 'Q': {
                if (infile.peek() == '\n' || infile.peek() == EOF) {
                    //outfile << "Q" << endl;

                    double meanRatio = symbolTableobject.getMeanCollisionRatio();
                    outfile << "\tMean Collision Ratio: " << meanRatio << endl;

                    symbolTableobject.deleteAllScopeTable();
                } else {
                    infile >> extraWord;
                    //outfile << "Q " << extraWord << endl;
                    //outfile << "\tNumber of parameters mismatch for the command Q" << endl;
                }
                break;
            }
        }
    }

    infile.close();
    //outfile.close();
    return 0;
}
