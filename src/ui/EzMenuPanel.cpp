#include "EzMenuPanel.hpp"

#include <algorithm>

using namespace geode::prelude;

namespace ez {

namespace {
	EzMenuPanel* s_instance = nullptr;

	std::string cycleText(int64_t value) {
		return value == 0 ? std::string("Auto") : std::to_string(value);
	}
}

EzMenuPanel::~EzMenuPanel() {
	if (s_instance == this) s_instance = nullptr;
}

EzMenuPanel* EzMenuPanel::create() {
	auto ret = new EzMenuPanel();
	if (ret && ret->init()) {
		ret->autorelease();
		return ret;
	}
	CC_SAFE_DELETE(ret);
	return nullptr;
}

bool EzMenuPanel::isOpen() {
	return s_instance != nullptr;
}

void EzMenuPanel::open() {
	if (s_instance) return;
	auto scene = CCDirector::get()->getRunningScene();
	if (!scene) return;

	auto panel = EzMenuPanel::create();
	if (!panel) return;
	s_instance = panel;
	scene->addChild(panel, 100000);
}

void EzMenuPanel::toggle() {
	if (s_instance) {
		s_instance->close();
	} else {
		open();
	}
}

bool EzMenuPanel::init() {
	if (!CCLayer::init()) return false;

	this->setTouchEnabled(true);
	this->setKeypadEnabled(true);

	auto winSize = CCDirector::get()->getWinSize();
	CCPoint center = {winSize.width / 2, winSize.height / 2};

	// Dim the game behind the panel
	this->addChild(CCLayerColor::create({0, 0, 0, 140}));

	// Gather the options of every module that has some
	struct Row {
		Module* module = nullptr;
		bool header = false;
		int optionIndex = -1;
	};
	std::vector<Row> rows;
	for (auto& module : ModuleManager::get().modules()) {
		auto options = module->options();
		if (options.empty()) continue;

		rows.push_back({module.get(), true, -1});
		for (auto& option : options) {
			rows.push_back({module.get(), false, static_cast<int>(m_options.size())});
			m_options.push_back(option);
		}
	}

	float panelW = 340.f;
	float panelH = std::min(70.f + static_cast<float>(rows.size()) * 30.f, winSize.height - 10.f);

	auto bg = CCScale9Sprite::create("GJ_square01.png");
	bg->setContentSize({panelW, panelH});
	bg->setPosition(center);
	this->addChild(bg);

	auto title = CCLabelBMFont::create("Essentialz", "goldFont.fnt");
	title->setScale(0.7f);
	title->setPosition({center.x, center.y + panelH / 2 - 22.f});
	this->addChild(title, 2);

	// Buttons live in a menu with a higher touch priority than this layer
	m_menu = CCMenu::create();
	m_menu->setPosition({0.f, 0.f});
	m_menu->setTouchPriority(-501);
	this->addChild(m_menu, 2);

	auto closeBtn = CCMenuItemSpriteExtra::create(
		CCSprite::createWithSpriteFrameName("GJ_closeBtn_001.png"),
		nullptr,
		this,
		menu_selector(EzMenuPanel::onClose)
	);
	closeBtn->setPosition({center.x - panelW / 2 + 4.f, center.y + panelH / 2 - 4.f});
	m_menu->addChild(closeBtn);

	float left = center.x - panelW / 2 + 22.f;
	float right = center.x + panelW / 2 - 34.f;
	float y = center.y + panelH / 2 - 56.f;

	for (auto& row : rows) {
		if (row.header) {
			auto label = CCLabelBMFont::create(row.module->name(), "goldFont.fnt");
			label->setScale(0.5f);
			label->setAnchorPoint({0.f, 0.5f});
			label->setPosition({left, y});
			this->addChild(label, 2);
		} else {
			auto const& option = m_options[row.optionIndex];

			auto label = CCLabelBMFont::create(option.label.c_str(), "bigFont.fnt");
			label->limitLabelWidth(190.f, 0.38f, 0.1f);
			label->setAnchorPoint({0.f, 0.5f});
			label->setPosition({left + 8.f, y});
			this->addChild(label, 2);

			if (option.kind == Option::Kind::Toggle) {
				auto toggler = CCMenuItemToggler::createWithStandardSprites(
					this, menu_selector(EzMenuPanel::onToggle), 0.6f
				);
				toggler->toggle(Mod::get()->getSettingValue<bool>(option.settingId));
				toggler->setTag(row.optionIndex);
				toggler->setPosition({right, y});
				m_menu->addChild(toggler);
			} else {
				auto sprite = ButtonSprite::create(
					cycleText(Mod::get()->getSettingValue<int64_t>(option.settingId)).c_str()
				);
				sprite->setScale(0.6f);
				auto button = CCMenuItemSpriteExtra::create(
					sprite, nullptr, this, menu_selector(EzMenuPanel::onCycle)
				);
				button->setTag(row.optionIndex);
				button->setPosition({right - 6.f, y});
				m_menu->addChild(button);
			}
		}
		y -= 30.f;
	}

	return true;
}

void EzMenuPanel::registerWithTouchDispatcher() {
	// Swallow every touch so nothing behind the panel reacts
	CCDirector::get()->getTouchDispatcher()->addTargetedDelegate(this, -500, true);
}

bool EzMenuPanel::ccTouchBegan(CCTouch*, CCEvent*) {
	return true;
}

void EzMenuPanel::keyBackClicked() {
	this->close();
}

void EzMenuPanel::close() {
	this->setKeypadEnabled(false);
	this->setTouchEnabled(false);
	this->removeFromParentAndCleanup(true);
}

void EzMenuPanel::onClose(CCObject*) {
	this->close();
}

void EzMenuPanel::onToggle(CCObject* sender) {
	auto toggler = static_cast<CCMenuItemToggler*>(sender);
	auto index = static_cast<size_t>(toggler->getTag());
	if (index >= m_options.size()) return;

	// Inside the callback the toggler still holds the old state
	Mod::get()->setSettingValue<bool>(m_options[index].settingId, !toggler->isToggled());
}

void EzMenuPanel::onCycle(CCObject* sender) {
	auto button = static_cast<CCMenuItemSpriteExtra*>(sender);
	auto index = static_cast<size_t>(button->getTag());
	if (index >= m_options.size()) return;

	auto const& option = m_options[index];
	if (option.values.empty()) return;

	auto current = Mod::get()->getSettingValue<int64_t>(option.settingId);
	size_t next = 0;
	for (size_t i = 0; i < option.values.size(); ++i) {
		if (option.values[i] == current) {
			next = (i + 1) % option.values.size();
			break;
		}
	}

	Mod::get()->setSettingValue<int64_t>(option.settingId, option.values[next]);
	static_cast<ButtonSprite*>(button->getNormalImage())->setString(cycleText(option.values[next]).c_str());
}

} // namespace ez
