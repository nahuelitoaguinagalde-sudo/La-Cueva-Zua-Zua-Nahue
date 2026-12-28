#include "mod/MyMod.h"

#include <filesystem>
#include <pl/Mod.hpp>
#include <pl/ModMenu.hpp>

namespace xik {

ThreeXIKMod& ThreeXIKMod::instance() {
    static ThreeXIKMod instance;
    return instance;
}

ThreeXIKMod::ThreeXIKMod() : mSelf(*ll::mod::NativeMod::current()) {}

bool ThreeXIKMod::load() {
    auto& self = getSelf();
    self.getLogger().info("3XIK Client 0.2.0: registering LeviLauncher menu modules");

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

    const std::string owner = self.getId();

    pl::modmenu::ModuleBuilder("3xik.core", "3XIK Client")
        .description("Main 3XIK client controls and status.")
        .modId(owner)
        .defaultEnabled(true)
        .onToggle([this](std::string_view, bool enabled) {
            getSelf().getLogger().info("3XIK Client {}", enabled ? "enabled" : "disabled");
        })
        .config("notifications", "Notifications", pl::modmenu::ConfigType::Toggle, "true")
        .registerModule();

    pl::modmenu::ModuleBuilder("3xik.watermark", "Watermark")
        .description("3XIK HUD branding overlay.")
        .modId(owner)
        .defaultEnabled(false)
        .onToggle([this](std::string_view, bool enabled) {
            getSelf().getLogger().info("Watermark {}", enabled ? "enabled" : "disabled");
        })
        .config("position", "Position", pl::modmenu::ConfigType::Radio, "Top Left")
        .registerModule();

    pl::modmenu::ModuleBuilder("3xik.visuals", "Visual Settings")
        .description("Visual client settings.")
        .modId(owner)
        .defaultEnabled(false)
        .onToggle([this](std::string_view, bool enabled) {
            getSelf().getLogger().info("Visual Settings {}", enabled ? "enabled" : "disabled");
        })
        .config("theme", "Theme", pl::modmenu::ConfigType::Radio, "Blood Red")
        .config("opacity", "Menu Opacity", pl::modmenu::ConfigType::SliderFloat, "0.92", "0.35", "1.0")
        .registerModule();

    pl::modmenu::ButtonBuilder("3xik.menu", "3XIK Menu")
        .moduleId("3xik.core")
        .modId(owner)
        .label("3XIK")
        .behavior(pl::modmenu::ButtonBehavior::Click)
        .defaultVisible(true)
        .stylePreset(pl::modmenu::ButtonStylePreset::Accent)
        .styleColors(0xFF241014, 0xFF9E1428, 0xFFFF334F)
        .textColor(0xFFFFFFFF)
        .activeTextColor(0xFFFFFFFF)
        .sizeScale(1.15f, 1.0f)
        .onEvent([this](std::string_view, pl::modmenu::ButtonEvent event, float) {
            if (event == pl::modmenu::ButtonEvent::Click) {
                getSelf().getLogger().info("3XIK menu button pressed");
            }
        })
        .registerButton();

    self.getLogger().info("3XIK menu modules registered.");
    return true;
}

bool ThreeXIKMod::enable() {
    getSelf().getLogger().info("3XIK Client enabled.");
    return true;
}

bool ThreeXIKMod::disable() {
    getSelf().getLogger().info("3XIK Client disabled.");
    return true;
}

bool ThreeXIKMod::unload() {
    getSelf().getLogger().info("3XIK Client unloading.");
    pl::modmenu::unregisterButton("3xik.menu");
    pl::modmenu::unregisterModule("3xik.visuals");
    pl::modmenu::unregisterModule("3xik.watermark");
    pl::modmenu::unregisterModule("3xik.core");
    mConfigFile.reset();
    return true;
}

} // namespace xik
