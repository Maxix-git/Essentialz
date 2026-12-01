#pragma once

#include "../core/ModuleManager.hpp"

#include <Geode/Geode.hpp>
#include <vector>

namespace ez {

// The Essentialz menu: a dimmed overlay with a panel listing every module's options.
class EzMenuPanel : public cocos2d::CCLayer {
public:
	static void open();
	static void toggle();
	static bool isOpen();

	~EzMenuPanel();

protected:
	static EzMenuPanel* create();

	bool init() override;
	void registerWithTouchDispatcher() override;
	bool ccTouchBegan(cocos2d::CCTouch* touch, cocos2d::CCEvent* event) override;
	void keyBackClicked() override;

	void close();
	void onClose(cocos2d::CCObject* sender);
	void onToggle(cocos2d::CCObject* sender);
	void onCycle(cocos2d::CCObject* sender);

	std::vector<Option> m_options; // a button's tag is its index in here
	cocos2d::CCMenu* m_menu = nullptr;
};

} // namespace ez
