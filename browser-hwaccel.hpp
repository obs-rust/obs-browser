#pragma once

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

	(void)renderer;
	return nullptr;
}
