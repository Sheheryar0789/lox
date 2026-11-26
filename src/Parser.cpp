#include "Parser.h"
#include "Token.h"

Pointer Parser::expression()
{
        return equality();
}

Pointer Parser::equality()
{
        Pointer expr = comparison();
        while (match({BANG_EQUAL, EQUAL_EQUAL}))
        {
                Token op = previous();
                Pointer right = comparison();
                expr = make_shared<Binary>(expr, op, right);
        }
        return expr;
}

bool Parser::match(initializer_list<TokenType> types)
{
        for (TokenType type : types)
        {
                if (check(type))
                {
                        advance();
                        return true;
                }
        }
        return false;
}

Token Parser::consume(TokenType type, string message)
{
        if (check(type))
                return advance();

        throw error(peek(), message);
}

bool Parser::check(TokenType type)
{
        if (isAtEnd())
                return false;
        return peek().type == type;
}

bool Parser::isAtEnd()
{
        return peek().type == END_OF_FILE;
}

Token Parser::advance()
{
        if (!isAtEnd())
        {
                current += 1;
        }
        return previous();
}

const Token &Parser::peek()
{
        // realizing now that using list in cpp was a wrong choice.
        // it maybe easily handled in java but vectors rock in cpp
        return tokens.at(current);
}

const Token &Parser::previous()
{
        return tokens.at(current - 1);
}

ParseError Parser::error(Token token, string message)
{
        Lox::error(token, message);
        return ParseError(message);
}

Pointer Parser::comparison()
{
        Pointer expr = term();

        while (match({GREATER, GREATER_EQUAL, LESS, LESS_EQUAL}))
        {
                Token op = previous();
                Pointer right = term();
                expr = make_shared<Binary>(expr, op, right);
        }

        return expr;
}

Pointer Parser::term()
{
        Pointer expr = factor();

        while (match({MINUS, PLUS}))
        {
                Token op = previous();
                Pointer right = factor();
                expr = make_shared<Binary>(expr, op, right);
        }
        return expr;
}

Pointer Parser::factor()
{
        Pointer expr = unary();

        while (match({SLASH, STAR}))
        {
                Token op = previous();
                Pointer right = unary();
                expr = make_shared<Binary>(expr, op, right);
        }
        return expr;
}

Pointer Parser::unary()
{
        if (match({BANG, MINUS}))
        {
                Token op = previous();
                Pointer right = unary();
                return make_shared<Unary>(op, right);
        }
        return primary();
}

Pointer Parser::primary()
{
        if (match({FALSE}))
                return make_shared<Literal>(false);
        if (match({TRUE}))
                return make_shared<Literal>(true);
        if (match({NIL}))
                return make_shared<Literal>(monostate{});

        if (match({NUMBER, STRING}))
        {
                return make_shared<Literal>(previous().literal);
        }

        if (match({LEFT_PAREN}))
        {
                Pointer expr = expression();
                consume(RIGHT_PAREN, "Expect ')' after expression.");
                return make_shared<Grouping>(expr);
        }

        throw error(peek(), "Expect expression.");
}

void Parser::synchronize()
{
        advance();

        while (!isAtEnd())
        {
                if (previous().type == SEMICOLON)
                        return;

                switch (peek().type)
                {
                case CLASS:
                case FUN:
                case VAR:
                case FOR:
                case IF:
                case WHILE:
                case PRINT:
                case RETURN:
                        return;
                default:
                        break;
                }

                advance();
        }
}


Pointer Parser::parse()
{
        try
        {
                return expression();
        }
        catch (const ParseError &)
        {
                return nullptr;
        }
}
