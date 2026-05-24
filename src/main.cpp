#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>
#include "StartPosPopup.hpp"

using namespace geode::prelude;

class $modify(StartPosEditorUI, EditorUI) {
    static void onModify(auto& self) {
        if (!self.setHookPriorityAfterPost("EditorUI::init", "geode.node-ids")) {
            log::warn("Failed to set hook priority after geode.node-ids");
        }
    }

    struct Fields { 
        CCMenuItemSpriteExtra* m_spBtn = nullptr; 
    };

    bool init(LevelEditorLayer* editorLayer) {
        if (!EditorUI::init(editorLayer)) return false;

        auto innerSpr = CCSprite::create("logo2.png"_spr);
        auto btnNode = CircleButtonSprite::create(innerSpr, CircleBaseColor::Gray, CircleBaseSize::Small);
        btnNode->setScale(0.6f);

        auto btn = CCMenuItemSpriteExtra::create(
            btnNode, this, menu_selector(StartPosEditorUI::onStartPosViewer)
        );
        btn->setID("start-pos-viewer-btn"_spr);
        m_fields->m_spBtn = btn;

        auto playtestMenu = this->getChildByID("playtest-menu");
        auto playbackMenu = this->getChildByID("playback-menu");

        auto createAndAddMenu = [&](CCPoint position) {
            auto startPosMenu = CCMenu::create();
            startPosMenu->setID("start-pos-viewer-menu"_spr);
            startPosMenu->ignoreAnchorPointForPosition(false);
            startPosMenu->setAnchorPoint({0.5f, 0.5f});
            startPosMenu->setContentSize({26.f, 26.f});
            startPosMenu->setLayout(
                RowLayout::create()
                    ->setAxisAlignment(AxisAlignment::Center)
                    ->setGap(0.f)
            );
            startPosMenu->addChild(btn);
            startPosMenu->setPosition(position + CCPoint{-10.f, 0.f});
            startPosMenu->updateLayout();
            this->addChild(startPosMenu);
        };

        if (playtestMenu && playbackMenu) {
            auto mid = CCPoint{
                (playtestMenu->getPositionX() + playbackMenu->getPositionX()) / 2.f,
                (playtestMenu->getPositionY() + playbackMenu->getPositionY()) / 2.f
            };
            createAndAddMenu(mid);
        } else if (m_playtestBtn) {
            auto parent = m_playtestBtn->getParent();
            auto worldPos = parent
                ? parent->convertToWorldSpace(m_playtestBtn->getPosition())
                : m_playtestBtn->getPosition();
            createAndAddMenu(this->convertToNodeSpace(worldPos));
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