#include "EzBubble.hpp"
#include "EzMenuPanel.hpp"

#include <algorithm>
#include <cmath>

using namespace geode::prelude;

namespace ez {

EzBubble* EzBubble::create() {
	auto ret = new EzBubble();
	if (ret && ret->init()) {
		ret->autorelease();
		return ret;
	}
	CC_SAFE_DELETE(ret);
	return nullptr;
}

bool EzBubble::init() {
	if (!CCLayer::init()) return false;

	m_sprite = CCSprite::create("bubble.png"_spr);
	if (!m_sprite) {
		log::warn("bubble.png not found, using a placeholder icon");
		m_sprite = CCSprite::createWithSpriteFrameName("GJ_optionsBtn_001.png");
	}
	if (!m_sprite) return false;

	float size = 38.f;
	m_sprite->setScale(size / m_sprite->getContentSize().width);
	m_sprite->setOpacity(220);
	this->addChild(m_sprite);
	m_radius = size / 2.f + 6.f; // a little bigger than the icon so it is easy to tap

	auto winSize = CCDirector::get()->getWinSize();
	float x = Mod::get()->getSavedValue<float>("bubble-x", 28.f);
	float y = Mod::get()->getSavedValue<float>("bubble-y", winSize.height - 60.f);
	this->setPosition({x, y});
	this->clampToScreen();

	this->setTouchEnabled(true);
	return true;
}

void EzBubble::registerWithTouchDispatcher() {
	// Behind GD popups (-500), in front of normal menus (-128)
	CCDirector::get()->getTouchDispatcher()->addTargetedDelegate(this, -400, true);
}

void EzBubble::clampToScreen() {
	auto winSize = CCDirector::get()->getWinSize();
	auto pos = this->getPosition();
	float x = std::clamp(pos.x, m_radius, winSize.width - m_radius);
	float y = std::clamp(pos.y, m_radius, winSize.height - m_radius);
	this->setPosition({x, y});
}

void EzBubble::savePosition() {
	auto pos = this->getPosition();
	Mod::get()->setSavedValue<float>("bubble-x", pos.x);
	Mod::get()->setSavedValue<float>("bubble-y", pos.y);
}

bool EzBubble::ccTouchBegan(CCTouch* touch, CCEvent*) {
	// The bubble sits directly in the scene, so its position is in screen coordinates
	auto touchPos = touch->getLocation();
	auto pos = this->getPosition();
	if (std::hypot(touchPos.x - pos.x, touchPos.y - pos.y) > m_radius) return false;

	m_dragging = false;
	m_touchStart = touchPos;
	m_startPos = pos;
	m_sprite->setOpacity(255);
	return true;
}

void EzBubble::ccTouchMoved(CCTouch* touch, CCEvent*) {
	auto touchPos = touch->getLocation();
	if (!m_dragging && std::hypot(touchPos.x - m_touchStart.x, touchPos.y - m_touchStart.y) > 10.f) {
		m_dragging = true;
	}
	if (m_dragging) {
		this->setPosition({
			m_startPos.x + (touchPos.x - m_touchStart.x),
			m_startPos.y + (touchPos.y - m_touchStart.y)
		});
		this->clampToScreen();
	}
}

void EzBubble::ccTouchEnded(CCTouch*, CCEvent*) {
	m_sprite->setOpacity(220);
	if (m_dragging) {
		this->savePosition();
	} else {
		EzMenuPanel::open();
	}
	m_dragging = false;
}

void EzBubble::ccTouchCancelled(CCTouch*, CCEvent*) {
	m_sprite->setOpacity(220);
	if (m_dragging) this->savePosition();
	m_dragging = false;
}

} // namespace ez
