#include "StartPosPopup.hpp"
#include "Utils.hpp"

float StartPosPopup::s_savedScroll = 0.f;
bool StartPosPopup::s_hasScroll = false;


PopupReopener* PopupReopener::create(EditorUI* e) {
    auto r = new PopupReopener();
    r->m_editorUI = e;
    r->autorelease();
    return r;
}

void PopupReopener::start() {
    this->retain();
    CCDirector::sharedDirector()->getScheduler()->scheduleSelector(
        schedule_selector(PopupReopener::check), this, 0.1f, false
    );
}

void PopupReopener::check(float) {
    if (!m_editorUI || !m_editorUI->m_editorLayer || !m_editorUI->m_editorLayer->m_editorUI) {
        this->die();
        return;
    }
    
    bool isSettingsOpen = false;
    if (auto scene = CCDirector::sharedDirector()->getRunningScene()) {
        for (auto node : CCArrayExt<CCNode*>(scene->getChildren())) {
            if (dynamic_cast<FLAlertLayer*>(node) && node->getZOrder() >= 100) {
                isSettingsOpen = true;
                break;
            }
        }
    }

    if (!isSettingsOpen) {
        StartPosPopup::create(m_editorUI)->show();
        this->die();
    }
}

void PopupReopener::die() {
    CCDirector::sharedDirector()->getScheduler()->unscheduleSelector(
        schedule_selector(PopupReopener::check), this
    );
    this->autorelease();
}


SpeedPopup* SpeedPopup::create(StartPosObject* sp, StartPosPopup* parent) {
    auto r = new SpeedPopup();
    if (r->init(sp, parent)) {
        r->autorelease();
        return r;
    }
    delete r;
    return nullptr;
}

bool SpeedPopup::init(StartPosObject* sp, StartPosPopup* parent) {
    if (!Popup::init(340.f, 120.f)) return false;
    
    m_sp = sp;
    m_parent = parent;
    this->setTitle("Select Speed");

    auto menu = CCMenu::create();
    menu->setContentSize(m_mainLayer->getContentSize());
    menu->setPosition({0, 0});
    m_mainLayer->addChild(menu);

    float spacing = 60.f;
    float startX = m_mainLayer->getContentSize().width / 2.f - (spacing * 2);
    
    for (int i = 0; i < 5; i++) {
        int realID = (i == 0) ? 1 : (i == 1) ? 0 : i;

        auto spr = CCSprite::createWithSpriteFrameName(getSpeedPortal(static_cast<Speed>(realID)));
        auto btn = CCMenuItemSpriteExtra::create(spr, this, menu_selector(SpeedPopup::onSelect));
        btn->setTag(realID);
        btn->setPosition({startX + i * spacing, m_mainLayer->getContentSize().height / 2.f - 10.f});
        btn->setID(fmt::format("speed-btn-{}"_spr, realID).c_str());
        menu->addChild(btn);
    }
    return true;
}

void SpeedPopup::onSelect(CCObject* sender) {
    if (m_sp && m_sp->m_startSettings) {
        m_sp->m_startSettings->m_startSpeed = static_cast<Speed>(sender->getTag());
        m_parent->refreshList(true);
    }
    this->onClose(nullptr);
}


ModePopup* ModePopup::create(StartPosObject* sp, StartPosPopup* parent) {
    auto r = new ModePopup();
    if (r->init(sp, parent)) {
        r->autorelease();
        return r;
    }
    delete r;
    return nullptr;
}

bool ModePopup::init(StartPosObject* sp, StartPosPopup* parent) {
    if (!Popup::init(380.f, 130.f)) return false;

    m_sp = sp;
    m_parent = parent;
    this->setTitle("Select Gamemode");

    auto menu = CCMenu::create();
    menu->setContentSize(m_mainLayer->getContentSize());
    menu->setPosition({0, 0});
    m_mainLayer->addChild(menu);

    float spacing = 42.f;
    float startX = m_mainLayer->getContentSize().width / 2.f - (spacing * 3.5f);
    
    for (int i = 0; i < 8; i++) {
        auto spr = CCSprite::createWithSpriteFrameName(getModePortal(i));
        spr->setScale(0.8f);
        auto btn = CCMenuItemSpriteExtra::create(spr, this, menu_selector(ModePopup::onSelect));
        btn->setTag(i);
        btn->setPosition({startX + i * spacing, m_mainLayer->getContentSize().height / 2.f - 10.f});
        btn->setID(fmt::format("mode-btn-{}"_spr, i).c_str());
        menu->addChild(btn);
    }
    return true;
}

