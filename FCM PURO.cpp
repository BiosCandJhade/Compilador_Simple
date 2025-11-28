//Análisis Semántico:
//Verificación de tipos 
//Manejo de atributos y tablas de símbolos

//Generación de código intermedio:
//Representaciones intermedias como código de tres direcciones 
//Optimización básica.
//==================================================================================================================
#include <vector>
#include <string>
#include <iostream>
using namespace std;

struct TAC {
    string op;   // operación (+, *, =, print, etc.)
    string arg1; // primer argumento
    string arg2; // segundo argumento
    string res;  // resultado
};

vector<TAC> IR;

// Genera código intermedio
void gen(string op, string arg1, string arg2, string res) {
    IR.push_back({op, arg1, arg2, res});
}

// Muestra código intermedio
void printIR() {
    for (auto &inst : IR) {
        cout << inst.res << " = " << inst.arg1;
        if (!inst.op.empty()) cout << " " << inst.op << " " << inst.arg2;
        cout << endl;
    }
}
int main() {
    // Simulamos generación de código intermedio
    gen("*", "b", "2", "t1");   // t1 = b * 2
    gen("+", "a", "t1", "t2");  // t2 = a + t1
    gen("=", "t2", "", "c");    // c  = t2

    printIR();
}
//==================================================================================================================
#include <iostream>
#include <vector>
#include <cctype>
#include <string>
using namespace std;

enum TokenType { IDENT, NUMBER, OP, END };

struct Token {
    TokenType type;
    string value;
};

// Tokenizador simple
vector<Token> tokenize(const string &src) {
    vector<Token> tokens;
    int i = 0;
    while (i < src.size()) {
        if (isspace(src[i])) { i++; continue; }

        if (isalpha(src[i])) {  // Identificador
            string id;
            while (i < src.size() && (isalnum(src[i]) || src[i] == '_'))
                id += src[i++];
            tokens.push_back({IDENT, id});
        }
        else if (isdigit(src[i])) {  // Número
            string num;
            while (i < src.size() && isdigit(src[i]))
                num += src[i++];
            tokens.push_back({NUMBER, num});
        }
        else {  // Operador
            string op(1, src[i++]);
            tokens.push_back({OP, op});
        }
    }
    tokens.push_back({END, ""});
    return tokens;
}

int main() {
    string code = "c = a + b * 2";
    vector<Token> tokens = tokenize(code);

    for (auto &t : tokens) {
        cout << "Token(" << t.value << ")\n";
    }
}
//==================================================================================================================
#include <unordered_map>

struct Symbol {
    string name;
    string type;   // "int", "float", etc.
    int value;     // aquí podrías almacenar valores en tiempo de compilación
};

unordered_map<string, Symbol> symbolTable;

void insertSymbol(string name, string type) {
    if (symbolTable.find(name) == symbolTable.end()) {
        symbolTable[name] = {name, type, 0};
    }
}

int main() {
    insertSymbol("a", "int");
    insertSymbol("b", "int");
    insertSymbol("c", "int");

    for (auto &p : symbolTable) {
        cout << p.second.name << " : " << p.second.type << endl;
    }
}
//==================================================================================================================
void optimizeIR() {
    for (auto &inst : IR) {
        // Multiplicación por 1
        if (inst.op == "*" && (inst.arg1 == "1" || inst.arg2 == "1")) {
            inst.op = "";
            inst.res = inst.arg1 == "1" ? inst.arg2 : inst.arg1;
            inst.arg1 = inst.res;
            inst.arg2 = "";
        }
        // Suma con 0
        else if (inst.op == "+" && (inst.arg1 == "0" || inst.arg2 == "0")) {
            inst.op = "";
            inst.res = inst.arg1 == "0" ? inst.arg2 : inst.arg1;
            inst.arg1 = inst.res;
            inst.arg2 = "";
        }
        // Propagación de constantes (ejemplo simple)
        else if (inst.op == "*" && inst.arg1 == "2" && inst.arg2 == "2") {
            inst.op = "";
            inst.arg1 = "4";
            inst.arg2 = "";
        }
    }
}
//==================================================================================================================