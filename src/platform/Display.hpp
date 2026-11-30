#pragma once

namespace ez::display {

struct Info {
	float currentHz = 0.f; // refresh rate the screen is using right now
	float maxHz = 0.f;     // highest refresh rate the screen supports
	bool ok = false;       // false if the info could not be read (always false off Android)
};

// Reads the screen's refresh rate (Android only).
Info query();

// Asks the system to run the screen at `hz` (Android only).
// Returns true if the request was delivered.
bool requestRefreshRate(float hz);

} // namespace ez::display
