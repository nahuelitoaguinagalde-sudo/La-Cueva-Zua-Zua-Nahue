#pragma once
#include <string>
#include <string_view>
#include <pl/Config.hpp>

namespace xik {
struct ModConfig {
    int version = 1;
    bool enabled = true;
    bool showWelcomeLog = true;
};
nlohmann::json makeDefaultConfigJson();
nlohmann::json makeConfigSchemaJson();
}
template <> struct pl::config::Schema<xik::ModConfig> {
    static constexpr std::string_view title = "3XIK Client Settings";
    static constexpr std::string_view description = "Initial settings for 3XIK Client.";
    static constexpr FieldSchema field(std::string_view name) {
        if (name == "version") return {.title = "Config version", .readOnly = true};
        if (name == "enabled") return {.title = "Enabled", .description = "Enable the 3XIK module."};
        if (name == "showWelcomeLog") return {.title = "Welcome log", .description = "Write startup information to the mod log."};
        return {};
    }
};
