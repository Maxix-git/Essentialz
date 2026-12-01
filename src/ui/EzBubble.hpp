#pragma once

#include <Geode/Geode.hpp>

namespace ez {

// The floating Essentialz button: tap to open the menu, drag to move it.
class EzBubble : public cocos2d::CCLayer {
public:
	static EzBubble* create();

protected:
	bool init() override;
	void registerWithTouchDispatcher() override;
	bool ccTouchBegan(cocos2d::CCTouch* touch, cocos2d::CCEvent* event) override;
	void ccTouchMoved(cocos2d::CCTouch* touch, cocos2d::CCEvent* event) override;
	void ccTouchEnded(cocos2d::CCTouch* touch, cocos2d::CCEvent* event) override;
	void ccTouchCancelled(cocos2d::CCTouch* touch, cocos2d::CCEvent* event) override;

	void clampToScreen();
	void savePosition();

	cocos2d::CCSprite* m_sprite = nullptr;
	float m_radius = 24.f;
	bool m_dragging = false;
	cocos2d::CCPoint m_touchStart = {0.f, 0.f};
	cocos2d::CCPoint m_startPos = {0.f, 0.f};
};

} // namespace ez
