#pragma once

#include <Geode/Geode.hpp>

using namespace geode::prelude;

const char* getSpeedPortal(Speed speed);
const char* getModePortal(int mode);

void setStartPosName(StartPosObject* sp, std::string const& name);
std::string getStartPosName(StartPosObject* sp);
