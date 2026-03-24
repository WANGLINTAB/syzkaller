#ifndef SYZ_TOKEN_H
#define SYZ_TOKEN_H

#include <string>
#include <unordered_map>

namespace syz {

enum class TokenKind {
    EndOfFile,
    
    // 关键字
    Keyword_Resource,
    Keyword_Struct,
    Keyword_Union,
    Keyword_Type,
    Keyword_Include,
    Keyword_Meta,           // meta 指令
    Keyword_Define,         // define 指令
    Keyword_Incdir,         // incdir 指令
    
    // 基本整数类型
    Type_Int8, Type_Int16, Type_Int32, Type_Int64,
    Type_Int8be, Type_Int16be, Type_Int32be, Type_Int64be,
    Type_Intptr,
    
    // 指针类型
    Type_Ptr, Type_Ptr64,
    
    // 数组类型
    Type_Array,
    
    // 字符串类型
    Type_String, Type_StringNoz, Type_Filename,
    
    // 特殊类型
    Type_Buffer,
    Type_Flags,
    Type_Len,
    Type_Const,
    Type_Proc,
    Type_Vma, Type_Vma64,
    Type_Bytesize, Type_Bytesize1, Type_Bytesize2, Type_Bytesize4, Type_Bytesize8,
    Type_Bitsize,
    Type_Offsetof,
    Type_Glob,
    Type_Fmt,
    Type_Text,
    Type_Void,
    Type_CompressedImage,
    
    // 标识符和字面量
    Identifier,
    IntegerLiteral,
    StringLiteral,
    CharLiteral,            // 字符常量，如 'a'
    
    // 符号
    LBrace, RBrace,         // { }
    LBracket, RBracket,     // [ ]
    LParen, RParen,         // ( )
    Comma, Colon, Semicolon,
    Equals, Arrow,          // = ->
    Question, At,           // ? @
    Dot,                    // .
    
    // 运算符
    Plus, Minus, Star, Slash, Percent,
    And, Or, Xor, Not,
    ShiftLeft, ShiftRight,
    
    // 比较运算符
    Less, Greater, LessEqual, GreaterEqual, EqualEqual, NotEqual,
    
    // 特殊标记
    Invalid
};

struct Token {
    TokenKind kind;
    std::string lexeme;
    int line;
    int column;
    std::string filename;
    
    Token() : kind(TokenKind::Invalid), line(0), column(0) {}
    
    Token(TokenKind k, const std::string& lex, int l, int c, const std::string& file = "")
        : kind(k), lexeme(lex), line(l), column(c), filename(file) {}
    
    std::string kindToString() const {
        switch (kind) {
            case TokenKind::EndOfFile: return "EOF";
            case TokenKind::Keyword_Resource: return "resource";
            case TokenKind::Keyword_Struct: return "struct";
            case TokenKind::Keyword_Union: return "union";
            case TokenKind::Keyword_Type: return "type";
            case TokenKind::Keyword_Include: return "include";
            case TokenKind::Keyword_Meta: return "meta";
            case TokenKind::Keyword_Define: return "define";
            case TokenKind::Keyword_Incdir: return "incdir";
            case TokenKind::Type_Int8: return "int8";
            case TokenKind::Type_Int16: return "int16";
            case TokenKind::Type_Int32: return "int32";
            case TokenKind::Type_Int64: return "int64";
            case TokenKind::Type_Int8be: return "int8be";
            case TokenKind::Type_Int16be: return "int16be";
            case TokenKind::Type_Int32be: return "int32be";
            case TokenKind::Type_Int64be: return "int64be";
            case TokenKind::Type_Intptr: return "intptr";
            case TokenKind::Type_Ptr: return "ptr";
            case TokenKind::Type_Ptr64: return "ptr64";
            case TokenKind::Type_Array: return "array";
            case TokenKind::Type_String: return "string";
            case TokenKind::Type_StringNoz: return "stringnoz";
            case TokenKind::Type_Filename: return "filename";
            case TokenKind::Type_Buffer: return "buffer";
            case TokenKind::Type_Flags: return "flags";
            case TokenKind::Type_Len: return "len";
            case TokenKind::Type_Const: return "const";
            case TokenKind::Type_Proc: return "proc";
            case TokenKind::Type_Vma: return "vma";
            case TokenKind::Type_Vma64: return "vma64";
            case TokenKind::Type_Bytesize: return "bytesize";
            case TokenKind::Type_Bytesize1: return "bytesize1";
            case TokenKind::Type_Bytesize2: return "bytesize2";
            case TokenKind::Type_Bytesize4: return "bytesize4";
            case TokenKind::Type_Bytesize8: return "bytesize8";
            case TokenKind::Type_Bitsize: return "bitsize";
            case TokenKind::Type_Offsetof: return "offsetof";
            case TokenKind::Type_Glob: return "glob";
            case TokenKind::Type_Fmt: return "fmt";
            case TokenKind::Type_Text: return "text";
            case TokenKind::Type_Void: return "void";
            case TokenKind::Type_CompressedImage: return "compressed_image";
            case TokenKind::Identifier: return "identifier";
            case TokenKind::IntegerLiteral: return "integer";
            case TokenKind::StringLiteral: return "string";
            case TokenKind::CharLiteral: return "char";
            case TokenKind::LBrace: return "{";
            case TokenKind::RBrace: return "}";
            case TokenKind::LBracket: return "[";
            case TokenKind::RBracket: return "]";
            case TokenKind::LParen: return "(";
            case TokenKind::RParen: return ")";
            case TokenKind::Comma: return ",";
            case TokenKind::Colon: return ":";
            case TokenKind::Semicolon: return ";";
            case TokenKind::Equals: return "=";
            case TokenKind::Arrow: return "->";
            case TokenKind::Question: return "?";
            case TokenKind::At: return "@";
            case TokenKind::Dot: return ".";
            case TokenKind::Plus: return "+";
            case TokenKind::Minus: return "-";
            case TokenKind::Star: return "*";
            case TokenKind::Slash: return "/";
            case TokenKind::Percent: return "%";
            case TokenKind::And: return "&";
            case TokenKind::Or: return "|";
            case TokenKind::Xor: return "^";
            case TokenKind::Not: return "!";
            case TokenKind::ShiftLeft: return "<<";
            case TokenKind::ShiftRight: return ">>";
            case TokenKind::Less: return "<";
            case TokenKind::Greater: return ">";
            case TokenKind::LessEqual: return "<=";
            case TokenKind::GreaterEqual: return ">=";
            case TokenKind::EqualEqual: return "==";
            case TokenKind::NotEqual: return "!=";
            default: return "unknown";
        }
    }
    
    std::string toString() const {
        return "Token(" + kindToString() + ", '" + lexeme + "', line " + 
               std::to_string(line) + ", col " + std::to_string(column) + ")";
    }
    
    bool is(TokenKind k) const { return kind == k; }
};

} // namespace syz

#endif