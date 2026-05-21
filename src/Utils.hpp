#pragma once

#include <Geode/Geode.hpp>

using namespace geode::prelude;

const char* getSpeedPortal(Speed speed);
const char* getModePortal(int mode);

std::string getNameKey(StartPosObject* sp);
void setStartPosName(StartPosObject* sp, std::string const& name);
std::string getStartPosName(StartPosObject* sp);
