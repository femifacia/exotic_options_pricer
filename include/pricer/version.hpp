#pragma once

#include <string_view>

namespace pricer {

    [[nodiscard]] constexpr std::string_view version() noexcept
    {
        return std::string_view("0.1.0");
    }

    [[nodiscard]] constexpr std::string_view project_name() noexcept
    {
        return std::string_view("OptionPricer");
    }

}


