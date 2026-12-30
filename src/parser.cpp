#include "parser.h"
#include <cctype>
#include <sstream>
#include <stdexcept>

ParseError::ParseError(size_t line,
                    size_t column,
                    const std::string& message)
    : std::runtime_error("Parse error at " + std::to_string(line) + ":" + std::to_string(column) + ": " + message),
    line_(line),
    column_(column) {}

size_t ParseError::get_line() const {
    return line_;
}

size_t ParseError::get_column() const {
    return column_;
}

Token::Token(size_t line, size_t column) : line_(line),
                                           column_(column) {}

size_t Token::get_line() const {
    return line_;
}

size_t Token::get_column() const {
    return column_;
}

WordToken::WordToken(const std::string& text, size_t line, size_t column)
    : Token(line, column), 
      text_(text) {}

TokenKind WordToken::get_kind() const {
    return TokenKind::Word;
}

void WordToken::print(std::ostream& os) const {
    os << text_;
}

const std::string& WordToken::get_text() const {
    return text_;
}

NumberToken::NumberToken(long long int value, size_t line, size_t column)
    : Token(line, column),
      value_(value) {}

TokenKind NumberToken::get_kind() const {
    return TokenKind::Number;
}

void NumberToken::print(std::ostream& os) const {
    os << value_;
}

long long int NumberToken::get_value() const {
    return value_;
}

Lexer::Lexer(std::istream& input) : input_(input) {}

int Lexer::peek() {
    return input_.peek();
}

int Lexer::get() {
    int c = input_.get();

    if (c == '\n') {
        ++line_;
        column_ = 1;
    } else if (c != std::char_traits<char>::eof()) {
        ++column_;
    }

    return c;
}

void Lexer::flush_lexeme(Tokens& tokens, std::string& lexeme, bool& is_digit, size_t start_line, size_t start_col) {
    if (is_digit && lexeme != "-" && lexeme != "+") {
        try {
            tokens.push_back(std::make_unique<NumberToken>(std::stoll(lexeme), start_line, start_col));
        } catch(const std::out_of_range&) {
            throw ParseError(start_line, start_col, "Number out of range");
        }
    } else {
        tokens.push_back(std::make_unique<WordToken>(lexeme, start_line, start_col));
    }

    is_digit = true;
    lexeme.clear();
}

Tokens Lexer::tokenize() {
    Tokens tokens;
    bool is_line_quote = false, is_block_quote = false;
    size_t start_line_quote = 1, start_col_quote = 1;
    bool is_digit = true;
    size_t start_line = line_;
    size_t start_col = column_;
    std::string lexeme;

    // !!! Skip invisible utf8-BOM at the start of the file
    if (input_.peek() == 0xEF) {
        input_.get();
        if (input_.peek() == 0xBB) input_.get();
        if (input_.peek() == 0xBF) input_.get();
    }

    while (peek() != std::char_traits<char>::eof()) {
        if (std::isspace(static_cast<unsigned char>(peek()))) {
            if (!lexeme.empty()) {
                flush_lexeme(tokens, lexeme, is_digit, start_line, start_col);
            }

            if (peek() == '\n') {
                is_line_quote = false;
            }

            get();
            continue;
        }

        int cur = get();

        if (is_block_quote) {
            if (cur == ')') {
                is_block_quote = false;
            }

            continue;
        }

        if (is_line_quote) {
            continue;
        }

        bool next_is_space = (peek() == std::char_traits<char>::eof() || std::isspace(static_cast<unsigned char>(peek())));

        if (cur == '(' && lexeme.empty() && next_is_space) {
            start_line_quote = line_;
            start_col_quote = column_ - 1;
            is_block_quote = true;
            continue;
        }

        if (cur == '\\' && lexeme.empty()) {
            is_line_quote = true;
            continue;
        }
        
        if (lexeme.empty()) {
            start_line = line_;
            start_col = column_ - 1;
        }

        lexeme.push_back(cur);
        
        bool is_first_sign = (lexeme.size() == 1 && (cur == '-' || cur == '+'));

        if (!std::isdigit(static_cast<unsigned char>(cur)) && !is_first_sign) {
            is_digit = false;
        }
    }
    
    if (is_block_quote) {
        throw ParseError(start_line_quote, start_col_quote, "block quote haven't been closed");
    }

    if (!lexeme.empty()) {
        flush_lexeme(tokens, lexeme, is_digit, start_line, start_col);
    }

    return tokens;
}

Parser::Parser(std::istream& input) : lexer_(input) {}

Tokens Parser::parse() {
    return lexer_.tokenize();
}
