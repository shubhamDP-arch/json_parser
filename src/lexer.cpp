#include "lexer.h"
#include <cctype>

Tokenizer::Tokenizer(const std::string& str)
    : source(str), it(source.begin())
{
    while (it != source.end()) {
        char ch = *it;

        if (std::isspace(static_cast<unsigned char>(ch))) {
            ++it;
            continue;
        }

        switch (ch) {
            case '{':
                tokens.push_back(Token::LEFTBRACE);
                ++it;
                break;

            case '}':
                tokens.push_back(Token::RIGHTBRACE);
                ++it;
                break;

            case '"':
                tokens.push_back(Token::STRING_OPENER);
                ++it;        
                stringParse(); 
                tokens.push_back(Token::STRING);
                tokens.push_back(Token::STRING_OPENER);
                break;
            case ':':
                tokens.push_back(Token::COLON);
                ++it;
                break;

            case ',':
                tokens.push_back(Token::COMMA);
                ++it;
                break;

            default:
                tokens.push_back(Token::INVALID);
                ++it;
                break;
        }
    }
}

void Tokenizer::stringParse() {
    while (it != source.end()) {
        if (*it == '"') {
            ++it;   
            return;
        }


        ++it;
    }
    tokens.push_back(Token::INVALID);
}
