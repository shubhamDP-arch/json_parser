#include "gtest/gtest.h"
#include "lexer.h"
#include <string>

TEST(TokenizerTest, BracesOnly) {
    std::string input = "{ }";
    Tokenizer tokenizer(input);

    ASSERT_EQ(tokenizer.tokens.size(), 2);
    EXPECT_EQ(tokenizer.tokens[0], Token::LEFTBRACE);
    EXPECT_EQ(tokenizer.tokens[1], Token::RIGHTBRACE);
}

TEST(TokenizerTest, withString) {
    std::string input = "{ \" sfdfsfd \" }";
    Tokenizer tokenizer(input);

    ASSERT_EQ(tokenizer.tokens.size(), 5);
    EXPECT_EQ(tokenizer.tokens[0], Token::LEFTBRACE);
    EXPECT_EQ(tokenizer.tokens[1], Token::STRING_OPENER);
    EXPECT_EQ(tokenizer.tokens[2], Token::STRING);
    EXPECT_EQ(tokenizer.tokens[3], Token::STRING_OPENER);
    EXPECT_EQ(tokenizer.tokens[4], Token::RIGHTBRACE);
}