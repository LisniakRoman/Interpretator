#pragma once
#include <istream>
#include <ostream>
#include <cstddef>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>

enum class TokenKind {
    Word,
    Number
};

class ParseError : public std::runtime_error {
private:
    size_t line_;
    size_t column_;
public:
    ParseError(size_t line, size_t column, const std::string& message);
    size_t get_line() const;
    size_t get_column() const;
};

class Token {
protected:
    size_t line_;
    size_t column_;
public:
    Token(size_t line, size_t column);
    virtual ~Token() = default;
    virtual TokenKind get_kind() const = 0;
    virtual void print(std::ostream& os) const = 0;
    size_t get_line() const;
    size_t get_column() const;
};

class WordToken : public Token {
private:
    std::string text_;
public:
    WordToken(const std::string& text, size_t line, size_t column);
    TokenKind get_kind() const override;
    void print(std::ostream& os) const override;
    const std::string& get_text() const;
};

class NumberToken : public Token {
private:
    long long int value_;
public:
    NumberToken(long long int value, size_t line, size_t column);
    TokenKind get_kind() const override;
    void print(std::ostream& os) const override;
    long long int get_value() const;
};

using TokenPtr = std::unique_ptr<Token>;
using Tokens = std::vector<TokenPtr>;

class Lexer {
private:
    std::istream& input_;
    size_t line_ = 1;
    size_t column_ = 1;

    int peek();
    int get();
    void flush_lexeme(Tokens& tokens, std::string& lexeme, 
                      bool& is_digit, size_t start_line, size_t start_col);
public:
    explicit Lexer(std::istream& input);
    Tokens tokenize();
};

class Parser {
private:
    Lexer lexer_;
public:
    explicit Parser(std::istream& input);
    Tokens parse();
};
