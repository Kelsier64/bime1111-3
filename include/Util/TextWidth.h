/**
 * @file TextWidth.h
 * @brief Terminal column widths of UTF-8 text.
 *
 * Chinese, Japanese and Korean characters take two terminal columns, while
 * std::string::size() counts bytes (three for most Chinese characters). Every
 * table on the screen pads and cuts text with these functions so that rows stay
 * aligned whatever language a name is in.
 */
#ifndef FOODPANDA_UTIL_TEXTWIDTH_H
#define FOODPANDA_UTIL_TEXTWIDTH_H

#include <string>
#include <string_view>

namespace text {

/**
 * @brief The number of terminal columns one Unicode code point takes.
 * @return 0 for control and combining characters, 2 for wide (East Asian)
 *         characters, 1 otherwise.
 */
int codePointWidth(char32_t codePoint);

/**
 * @brief The number of terminal columns @p text takes.
 * @param text UTF-8 text. Complete ANSI CSI sequences take zero columns.
 * Each invalid UTF-8 byte counts as one column.
 */
int displayWidth(std::string_view text);

/**
 * @brief The longest beginning of @p text that fits in @p width columns.
 *
 * The text is cut only between code points, never inside a multi-byte character.
 * Pass plain text here and to the padding functions. Apply SGR styling after fitting.
 * @return @p text unchanged if it already fits; an empty string if @p width <= 0.
 */
std::string fitWidth(std::string_view text, int width);

/**
 * @brief @p text cut to @p width columns, then padded with spaces on the right.
 * @return Exactly @p width columns (or an empty string if @p width <= 0).
 */
std::string padRight(std::string_view text, int width);

/**
 * @brief @p text cut to @p width columns, then padded with spaces on the left.
 * @return Exactly @p width columns (or an empty string if @p width <= 0).
 */
std::string padLeft(std::string_view text, int width);

/// Replaces terminal control characters and line separators with spaces.
std::string singleLine(std::string_view text);

}  // namespace text

#endif
