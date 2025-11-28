#if __cplusplus < 201103L
#error "Este programa requiere C++11 o superior. Compílelo con -std=c++11 o mayor."
#endif

#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>
#include <stdexcept>
#include <cctype>
enum class TokenType {
    END,
    INTEGER,
    IDENT,
    PLUS, MINUS, MUL, DIV,
    LPAREN, RPAREN,
    ASSIGN,
    UNKNOWN
};

struct Token {
    TokenType type;
    std::string text;
    double value; //acá definimos sin int o double                     //int
    Token(TokenType t = TokenType::UNKNOWN, const std::string &s = "", double v = 0.0)
        : type(t), text(s), value(v) {}
};

std::vector<Token> tokenize(const std::string &line) {
    std::vector<Token> tokens;
    size_t i = 0, n = line.size();
    while (i < n) {
        char c = line[i];
        if (std::isspace((unsigned char)c)) { ++i; continue; }
        if (std::isdigit((unsigned char)c)) {
            //double val = 0; xd
            //long long
            size_t start = i;
            bool hasDot = false; //agregado                      //apartir de acá 
            while (i < n && (std::isdigit((unsigned char)line[i]) || (!hasDot && line[i] == '.'))) {
                if (line[i] == '.') hasDot = true;
                //val = val * 10 + (line[i] - '0'); //SILENCIADO POR EL BIEN DE LA TRAMA
                ++i;
            }
            std::string numStr = line.substr(start, i - start); //add
            double val = std::stod(numStr); //add
            tokens.emplace_back(TokenType::INTEGER, numStr, val); //line.substr(start, i - start));//, static_cast<int>(val));
            continue;
        }
        if (std::isalpha((unsigned char)c) || c == '_') {
            size_t start = i;
            while (i < n && (std::isalnum((unsigned char)line[i]) || line[i] == '_')) ++i;
            std::string ident = line.substr(start, i - start);
            tokens.emplace_back(TokenType::IDENT, ident, 0);
            continue;
        }
        switch (c) {
            case '+': tokens.emplace_back(TokenType::PLUS, "+"); break;
            case '-': tokens.emplace_back(TokenType::MINUS, "-"); break;
            case '*': tokens.emplace_back(TokenType::MUL, "*"); break;
            case '/': tokens.emplace_back(TokenType::DIV, "/"); break;
            case '(': tokens.emplace_back(TokenType::LPAREN, "("); break;
            case ')': tokens.emplace_back(TokenType::RPAREN, ")"); break;
            case '=': tokens.emplace_back(TokenType::ASSIGN, "="); break;
            default:
                tokens.emplace_back(TokenType::UNKNOWN, std::string(1, c));
        }
        ++i;
    }
    tokens.emplace_back(TokenType::END, "");
    return tokens;
}

class Parser {
public:                                                                   //int
    Parser(const std::vector<Token> &toks, std::unordered_map<std::string,double> &sym)
        : tokens(toks), pos(0), symbols(sym) {}
    //int
    double parseExpression() { return parseAddSub(); }

private:
    const std::vector<Token> &tokens;
    size_t pos;                     //estaba en int
    std::unordered_map<std::string,double> &symbols;

    const Token& peek() const { return tokens[pos]; }
    const Token& get() { return tokens[pos++]; }
    //int
    double parseAddSub() {
        //int
        double value = parseMulDiv();
        while (true) {
            TokenType t = peek().type;
            if (t == TokenType::PLUS) {
                get();
                //int
                double rhs = parseMulDiv();
                value = value + rhs;
            } else if (t == TokenType::MINUS) {
                get();
                //int
                double rhs = parseMulDiv();
                value = value - rhs;
            } else break;
        }
        return value;
    }
    //int
    double parseMulDiv() {
        //int
        double value = parseFactor();
        while (true) {
            TokenType t = peek().type;
            if (t == TokenType::MUL) {
                get();
                //int
                double rhs = parseFactor();
                value = value * rhs;
            } else if (t == TokenType::DIV) {
                get();
                //int
                double rhs = parseFactor();
                if (rhs == 0) throw std::runtime_error("Error: división por cero.");
                value = value / rhs;
            } else break;
        }
        return value;
    }
    //int
    double parseFactor() {
        TokenType t = peek().type;
        if (t == TokenType::PLUS) {
            get();
            return parseFactor();
        } else if (t == TokenType::MINUS) {
            get();
            return -parseFactor();
        } else {
            return parsePrimary();
        }
    }
    //int
    double parsePrimary() {
        Token tok = peek();
        if (tok.type == TokenType::INTEGER) {
            get();
            return tok.value;
        } else if (tok.type == TokenType::IDENT) {
            get();
            auto it = symbols.find(tok.text);
            if (it == symbols.end()) {
                throw std::runtime_error("Error: variable '" + tok.text + "' no definida.");
            }
            return it->second;
        } else if (tok.type == TokenType::LPAREN) {
            get();
            //int
            double val = parseExpression();
            if (peek().type != TokenType::RPAREN) {
                throw std::runtime_error("Error: paréntesis no balanceados (se esperaba ')').");
            }
            get();
            return val;
        } else {
            throw std::runtime_error("Error: token inesperado '" + tok.text + "'.");
        }
    }
};
                                                                        //int
