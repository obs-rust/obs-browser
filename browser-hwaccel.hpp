#pragma once

#include <algorithm>
#include <cctype>
#include <string>
#include <string_view>

/* Why browser sources cannot share textures with CEF on this Linux OpenGL
 * driver (the log text), or nullptr when they can. Pure, so the test needs no
 * CEF and no libobs. gl_version and renderer are the driver's GL_VERSION and
 * GL_RENDERER strings; either can be null. */
inline const char *browser_hwaccel_blocked(const char *gl_version, const char *renderer)
{
	/* GL_VERSION contains the driver vendor. */
	if (gl_version && std::string_view(gl_version).find("NVIDIA") != std::string_view::npos) {
		return "Blacklisted driver detected";
	}

	/* Without a GPU, Chromium turns GPU compositing off and paints on the CPU.
	 * No texture arrives then, and the source would stay black
	 * (obs-rust/obs-studio#7268). */
	if (renderer) {
		std::string name(renderer);
		std::transform(name.begin(), name.end(), name.begin(),
			       [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
		for (const char *software : {"llvmpipe", "softpipe", "software rasterizer", "swiftshader"}) {
			if (name.find(software) != std::string::npos) {
				return "Software renderer detected";
			}
		}
	}

	return nullptr;
}
