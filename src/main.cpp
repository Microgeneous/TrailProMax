#include <Geode/Geode.hpp>
#include "Config.hpp"
#include <Geode/modify/PauseLayer.hpp>
#include "TrailSettingsPopup.hpp"
#include "PlayerObject.hpp"

using namespace geode::prelude;

$on_mod(Loaded) {
	Config::get().load();
}

$on_mod(DataSaved) {
	Config::get().save();
}

$on_game(ModsLoaded) {
	Config::get().recoverFromPredecessor();
}

class $modify(MyPauseLayer, PauseLayer) {
	void customSetup() {
		PauseLayer::customSetup();
		CCNode* menu = getChildByIDRecursive("right-button-menu");
		if (!menu) return;

		auto iconSpr = CCSprite::create("button-icon.png"_spr);
		auto spr = CircleButtonSprite::create(iconSpr, CircleBaseColor::Green, CircleBaseSize::MediumAlt);
		spr->setScale(0.6f);
		auto btn = CCMenuItemSpriteExtra::create(spr, this, menu_selector(MyPauseLayer::onTrailProMax));
		menu->addChild(btn);
		menu->updateLayout();
	}

	void onTrailProMax(CCObject* sender) {
		TrailSettingsPopup::create()->show();
	}
};
