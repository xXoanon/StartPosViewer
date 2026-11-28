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
        auto btnNode = CircleButtonSprite::create(innerSpr, CircleBaseColor::Gray, CircleBaseSize::Small);
        btnNode->setScale(0.6f);

        auto btn = CCMenuItemSpriteExtra::create(
            btnNode, this, menu_selector(StartPosEditorUI::onStartPosViewer)
        );
        btn->setID("start-pos-viewer-btn"_spr);
        m_fields->m_spBtn = btn;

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
            startPosMenu->setPosition(position);
            startPosMenu->updateLayout();
            this->addChild(startPosMenu);
        };

        auto getBtnPos = [&](CCNode* node) {
            auto parent = node->getParent();
            auto world = parent
                ? parent->convertToWorldSpace(node->getPosition())
                : node->getPosition();
            return this->convertToNodeSpace(world);
        };

        if (m_playtestBtn && m_playbackBtn) {
            auto ptPos = getBtnPos(m_playtestBtn);
            auto pbPos = getBtnPos(m_playbackBtn);
            createAndAddMenu({
                (ptPos.x + pbPos.x) / 2.f + 25.f,
                (ptPos.y + pbPos.y) / 2.f
            });
        } else if (m_playtestBtn) {
            createAndAddMenu(getBtnPos(m_playtestBtn) + CCPoint{25.f, 0.f});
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