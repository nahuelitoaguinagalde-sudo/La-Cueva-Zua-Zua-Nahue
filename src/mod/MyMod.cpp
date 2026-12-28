#include "mod/MyMod.h"
#include <filesystem>
#include <pl/Mod.hpp>

namespace xik {
ThreeXIKMod& ThreeXIKMod::instance() {
    static ThreeXIKMod instance;
    return instance;
}
ThreeXIKMod::ThreeXIKMod() : mSelf(*ll::mod::NativeMod::current()) {}

bool ThreeXIKMod::load() {
    auto& self = getSelf();
    self.getLogger().info("3XIK Client 0.1.0: loading native module");
    std::error_code ec;
    std::filesystem::create_directories(self.getDataDir(), ec);
    if (ec) {
        self.getLogger().error("Cannot create data directory: {}", ec.message());
        return false;
    }
    std::filesystem::create_directories(self.getConfigDir(), ec);
    if (ec) {
        self.getLogger().error("Cannot create config directory: {}", ec.message());
        return false;
    }
    mConfigFile.emplace();
    if (!mConfigFile->load()) {
        self.getLogger().error("Cannot load 3XIK config");
        return false;
    }
    mConfig = mConfigFile->value();
    self.getLogger().info("3XIK Client loaded. Native framework initialized.");
    return true;
}
bool ThreeXIKMod::enable() {
    getSelf().getLogger().info("3XIK Client enabled; menu/UI layer is not implemented yet.");
    return true;
}
bool ThreeXIKMod::disable() {
    getSelf().getLogger().info("3XIK Client disabled.");
    return true;
}
bool ThreeXIKMod::unload() {
    getSelf().getLogger().info("3XIK Client unloading.");
    mConfigFile.reset();
    return true;
}
}
