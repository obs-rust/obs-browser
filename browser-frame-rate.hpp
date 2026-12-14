#pragma once

#include <atomic>

/* A frontend can cap how often browser sources that follow the canvas frame
 * rate repaint (obs_browser_set_frame_rate_cap; 0: no cap), e.g. to leave more
 * of a weak PC to the stream. A source with its own custom FPS keeps it. */
inline std::atomic<double> &browser_frame_rate_cap()
{
	static std::atomic<double> cap{0.0};
	return cap;
}

/* The frame rate a source that follows the canvas paints at. */
inline double browser_canvas_frame_rate(double canvas_fps, double cap)
{
	return (cap > 0.0 && canvas_fps > cap) ? cap : canvas_fps;
}

/* A requested cap: 0 (none) unless it is a usable frame rate. */
inline double browser_sanitize_frame_rate_cap(double fps)
{
	return (fps >= 1.0 && fps <= 1000.0) ? fps : 0.0;
}
