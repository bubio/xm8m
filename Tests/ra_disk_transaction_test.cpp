#include "ra_disk_transaction.h"
#include <cstdlib>
#include <iostream>

namespace {
void Check(bool value, const char *message)
{
	if (!value) { std::cerr << "FAIL: " << message << '\n'; std::exit(EXIT_FAILURE); }
}
}

int main()
{
	using namespace Xm8Ra;
	// Login, unlock sync and identification share one bounded wait.
	Check(!IsRaLaunchDeadlineExpired(1000, 1000), "deadline starts unexpired");
	Check(!IsRaLaunchDeadlineExpired(1000, 1000 + kRaLaunchDeadlineMs - 1),
		"deadline holds until its last millisecond");
	Check(IsRaLaunchDeadlineExpired(1000, 1000 + kRaLaunchDeadlineMs),
		"deadline expires after the bounded wait");
	Check(!IsRaLaunchDeadlineExpired(0xfffffff0u, 0x00000010u),
		"tick wrap-around does not expire the deadline early");
	Check(IsRaLaunchDeadlineExpired(0xfffffff0u,
		0xfffffff0u + kRaLaunchDeadlineMs),
		"deadline expires across tick wrap-around");
	return EXIT_SUCCESS;
}
