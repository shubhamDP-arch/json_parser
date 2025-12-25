#include "parser.h"
#include "exceptions.h"
#include "lexer.h"
#include <iostream>
#include <memory>
#include <utility>

Parser::Parser(std::unique_ptr<Tokenizer> tokenizer)
    : tokenizer(std::move(tokenizer))
{
    auto token_iter = this->tokenizer->tokens.begin();
    if(*token_iter != Token::LEFTBRACE){
        throw (InvalidJsonException(*token_iter));
    }
    ++token_iter;
    if(*token_iter != Token::RIGHTBRACE){
        throw (InvalidJsonException(*token_iter));
    }
    std::cout<<"The given string is can be parsed to json"<<"\n";
}
