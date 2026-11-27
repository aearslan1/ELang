#include "../include/lexer.h"
#include <cctype>
#include <iostream>
#include <string>
#include <sstream>


/*
   ----TOKEN----
   */

// filling token constructor
Token::Token(TokenType type, const std::string &value, int line, int column)
{
  this->type = type;
  this->value = value;
  this->line = line;
  this->column = column;
}

void Token::show() const
{
  std::cout << "{type: " << static_cast<int>(type) << " -> "
            << "value: " << value << "} (" << line << ", " << column << ")\n";
}

std::string Token::getValue() const{
  return this->value;
}

TokenType Token::getType() const{
  return this->type;
}

/*
   ----TOKEN LIST----
   */

// filling token list constructor
TokenList::TokenList() { this->tokenList = {}; }

// filling token list append method: appends token to token list
void TokenList::append(Token token) { this->tokenList.push_back(token); }

// filling token get list method
std::vector<Token> &TokenList::getList() { return this->tokenList; }

// filling token show method
void TokenList::show()
{
  for (unsigned int i = 0; i < TokenList::getList().size(); i++)
  {
    TokenList::getList()[i].show();
  }
}

/*
   ----LEXER----
   */

// filling lexer constructor
Lexer::Lexer(const std::string &source)
{
  this->source = source;
  this->position = 0;
  this->line = 0;
  this->column = 0;
}

// filling lexer peek method: returns current char in source
char Lexer::peek() const 
{ 
  if (position < source.length())
    return source[position];
  return '\0';
}

bool Lexer::isEnd() const
{
  return position >= source.length(); 
}
// postion to one
char Lexer::advance() 
{
  if (isEnd())
    return '\0';

  if (source[position] == '\n')
  {
    line++;
    column = 0;
  }
  else
    column++;

  position++;
  return peek();
}

// filling lexer look method: returns postion + offset th char
char Lexer::look(const int &offset) const
{
  if (position + offset < source.length())
    return source[position + offset];
  return '\0';
}

// filling lexer jump metod: return postion + offset char and increafe offset amount to position
char Lexer::jump(const int &offset) 
{
  for (int i = 0; i < offset && !isEnd(); i++)
    advance();
  return peek();
}

/*
   ---LEXERERROR---
   */

LexerError::LexerError(LexerErrorType type, const std::string &message,
                       unsigned int line, unsigned int column,
                       const std::string &source)
{
  this->type = type;
  this->message = message;
  this->line = line;
  this->column = column;
  this->source = source;
}

LexerError::~LexerError() {  }

std::string LexerError::errorPart() const{
  std::istringstream stream(source);
  std::string text;
  unsigned int index = 0;
  while (std::getline(stream, text))
  {
    if (index == line)
      return text;
    index++;
  }
  return "";
}

void LexerError::report() const
{
  std::string text = errorPart();
  std::cerr << "LexerError (line " << line + 1 << ", column " << column + 1 << ")\n";
  std::cerr << "\t" << text << "\n";
  std::cerr << "\t" << std::string(column, ' ') << "^\n";
  std::cerr << "Type " << static_cast<int>(type) << ": " << message << "\n";
}
/*
   ----ERRORLIST----
*/
void ErrorList::append(const LexerError& error)
{
  errors.push_back(error);
}

bool ErrorList::hasErrors() const{
    return !errors.empty();
}

void ErrorList::show() const
{
  for (const LexerError &error : errors)
  {
    error.report();
    std::cout << "\n";
  }
}
/*
   ----TOKENIZER----
*/

// Filling tokenizer constructor: routing source to lexer
Tokenizer::Tokenizer(const std::string &source) : lexer(source)
{
  this->tokenList = {};
  this->source = source;
}

Token Tokenizer::whitespace()
{
  int startLine = lexer.line;
  int startColumn = lexer.column;
  char ch = lexer.peek();
  lexer.advance();

  if (ch == '\n')
    return Token(TokenType::NEWLINE, "", startLine, startColumn);

  return Token(TokenType::SKIP, "", startLine, startColumn);
}

Token Tokenizer::number()
{ 
  int startLine = lexer.line;
  int startColumn = lexer.column;
  bool isFloat = false;
  char ch = lexer.peek();
  std::string parsedNumber = "";

  while (std::isdigit(static_cast<unsigned char>(ch)))
  {
    parsedNumber += ch;
    ch = lexer.advance();
  }

  if (ch == '.')
  {
    if (std::isdigit(static_cast<unsigned char>(lexer.look(1))))
    {
      isFloat = true;
      parsedNumber += ch;
      ch = lexer.advance();
      while (std::isdigit(ch))
      {
        parsedNumber += ch;
        ch = lexer.advance();
      }
    }
    else
    {
      errorList.append(LexerError(LexerErrorType::FaultyFloat, "there is a no number after '.'",
                 lexer.line, lexer.column, source));
    }
  }
  if (isFloat)
  {
    return Token(TokenType::FLOAT, parsedNumber, startLine, startColumn);
  }
  return Token(TokenType::INTEGER, parsedNumber, startLine, startColumn);
}

