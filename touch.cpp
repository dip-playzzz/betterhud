#include <pl/Mod.hpp>
#include <pl/ModMenu.hpp>
#include <array>
#include <charconv>
#include <filesystem>
#include <fstream>
#include <map>
#include <mutex>
#include <string>

namespace {
using namespace pl::modmenu;
constexpr auto module = "betterhud.controls";
constexpr int slots = 4;
std::string id(int i) { return "betterhud.slot" + std::to_string(i); }
std::string field(int i, const char* name) { return std::to_string(i) + "_" + name; }
std::string label(int key, int slot) {
    switch (key) {
        case 62: return "JUMP"; case 45: return "DROP"; case 33: return "INV";
        case 48: return "CHAT"; case 59: return "SNEAK"; case 113: return "SPRINT";
        default: return "KEY " + std::to_string(key) + " / " + std::to_string(slot);
    }
}
class TouchControls {
    ll::mod::NativeMod& self = *ll::mod::NativeMod::current();
    std::map<std::string, std::array<int,3>> settings;
    std::mutex lock;
    std::array<bool, slots> installed{};
    bool active = false;
    void define(std::string key, int value, int min, int max) {
        settings.emplace(std::move(key), std::array{value,min,max});
    }
    int get(const std::string& key) const { return settings.at(key)[0]; }
    void assign(const std::string& key, std::string_view value) {
        const auto it = settings.find(key);
        if (it == settings.end() || value.empty()) return;
        int n{};
        if (value == "true") n = 1;
        else if (value == "false") n = 0;
        else {
            const auto end = value.data() + value.size();
            const auto r = std::from_chars(value.data(), end, n);
            if (r.ec != std::errc{} || r.ptr != end) return;
        }
        if (n >= it->second[1] && n <= it->second[2]) it->second[0] = n;
    }
    auto path() const { return self.getConfigDir() / "touch-controls.txt"; }
    void save() {
        auto tmp = path(); tmp += ".tmp";
        std::ofstream out(tmp);
        for (const auto& [key, values] : settings) out << key << ' ' << values[0] << '\n';
        out.close();
        std::error_code ec;
        if (out) std::filesystem::rename(tmp, path(), ec);
        if (!out || ec) self.getLogger().info("Could not save betterhud settings");
    }
    unsigned color(const std::string& prefix) const {
        return 0xFF000000u | (unsigned(get(prefix+"_r")) << 16) |
               (unsigned(get(prefix+"_g")) << 8) | unsigned(get(prefix+"_b"));
    }
public:
    static TouchControls& instance() { static TouchControls mod; return mod; }
    ll::mod::NativeMod& getSelf() const { return self; }
    bool load() {
        std::error_code ec;
        std::filesystem::create_directories(self.getConfigDir(), ec);
        if (ec) return false;
        define("accent_r", 157, 0, 255); define("accent_g", 125, 0, 255); define("accent_b", 255, 0, 255);
        define("border_r", 84, 0, 255); define("border_g", 73, 0, 255); define("border_b", 113, 0, 255);
        constexpr int keys[]{62,45,33,48};
        for (int i = 1; i <= slots; ++i) {
            define(field(i,"enabled"), i == 1, 0, 1);
            define(field(i,"key"), keys[i-1], 1, 288);
            define(field(i,"mode"), i == 1, 0, 2);
            define(field(i,"size"), 100, 75, 175);
        }
        std::ifstream in(path());
        for (std::string key, value; in >> key >> value;) assign(key, value);
        return true;
    }
    bool enable() {
        // Snapshot values before registration: launcher may call back while publishing UI.
        ModuleBuilder menu(module, "betterhud");
        menu.modId(self.getId()).defaultEnabled(true)
            .description("Edit four button slots. Relaunch to apply. Key codes: Jump 62, Drop 45, Inventory 33, Chat 48.")
            .onConfigChanged([this](std::string_view, std::string_view key, std::string_view value) {
                std::scoped_lock guard(lock);
                assign(std::string(key), value);
                save();
            });
        std::array<ButtonInfo, slots> buttons;
        {
            std::scoped_lock guard(lock);
            auto slider = [&](const std::string& key, const std::string& title) {
                const auto v = settings.at(key);
                menu.config(key,title,ConfigType::SliderInt,std::to_string(v[0]),std::to_string(v[1]),std::to_string(v[2]));
            };
            for (int i = 1; i <= slots; ++i) {
                auto key = field(i,"enabled");
                auto title = "Slot " + std::to_string(i);
                menu.config(key,title + " enabled",ConfigType::Toggle,get(key) ? "true" : "false");
                slider(field(i,"key"),title + " Android key code");
                slider(field(i,"mode"),title + " mode (0 Tap, 1 Hold, 2 Toggle)");
                slider(field(i,"size"),title + " size (%)");
                if (!get(key)) continue;
                auto& b = buttons[i-1];
                b.buttonId = id(i); b.moduleId = module; b.modId = self.getId();
                b.androidKeyCode = get(field(i,"key"));
                b.label = label(b.androidKeyCode, i); b.displayName = title + " · " + b.label;
                constexpr ButtonBehavior modes[]{ButtonBehavior::Click,ButtonBehavior::Hold,ButtonBehavior::Toggle};
                b.behavior = modes[get(field(i,"mode"))]; b.defaultVisible = true;
                b.normalBgColor = 0xFF151519; b.activeBgColor = color("accent");
                b.borderColor = color("border"); b.textColor = 0xFFF5F2FA; b.activeTextColor = 0xFF08080A;
                b.widthScale = b.heightScale = get(field(i,"size")) / 100.f;
            }
            for (const std::string component : {"r", "g", "b"}) {
                slider("accent_" + component,"Accent " + component);
                slider("border_" + component,"Border " + component);
            }
        }
        if (!menu.registerModule()) return false;
        active = true;
        for (unsigned i = 0; i < buttons.size(); ++i) {
            if (buttons[i].buttonId.empty()) continue;
            if (!(installed[i] = registerButton(buttons[i]))) { disable(); return false; }
        }
        return true;
    }
    bool disable() {
        for (unsigned i = 0; i < installed.size(); ++i) {
            if (installed[i]) unregisterButton(id(i+1));
            installed[i] = false;
        }
        if (active) unregisterModule(module);
        active = false;
        return true;
    }
};
}
PL_REGISTER_MOD(TouchControls, TouchControls::instance())
