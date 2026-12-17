#include <Geode/Geode.hpp>
#include <Geode/modify/ProfilePage.hpp>

using namespace geode::prelude;

class $modify(FakeModProfilePage, ProfilePage) {
    void loadPageFromUserInfo(GJUserScore* score) {
        ProfilePage::loadPageFromUserInfo(score);

        if (!score->isCurrentUser()) {
            return;
        }

        auto usernameMenu = typeinfo_cast<CCMenu*>(
            m_mainLayer->getChildByIDRecursive("username-menu")
        );
        if (!usernameMenu) {
            return;
        }

        if (usernameMenu->getChildByID("fake-mod-badge"_spr)) {
            return;
        }

        auto badgeSetting = Mod::get()->getSettingValue<std::string>("badge-type");
        const char* spriteName = "GJ_modBadge_02_001.png";
        const char* popupTitle = "Elder Moderator";
        const char* popupDesc = "This user is an <cg>Elder Moderator</c> (Fake).";

        if (badgeSetting == "Mod") {
            spriteName = "GJ_modBadge_01_001.png";
            popupTitle = "Moderator";
            popupDesc = "This user is a <cy>Moderator</c> (Fake).";
        } else if (badgeSetting == "Leaderboard Mod") {
            spriteName = "GJ_modBadge_03_001.png";
            popupTitle = "Leaderboard Moderator";
            popupDesc = "This user is a <cb>Leaderboard Moderator</c> (Fake).";
        }

        auto badgeSprite = CCSprite::createWithSpriteFrameName(spriteName);
        if (!badgeSprite) {
            return;
        }

        auto badgeBtn = CCMenuItemExt::createSpriteExtra(
            badgeSprite,
            [popupTitle, popupDesc](CCMenuItemSpriteExtra*) {
                FLAlertLayer::create(
                    popupTitle,
                    popupDesc,
                    "OK"
                )->show();
            }
        );

        badgeBtn->setID("fake-mod-badge"_spr);
        usernameMenu->addChild(badgeBtn);
        usernameMenu->updateLayout();
    }
};
};
