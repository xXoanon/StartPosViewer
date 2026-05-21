#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>
#include "StartPosPopup.hpp"

using namespace geode::prelude;

class $modify(StartPosEditorUI, EditorUI) {
    struct Fields { 
        CCMenuItemSpriteExtra* m_spBtn = nullptr; 
    };

    bool init(LevelEditorLayer* editorLayer) {
        if (!EditorUI::init(editorLayer)) return false;

        auto innerSpr = CCSprite::create("logo2.png"_spr);
        innerSpr->setScale(22.f / std::max(innerSpr->getContentSize().width, innerSpr->getContentSize().height));
        auto btnNode = CircleButtonSprite::create(innerSpr, CircleBaseColor::Gray, CircleBaseSize::Small);

        auto btn = CCMenuItemSpriteExtra::create(
            btnNode, this, menu_selector(StartPosEditorUI::onStartPosViewer)
        );
        m_fields->m_spBtn = btn;

        if (m_playtestBtn && m_playbackBtn) {
            auto playtestWorld = m_playtestBtn->getParent()->convertToWorldSpace(m_playtestBtn->getPosition());
            auto playbackWorld = m_playbackBtn->getParent()->convertToWorldSpace(m_playbackBtn->getPosition());
            auto midWorld = ccp((playtestWorld.x + playbackWorld.x) / 2.f, (playtestWorld.y + playbackWorld.y) / 2.f);

            // Create a dedicated menu so we don't break geode.node-ids AxisLayouts
            auto newMenu = CCMenu::create();
            newMenu->setID("start-pos-menu"_spr);
            newMenu->setPosition({0, 0});
            this->addChild(newMenu);

            newMenu->addChild(btn);
            btn->setPosition({midWorld.x + 25.f, midWorld.y});
            btn->setScale(0.6f);
            btn->m_baseScale = 0.6f;
            btn->setID("start-pos-viewer-btn"_spr);
        }
        return true;
    }

    void showUI(bool show) {
        EditorUI::showUI(show);
        if (m_fields->m_spBtn) {
            m_fields->m_spBtn->setVisible(show);
        }
    }

    void onStartPosViewer(CCObject*) { 
        StartPosPopup::create(this)->show(); 
    }
};