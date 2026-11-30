#pragma once

#include <string_view>

namespace StringUtils
{
    bool Compare(std::string_view in_left, std::string_view in_right, bool in_caseSensitive = true);
}
