#include "string_utils.h"

#include <algorithm>
#include <cctype>

bool StringUtils::Compare(const std::string_view in_left, const std::string_view in_right, const bool in_caseSensitive)
{
    if (!in_caseSensitive)
    {
        return std::ranges::equal(in_left, in_right, [](const char in_leftChar, const char in_rightChar)
        {
            return std::tolower(static_cast<int>(in_leftChar)) == std::tolower(static_cast<int>(in_rightChar));
        });
    }

    return in_left == in_right;
}