void ModePopup::onSelect(CCObject* sender) {
    if (m_sp && m_sp->m_startSettings) {
        m_sp->m_startSettings->m_startMode = sender->getTag();
        m_parent->refreshList(true);
    }
    this->onClose(nullptr);
}


StartPosPopup* StartPosPopup::create(EditorUI* e) {
    auto r = new StartPosPopup();
    if (r->init(410.f, 290.f)) {
        r->setup(e);
        r->autorelease();
        return r;
    }
    delete r;
    return nullptr;
}

bool StartPosPopup::setup(EditorUI* editorUI) {
    m_editorUI = editorUI;
    this->setTitle("Start Positions");

    float sw = 360.f;
    float sh = 195.f;
    auto bg = m_bgSprite->getContentSize();

    m_scrollLayer = ScrollLayer::create({sw, sh});
    m_scrollLayer->m_cutContent = true;
    m_scrollLayer->setPosition({(bg.width - sw) / 2.f, 42.f});
    m_scrollLayer->setID("start-pos-scroll"_spr);
    m_bgSprite->addChild(m_scrollLayer);

    auto infoMenu = CCMenu::create();
    infoMenu->setPosition({bg.width - 20.f, bg.height - 20.f});
    infoMenu->setID("info-menu"_spr);
    m_bgSprite->addChild(infoMenu);

    auto infoSpr = CCSprite::createWithSpriteFrameName("GJ_infoIcon_001.png");
    infoSpr->setScale(0.8f);
    auto infoBtn = CCMenuItemSpriteExtra::create(infoSpr, this, menu_selector(StartPosPopup::onInfo));
    infoMenu->addChild(infoBtn);

    refreshList();
    if (s_hasScroll) m_scrollLayer->m_contentLayer->setPositionY(s_savedScroll);

    auto bar = CCMenu::create();
    bar->setContentSize({sw, 22.f});
    bar->ignoreAnchorPointForPosition(false);
    bar->setAnchorPoint({0.5f, 0.5f});
    bar->setPosition({bg.width / 2.f, 28.f});
    bar->setID("bottom-bar"_spr);
    m_bgSprite->addChild(bar);

    auto mkBtn = [&](const char* t, const char* s, SEL_MenuHandler cb) {
        auto sp = ButtonSprite::create(t, "bigFont.fnt", s, 0.6f);
        sp->setScale(0.4f);
        return CCMenuItemSpriteExtra::create(sp, this, cb);
    };
    bar->addChild(mkBtn("Enable All",  "GJ_button_01.png", menu_selector(StartPosPopup::onEnableAll)));
    bar->addChild(mkBtn("Disable All", "GJ_button_06.png", menu_selector(StartPosPopup::onDisableAll)));
    bar->setLayout(RowLayout::create()->setGap(8.f)->setAxisAlignment(AxisAlignment::Center));
    bar->updateLayout();

    auto refreshMenu = CCMenu::create();
    refreshMenu->setContentSize({30.f, 30.f});
    refreshMenu->ignoreAnchorPointForPosition(false);
    refreshMenu->setAnchorPoint({1.f, 0.f});
    refreshMenu->setPosition({bg.width - 8.f, 8.f});
    refreshMenu->setID("refresh-menu"_spr);
    m_bgSprite->addChild(refreshMenu);

    auto refreshSpr = CCSprite::createWithSpriteFrameName("GJ_updateBtn_001.png");
    refreshSpr->setScale(0.5f);
    auto rb = CCMenuItemSpriteExtra::create(refreshSpr, this, menu_selector(StartPosPopup::onRefresh));
    rb->setPosition({15.f, 15.f});
    refreshMenu->addChild(rb);

    return true;
}

void StartPosPopup::onClose(CCObject* s) {
    s_savedScroll = m_scrollLayer->m_contentLayer->getPositionY();
    s_hasScroll = true;
    Popup::onClose(s);
}

void StartPosPopup::onInfo(CCObject*) {
    geode::createQuickPopup(
        "Start Position Viewer",
        "You can <cy>view</c> and <cl>manage</c> all of the start positions placed in the level in one place.\n\n<cp>Saved you some time? Support me!</c>",
        "Cancel", "Open",
        [](auto, bool btn2) {
            if (btn2) {
                geode::utils::web::openLinkInBrowser("https://www.patreon.com/cw/d050/membership");
            }
        },
        false
    )->show();
}

