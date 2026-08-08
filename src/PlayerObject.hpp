#include <Geode/modify/PlayerObject.hpp>
#include "Config.hpp"
#include "Utils.hpp"

using namespace geode::prelude;

class $modify(MyPlayerObject, PlayerObject) {
	void update(float p0) {
		PlayerObject::update(p0);
		if (!PlayLayer::get() || !this->isVanillaPlayer()) return;

		if (this->m_isShip) checkSetting(Gamemode::SHIP);
		else if (this->m_isBird) checkSetting(Gamemode::UFO);
		else if (this->m_isBall) checkSetting(Gamemode::BALL);
		else if (this->m_isDart) checkSetting(Gamemode::WAVE);
		else if (this->m_isRobot) checkSetting(Gamemode::ROBOT);
		else if (this->m_isSpider) checkSetting(Gamemode::SPIDER);
		else if (this->m_isSwing) checkSetting(Gamemode::SWING);
		else checkSetting(Gamemode::CUBE);
	}

	void checkSetting(Gamemode gamemode) {
		this->setStreak(gamemode);
		this->checkParticlesEnabled(gamemode);
		this->checkParticlesColor(gamemode);
	}

	void setStreak(Gamemode gamemode) {
		if (!PlayLayer::get() || !this->isVisible() || !this->isVanillaPlayer()) return;
		Loader::get()->queueInMainThread([self = Ref(this), gamemode] {
			GamemodeData& gamemodeData = Config::get().getGamemodeData(gamemode);
			if (gamemodeData.isTrailEnabled()) {
				self->activateStreak();
				return;
			}
			if (gamemodeData.isTrailForceDisabled() || defaultTrailStateForGamemode(gamemode)) {
				self->deactivateStreak(true);
			}
		});
	}

	bool getParticleEnabled(Gamemode gamemode, TrailType type) {
		Config& config = Config::get();
		GamemodeData& gamemodeData = config.getGamemodeData(gamemode);
		ParticleTrailData& trailData = gamemodeData.getTrailData(type);
		return trailData.isParticlesEnabled();
	}

	void checkParticlesEnabled(Gamemode gamemode) {
		if (this->m_playerGroundParticles) this->m_playerGroundParticles->setVisible(getParticleEnabled(gamemode, TrailType::GROUND));
		if (this->m_ufoClickParticles) this->m_ufoClickParticles->setVisible(getParticleEnabled(gamemode, TrailType::UFO_CLICK));
		if (this->m_dashParticles) this->m_dashParticles->setVisible(getParticleEnabled(gamemode, TrailType::DASH));
		if (this->m_robotBurstParticles) this->m_robotBurstParticles->setVisible(getParticleEnabled(gamemode, TrailType::ROBOT_BURST));
		if (this->m_trailingParticles) this->m_trailingParticles->setVisible(getParticleEnabled(gamemode, TrailType::TRAILING));
		if (this->m_shipClickParticles) this->m_shipClickParticles->setVisible(getParticleEnabled(gamemode, TrailType::SHIP_CLICK));
		if (this->m_vehicleGroundParticles) this->m_vehicleGroundParticles->setVisible(getParticleEnabled(gamemode, TrailType::VEHICLE_GROUND));
		if (this->m_landParticles0) this->m_landParticles0->setVisible(getParticleEnabled(gamemode, TrailType::LAND));
		if (this->m_landParticles1) this->m_landParticles1->setVisible(getParticleEnabled(gamemode, TrailType::LAND));
		if (this->m_swingBurstParticles1) this->m_swingBurstParticles1->setVisible(getParticleEnabled(gamemode, TrailType::SWING_BURST));
		if (this->m_swingBurstParticles2) this->m_swingBurstParticles2->setVisible(getParticleEnabled(gamemode, TrailType::SWING_BURST));
	}

	void checkParticlesColor(Gamemode gamemode) {
		this->setParticleColor(m_playerGroundParticles, gamemode, TrailType::GROUND);
		this->setParticleColor(m_ufoClickParticles, gamemode, TrailType::UFO_CLICK);
		this->setParticleColor(m_dashParticles, gamemode, TrailType::DASH);
		this->setParticleColor(m_robotBurstParticles, gamemode, TrailType::ROBOT_BURST);
		this->setParticleColor(m_trailingParticles, gamemode, TrailType::TRAILING);
		this->setParticleColor(m_shipClickParticles, gamemode, TrailType::SHIP_CLICK);
		this->setParticleColor(m_vehicleGroundParticles, gamemode, TrailType::VEHICLE_GROUND);
		this->setParticleColor(m_landParticles0, gamemode, TrailType::LAND);
		this->setParticleColor(m_landParticles1, gamemode, TrailType::LAND);
		this->setParticleColor(m_swingBurstParticles1, gamemode, TrailType::SWING_BURST);
		this->setParticleColor(m_swingBurstParticles2, gamemode, TrailType::SWING_BURST);
	}

	void setParticleColor(CCParticleSystemQuad* particles, Gamemode gamemode, TrailType type) {
	if (!particles) return;
		Config& config = Config::get();
		GamemodeData& gamemodeData = config.getGamemodeData(gamemode);
		ParticleTrailData& trailData = gamemodeData.getTrailData(type);

		if (!trailData.isParticlesEnabled()) {
			const DefaultColors& colors = defaultColorsForType(type);
			particles->setStartColor(colors.start);
			particles->setEndColor(colors.end);
			return;
		}

		if (trailData.isRainbowEnabled()) {
			if (trailData.getCurrentHue() >= 360) trailData.setCurrentHue(0);
			ccColor4F color = trailData.getRainbowColor();
			trail::utils::hueShift(color, trailData.getCurrentHue());
			particles->setStartColor(color);
			particles->setEndColor(color);
			trailData.setCurrentHue(trailData.getCurrentHue() + trailData.getHueShift()/240.f);
		} else if (trailData.isColorEnabled()){
			ccColor4F start = trailData.getStartColor();
			ccColor4F end = trailData.getEndColor();
			particles->setStartColor(start);
			particles->setEndColor(end);
		} else {
			DefaultColors defaults = defaultColorsForType(type);
			particles->setStartColor(defaults.start);
			particles->setEndColor(defaults.end);
		}
	}
};
