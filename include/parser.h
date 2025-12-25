#include "lexer.h"
#include <memory>

class Parser{
    /*
    Grammar (LL(1), recursive descent, using ONLY given tokens)

    json
        → object

    object
        → LEFTBRACE object_tail

    object_tail
        → RIGHTBRACE 
        | members RIGHTBRACE 

    members -> 
        member member_tail
    
    members_tail -> 
        COMMA member members_tail 
        | epsilon

    member 
        -> string colon string

    string
        → STRING_OPENER STRING STRING_OPENER
    */
    private:
        std::unique_ptr<Tokenizer> tokenizer;
        std::vector<Token>::iterator it;
        void parseJson();        // json → object
        void parseObject();      // object → LEFTBRACE object_tail
        void parseObjectTail();  // object_tail → RIGHTBRACE | member RIGHTBRACE
        void parseMember();      // member -> string COLON string
        void parseMembers();   //  members -> member member_tail
        void parseMembersTail(); // memberstail -> COMMA member members_tail | epsilon
        void parseString();      // string → STRING_OPENER STRING STRING_OPENER

        Token lookahead() const;
        void match(Token t);
    public:
        Parser(std::unique_ptr<Tokenizer> tokenizer);

};