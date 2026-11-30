#pragma once

#include <memory>
#include <utility>
#include <vector>

namespace ez {

// Every feature of Essentialz is a Module: one small class with its own hooks.
class Module {
public:
	virtual ~Module() = default;

	virtual char const* id() const = 0;
	virtual char const* name() const = 0;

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