Token Tokenizer::alpha()
{
  char ch = lexer.peek();
  std::string parsedAlpha = "";
  int startLine = lexer.line;
  int startColumn = lexer.column;
  while (std::isalnum(static_cast<unsigned char>(ch)) || ch == '_')
  {
    parsedAlpha += ch; // adding char to blank string
    ch = lexer.advance();
  }

  //Variable keywords
  if (parsedAlpha == "id")
    return Token(TokenType::DEFINE, parsedAlpha, startLine, startColumn);

  else if (parsedAlpha == "const")
    return Token(TokenType::CONST, parsedAlpha, startLine, startColumn);

  else if (parsedAlpha == "ref")
    return Token(TokenType::REF, parsedAlpha, startLine, startColumn);
    
  else if (parsedAlpha == "true" || parsedAlpha == "false")
    return Token(TokenType::BOOL, parsedAlpha, startLine, startColumn);

  // Comparison keywords
  else if (parsedAlpha == "if")
    return Token(TokenType::IF, parsedAlpha, startLine, startColumn);

  else if (parsedAlpha == "elif")
    return Token(TokenType::ELIF, parsedAlpha, startLine, startColumn);

  else if (parsedAlpha == "else")
    return Token(TokenType::ELSE, parsedAlpha, startLine, startColumn);
  
  else if (parsedAlpha == "end")
    return Token(TokenType::END, parsedAlpha, startLine, startColumn);
  
    // Function keywords
  else if (parsedAlpha == "function")
    return Token(TokenType::FUNCDEFINE, parsedAlpha, startLine, startColumn);

  else if (parsedAlpha == "return")
    return Token(TokenType::RETURN, parsedAlpha, startLine, startColumn);

  // Logical operator keyword
  else if (parsedAlpha == "and")
    return Token(TokenType::AND, parsedAlpha, startLine, startColumn);

  else if (parsedAlpha == "or")
    return Token(TokenType::OR, parsedAlpha, startLine, startColumn);

  else if (parsedAlpha == "xor")
    return Token(TokenType::XOR, parsedAlpha, startLine, startColumn);

  else if (parsedAlpha == "not")
    return Token(TokenType::NOT, parsedAlpha, startLine, startColumn);

  // Loops
  else if (parsedAlpha == "while")
    return Token(TokenType::WHILE, parsedAlpha, startLine, startColumn);

  else if (parsedAlpha == "loop")
    return Token(TokenType::LOOP, parsedAlpha, startLine, startColumn);

  else if (parsedAlpha == "break")
    return Token(TokenType::BREAK, parsedAlpha, startLine, startColumn);

  else if (parsedAlpha == "continue")
    return Token(TokenType::CONTINUE, parsedAlpha, startLine, startColumn);

  // Library keywords
  else if (parsedAlpha == "include")
    return Token(TokenType::INCLUDE, parsedAlpha, startLine, startColumn);
  
  // OOP keywords
  else if (parsedAlpha == "class")
    return Token(TokenType::CLASS, parsedAlpha, startLine, startColumn);

  else if (parsedAlpha == "this")
    return Token(TokenType::THIS, parsedAlpha, startLine, startColumn);
  // Return normal ID  
  return Token(TokenType::ID, parsedAlpha, startLine, startColumn);

}

Token Tokenizer::string()
{
  int startLine = lexer.line;
  int startColumn = lexer.column;
  char ch = lexer.advance();
  std::string parsedString = "";

  while (ch != '"' && ch != '\0')
  {

    if (ch == '\\')
    {
      ch = lexer.advance();

      switch (ch)
      {
      case 'n':
        parsedString += '\n';
        break;

      case 't':
        parsedString += '\t';
        break;

      case 'r':
        parsedString += '\r';
        break;

      case '"':
        parsedString += '"';
        break;

      case '\\':
        parsedString += '\\';
        break;

      default:
        errorList.append(LexerError(LexerErrorType::InvalidEscapeSequence, "invalid escape sequence",
                   lexer.line, lexer.column, source));

        break;
      }

      ch = lexer.advance();
      continue;
    }

    parsedString += ch;
    ch = lexer.advance();
  }
  if (ch == '\0')
  {
    errorList.append(LexerError(LexerErrorType::FaultyString, "there is a string that is not closed",
               lexer.line, lexer.column, source));
  }

  lexer.advance();

  return Token(TokenType::STRING, parsedString, startLine, startColumn);
}

