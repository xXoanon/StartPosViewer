#include "Utils.hpp"

const char* getSpeedPortal(Speed speed) {
    switch (speed) {
        case Speed::Slow:    return "boost_01_001.png";
        case Speed::Normal:  return "boost_02_001.png";
        case Speed::Fast:    return "boost_03_001.png";
        case Speed::Faster:  return "boost_04_001.png";
        case Speed::Fastest: return "boost_05_001.png";
        default:             return "boost_02_001.png";
    }
}

const char* getModePortal(int mode) {
    switch (mode) {
        case 0: return "portal_03_front_001.png";
        case 1: return "portal_04_front_001.png";
        case 2: return "portal_07_front_001.png";
        case 3: return "portal_10_front_001.png";
        case 4: return "portal_13_front_001.png";
        case 5: return "portal_14_front_001.png";
        case 6: return "portal_17_front_001.png";
        case 7: return "portal_18_front_001.png";
        default: return "portal_03_front_001.png";
    }
}

std::string getNameKey(StartPosObject* sp) {
    auto p = sp->getPosition();
    int levelID = 0;
    int levelIndex = 0;
    std::string name = "";
    if (auto editor = LevelEditorLayer::get()) {
        if (auto level = editor->m_level) {
            levelID = level->m_levelID;
            levelIndex = level->m_levelIndex;
            name = level->m_levelName;
        }
    }
    if (levelID > 0) {
        return fmt::format("sp_name_{}_{:.0f}_{:.0f}", levelID, p.x, p.y);
    } else {
        return fmt::format("sp_name_local_{}_{}_{:.0f}_{:.0f}", levelIndex, name, p.x, p.y);
    }
}

void setStartPosName(StartPosObject* sp, std::string const& name) {
    Mod::get()->setSavedValue<std::string>(getNameKey(sp), name);
}

std::string getStartPosName(StartPosObject* sp) {
    return Mod::get()->getSavedValue<std::string>(getNameKey(sp), "");
}
