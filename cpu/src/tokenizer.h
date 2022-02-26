#ifndef TOKENIZER_H
#define TOKENIZER_H

#include <string>

namespace cpview
{

/**
 * Class providing a simple but efficient way to parse a stream of characters for use in expression
 * or programming-language oriented domains.
 */
class tokenizer
{
private:
    std::string _s;
    std::string _source;
    int _head;

public:
    /** Construct instance from a string.
     * @param s the string to tokenize
     */
    tokenizer(const std::string s, const std::string source)
    {
        _s = s;
        _source = source;
        _head = 0;
    }
    tokenizer(const tokenizer &rhs) = default;
    tokenizer(tokenizer &&rhs) = default;

    /** @return indication if the tokenizer is at the end of the stream. */
    bool isEof()
    {
        return _head == (int) _s.size();
    }

    /** @return the character at the head of the stream without moving the pointer in the stream. */
    int head()
    {
        if (isEof())
            return 0;
        return _s[_head];
    }

    /**
     * Advance the pointer a number of positions forward or backward in the stream.
     * @param n The number of places to move.
     * @return result of isEof().
     */
    bool advance(int n = 1);

    /** @return head() and advance() to next position. */
    int next()
    {
        char c = head();
        advance();
        return c;
    }

    /** advance over any whitespace at the head of the stream. is a no-op when head() does currently not point
     * to whitespace.
     */
    void skipWhites();

    /**
     * @param c the character to check
     * @return true iff c is classified as a character that may occur in an identifier.
     */
    static bool isidentifier(int c)
    {
        return ::isalnum(c) || c == '_';
    }

    /**
     * Try to extract an identifier from the stream. An identifier is any sequence of characters that complies
     * to isidentifier(). This method first skip whitespace.
     * If an identifier was found, the stream is advanced just beyond the identifier.
     * If no identifier was found, the pointer is restored to first non-whitespace.
     * @param store location where to store the extracted identifier (if any)
     * @return true if identifier was found
     */
    bool parseIdentifier(std::string &store);

    /**
     * Check if head() matches c, if so advance the stream. in case of a mismatch the stream is untouched.
     * @param c the character to match
     * @return true iff c matches the head of the stream.
     */
    bool match(int c);

    /**
     * Check if the stream matches a given token, if so advance the stream.
     * Note that skipwhites() is called before a match attempt.
     * in case of a mismatch the stream is restored to the first non-whitespace.
     * @param token the character sequence to match
     * @return true iff token matches the head of the stream.
     */
    bool match(const std::string token);

    bool trymatch(const std::string token);

    bool parseInteger(int& store, int base=10);

    /** @return The current linenumber in the stream. */
    int lineno() const;

    /** @return The current column in the stream. */
    int column() const;

    std::string source() const { return _source; }

    std::string location() const;

    int save() const { return _head; }

    void restore(int pos) { _head = pos; }

private:
    bool isbasedigit(char c, int base);
    int tobasedigit(char c, int base);
};

} // namespace api

#endif // TOKENIZER_H
