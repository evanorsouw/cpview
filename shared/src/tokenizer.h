#ifndef _TOKENIZER_H_
#define _TOKENIZER_H_

#ifndef TOKENIZER_H
#define TOKENIZER_H

#include <cstdint>
#include <string>

namespace shared
{
    /**
     * Class providing a simple but efficient way to parse a stream of characters for use in expression
     * or programming-language oriented domains.
     */
    class Tokenizer
    {
    private:
        std::string _s;
        int _head;
        bool _eolistoken;
        bool _ignorecase;
        std::string _linecomment;

    public:
        /** Construct instance from a string.
         * @param s the string to tokenize
         */
        Tokenizer(const std::string s)
        {
            _s = s;
           _head = 0;
           _eolistoken = false;
           _ignorecase = false;
        }
        Tokenizer(const Tokenizer& rhs) = default;
        Tokenizer(Tokenizer&& rhs) = default;

        Tokenizer& eolIsToken(bool istoken = true) { _eolistoken = istoken; return *this; }
        Tokenizer& ignorecase(bool ignore = true) { _ignorecase = ignore; return *this; }

        /* @brief set the character sequence that denotes a line-comment
         * When set and the stream contains the start sequence, all characters up to end-of-line 
         * are treated as whitespace
         * @param start the character sequence, e.g. ";" or "//"
         * @return this for chaining.
         */
        Tokenizer& linecomment(const std::string &start) { _linecomment = start; return *this; }

        /** @return indication if the tokenizer is at the end of the stream. */
        bool isEof()
        {
            return _head == (int)_s.size();
        }

        /** @return indication there is anything else left then whitespace. */
        bool moreTokens()
        {
            skipWhites();
            return !isEof();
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
        bool advance(int n = 1)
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
        void skipWhites()
        {
            while (!isEof())
            {
                if ((!_eolistoken || head() != '\n') && ::isspace(head()))
                {
                    advance();
                }
                else if (!_linecomment.empty() && matchesLineComment())
                {
                    while (!isEof() && head() != '\n')
                        next();
                }
                else
                    break;
            }
        }

        /** @return true if the stream at the current position starts with the line comment sequence. */
        bool matchesLineComment()
        {
            for (size_t i = 0; i < _linecomment.size(); ++i)
            {
                if (_head + (int)i >= (int)_s.size() || _s[_head + i] != _linecomment[i])
                    return false;
            }
            return true;
        }

        /**
         * @param c the character to check
         * @return true iff c is classified as a character that may occur in an identifier.
         */
        static bool isidentifier(int c, bool initial=false)
        {
            if (initial)
                return ::isalpha(c) || c == '_';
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
        bool identifier(std::string& store)
        {
            skipWhites();
            if (!isidentifier(head(), true))
                return false;

            store = "";
            while (isidentifier(head()))
                store += next();

            return true;
        }

        /* @brief check if the next token in the stream is an identifier.
         * After the check possible whitespace have been skipped.
         * @param store if an identifier was found it is stored here
         * @return true if the next token is an identifier, false otherwise.
         */
        bool tryidentifier(std::string &store)
        {
           auto pos = save();
           auto isidentifier = identifier(store);
           restore(pos);
           return isidentifier;
        }

        /**
         * Check if head() matches c, if so advance the stream. in case of a mismatch the stream is untouched.
         * @param c the character to match
         * @return true iff c matches the head of the stream.
         */
        bool match(int c)
        {
            if (head() != c)
                return false;
            advance();
            return true;
        }

        /**
         * Check if the stream matches a given token, if so advance the stream.
         * Optionally whites are skipped before attempting to match.
         * in case of a mismatch the stream is restored to the first non-whitespace.
         * @param token the character sequence to match
         * @param skipwhites when true white spaces are skipped before the match
         * @return true iff token matches the head of the stream.
         */
        bool match(const std::string token, bool skipwhites=true)
        {
            if (skipwhites)
            {
                skipWhites();
            }
            auto save = _head;
            const char* ptok = token.c_str();
            while (*ptok)
            {
                if (!compare(next(), *ptok++))
                {
                    _head = save;
                    return false;
                }
            }
            return true;
        }

        bool trymatch(const std::string token, bool skipwhites=true)
        {
            auto save = _head;
            auto found = match(token, skipwhites);
            _head = save;
            return found;
        }

        /* @brief check if the net token in the stream is an integer. The position
         * in the stream is behind the integer if found. If skipwhites is enabled
         * then any whitespace is skipped in the stream upoin return.
         * @param store here the integer token value is stored upon return
         * @param base the base of the expected token
         * @param skipwhites when true, preceding whitespaces are skipped.
         * @return true if an integer was found.
         */
        bool integer(int64_t& store, int base = 10, bool skipwhites=true)
        {
            if (skipwhites)
            {
                skipWhites();
            }
            auto save = _head;

            store = 0;
            auto negative = base == 10 && match('-');
            if (isbasedigit(head(), base))
            {
                while (isbasedigit(head(), base))
                {
                    store = store * base + tobasedigit(next());
                }
                store = negative ? -store : store;
                return true;
            }

            _head = save;
            return false;
        }

        /* @brief check if the net token in the stream is an integer. The position
         * in the stream is not affected by this call.
         * @param store here the integer token value is stored upon return
         * @param base the base of the expected token
         * @param skipwhites when true, preceding whitespaces are skipped.
         * @return true if the next token iis an integer, false otherwise.
         */
        bool tryinteger(int64_t& store, int base = 10, bool skipwhites = true)
        {
           auto pos = save();
           auto ok = integer(store, base, skipwhites);
           restore(pos);
           return ok;
        }

        bool token(std::string &store, const std::string &charset, bool skipwhites=true)
        {
            if (skipwhites)
            {
                skipWhites();
            }

            store = "";
            while (contains(charset, head()))
            {
                store += next();
            }

            return store.length() > 0;
        }

        /** @return The current linenumber in the stream. */
        int lineno() const
        {
            int lineno = 1;
            for (int i = 0; i < _head; ++i)
            {
                if (_s[i] == '\n')
                    ++lineno;
            }
            return lineno;
        }

        /** @return The current column in the stream. */
        int column() const
        {
            int column = 1;
            for (int i = 0; i < _head; ++i)
            {
                if (_s[i] == '\n')
                    column = 1;
                else
                    ++column;
            }
            return column;
        }

        std::string location() const
        {
            return std::to_string(lineno()) + ":" + std::to_string(column());
        }

        int save() const { return _head; }

        void restore(int pos) { _head = pos; }

    private:
        bool isbasedigit(char c, unsigned base)
        {
            if (isdigit(c))
                return (c - '0') < (int)base;
            int v = std::tolower(c) - 'a';
            return v >= 0 && v < ((int)base - 10);
        }
        int tobasedigit(char c)
        {
            if (isdigit(c))
                return c - '0';
            return 10 + std::tolower(c) - 'a';
        }
        bool contains(const std::string &set, char c)
        {
            for (size_t i = 0; i < set.length(); ) {
                if (i + 2 < set.length() && set[i + 1] == '-')
                {
                    if (c >= set[i] && c <= set[i + 2]) return true;
                    i += 3;
                }
                else
                {
                    if (set[i++] == c) return true;
                }
            }
            return false;
        }
        bool compare(char c1, char c2)
        {
            if (_ignorecase)
                return std::tolower(static_cast<unsigned char>(c1)) == std::tolower(static_cast<unsigned char>(c2));
            return c1 == c2;
        }
    };
}

#endif // TOKENIZER_H



#endif

