#include "lexer.h"
#include <memory>

class Parser{
    std::unique_ptr<Tokenizer> tokenizer;
    decltype(tokenizer->tokens.begin()) token_iter;
    public:
        Parser(std::unique_ptr<Tokenizer> tokenizer);
};