CCNode* StartPosPopup::createCard(StartPosObject* sp, size_t idx, float w) {
    float h = 65.f;
    auto card = CCNode::create();
    card->setContentSize({w, h});
    card->setAnchorPoint({0.f, 0.5f});
    card->setID(fmt::format("start-pos-card-{}"_spr, idx).c_str());

    auto settings = sp->m_startSettings;
    bool off = settings ? settings->m_disableStartPos : false;

    auto panel = CCScale9Sprite::create("square02_small.png");
    panel->setContentSize({w - 8.f, h - 4.f});
    panel->setAnchorPoint({0.5f, 0.5f});
    panel->setPosition({w / 2.f, h / 2.f});
    panel->setColor({0, 0, 0});
    panel->setOpacity(120);
    card->addChild(panel, -1);

    if (off) {
        auto redOv = CCLayerColor::create(ccc4(180, 20, 20, 80), w - 8.f, h - 4.f);
        redOv->setAnchorPoint({0.5f, 0.5f});
        redOv->ignoreAnchorPointForPosition(false);
        redOv->setPosition({w / 2.f, h / 2.f});
        card->addChild(redOv, 0);
    }

    GLubyte alpha = off ? 80 : 255;

    auto menu = CCMenu::create();
    menu->setContentSize(card->getContentSize());
    menu->setPosition({0.f, 0.f});
    menu->setAnchorPoint({0.f, 0.f});
    menu->ignoreAnchorPointForPosition(false);
    menu->setID(fmt::format("card-menu-{}"_spr, idx).c_str());
    card->addChild(menu);

    auto placeholder = fmt::format("Start Pos {}", idx + 1);
    auto nameInput = TextInput::create(w * 0.45f, placeholder.c_str(), "bigFont.fnt");
    nameInput->setScale(0.48f);
    nameInput->setAnchorPoint({0.5f, 0.5f});
    nameInput->setPosition({w / 2.f, h - 14.f});
    nameInput->setMaxCharCount(24);
    nameInput->setID(fmt::format("name-input-{}"_spr, idx).c_str());

    nameInput->hideBG();

    auto savedName = getStartPosName(sp);
    if (!savedName.empty()) {
        nameInput->setString(savedName);
    }

    nameInput->setCallback([sp](const std::string& text) {
        setStartPosName(sp, text);
    });

    card->addChild(nameInput);

    if (settings) {
        float topY = 46.f;
        float botY = 18.f;

        auto portalsBg = CCScale9Sprite::create("square02_small.png");
        portalsBg->setContentSize({90.f, 50.f});
        portalsBg->setPosition({60.f, h / 2.f});
        portalsBg->setColor({0, 0, 0});
        portalsBg->setOpacity(120);
        card->addChild(portalsBg, -1);

        auto spSpr = CCSprite::createWithSpriteFrameName(getSpeedPortal(settings->m_startSpeed));
        spSpr->setScale(0.28f);
        spSpr->setOpacity(alpha);
        auto spBtn = CCMenuItemSpriteExtra::create(spSpr, this, menu_selector(StartPosPopup::onSpeedPopup));
        spBtn->setUserObject(sp);
        spBtn->setPosition({45.f, topY});
        spBtn->m_scaleMultiplier = 1.15f;
        spBtn->setID("speed-btn"_spr);
        menu->addChild(spBtn);

        auto gmSpr = CCSprite::createWithSpriteFrameName(getModePortal(settings->m_startMode));
        gmSpr->setScale(0.28f);
        gmSpr->setOpacity(alpha);
        auto gmBtn = CCMenuItemSpriteExtra::create(gmSpr, this, menu_selector(StartPosPopup::onModePopup));
        gmBtn->setUserObject(sp);
        gmBtn->setPosition({75.f, topY});
        gmBtn->m_scaleMultiplier = 1.15f;
        gmBtn->setID("mode-btn"_spr);
        menu->addChild(gmBtn);

        float subScale = 0.18f;

        auto miniSpr = CCSprite::createWithSpriteFrameName(
            settings->m_startMini ? "portal_09_front_001.png" : "portal_08_front_001.png");
        miniSpr->setScale(subScale);
        miniSpr->setOpacity(alpha);
        auto btnMini = CCMenuItemSpriteExtra::create(miniSpr, this, menu_selector(StartPosPopup::onToggleMini));
        btnMini->setUserObject(sp);
        btnMini->setPosition({30.f, botY}); 
        btnMini->m_scaleMultiplier = 1.15f;
        btnMini->setID("mini-btn"_spr);
        menu->addChild(btnMini);

        auto dualSpr = CCSprite::createWithSpriteFrameName(
            settings->m_startDual ? "portal_11_front_001.png" : "portal_12_front_001.png");
        dualSpr->setScale(subScale);
        dualSpr->setOpacity(alpha);
        auto btnDual = CCMenuItemSpriteExtra::create(dualSpr, this, menu_selector(StartPosPopup::onToggleDual));
        btnDual->setUserObject(sp);
        btnDual->setPosition({60.f, botY}); 
        btnDual->m_scaleMultiplier = 1.15f;
        btnDual->setID("dual-btn"_spr);
        menu->addChild(btnDual);

        auto flipSpr = CCSprite::createWithSpriteFrameName(
            settings->m_isFlipped ? "portal_02_front_001.png" : "portal_01_front_001.png");
        flipSpr->setScale(subScale);
        flipSpr->setOpacity(alpha);
        auto btnFlip = CCMenuItemSpriteExtra::create(flipSpr, this, menu_selector(StartPosPopup::onToggleFlipGravity));
        btnFlip->setUserObject(sp);
        btnFlip->setPosition({90.f, botY}); 
        btnFlip->m_scaleMultiplier = 1.15f;
        btnFlip->setID("flip-gravity-btn"_spr);
        menu->addChild(btnFlip);
    }

    auto pos = sp->getPosition();
    auto posLbl = CCLabelBMFont::create(
        fmt::format("X:{:.0f} Y:{:.0f}", pos.x, pos.y).c_str(), "chatFont.fnt");
    posLbl->setScale(0.3f);
    posLbl->setAnchorPoint({0.5f, 0.5f});
    posLbl->setPosition({w / 2.f, h - 23.f});
    posLbl->setColor({120, 120, 120});
    card->addChild(posLbl);

    float listBtnY = h / 2.f;

    auto goSpr = ButtonSprite::create("Go To", "bigFont.fnt", "GJ_button_04.png", 0.6f);
    goSpr->setScale(0.35f);
    auto goBtn = CCMenuItemSpriteExtra::create(goSpr, this, menu_selector(StartPosPopup::onGoTo));
    goBtn->setUserObject(sp);
    goBtn->setPosition({w - 85.f, listBtnY + 14.f});
    menu->addChild(goBtn);

    auto editSpr = ButtonSprite::create("Edit", "bigFont.fnt", "GJ_button_02.png", 0.6f);
    editSpr->setScale(0.35f);
    auto editBtn = CCMenuItemSpriteExtra::create(editSpr, this, menu_selector(StartPosPopup::onEdit));
    editBtn->setUserObject(sp);
    editBtn->setPosition({w - 85.f, listBtnY - 12.f});
    menu->addChild(editBtn);

    auto tLbl = CCLabelBMFont::create(off ? "Off" : "On", "bigFont.fnt");
    tLbl->setScale(0.55f);
    auto tSpr = geode::CircleButtonSprite::create(tLbl,
        off ? geode::CircleBaseColor::Gray : geode::CircleBaseColor::Green,
        geode::CircleBaseSize::Medium);
    tSpr->setScale(0.7f);
    auto tBtn = CCMenuItemSpriteExtra::create(tSpr, this, menu_selector(StartPosPopup::onToggle));
    tBtn->setUserObject(sp);
    tBtn->setPosition({w - 32.f, listBtnY});
    menu->addChild(tBtn);

    return card;
}

