#include <Geode/Geode.hpp>
#include <Geode/modify/GameStatsManager.hpp>
#include <Geode/modify/GameOptionsLayer.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <set>
#include <utility>

using namespace geode::prelude;

namespace {
    // while above zero, every unlock check answers "yes"
    int g_force = 0;
    std::set<std::pair<int, int>> g_seen;

    struct ForceUnlock {
        ForceUnlock() { g_force++; }
        ~ForceUnlock() { g_force--; }
    };
}

class $modify(PMUStats, GameStatsManager) {
    bool isItemUnlocked(UnlockType type, int id) {
        bool result = GameStatsManager::isItemUnlocked(type, id);
        int t = static_cast<int>(type);
        bool forced = g_force > 0;

        // log each check once (only inside a level or while forced)
        if ((forced || PlayLayer::get()) && Mod::get()->getSettingValue<bool>("log-checks")) {
            if (g_seen.insert({t, id}).second) {
                log::info("[PMU] isItemUnlocked type={} id={} result={} forced={}",
                          t, id, result, forced);
            }
        }

        if (forced) return true;
        return result;
    }
};

// the practice settings checkbox
class $modify(PMUOptions, GameOptionsLayer) {
    void setupOptions() {
        ForceUnlock guard;
        GameOptionsLayer::setupOptions();
    }

    void didToggle(int tag) {
        ForceUnlock guard;
        GameOptionsLayer::didToggle(tag);
    }

    void onPracticeMusicSync() {
        ForceUnlock guard;
        GameOptionsLayer::onPracticeMusicSync();
    }
};

// the music itself
class $modify(PMUPlay, PlayLayer) {
    void togglePracticeMode(bool practiceMode) {
        ForceUnlock guard;
        PlayLayer::togglePracticeMode(practiceMode);
    }

    void toggleMusicInPractice() {
        ForceUnlock guard;
        PlayLayer::toggleMusicInPractice();
    }

    void playPracticeMusic() {
        ForceUnlock guard;
        PlayLayer::playPracticeMusic();
    }

    void startMusic() {
        ForceUnlock guard;
        PlayLayer::startMusic();
    }

    void prepareMusic(bool dontWait) {
        ForceUnlock guard;
        PlayLayer::prepareMusic(dontWait);
    }
};
