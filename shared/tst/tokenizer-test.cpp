
#include "gtest/gtest.h"
#include "tokenizer.h"

using namespace shared;

// Basic construction and state tests

TEST(tokenizer, empty_string_is_eof)
{
    // arrange
    Tokenizer t("");

    // act & assert
    EXPECT_TRUE(t.isEof());
}

TEST(tokenizer, non_empty_string_not_eof)
{
    // arrange
    Tokenizer t("hello");

    // act & assert
    EXPECT_FALSE(t.isEof());
}

TEST(tokenizer, head_returns_first_char)
{
    // arrange
    Tokenizer t("abc");

    // act
    auto c = t.head();

    // assert
    EXPECT_EQ(c, 'a');
}

TEST(tokenizer, head_returns_zero_at_eof)
{
    // arrange
    Tokenizer t("");

    // act
    auto c = t.head();

    // assert
    EXPECT_EQ(c, 0);
}

// advance() tests

TEST(tokenizer, advance_moves_forward)
{
    // arrange
    Tokenizer t("abc");

    // act
    t.advance();

    // assert
    EXPECT_EQ(t.head(), 'b');
}

TEST(tokenizer, advance_by_n_moves_n_positions)
{
    // arrange
    Tokenizer t("abcdef");

    // act
    t.advance(3);

    // assert
    EXPECT_EQ(t.head(), 'd');
}

TEST(tokenizer, advance_negative_moves_backward)
{
    // arrange
    Tokenizer t("abcdef");
    t.advance(3);

    // act
    t.advance(-2);

    // assert
    EXPECT_EQ(t.head(), 'b');
}

TEST(tokenizer, advance_past_end_stops_at_eof)
{
    // arrange
    Tokenizer t("ab");

    // act
    t.advance(10);

    // assert
    EXPECT_TRUE(t.isEof());
}

TEST(tokenizer, advance_before_start_stops_at_zero)
{
    // arrange
    Tokenizer t("abc");
    t.advance(1);

    // act
    t.advance(-10);

    // assert
    EXPECT_EQ(t.head(), 'a');
}

// next() tests

TEST(tokenizer, next_returns_current_and_advances)
{
    // arrange
    Tokenizer t("abc");

    // act
    auto c = t.next();

    // assert
    EXPECT_EQ(c, 'a');
    EXPECT_EQ(t.head(), 'b');
}

// skipWhites() tests

TEST(tokenizer, skip_whites_skips_spaces)
{
    // arrange
    Tokenizer t("   abc");

    // act
    t.skipWhites();

    // assert
    EXPECT_EQ(t.head(), 'a');
}

TEST(tokenizer, skip_whites_skips_tabs_and_newlines)
{
    // arrange
    Tokenizer t("\t\n\r  abc");

    // act
    t.skipWhites();

    // assert
    EXPECT_EQ(t.head(), 'a');
}

TEST(tokenizer, skip_whites_with_eol_token_stops_at_newline)
{
    // arrange
    Tokenizer t("  \nabc");
    t.eolIsToken();

    // act
    t.skipWhites();

    // assert
    EXPECT_EQ(t.head(), '\n');
}

TEST(tokenizer, skip_whites_skips_line_comment)
{
    // arrange
    Tokenizer t("; this is a comment\nabc");
    t.linecomment(";");

    // act
    t.skipWhites();

    // assert
    EXPECT_EQ(t.head(), 'a');
}

TEST(tokenizer, skip_whites_skips_cpp_style_comment)
{
    // arrange
    Tokenizer t("// this is a comment\nabc");
    t.linecomment("//");

    // act
    t.skipWhites();

    // assert
    EXPECT_EQ(t.head(), 'a');
}

TEST(tokenizer, skip_whites_no_comment_without_linecomment_set)
{
    // arrange
    Tokenizer t("; not a comment");

    // act
    t.skipWhites();

    // assert
    EXPECT_EQ(t.head(), ';');
}

TEST(tokenizer, skip_whites_multiple_comment_lines)
{
    // arrange
    Tokenizer t("; comment 1\n; comment 2\nabc");
    t.linecomment(";");

    // act
    t.skipWhites();

    // assert
    EXPECT_EQ(t.head(), 'a');
}

// moreTokens() tests

TEST(tokenizer, more_tokens_true_when_content_remains)
{
    // arrange
    Tokenizer t("   abc");

    // act & assert
    EXPECT_TRUE(t.moreTokens());
}

