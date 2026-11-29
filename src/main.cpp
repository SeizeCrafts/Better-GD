#include <Geode/Geode.hpp>
#include <Geode/ui/GeodeUI.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <Geode/modify/PauseLayer.hpp>
#include <Geode/modify/LevelInfoLayer.hpp>
#include <Geode/modify/GameManager.hpp>
#include <Geode/modify/GameStatsManager.hpp>
#include <Geode/modify/EditLevelLayer.hpp>

using namespace geode::prelude;

class $modify(OmniPlayLayer, PlayLayer) {
    struct Fields {
        CCLabelBMFont* coinLabel = nullptr;
    };

    bool init(GJGameLevel* level, bool useReplay, bool dontCreateObjects) {
        if (!PlayLayer::init(level, useReplay, dontCreateObjects)) {
            return false;
        }

        auto winSize = CCDirector::get()->getWinSize();

        m_fields->coinLabel = CCLabelBMFont::create("", "bigFont.fnt");
        m_fields->coinLabel->setScale(0.35f);
        m_fields->coinLabel->setOpacity(195);
        m_fields->coinLabel->setAnchorPoint({ 1.f, 1.f });
        m_fields->coinLabel->setPosition({ winSize.width - 12.f, winSize.height - 10.f });

        this->addChild(m_fields->coinLabel, 100);
        this->updateCoinHUD();

        return true;
    }

    void updateCoinHUD() {
        if (!m_fields->coinLabel || !m_level) return;

        if (!Mod::get()->getSettingValue<bool>("coin-display")) {
            m_fields->coinLabel->setVisible(false);
            return;
        }
        m_fields->coinLabel->setVisible(true);

        int totalCoins = m_level->m_coins;
        int collected = 0;

        for (int i = 1; i <= totalCoins; i++) {
            if (GameStatsManager::get()->hasSecretCoin(
                fmt::format("{}_{}", m_level->m_levelID.value(), i).c_str()
            )) {
                collected++;
            }
        }

        std::string status = Mod::get()->getSettingValue<bool>("noclip") ? " [NC]" : "";
        m_fields->coinLabel->setString(
            fmt::format("Coins: {}/{} | Att: {}{}", collected, totalCoins, m_attempts, status).c_str()
        );
    }

    void resetLevel() {
        PlayLayer::resetLevel();
        this->updateCoinHUD();
    }

    void destroyPlayer(PlayerObject* player, GameObject* object) {
        if (Mod::get()->getSettingValue<bool>("noclip") && object != m_anticheatSpike) {
            return;
        }
        PlayLayer::destroyPlayer(player, object);
    }

    void levelComplete() {
        if (Mod::get()->getSettingValue<bool>("safe-mode") &&
            (Mod::get()->getSettingValue<bool>("noclip") ||
             Mod::get()->getSettingValue<double>("speedhack") != 1.0)) {
            this->resetLevel();
            return;
        }
        PlayLayer::levelComplete();
    }

    void update(float dt) {
        float speed = static_cast<float>(Mod::get()->getSettingValue<double>("speedhack"));
        if (speed <= 0.05f) speed = 1.0f;
        CCDirector::get()->getScheduler()->setTimeScale(speed);
        PlayLayer::update(dt);
    }

    void onQuit() {
        CCDirector::get()->getScheduler()->setTimeScale(1.0f);
        PlayLayer::onQuit();
    }
};

class $modify(OmniGameStats, GameStatsManager) {
    bool isItemUnlocked(UnlockType type, int key) {
        if (type == UnlockType::GJItem && key == 17 &&
            Mod::get()->getSettingValue<bool>("practice-music")) {
            return true;
        }
        return GameStatsManager::isItemUnlocked(type, key);
    }
};

class $modify(OmniGameManager, GameManager) {
    bool isIconUnlocked(int id, IconType type) {
        if (Mod::get()->getSettingValue<bool>("icon-hack")) {
            return true;
        }
        return GameManager::isIconUnlocked(id, type);
    }

    bool isColorUnlocked(int id, UnlockType type) {
        if (Mod::get()->getSettingValue<bool>("icon-hack")) {
            return true;
        }
        return GameManager::isColorUnlocked(id, type);
    }
};

class $modify(OmniLevelInfo, LevelInfoLayer) {
    bool init(GJGameLevel* level, bool challenge) {
        if (!LevelInfoLayer::init(level, challenge)) return false;

        if (Mod::get()->getSettingValue<bool>("copy-hack")) {
            level->m_password = 1;
        }
        return true;
    }
};

class $modify(OmniEditLevel, EditLevelLayer) {
    bool init(GJGameLevel* level) {
        if (!EditLevelLayer::init(level)) return false;

        if (Mod::get()->getSettingValue<bool>("editor-bypasses")) {
            level->m_isVerifiedRaw = true;
        }
        return true;
    }
};

class $modify(OmniPauseLayer, PauseLayer) {
    void customSetup() {
        PauseLayer::customSetup();

        auto winSize = CCDirector::get()->getWinSize();
        auto menu = CCMenu::create();
        menu->setPosition({ 0.f, 0.f });

        auto spr = ButtonSprite::create("OMNI", "goldFont.fnt", "GJ_button_01.png", 0.6f);
        spr->setScale(0.65f);

        auto btn = CCMenuItemSpriteExtra::create(
            spr, this, menu_selector(OmniPauseLayer::onOpenOmniMenu)
        );
        btn->setPosition({ 45.f, winSize.height - 30.f });

        menu->addChild(btn);
        this->addChild(menu, 100);
    }

    void onOpenOmniMenu(CCObject*) {
        openSettingsPopup(Mod::get());
    }
};
