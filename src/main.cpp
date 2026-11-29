#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>

using namespace geode::prelude;

class $modify(CoinDisplayLayer, PlayLayer) {
    struct Fields {
        CCLabelBMFont* coinLabel = nullptr;
    };

    bool init(GJGameLevel* level, bool useReplay, bool dontCreateObjects) {
        if (!PlayLayer::init(level, useReplay, dontCreateObjects)) {
            return false;
        }

        auto winSize = CCDirector::sharedDirector()->getWinSize();

        // Create text label using Geometry Dash's built-in font
        m_fields->coinLabel = CCLabelBMFont::create("Coins: 0/3", "bigFont.fnt");
        m_fields->coinLabel->setScale(0.4f);
        m_fields->coinLabel->setAnchorPoint({0.f, 1.f});
        m_fields->coinLabel->setPosition({15.f, winSize.height - 15.f});
        m_fields->coinLabel->setOpacity(180);

        this->addChild(m_fields->coinLabel, 100);
        return true;
    }

    void postUpdate(float dt) {
        PlayLayer::postUpdate(dt);

        if (m_fields->coinLabel && m_level) {
            int totalCoins = m_level->m_coins;
            // Count collected coins in the current attempt
            int collected = 0;
            for (auto* obj : CCArrayExt<GameObject*>(m_objects)) {
                if (obj->m_objectType == GameObjectType::UserCoin || 
                    obj->m_objectType == GameObjectType::SecretCoin) {
                    if (obj->m_isCollected) {
                        collected++;
                    }
                }
            }
            m_fields->coinLabel->setString(
                fmt::format("Coins: {}/{}", collected, totalCoins).c_str()
            );
        }
    }
};
