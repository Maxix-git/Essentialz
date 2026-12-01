#include <Geode/Geode.hpp>
#include <Geode/modify/CCScheduler.hpp>

#include "core/ModuleManager.hpp"
#include "modules/FpsModule.hpp"
#include "modules/MenuModule.hpp"

using namespace geode::prelude;

$on_mod(Loaded) {
	log::info("Essentialz v0.2.1 loaded");

	auto& modules = ez::ModuleManager::get();
	modules.add(std::make_unique<ez::FpsModule>());
	modules.add(std::make_unique<ez::MenuModule>());
	modules.onLoad();
}

// The scheduler ticks once per rendered frame, so it drives every module's onFrame
class $modify(EzScheduler, CCScheduler) {
	void update(float dt) {
		ez::ModuleManager::get().onFrame(dt);
		CCScheduler::update(dt);
	}
};