void StartPosPopup::saveScroll() {
    m_savedY = m_scrollLayer->m_contentLayer->getPositionY();
}

void StartPosPopup::restoreScroll() {
    m_scrollLayer->m_contentLayer->setPositionY(m_savedY);
}

void StartPosPopup::refreshList(bool keep) {
    if (keep) saveScroll();
    auto content = m_scrollLayer->m_contentLayer;
    content->removeAllChildren();

    auto objects = m_editorUI->m_editorLayer->m_objects;
    std::vector<StartPosObject*> sps;
    if (objects) {
        for (int i = 0; i < objects->count(); i++) {
            auto o = static_cast<GameObject*>(objects->objectAtIndex(i));
            if (o && o->m_objectID == 31) sps.push_back(static_cast<StartPosObject*>(o));
        }
    }

    float cardH = 65.f;
    float gap = 5.f;
    float sw = 360.f;
    float sh = 195.f;

    if (sps.empty()) {
        auto lbl = CCLabelBMFont::create("No start positions found", "bigFont.fnt");
        lbl->setScale(0.35f);
        lbl->setColor({150,150,150});
        lbl->setPosition({sw/2.f, sh/2.f});
        content->setContentSize({sw, sh});
        content->addChild(lbl);
        this->setTitle("Start Positions (0)");
        return;
    }

    std::sort(sps.begin(), sps.end(), [](auto a, auto b) {
        return a->getPositionX() < b->getPositionX();
    });

    float total = std::max((float)(sps.size() * (cardH + gap) + gap), sh);
    content->setContentSize({sw, total});

    for (size_t i = 0; i < sps.size(); i++) {
        auto card = createCard(sps[i], i, sw);
        card->setPosition({0.f, total - (i + 0.5f) * (cardH + gap)});
        content->addChild(card);
    }

    if (keep) restoreScroll();
    else m_scrollLayer->scrollToTop();
    
    this->setTitle(fmt::format("Start Positions ({})", sps.size()));
}

