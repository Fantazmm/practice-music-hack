#include <Geode/Geode.hpp>
#include <Geode/modify/GameStatsManager.hpp>
#include <set>
#include <utility>

using namespace geode::prelude;

namespace {
    // every (type, id) pair is logged only once
    std::set<std::pair<int, int>> g_seen;
}

class $modify(PMUStats, GameStatsManager) {
    bool isItemUnlocked(UnlockType type, int id) {
        bool result = GameStatsManager::isItemUnlocked(type, id);
        int t = static_cast<int>(type);

        // log the checks made while a level is open (pause menu, practice settings)
        if (PlayLayer::get() && Mod::get()->getSettingValue<bool>("log-checks")) {
            if (g_seen.insert({t, id}).second) {
                log::info("[PMU] isItemUnlocked type={} id={} result={}", t, id, result);
            }
        }

        // report the Music Unlocker as bought
        auto wantType = Mod::get()->getSettingValue<int64_t>("unlock-type");
        auto wantId = Mod::get()->getSettingValue<int64_t>("unlock-id");
        if (wantType >= 0 && wantId >= 0 && t == wantType && id == wantId) {
            return true;
        }

        return result;
    }
};
