#include "gtest/gtest.h"
#include "exceptions.h"
#include "lexer.h"
#include <memory>
#include <string>
#include <utility>
#include "parser.h"

TEST(TokenizerTest, BracesOnly) {
    std::string input = "{ }";
    Tokenizer tokenizer(input);

    ASSERT_EQ(tokenizer.tokens.size(), 2);
    EXPECT_EQ(tokenizer.tokens[0], Token::LEFTBRACE);
    EXPECT_EQ(tokenizer.tokens[1], Token::RIGHTBRACE);
}

TEST(TokenizerTest, withString) {
    std::string input = "{ \" sfdfsfd \" }";
    std::unique_ptr<Tokenizer>tokenizer = std::make_unique<Tokenizer>(input);

    ASSERT_EQ(tokenizer->tokens.size(), 5);
    EXPECT_EQ(tokenizer->tokens[0], Token::LEFTBRACE);
    EXPECT_EQ(tokenizer->tokens[1], Token::STRING_OPENER);
    EXPECT_EQ(tokenizer->tokens[2], Token::STRING);
    EXPECT_EQ(tokenizer->tokens[3], Token::STRING_OPENER);
    EXPECT_EQ(tokenizer->tokens[4], Token::RIGHTBRACE);
}

TEST(ParserTest,
     withStringColon){
        std::string input = R"({" sfdfd " : " hello" })";
        std::unique_ptr<Tokenizer>tokenzier = std::make_unique<Tokenizer>(input);
        std::unique_ptr<Parser>parser = std::make_unique<Parser>(std::move(tokenzier));
    }


TEST(ParserTest,
     withStringColonRecursive){
        std::string input = R"({" sfdfd " : " hello" })";
        std::unique_ptr<Tokenizer>tokenzier = std::make_unique<Tokenizer>(input);
        std::unique_ptr<Parser>parser = std::make_unique<Parser>(std::move(tokenzier));
    }

TEST(ParserTest, MissingColon) {
    std::string input = R"({"key" "value"})";
    std::unique_ptr<Tokenizer> tokenizer = std::make_unique<Tokenizer>(input);
    EXPECT_THROW({
        std::unique_ptr<Parser> parser = std::make_unique<Parser>(std::move(tokenizer));
    }, InvalidJsonException);
}
