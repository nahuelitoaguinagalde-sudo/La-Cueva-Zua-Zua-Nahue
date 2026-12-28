#include "mod/Config.h"
namespace xik {
nlohmann::json makeDefaultConfigJson() { return pl::config::defaultJson(ModConfig{}); }
nlohmann::json makeConfigSchemaJson() { return pl::config::schema(ModConfig{}); }
}
