#pragma once
#include <iostream>
#include <string>
#include <vector>

//Error types
enum class LexerErrorType{
    UnexpectedChar,
    FaultyFloat,
    FaultyString,
    InvalidEscapeSequence,
    InvalidSymbol
};

//Token types
enum class TokenType {
    //Variable and datatypes
    ID,
    CONST,
    REF,
    STRING,
    INTEGER,
    FLOAT,
    LIST,
    BOOL,
    ASSIGN,
    DEFINE,

    //Conditional statements
    IF,
    ELIF,
    ELSE,
    END,

    // Functions
    FUNCDEFINE,
    RETURN,
    ARROW,

    // Comparison Operators
    EQUAL,
    NOTEQUAL,
    GREATER,
    LESS,
    GREATEREQUAL,
    LESSEQUAL,

    //Operators
    //-Arithmetic Operators
    PLUS,
    PLUSPLUS,
    MINUS,
    MINUSMINUS,
    MULT,
    DIVIDE,
    MODULO,

    //-Logical Operators
    AND,
    OR,
    NOT,
    XOR,

    //Loops
    WHILE,
    LOOP,
    BREAK,
    CONTINUE,

    //Other
    LPAREN,
    RPAREN,
    LBRACKET,
    RBRACKET,
    LBRACE,
    RBRACE,

    //Whitespaces
    NEWLINE,
    TAB,
    SKIP,
    ENDFILE,
    UNKNOWN,

    // Punctions
    DOT,
    COMMA,
    COLON,
    SEMICOLON,

    // Libs
    INCLUDE,

    // OOP
    CLASS,
    THIS,

};

//Token class
struct Token {
    //Token type
    TokenType type;

    //Token value
    std::string value;

    //Line and column info
    int line;
    int column;


    Token(TokenType type, const std::string& value, int line, int column);
    void show() const;
    std::string getValue() const; 
    TokenType getType() const;

};

//TokenList class
class TokenList{
    std::vector<Token> tokenList;

    public:
        TokenList();
        void append(Token token);
        std::vector<Token>& getList(); //reference because copy is unhealthy
        void show();
};

//Lexer class
class Lexer {
    //string index
    unsigned int position;
    std::string source;


    public:
        unsigned int line;
        unsigned int column;
        //get source code
        explicit Lexer(const std::string& source);

        //get current char
        char peek() const;

        //get current char and resume position
        char advance();

        //get position + offset char
        char look(const int& offset) const;

        //returns positon + offset char in source
        char jump (const int& offset);

        //is position legal
        bool isEnd() const; 
};

//LexerError class
class LexerError{
    LexerErrorType type;
    std::string message;
    unsigned int line;
    unsigned int column;
    std::string source;

    public:
        
        LexerError(LexerErrorType type, const std::string& message, unsigned int line, unsigned int column, const std::string& source);
        ~LexerError();
        std::string errorPart() const;
        void report() const;
};

class ErrorList{
    std::vector<LexerError> errors;  
    
    public:
        void append(const LexerError &error);
        bool hasErrors() const;
        void show() const;

};
//Tokenizer class
class Tokenizer{
    Lexer lexer;
    TokenList tokenList;
    std::string source;
    ErrorList errorList;
    public:
        
        explicit Tokenizer(const std::string& source);
        Token whitespace(); // NEWLINE, TAB ...
        Token number(); // INTEGER, FLOAT
        Token alpha(); // KEYWORDS, ID, FUNCTION
        Token string(); // "HELLO WORLD!"
        Token op(); // +, -, *, /, %
        Token punctuation(); // (, ), [, ], {, }
        TokenList tokenize();
        ErrorList getErrors() const;
};
