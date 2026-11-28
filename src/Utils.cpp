#include "Utils.hpp"
#include <Geode/utils/base64.hpp>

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

void setStartPosName(StartPosObject* sp, std::string const& name) {
    if (sp && sp->m_startSettings) {
        sp->m_startSettings->m_startPosName = name.empty()
            ? ""
            : utils::base64::encode(name);
    }
}

std::string getStartPosName(StartPosObject* sp) {
    if (sp && sp->m_startSettings && !sp->m_startSettings->m_startPosName.empty()) {
        auto const& raw = sp->m_startSettings->m_startPosName;
        return utils::base64::decodeString(raw).unwrapOr(raw);
    }
    return "";
}
