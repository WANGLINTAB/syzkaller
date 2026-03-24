#ifndef SYZ_LEXER_H
#define SYZ_LEXER_H

#include "token.h"
#include <string>
#include <vector>
#include <unordered_map>

namespace syz {

class Lexer {
public:
    Lexer(const std::string& source, const std::string& filename = "<input>");
    
    Token nextToken();
    Token peekToken();
    std::vector<Token> tokenizeAll();
    
    struct Error {
        std::string message;
        int line;
        int column;
        std::string filename;
        
        std::string toString() const {
            return filename + ":" + std::to_string(line) + ":" + 
                   std::to_string(column) + ": error: " + message;
        }
    };
    
    const std::vector<Error>& getErrors() const { return errors_; }
    bool hasErrors() const { return !errors_.empty(); }
    
private:
    char currentChar() const;
    char peekChar() const;
    void advance();
    void skipWhitespace();
    void skipComment();
    
    Token readIdentifier();
    Token readNumber();
    Token readString();
    Token readBacktickString();   // 新增：处理反引号字符串
    Token readCharLiteral();
    Token readSymbol();
    TokenKind checkKeyword(const std::string& str);
    void error(const std::string& message);
    
    std::string source_;
    std::string filename_;
    size_t pos_;
    int line_;
    int column_;
    std::vector<Error> errors_;
    
    static const std::unordered_map<std::string, TokenKind> keywords_;
    static const std::unordered_map<std::string, TokenKind> typeKeywords_;
};

} // namespace syz

#endif