TEST(tokenizer, more_tokens_false_at_eof)
{
    // arrange
    Tokenizer t("   ");

    // act & assert
    EXPECT_FALSE(t.moreTokens());
}

// identifier() tests

TEST(tokenizer, identifier_extracts_simple_identifier)
{
    // arrange
    Tokenizer t("hello world");
    std::string id;

    // act
    bool found = t.identifier(id);

    // assert
    EXPECT_TRUE(found);
    EXPECT_EQ(id, "hello");
}

TEST(tokenizer, identifier_with_underscore)
{
    // arrange
    Tokenizer t("_hello_world");
    std::string id;

    // act
    bool found = t.identifier(id);

    // assert
    EXPECT_TRUE(found);
    EXPECT_EQ(id, "_hello_world");
}

TEST(tokenizer, identifier_with_numbers)
{
    // arrange
    Tokenizer t("var123");
    std::string id;

    // act
    bool found = t.identifier(id);

    // assert
    EXPECT_TRUE(found);
    EXPECT_EQ(id, "var123");
}

TEST(tokenizer, identifier_cannot_start_with_number)
{
    // arrange
    Tokenizer t("123abc");
    std::string id;

    // act
    bool found = t.identifier(id);

    // assert
    EXPECT_FALSE(found);
}

TEST(tokenizer, identifier_skips_leading_whitespace)
{
    // arrange
    Tokenizer t("   hello");
    std::string id;

    // act
    bool found = t.identifier(id);

    // assert
    EXPECT_TRUE(found);
    EXPECT_EQ(id, "hello");
}

// match(char) tests

TEST(tokenizer, match_char_succeeds_on_match)
{
    // arrange
    Tokenizer t("abc");

    // act
    bool matched = t.match('a');

    // assert
    EXPECT_TRUE(matched);
    EXPECT_EQ(t.head(), 'b');
}

TEST(tokenizer, match_char_fails_on_mismatch)
{
    // arrange
    Tokenizer t("abc");

    // act
    bool matched = t.match('x');

    // assert
    EXPECT_FALSE(matched);
    EXPECT_EQ(t.head(), 'a');
}

// match(string) tests

TEST(tokenizer, match_string_succeeds_on_match)
{
    // arrange
    Tokenizer t("hello world");

    // act
    bool matched = t.match("hello");

    // assert
    EXPECT_TRUE(matched);
    EXPECT_EQ(t.head(), ' ');
}

TEST(tokenizer, match_string_fails_on_mismatch)
{
    // arrange
    Tokenizer t("hello world");

    // act
    bool matched = t.match("world");

    // assert
    EXPECT_FALSE(matched);
    EXPECT_EQ(t.head(), 'h');
}

TEST(tokenizer, match_string_skips_whitespace)
{
    // arrange
    Tokenizer t("   hello");

    // act
    bool matched = t.match("hello");

    // assert
    EXPECT_TRUE(matched);
}

TEST(tokenizer, match_string_ignorecase)
{
    // arrange
    Tokenizer t("HELLO world");
    t.ignorecase();

    // act
    bool matched = t.match("hello");

    // assert
    EXPECT_TRUE(matched);
}

TEST(tokenizer, match_string_case_sensitive_by_default)
{
    // arrange
    Tokenizer t("HELLO world");

    // act
    bool matched = t.match("hello");

    // assert
    EXPECT_FALSE(matched);
}

// trymatch() tests

TEST(tokenizer, trymatch_does_not_consume)
{
    // arrange
    Tokenizer t("hello world");

    // act
    bool matched = t.trymatch("hello");

    // assert
    EXPECT_TRUE(matched);
    EXPECT_EQ(t.head(), 'h');
}

// integer() tests

TEST(tokenizer, integer_parses_decimal)
{
    // arrange
    Tokenizer t("123 abc");
    int64_t value;

    // act
    bool found = t.integer(value);

    // assert
    EXPECT_TRUE(found);
    EXPECT_EQ(value, 123);
}

TEST(tokenizer, integer_parses_negative)
{
    // arrange
    Tokenizer t("-456");
    int64_t value;

    // act
    bool found = t.integer(value);

    // assert
    EXPECT_TRUE(found);
    EXPECT_EQ(value, -456);
}

