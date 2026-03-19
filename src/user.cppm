module;
#include <string_view>
#include <regex>
#include <iostream>

export module user;

export class User {
public:
    User() = default;

    [[nodiscard]] static auto validate(const std::string_view name) -> bool
    {
        return std::regex_match(name.data(), std::regex{ "^[a-zA-Z0-9_]{3,16}$" });
    }

    auto setName(const std::string_view name) -> bool
    {
        if (validate(name)) {
            m_name = name.data();
            return true;
        }
        return false;
    }

    [[nodiscard]] auto getName() const -> std::string_view { return m_name; }

    [[nodiscard]] auto isEmpty() const -> bool { return m_name.empty(); }

private:
    std::string m_name{};
};