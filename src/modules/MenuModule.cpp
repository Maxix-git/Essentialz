#include "MenuModule.hpp"
#include "../ui/EzMenuPanel.hpp"

using namespace geode::prelude;

namespace ez {

bool MenuModule::keyDown() const {
#if defined(GEODE_IS_WINDOWS) || defined(GEODE_IS_MACOS)
	auto keyboard = CCKeyboardDispatcher::get();
	if (!keyboard) return false;

	if (m_key == "Shift") return keyboard->getShiftKeyPressed();
	if (m_key == "Ctrl") return keyboard->getControlKeyPressed();
	if (m_key == "Alt") return keyboard->getAltKeyPressed();
#endif
	return false;
}

void MenuModule::onFrame(float) {
	// Re-read the settings about twice per second
	if (m_tick++ % 30 == 0) {
		m_showBubble = Mod::get()->getSettingValue<bool>("show-bubble");
		m_key = Mod::get()->getSettingValue<std::string>("menu-key");
	}

#if defined(GEODE_IS_WINDOWS) || defined(GEODE_IS_MACOS)
	// PC: open or close the menu when the key goes down (holding it does nothing extra)
	bool down = this->keyDown();
	if (down && !m_keyWasDown) EzMenuPanel::toggle();
	m_keyWasDown = down;
#endif

	// Mobile: keep the floating bubble on top of whichever scene is running
	bool wantBubble = false;
#if defined(GEODE_IS_ANDROID) || defined(GEODE_IS_IOS)
	wantBubble = m_showBubble;
#endif

	auto scene = CCDirector::get()->getRunningScene();
	if (!scene) return;

	if (wantBubble) {
		if (!m_bubble) {
			m_bubble = EzBubble::create();
			if (!m_bubble) return;
		}
		if (m_bubble->getParent() != scene) {
			m_bubble->removeFromParentAndCleanup(false);
			scene->addChild(m_bubble.data(), 99998);
		}
	} else if (m_bubble && m_bubble->getParent()) {
		m_bubble->removeFromParentAndCleanup(false);
	}
}

} // namespace ez
