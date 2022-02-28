
#include "tokenizer.h"

namespace cpview {

bool tokenizer::advance(int n)
{
    _head += n;
    if (_head > (int)_s.size())
    {
        _head = (int)_s.size();
        return true;
    }
    if (_head < 0)
    {
        _head = 0;
    }
    return false;
}

void tokenizer::skipWhites()
{
    while (!isEof())
    {
        if (::isspace(head()))
        {
            advance();
        }
        else if (head() == ';')
        {
            while (!isEof() && next() != '\n')
                ;
        }
        else
            break;
    }
}

bool tokenizer::parseIdentifier(std::string &store)
{
    skipWhites();
    if (!isidentifier(head()))
        return false;

    store = "";
    while (isidentifier(head()))
        store += next();

    return true;
}

bool tokenizer::match(int c)
{
    if (head() != c)
        return false;
    advance();
    return true;
}

bool tokenizer::match(std::string token)
{
    skipWhites();
    auto save = _head;
    const char* ptok = token.c_str();
    while (*ptok)
    {
        if (next() != *ptok++)
        {
            _head = save;
            return false;
        }
    }
    return true;
}

bool tokenizer::trymatch(std::string token)
{
    auto save = _head;
    auto found = match(token);
    _head = save;
    return found;
}

bool tokenizer::parseInteger(int &store, int base)
{
    skipWhites();
    auto save = _head;

    store = 0;
    auto negative = base == 10 && match('-');
    if (isbasedigit(head(), base))
    {
        while (isbasedigit(head(), base))
        {
            store = store * base + tobasedigit(next(), base);
        }
        store = negative ? -store : store;
        return true;
    }

    _head = save;
    return false;
}

bool tokenizer::isbasedigit(char c, int base)
{
    if (base == 2 && c == '0' || c == '1')
        return true;
    if (base == 10 && ::isdigit(c))
        return true;
    if (base == 16 && ::isxdigit(c))
        return true;
    return false;
}

int tokenizer::tobasedigit(char c, int base)
{
    if (base == 2 || base == 10)
        return c - '0';
    if (c >= '0' && c <= '9')
        return c - '0';
    return ::tolower(c) - 'a' + 10;
}

int tokenizer::lineno() const
{
    int lineno = 1;
    for (int i=0; i<_head; ++i)
    {
        if (_s[i] == '\n')
            ++lineno;
    }
    return lineno;
}

int tokenizer::column() const
{
    int column = 1;
    for (int i=0; i<_head; ++i)
    {
        if (_s[i] == '\n')
            column = 0;
        else
            ++column;
    }
    return column;
}

std::string tokenizer::location() const
{
    return source() + "(" + std::to_string(lineno()) + ":" + std::to_string(column()) + ")";
}

}

