#include <iostream>
#include <fstream>
#include <string>
#include <cctype>
#include <unordered_set>
using namespace std;

enum TokenType { IDENTIFIER, INTEGER, KEYWORD, OPERATOR, PUNCTUATION, STRING, INVALID };

unordered_set<string> keywords = {"int", "float", "return", "if", "else", "while", "for"};

struct Token {
    TokenType type;
    string lexeme;
};

Token lexer(ifstream &in) {
    char ch;
    string lexeme;
    while (in.get(ch)) {
        if (isspace(ch)) continue;

        // IDENTIFIER or KEYWORD
        if (isalpha(ch) || ch == '_') {
            lexeme += ch;
            while (in.peek() != EOF && (isalnum(in.peek()) || in.peek() == '_')) {
                in.get(ch);
                lexeme += ch;
            }
            if (keywords.count(lexeme)) return {KEYWORD, lexeme};
            return {IDENTIFIER, lexeme};
        }

        // INTEGER
        if (isdigit(ch)) {
            lexeme += ch;
            bool leadingZero = (ch == '0');
            while (isdigit(in.peek())) {
                in.get(ch);
                lexeme += ch;
            }
            if (leadingZero && lexeme.length() > 1) return {INVALID, lexeme};
            return {INTEGER, lexeme};
        }

        // STRING
        if (ch == '"') {
            lexeme += ch;
            while (in.get(ch)) {
                lexeme += ch;
                if (ch == '"') break;
                if (ch == '\\') {
                    in.get(ch);
                    lexeme += ch;
                }
            }
            return {STRING, lexeme};
        }

        // OPERATOR
        if (ch == '+' || ch == '-' || ch == '*' || ch == '/' || ch == '=' || ch == '!' || ch == '<' || ch == '>') {
            lexeme += ch;
            if (in.peek() == '=' || (ch == '=' && in.peek() == '=')) {
                in.get(ch);
                lexeme += ch;
            }
            return {OPERATOR, lexeme};
        }

        // PUNCTUATION
        if (ch == ';' || ch == ',' || ch == '(' || ch == ')' || ch == '{' || ch == '}') {
            lexeme += ch;
            return {PUNCTUATION, lexeme};
        }

        // INVALID
        lexeme += ch;
        return {INVALID, lexeme};
    }
    return {INVALID, ""}; // End of file
}

int main() {
    ifstream in("input_sourcecode.txt");
    ofstream out("Output");
    Token token;
    while (in.peek() != EOF) {
        token = lexer(in);
        if (!token.lexeme.empty())
            out << token.type << "\t" << token.lexeme << endl;
    }
    in.close();
    out.close();
    return 0;
}