void StartPosPopup::onToggle(CCObject* s) {
    auto sp = static_cast<StartPosObject*>(static_cast<CCNode*>(s)->getUserObject());
    if (sp && sp->m_startSettings) {
        sp->m_startSettings->m_disableStartPos = !sp->m_startSettings->m_disableStartPos;
        refreshList(true);
    }
}

void StartPosPopup::onGoTo(CCObject* s) {
    auto sp = static_cast<StartPosObject*>(static_cast<CCNode*>(s)->getUserObject());
    if (!sp || !m_editorUI) return;
    this->onClose(nullptr);
    m_editorUI->selectObject(sp, true);
    auto ws = CCDirector::sharedDirector()->getWinSize();
    auto ol = m_editorUI->m_editorLayer->m_objectLayer;
    float sc = ol->getScale();
    auto lp = ol->getPosition();
    m_editorUI->moveGamelayer({
        -sp->getPositionX()*sc + ws.width/2.f - lp.x,
        -sp->getPositionY()*sc + ws.height/2.f - lp.y
    });
}

void StartPosPopup::onEdit(CCObject* s) {
    auto sp = static_cast<StartPosObject*>(static_cast<CCNode*>(s)->getUserObject());
    if (!sp || !m_editorUI) return;
    auto editor = m_editorUI;
    this->onClose(nullptr);
    editor->selectObject(sp, true);
    editor->editObject(sp);
    PopupReopener::create(editor)->start();
}

void StartPosPopup::onEnableAll(CCObject*) { setAll(false); }
void StartPosPopup::onDisableAll(CCObject*) { setAll(true); }

void StartPosPopup::setAll(bool disable) {
    auto objects = m_editorUI->m_editorLayer->m_objects;
    if (!objects) return;
    for (int i = 0; i < objects->count(); i++) {
        auto o = static_cast<GameObject*>(objects->objectAtIndex(i));
        if (o && o->m_objectID == 31) {
            auto sp = static_cast<StartPosObject*>(o);
            if (sp->m_startSettings) sp->m_startSettings->m_disableStartPos = disable;
        }
    }
    refreshList(true);
}

void StartPosPopup::onRefresh(CCObject*) { refreshList(true); }

void StartPosPopup::onToggleMini(CCObject* s) {
    auto sp = static_cast<StartPosObject*>(static_cast<CCNode*>(s)->getUserObject());
    if (sp && sp->m_startSettings) {
        sp->m_startSettings->m_startMini = !sp->m_startSettings->m_startMini;
        refreshList(true);
    }
}

void StartPosPopup::onToggleDual(CCObject* s) {
    auto sp = static_cast<StartPosObject*>(static_cast<CCNode*>(s)->getUserObject());
    if (sp && sp->m_startSettings) {
        sp->m_startSettings->m_startDual = !sp->m_startSettings->m_startDual;
        refreshList(true);
    }
}

void StartPosPopup::onToggleFlipGravity(CCObject* s) {
    auto sp = static_cast<StartPosObject*>(static_cast<CCNode*>(s)->getUserObject());
    if (sp && sp->m_startSettings) {
        sp->m_startSettings->m_isFlipped = !sp->m_startSettings->m_isFlipped;
        refreshList(true);
    }
}

void StartPosPopup::onSpeedPopup(CCObject* s) {
    auto sp = static_cast<StartPosObject*>(static_cast<CCNode*>(s)->getUserObject());
    if (!sp) return;
    SpeedPopup::create(sp, this)->show();
}

void StartPosPopup::onModePopup(CCObject* s) {
    auto sp = static_cast<StartPosObject*>(static_cast<CCNode*>(s)->getUserObject());
    if (!sp) return;
    ModePopup::create(sp, this)->show();
}

void StartPosPopup::doRefresh() {
    refreshList(true);
}
