#include "FpsModule.hpp"
#include "../platform/Display.hpp"

using namespace geode::prelude;

namespace ez {

void FpsModule::onLoad() {
	log::info("FPS module loaded");
}

std::vector<Option> FpsModule::options() const {
	return {
		{Option::Kind::Toggle, "show-fps", "Show FPS counter", {}},
		{Option::Kind::Toggle, "force-high-refresh", "Force high refresh rate (Android)", {}},
		{Option::Kind::Cycle, "target-hz", "Target refresh rate (Hz)", {0, 60, 90, 120, 144, 240}},
	};
}

void FpsModule::applyBoost() {
	auto info = display::query();
	if (info.ok) {
		m_currentHz = info.currentHz;
		m_maxHz = info.maxHz;
	}

	auto target = Mod::get()->getSettingValue<int64_t>("target-hz");
	float hz = target > 0 ? static_cast<float>(target) : (m_maxHz > 0.f ? m_maxHz : 240.f);

	bool ok = display::requestRefreshRate(hz);

	if (m_loggedOk != static_cast<int>(ok) || m_loggedHz != m_currentHz) {
		m_loggedOk = static_cast<int>(ok);
		m_loggedHz = m_currentHz;
		log::info(
			"Display now {:.1f} Hz (max {:.1f} Hz). Asked Android for {:.1f} Hz -> {}",
			m_currentHz, m_maxHz, hz, ok ? "request delivered" : "request FAILED"
		);
	}
}

void FpsModule::refreshLabel(CCNode* scene) {
	if (!m_label) {
		m_label = CCLabelBMFont::create("", "bigFont.fnt");
		m_label->setAnchorPoint({0.f, 1.f});
		m_label->setScale(0.35f);
		m_label->setOpacity(170);
	}
	if (m_label->getParent() != scene) {
		m_label->removeFromParentAndCleanup(false);
		scene->addChild(m_label.data(), 99999);
		m_label->setPosition({4.f, CCDirector::get()->getWinSize().height - 4.f});
	}
}

void FpsModule::onFrame(float) {
	auto now = Clock::now();
	++m_frames;

	// Real FPS, refreshed twice per second
	auto elapsed = std::chrono::duration<float>(now - m_lastReport).count();
	if (elapsed >= 0.5f) {
		m_fps = static_cast<float>(m_frames) / elapsed;
		m_frames = 0;
		m_lastReport = now;

		m_showFps = Mod::get()->getSettingValue<bool>("show-fps");
		m_forceBoost = Mod::get()->getSettingValue<bool>("force-high-refresh");

		if (m_label) {
			std::string text = fmt::format("{:.0f} FPS", m_fps);
#ifdef GEODE_IS_ANDROID
			if (m_currentHz > 0.f) text += fmt::format(" | {:.0f} Hz", m_currentHz);
#endif
			m_label->setString(text.c_str());
		}
	}

#ifdef GEODE_IS_ANDROID
	// Re-apply every 2 seconds so the request survives pausing, scene changes and app switching
	if (m_forceBoost && now - m_lastApply >= std::chrono::seconds(2)) {
		m_lastApply = now;
		applyBoost();
	}
#endif

	auto scene = CCDirector::get()->getRunningScene();
	if (m_showFps && scene) {
		this->refreshLabel(scene);
	}
	if (m_label) {
		m_label->setVisible(m_showFps);
	}
}

} // namespace ez