void handleLine(const std::string &line, std::unordered_map<std::string,double> &symbols, bool &shouldExit) {
    std::string trimmed = line;
    auto lpos = trimmed.find_first_not_of(" \t\r\n");
    if (lpos == std::string::npos) return;
    trimmed = trimmed.substr(lpos);
    std::vector<Token> tokens = tokenize(trimmed);

    if (tokens.size() >= 1 && tokens[0].type == TokenType::IDENT) {
        std::string kw = tokens[0].text;
        if (kw == "exit") {
            shouldExit = true;
            return;
        }
        if (kw == "_v") {
            if (tokens.size() < 3) {
                std::cout << "Error: sintaxis inválida para '_v'. Ej: let x = 5\n";
                return;
            }
            if (tokens[1].type != TokenType::IDENT) {
                std::cout << "Error: nombre de variable inválido.\n";
                return;
            }
            std::string varname = tokens[1].text;
            size_t eq_idx = 2;
            if (tokens[eq_idx].type != TokenType::ASSIGN) {
                std::cout << "Error: se esperaba '=' en la declaración 'let'.\n";
                return;
            }
            std::vector<Token> exprTokens;
            for (size_t i = eq_idx + 1; i < tokens.size(); ++i) {
                if (tokens[i].type == TokenType::END) break;
                exprTokens.push_back(tokens[i]);
            }
            exprTokens.emplace_back(TokenType::END, "");
            try {
                Parser p(exprTokens, symbols);
                //int
                double val = p.parseExpression();
                symbols[varname] = val;
            } catch (const std::exception &e) {
                std::cout << e.what() << "\n";
            }
            return;
        }
        if (kw == "print") {
            std::vector<Token> exprTokens;
            for (size_t i = 1; i < tokens.size(); ++i) {
                if (tokens[i].type == TokenType::END) break;
                exprTokens.push_back(tokens[i]);
            }
            exprTokens.emplace_back(TokenType::END, "");
            try {
                Parser p(exprTokens, symbols);
                //int
                double val = p.parseExpression();
                std::cout << val << "\n";
            } catch (const std::exception &e) {
                std::cout << e.what() << "\n";
            }
            return;
        }
    }

    try {
        std::vector<Token> exprTokens;
        for (size_t i = 0; i < tokens.size(); ++i) {
            if (tokens[i].type == TokenType::END) break;
            exprTokens.push_back(tokens[i]);
        }
        exprTokens.emplace_back(TokenType::END, "");
        Parser p(exprTokens, symbols);
        //int
        double val = p.parseExpression();
        std::cout << val << "\n";
    } catch (const std::exception &e) {
        std::cout << e.what() << "\n";
    }
}

int main() {                       //int
    std::unordered_map<std::string,double> symbols;
    std::cout << "Constantino 0.1\n";
    bool shouldExit = false;
    while (!shouldExit) {
        std::cout << "> " << std::flush;
        std::string line;
        if (!std::getline(std::cin, line)) break;
        try {
            handleLine(line, symbols, shouldExit);
        } catch (const std::exception &e) {
            std::cout << "Excepción: " << e.what() << "\n";
        }
    }
    std::cout << "Saliendo...\n";
    return 0;
}