Token Tokenizer::op()
{
  char ch = lexer.peek();
  int startLine = lexer.line;
  int startColumn = lexer.column;

  // Arithmetic Operators (arrow)
  switch (ch)
  {
  case '+':
    if (lexer.look(1) == '+')
    {
      ch = lexer.jump(2);
      return Token(TokenType::PLUSPLUS, "++", startLine, startColumn);
    }
    ch = lexer.advance();
    return Token(TokenType::PLUS, "+", startLine, startColumn);

  case '-':
    if (lexer.look(1) == '-')
    {
      ch = lexer.jump(2);
      return Token(TokenType::MINUSMINUS, "--", startLine, startColumn);
    }

    else if (lexer.look(1) == '>')
    {
      ch = lexer.jump(2);
      return Token(TokenType::ARROW, "->", startLine, startColumn);
    }

    ch = lexer.advance();
    return Token(TokenType::MINUS, "-", startLine, startColumn);

  case '*':
    lexer.advance();
    return Token(TokenType::MULT, "*", startLine, startColumn);

  case '/':
    lexer.advance();
    return Token(TokenType::DIVIDE, "/", startLine, startColumn);
  case '%':
    lexer.advance();
    return Token(TokenType::MODULO, "%", startLine, startColumn);

  // Comparison opeartors
  case '=':
    if (lexer.look(1) == '=')
    {
      ch = lexer.jump(2);
      return Token(TokenType::EQUAL, "==", startLine, startColumn);
    }
    ch = lexer.advance();
    return Token(TokenType::ASSIGN, "=", startLine, startColumn);

  case '!':
    if (lexer.look(1) == '=')
    {
      ch = lexer.jump(2);
      return Token(TokenType::NOTEQUAL, "!=", startLine, startColumn);
    }
    ch = lexer.advance();
    return Token(TokenType::NOT, "!", startLine, startColumn);

  case '<':
    if (lexer.look(1) == '=')
    {
      ch = lexer.jump(2);
      return Token(TokenType::LESSEQUAL, "<=", startLine, startColumn);
    }
    ch = lexer.advance();
    return Token(TokenType::LESS, "<", startLine, startColumn);

  case '>':
    if (lexer.look(1) == '=')
    {
      ch = lexer.jump(2);
      return Token(TokenType::GREATEREQUAL, ">=", startLine, startColumn);
    }
    ch = lexer.advance();
    return Token(TokenType::GREATER, ">", startLine, startColumn);

  default:
    errorList.append(LexerError(LexerErrorType::InvalidSymbol, "there is a invalid symbol",
               startLine, startColumn, source));
    
    lexer.advance();

    return Token(TokenType::SKIP, "", startLine, startColumn);
  }
}

Token Tokenizer::punctuation()
{
  char ch = lexer.peek();
  int startLine = lexer.line;
  int startColumn = lexer.column;
  switch (ch)
  {
  case '(':
    lexer.advance();
    return Token(TokenType::LPAREN, "(", startLine, startColumn);
  case ')':
    lexer.advance();
    return Token(TokenType::RPAREN, ")", startLine, startColumn);
  case '[':
    lexer.advance();
    return Token(TokenType::LBRACKET, "[", startLine, startColumn);
  case ']':
    lexer.advance();
    return Token(TokenType::RBRACKET, "]", startLine, startColumn);
  case '{':
    lexer.advance();
    return Token(TokenType::LBRACE, "{", startLine, startColumn);
  case '}':
    lexer.advance();
    return Token(TokenType::RBRACE, "}", startLine, startColumn);
  case '.':
    lexer.advance();
    return Token(TokenType::DOT, ".", startLine, startColumn);
  case ',':
    lexer.advance();
    return Token(TokenType::COMMA, ",", startLine, startColumn);
  case ':':
    lexer.advance();
    return Token(TokenType::COLON, ":", startLine, startColumn);
  case ';':
    lexer.advance();
    return Token(TokenType::SEMICOLON, ";", startLine, startColumn);
  default:
    errorList.append(LexerError(LexerErrorType::UnexpectedChar, "there is a unexpected token",
               startLine, startColumn, source));
    lexer.advance();
    return Token(TokenType::SKIP, "", startLine, startColumn);
  }
  
}

ErrorList Tokenizer::getErrors() const{
  return errorList;
}

TokenList Tokenizer::tokenize()
{
  char ch = lexer.peek();

  while (!lexer.isEnd())
  {
    ch = lexer.peek();

    if (std::isalpha(static_cast<unsigned char>(ch)))
    {
      tokenList.append(alpha());
    }
    else if (std::isdigit(static_cast<unsigned char>(ch)))
    {
      tokenList.append(number());
    }
    else if (ch == '"')
    {
      tokenList.append(string());
    }
    else if (ch == '+' || ch == '-' || ch == '*' || ch == '/' || ch == '%' ||
             ch == '<' || ch == '>' || ch == '=' || ch == '!')
    {
      tokenList.append(op());
    }
    else if (ch == '.' || ch == ',' || ch == ':' || ch == ';' || ch == '(' ||
             ch == ')' || ch == '[' || ch == ']' || ch == '{' || ch == '}')
    {
      tokenList.append(punctuation());
    }
    else if (ch == '\n' || ch == ' ' || ch == '\t' || ch == '\r')
    {
      Token token = whitespace();
      if (token.type != TokenType::SKIP)
        tokenList.append(token);
    }

    else{
        errorList.append(LexerError(LexerErrorType::UnexpectedChar, "there is a unexpected char", lexer.line, lexer.column, source));
        lexer.advance();
    }
    
  }
  tokenList.append(Token(TokenType::ENDFILE, "", lexer.line, lexer.column));
  return tokenList;

}