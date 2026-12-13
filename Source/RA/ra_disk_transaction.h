#ifndef XM8_RA_DISK_TRANSACTION_H
#define XM8_RA_DISK_TRANSACTION_H

#include <cstdint>

namespace Xm8Ra {

// Identification, login and the retained-unlock sync share one deadline.
// After it the game runs without an RA session instead of waiting forever.
constexpr uint32_t kRaLaunchDeadlineMs = 15000;

inline bool IsRaLaunchDeadlineExpired(uint32_t started_ticks, uint32_t now_ticks)
{
	// Unsigned subtraction keeps this correct across SDL tick wrap-around.
	return static_cast<uint32_t>(now_ticks - started_ticks) >= kRaLaunchDeadlineMs;
}

} // namespace Xm8Ra

#endif
