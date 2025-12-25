#include "parser.h"
#include "exceptions.h"
#include "lexer.h"
#include <iostream>
#include <memory>
#include <utility>

Parser::Parser(std::unique_ptr<Tokenizer> tokenizer)
    : tokenizer(std::move(tokenizer))
{
    it = this->tokenizer->tokens.begin();
    parseJson();

    if (it != this->tokenizer->tokens.end()) {
        throw InvalidJsonException(*it);
    }

    std::cout << "Valid JSON (recursive descent)\n";
}

Token Parser::lookahead() const {
    if (it == tokenizer->tokens.end()) {
        return Token::INVALID;
    }
    return *it;
}

void Parser::match(Token t) {
    if (lookahead() != t) {
        throw InvalidJsonException(lookahead());
    }
    ++it;
}

void Parser::parseJson(){ // json->obj
    parseObject();
}

void Parser::parseObject(){ // obj->LEFTBRACE obj_tail
    match(Token::LEFTBRACE);
    parseObjectTail();

}

void Parser::parseObjectTail(){ // obj_tail -> RIGHTBRACE | strings RIGHTBRACE
    if(lookahead() == Token::RIGHTBRACE){
        match(Token::RIGHTBRACE);
        return;
    }
    if(lookahead() == Token::STRING_OPENER){
        parseMembers();
        match(Token::RIGHTBRACE);
        return;
    }
    throw InvalidJsonException(lookahead());
}
void Parser::parseMembers(){ // parsemembers -> parseMember parseMembersTail
    parseMember();
    parseMembersTail();
}

void Parser::parseMembersTail(){
    if(lookahead() == Token::COMMA){
        match(Token::COMMA);
        parseMember();
        parseMembersTail();
    }
    //epsilon
}

void Parser::parseMember(){ // member -> string COLON string
    parseString();
    match(Token::COLON);
    parseString();
}

void Parser::parseString(){ //string -> STRING_OPENER STRING STRING_OPENER
    match(Token::STRING_OPENER);
    match(Token::STRING);
    match(Token::STRING_OPENER);
}

