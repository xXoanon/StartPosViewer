#pragma once

#include <Geode/Geode.hpp>
#include <Geode/ui/Popup.hpp>
#include <Geode/ui/ScrollLayer.hpp>
#include <Geode/ui/TextInput.hpp>
#include <Geode/modify/EditorUI.hpp>

using namespace geode::prelude;

class StartPosWrapper : public cocos2d::CCObject {
public:
    WeakRef<StartPosObject> m_sp;
    static StartPosWrapper* create(StartPosObject* sp);
};

class StartPosPopup : public geode::Popup {
protected:
    WeakRef<EditorUI> m_editorUI;
    ScrollLayer* m_scrollLayer = nullptr;
    float m_savedY = 0.f;

    static float s_savedScroll;
    static bool s_hasScroll;
    std::vector<WeakRef<StartPosObject>> m_startPositions;

    bool setup(EditorUI* editorUI);

    void onInfo(CCObject*);
    void onToggle(CCObject* s);
    void onGoTo(CCObject* s);
    void onEdit(CCObject* s);
    void onEnableAll(CCObject*);
    void onDisableAll(CCObject*);
    void onRefresh(CCObject*);

    void onToggleMini(CCObject* s);
    void onToggleDual(CCObject* s);
    void onToggleFlipGravity(CCObject* s);

    void onSpeedPopup(CCObject* s);
    void onModePopup(CCObject* s);

    void loadStartPositions();
    void setAll(bool disable);
    void saveScroll();
    void restoreScroll();

    CCNode* createCard(StartPosObject* sp, size_t idx, float w);

public:
    static StartPosPopup* create(EditorUI* e);
    void onClose(CCObject* s) override;
    void refreshList(bool keep = false);
    void doRefresh();
};

class SpeedPopup : public geode::Popup {
protected:
    WeakRef<StartPosObject> m_sp;
    WeakRef<StartPosPopup> m_parent;

    bool init(StartPosObject* sp, StartPosPopup* parent);
    void onSelect(CCObject* sender);

public:
    static SpeedPopup* create(StartPosObject* sp, StartPosPopup* parent);
};

class ModePopup : public geode::Popup {
protected:
    WeakRef<StartPosObject> m_sp;
    WeakRef<StartPosPopup> m_parent;

    bool init(StartPosObject* sp, StartPosPopup* parent);
    void onSelect(CCObject* sender);

public:
    static ModePopup* create(StartPosObject* sp, StartPosPopup* parent);
};

class PopupReopener : public CCNode {
    WeakRef<EditorUI> m_editorUI;
public:
    static PopupReopener* create(EditorUI* e);
    void start();
    void check(float);
    void die();
};
