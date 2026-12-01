#pragma once

#include <cstdint>
#include <memory>
#include <string>
#include <utility>
#include <vector>

namespace ez {

// One entry in the Essentialz menu. It is backed by a setting from mod.json.
struct Option {
	enum class Kind { Toggle, Cycle };

	Kind kind = Kind::Toggle;
	std::string settingId;       // id of the setting in mod.json
	std::string label;           // text shown in the menu
	std::vector<int64_t> values; // Cycle only: the values the button steps through
};

// Every feature of Essentialz is a Module: one small class with its own hooks.
class Module {
public:
	virtual ~Module() = default;

	virtual char const* id() const = 0;
	virtual char const* name() const = 0;

	// Menu entries for this module (leave empty for none).
	virtual std::vector<Option> options() const { return {}; }

	// Called once when the mod finishes loading.
	virtual void onLoad() {}
	// Called once per rendered frame (from the scheduler).
	virtual void onFrame(float dt) {}
};

class ModuleManager {
public:
	static ModuleManager& get() {
		static ModuleManager instance;
		return instance;
	}

	void add(std::unique_ptr<Module> module) {
		m_modules.push_back(std::move(module));
	}

	std::vector<std::unique_ptr<Module>> const& modules() const {
		return m_modules;
	}

	void onLoad() {
		for (auto& m : m_modules) m->onLoad();
	}

	void onFrame(float dt) {
		for (auto& m : m_modules) m->onFrame(dt);
	}

private:
	std::vector<std::unique_ptr<Module>> m_modules;
};

} // namespace ez
