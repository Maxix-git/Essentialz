#pragma once

#include "../core/ModuleManager.hpp"
#include "../ui/EzBubble.hpp"

#include <Geode/Geode.hpp>
#include <string>

namespace ez {

// Opens the menu: the floating bubble on mobile, a modifier key (Shift by default) on PC.
class MenuModule : public Module {
public:
	char const* id() const override { return "menu"; }
	char const* name() const override { return "Menu"; }

	void onFrame(float dt) override;

private:
	bool keyDown() const;

	geode::Ref<EzBubble> m_bubble;
	int m_tick = 0;
	bool m_showBubble = true;
	std::string m_key = "Shift";
	bool m_keyWasDown = false;
};

} // namespace ez
