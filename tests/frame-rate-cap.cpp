#include "../browser-frame-rate.hpp"
#include <cassert>
#include <cmath>
#include <cstdio>
int main()
{
	assert(browser_canvas_frame_rate(60, 0) == 60);
	assert(browser_canvas_frame_rate(60, 30) == 30);
	assert(browser_canvas_frame_rate(24, 30) == 24);
	assert(browser_canvas_frame_rate(59.94, 30) == 30);
	assert(browser_sanitize_frame_rate_cap(30) == 30);
	assert(browser_sanitize_frame_rate_cap(0) == 0);
	assert(browser_sanitize_frame_rate_cap(-5) == 0);
	assert(browser_sanitize_frame_rate_cap(NAN) == 0);
	assert(browser_sanitize_frame_rate_cap(INFINITY) == 0);
	assert(browser_sanitize_frame_rate_cap(0.5) == 0);
	browser_frame_rate_cap().store(30);
	assert(browser_frame_rate_cap().load() == 30);
	puts("frame rate cap: ok");
}
