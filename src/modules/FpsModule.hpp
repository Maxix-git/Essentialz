#pragma once

#include "../core/ModuleManager.hpp"

#include <Geode/Geode.hpp>
#include <chrono>
#include <vector>

namespace ez {

// Mobile: keeps the screen on its highest refresh rate. Everywhere: optional FPS counter.
class FpsModule : public Module {
public:
	char const* id() const override { return "fps"; }
	char const* name() const override { return "FPS"; }

	std::vector<Option> options() const override;

	void onLoad() override;
	void onFrame(float dt) override;

private:
	using Clock = std::chrono::steady_clock;

	void applyBoost();
	void refreshLabel(cocos2d::CCNode* scene);

	geode::Ref<cocos2d::CCLabelBMFont> m_label;

	Clock::time_point m_lastReport = Clock::now();
	Clock::time_point m_lastApply = Clock::time_point{};
	int m_frames = 0;
	float m_fps = 0.f;

	bool m_showFps = true;
	bool m_forceBoost = true;
	float m_currentHz = 0.f;
	float m_maxHz = 0.f;

	// Only used to avoid spamming the log
	float m_loggedHz = -1.f;
	int m_loggedOk = -1;
};

} // namespace ez
