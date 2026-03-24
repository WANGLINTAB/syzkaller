#include "lexer.h"
#include <cctype>
#include <unordered_map>

namespace syz {

// 初始化关键字映射表
const std::unordered_map<std::string, TokenKind> Lexer::keywords_ = {
    {"resource", TokenKind::Keyword_Resource},
    {"struct", TokenKind::Keyword_Struct},
    {"union", TokenKind::Keyword_Union},
    {"type", TokenKind::Keyword_Type},
    {"include", TokenKind::Keyword_Include},
    {"meta", TokenKind::Keyword_Meta},
    {"define", TokenKind::Keyword_Define},
    {"incdir", TokenKind::Keyword_Incdir}
};

// 初始化类型关键字映射表
const std::unordered_map<std::string, TokenKind> Lexer::typeKeywords_ = {
    {"int8", TokenKind::Type_Int8},
    {"int16", TokenKind::Type_Int16},
    {"int32", TokenKind::Type_Int32},
    {"int64", TokenKind::Type_Int64},
    {"int8be", TokenKind::Type_Int8be},
    {"int16be", TokenKind::Type_Int16be},
    {"int32be", TokenKind::Type_Int32be},
    {"int64be", TokenKind::Type_Int64be},
    {"intptr", TokenKind::Type_Intptr},
    {"ptr", TokenKind::Type_Ptr},
    {"ptr64", TokenKind::Type_Ptr64},
    {"array", TokenKind::Type_Array},
    {"string", TokenKind::Type_String},
    {"stringnoz", TokenKind::Type_StringNoz},
    {"filename", TokenKind::Type_Filename},
    {"buffer", TokenKind::Type_Buffer},
    {"flags", TokenKind::Type_Flags},
    {"len", TokenKind::Type_Len},
    {"const", TokenKind::Type_Const},
    {"proc", TokenKind::Type_Proc},
    {"vma", TokenKind::Type_Vma},
    {"vma64", TokenKind::Type_Vma64},
    {"bytesize", TokenKind::Type_Bytesize},
    {"bytesize1", TokenKind::Type_Bytesize1},
    {"bytesize2", TokenKind::Type_Bytesize2},
    {"bytesize4", TokenKind::Type_Bytesize4},
    {"bytesize8", TokenKind::Type_Bytesize8},
    {"bitsize", TokenKind::Type_Bitsize},
    {"offsetof", TokenKind::Type_Offsetof},
    {"glob", TokenKind::Type_Glob},
    {"fmt", TokenKind::Type_Fmt},
    {"text", TokenKind::Type_Text},
    {"void", TokenKind::Type_Void},
    {"compressed_image", TokenKind::Type_CompressedImage}
};

Lexer::Lexer(const std::string& source, const std::string& filename)
    : source_(source), filename_(filename), pos_(0), line_(1), column_(1) {}

char Lexer::currentChar() const {
    if (pos_ >= source_.size()) return '\0';
    return source_[pos_];
}

char Lexer::peekChar() const {
    if (pos_ + 1 >= source_.size()) return '\0';
    return source_[pos_ + 1];
}

void Lexer::advance() {
    if (currentChar() == '\n') {
        line_++;
        column_ = 1;
    } else {
        column_++;
    }
    pos_++;
}

void Lexer::skipWhitespace() {
    // 跳过空格、制表符、回车，但不跳过换行符（因为我们需要知道行号）
    // 注意：这里不跳过 \n，因为 nextToken 需要处理它
    while (currentChar() == ' ' || currentChar() == '\t' || currentChar() == '\r') {
        advance();
    }
}

void Lexer::skipComment() {
    // 跳过 # 开头的注释（整行）
    if (currentChar() == '#') {
        while (currentChar() != '\n' && currentChar() != '\0') {
            advance();
        }
    }
}

TokenKind Lexer::checkKeyword(const std::string& str) {
    auto it = keywords_.find(str);
    if (it != keywords_.end()) return it->second;
    it = typeKeywords_.find(str);
    if (it != typeKeywords_.end()) return it->second;
    return TokenKind::Identifier;
}

Token Lexer::readIdentifier() {
    int startLine = line_, startCol = column_;
    std::string ident;
    
    while (std::isalnum(currentChar()) || currentChar() == '_' || 
           currentChar() == '$' || currentChar() == '@') {
        ident += currentChar();
        advance();
    }
    
    return Token(checkKeyword(ident), ident, startLine, startCol, filename_);
}

Token Lexer::readNumber() {
    int startLine = line_, startCol = column_;
    std::string num;
    
    while (std::isdigit(currentChar())) {
        num += currentChar();
        advance();
    }
    
    if (num == "0" && (currentChar() == 'x' || currentChar() == 'X')) {
        num += currentChar();
        advance();
        while (std::isxdigit(currentChar())) {
            num += currentChar();
            advance();
        }
    }
    
    return Token(TokenKind::IntegerLiteral, num, startLine, startCol, filename_);
}

Token Lexer::readString() {
    int startLine = line_, startCol = column_;
    std::string str;
    advance();
    
    while (currentChar() != '"' && currentChar() != '\0') {
        if (currentChar() == '\\') {
            advance();
            switch (currentChar()) {
                case 'n': str += '\n'; break;
                case 't': str += '\t'; break;
                case 'r': str += '\r'; break;
                case '\\': str += '\\'; break;
                case '"': str += '"'; break;
                default: str += currentChar(); break;
            }
        } else {
            str += currentChar();
        }
        advance();
    }
    
    if (currentChar() == '"') {
        advance();
    } else {
        error("Unterminated string literal");
    }
    
    return Token(TokenKind::StringLiteral, str, startLine, startCol, filename_);
}

Token Lexer::readBacktickString() {
    int startLine = line_, startCol = column_;
    std::string str;
    advance();
    
    while (currentChar() != '`' && currentChar() != '\0') {
        str += currentChar();
        advance();
    }
    
    if (currentChar() == '`') {
        advance();
    } else {
        error("Unterminated backtick string");
    }
    
    return Token(TokenKind::StringLiteral, str, startLine, startCol, filename_);
}

Token Lexer::readCharLiteral() {
    int startLine = line_, startCol = column_;
    std::string ch;
    advance();
    
    if (currentChar() == '\\') {
        advance();
        switch (currentChar()) {
            case 'n': ch = '\n'; break;
            case 't': ch = '\t'; break;
            case 'r': ch = '\r'; break;
            case '\\': ch = '\\'; break;
            case '\'': ch = '\''; break;
            default: ch = currentChar(); break;
        }
        advance();
    } else {
        ch = currentChar();
        advance();
    }
    
    if (currentChar() == '\'') {
        advance();
    } else {
        error("Unterminated character literal");
    }
    
    return Token(TokenKind::CharLiteral, ch, startLine, startCol, filename_);
}

Token Lexer::readSymbol() {
    int startLine = line_, startCol = column_;
    char c = currentChar();
    advance();
    
    switch (c) {
        case '{': return Token(TokenKind::LBrace, "{", startLine, startCol, filename_);
        case '}': return Token(TokenKind::RBrace, "}", startLine, startCol, filename_);
        case '[': return Token(TokenKind::LBracket, "[", startLine, startCol, filename_);
        case ']': return Token(TokenKind::RBracket, "]", startLine, startCol, filename_);
        case '(': return Token(TokenKind::LParen, "(", startLine, startCol, filename_);
        case ')': return Token(TokenKind::RParen, ")", startLine, startCol, filename_);
        case ',': return Token(TokenKind::Comma, ",", startLine, startCol, filename_);
        case ':': return Token(TokenKind::Colon, ":", startLine, startCol, filename_);
        case ';': return Token(TokenKind::Semicolon, ";", startLine, startCol, filename_);
        case '?': return Token(TokenKind::Question, "?", startLine, startCol, filename_);
        case '@': return Token(TokenKind::At, "@", startLine, startCol, filename_);
        case '.': return Token(TokenKind::Dot, ".", startLine, startCol, filename_);
        case '=': 
            if (currentChar() == '=') {
                advance();
                return Token(TokenKind::EqualEqual, "==", startLine, startCol, filename_);
            }
            return Token(TokenKind::Equals, "=", startLine, startCol, filename_);
        case '-': 
            if (currentChar() == '>') { 
                advance(); 
                return Token(TokenKind::Arrow, "->", startLine, startCol, filename_);
            }
            return Token(TokenKind::Minus, "-", startLine, startCol, filename_);
        case '+': return Token(TokenKind::Plus, "+", startLine, startCol, filename_);
        case '*': return Token(TokenKind::Star, "*", startLine, startCol, filename_);
        case '/': return Token(TokenKind::Slash, "/", startLine, startCol, filename_);
        case '%': return Token(TokenKind::Percent, "%", startLine, startCol, filename_);
        case '&': 
            if (currentChar() == '&') {
                advance();
                return Token(TokenKind::And, "&&", startLine, startCol, filename_);
            }
            return Token(TokenKind::And, "&", startLine, startCol, filename_);
        case '|':
            if (currentChar() == '|') {
                advance();
                return Token(TokenKind::Or, "||", startLine, startCol, filename_);
            }
            return Token(TokenKind::Or, "|", startLine, startCol, filename_);
        case '^': return Token(TokenKind::Xor, "^", startLine, startCol, filename_);
        case '!':
            if (currentChar() == '=') {
                advance();
                return Token(TokenKind::NotEqual, "!=", startLine, startCol, filename_);
            }
            return Token(TokenKind::Not, "!", startLine, startCol, filename_);
        case '<':
            if (currentChar() == '<') {
                advance();
                return Token(TokenKind::ShiftLeft, "<<", startLine, startCol, filename_);
            }
            if (currentChar() == '=') {
                advance();
                return Token(TokenKind::LessEqual, "<=", startLine, startCol, filename_);
            }
            return Token(TokenKind::Less, "<", startLine, startCol, filename_);
        case '>':
            if (currentChar() == '>') {
                advance();
                return Token(TokenKind::ShiftRight, ">>", startLine, startCol, filename_);
            }
            if (currentChar() == '=') {
                advance();
                return Token(TokenKind::GreaterEqual, ">=", startLine, startCol, filename_);
            }
            return Token(TokenKind::Greater, ">", startLine, startCol, filename_);
        case '\n':
            // 换行符：跳过它，不产生 token
            return nextToken();
        default:
            error("Unexpected character: " + std::string(1, c));
            return Token(TokenKind::Invalid, std::string(1, c), startLine, startCol, filename_);
    }
}

Token Lexer::nextToken() {
    skipWhitespace();
    skipComment();
    
    if (currentChar() == '\0') {
        return Token(TokenKind::EndOfFile, "", line_, column_, filename_);
    }
    
    // 处理换行符
    if (currentChar() == '\n') {
        advance();
        return nextToken();  // 跳过换行符，继续获取下一个 token
    }
    
    // 标识符
    if (std::isalpha(currentChar()) || currentChar() == '_' || 
        currentChar() == '$' || currentChar() == '@') {
        return readIdentifier();
    }
    
    if (std::isdigit(currentChar())) {
        return readNumber();
    }
    
    if (currentChar() == '"') {
        return readString();
    }
    
    if (currentChar() == '`') {
        return readBacktickString();
    }
    
    if (currentChar() == '\'') {
        return readCharLiteral();
    }
    
    return readSymbol();
}

Token Lexer::peekToken() {
    size_t savedPos = pos_;
    int savedLine = line_, savedCol = column_;
    Token token = nextToken();
    pos_ = savedPos;
    line_ = savedLine;
    column_ = savedCol;
    return token;
}

std::vector<Token> Lexer::tokenizeAll() {
    std::vector<Token> tokens;
    Token token = nextToken();
    
    while (token.kind != TokenKind::EndOfFile) {
        tokens.push_back(token);
        token = nextToken();
    }
    
    tokens.push_back(token);
    return tokens;
}

void Lexer::error(const std::string& message) {
    errors_.push_back({message, line_, column_, filename_});
}

} // namespace syz