TEST(tokenizer, integer_parses_hex)
{
    // arrange
    Tokenizer t("FF");
    int64_t value;

    // act
    bool found = t.integer(value, 16);

    // assert
    EXPECT_TRUE(found);
    EXPECT_EQ(value, 255);
}

TEST(tokenizer, integer_parses_binary)
{
    // arrange
    Tokenizer t("1010");
    int64_t value;

    // act
    bool found = t.integer(value, 2);

    // assert
    EXPECT_TRUE(found);
    EXPECT_EQ(value, 10);
}

TEST(tokenizer, integer_fails_on_non_digit)
{
    // arrange
    Tokenizer t("abc");
    int64_t value;

    // act
    bool found = t.integer(value);

    // assert
    EXPECT_FALSE(found);
}

TEST(tokenizer, integer_skips_whitespace)
{
    // arrange
    Tokenizer t("   42");
    int64_t value;

    // act
    bool found = t.integer(value);

    // assert
    EXPECT_TRUE(found);
    EXPECT_EQ(value, 42);
}

// token() tests

TEST(tokenizer, token_extracts_from_charset)
{
    // arrange
    Tokenizer t("abc123xyz");
    std::string tok;

    // act
    bool found = t.token(tok, "a-z");

    // assert
    EXPECT_TRUE(found);
    EXPECT_EQ(tok, "abc");
}

TEST(tokenizer, token_with_range_charset)
{
    // arrange
    Tokenizer t("12345abc");
    std::string tok;

    // act
    bool found = t.token(tok, "0-9");

    // assert
    EXPECT_TRUE(found);
    EXPECT_EQ(tok, "12345");
}

TEST(tokenizer, token_empty_when_no_match)
{
    // arrange
    Tokenizer t("abc");
    std::string tok;

    // act
    bool found = t.token(tok, "0-9");

    // assert
    EXPECT_FALSE(found);
    EXPECT_EQ(tok, "");
}

// lineno() and column() tests

TEST(tokenizer, lineno_starts_at_one)
{
    // arrange
    Tokenizer t("hello");

    // act & assert
    EXPECT_EQ(t.lineno(), 1);
}

TEST(tokenizer, lineno_increments_on_newline)
{
    // arrange
    Tokenizer t("line1\nline2\nline3");
    t.advance(6);  // past first newline

    // act & assert
    EXPECT_EQ(t.lineno(), 2);
}

TEST(tokenizer, column_starts_at_one)
{
    // arrange
    Tokenizer t("hello");

    // act & assert
    EXPECT_EQ(t.column(), 1);
}

TEST(tokenizer, column_increments_with_advance)
{
    // arrange
    Tokenizer t("hello");
    t.advance(3);

    // act & assert
    EXPECT_EQ(t.column(), 4);
}

TEST(tokenizer, column_resets_after_newline)
{
    // arrange
    Tokenizer t("abc\nde");
    t.advance(5);  // at 'e'

    // act & assert
    EXPECT_EQ(t.lineno(), 2);
    EXPECT_EQ(t.column(), 2);
}

TEST(tokenizer, location_returns_formatted_string)
{
    // arrange
    Tokenizer t("abc\ndefgh");
    t.advance(6);  // at 'f'

    // act
    auto loc = t.location();

    // assert
    EXPECT_EQ(loc, "2:3");
}

// save() and restore() tests

TEST(tokenizer, save_and_restore_position)
{
    // arrange
    Tokenizer t("hello world");
    t.advance(3);
    auto saved = t.save();
    t.advance(5);

    // act
    t.restore(saved);

    // assert
    EXPECT_EQ(t.head(), 'l');
}

// isidentifier() tests

TEST(tokenizer, isidentifier_alpha_initial)
{
    // arrange & act & assert
    EXPECT_TRUE(Tokenizer::isidentifier('a', true));
    EXPECT_TRUE(Tokenizer::isidentifier('Z', true));
    EXPECT_TRUE(Tokenizer::isidentifier('_', true));
    EXPECT_FALSE(Tokenizer::isidentifier('0', true));
}

TEST(tokenizer, isidentifier_alphanumeric_non_initial)
{
    // arrange & act & assert
    EXPECT_TRUE(Tokenizer::isidentifier('a', false));
    EXPECT_TRUE(Tokenizer::isidentifier('0', false));
    EXPECT_TRUE(Tokenizer::isidentifier('_', false));
    EXPECT_FALSE(Tokenizer::isidentifier('-', false));
}
