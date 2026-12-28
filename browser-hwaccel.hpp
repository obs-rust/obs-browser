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

/* The ANGLE backend that CEF must use on Linux (the value of --use-angle), or
 * nullptr to keep Chromium's own choice. user_choice: the command line already
 * selects a GL implementation. */
inline const char *browser_angle_backend(bool shared_textures, bool wayland, bool user_choice)
{
	/* On X11, Chromium's default backend reports a frame before it submits the
	 * drawing to the GPU, so OBS reads old or empty buffers
	 * (obs-rust/obs-studio#7208). The EGL backend submits each frame. */
	return shared_textures && !wayland && !user_choice ? "gl-egl" : nullptr;
}

/* Decides when a browser source stops using shared textures, because OBS cannot
 * import them (for example a buffer in a layout of another GPU). Used on the
 * CEF UI thread only. */
class BrowserTextureImports {
public:
	/* Call after each import. True one time: when the source must change to
	 * CPU painting. */
	bool MustFallBack(bool imported)
	{
		const bool first = !decided;
		decided = true;
		return first && !imported;
	}

private:
	/* The first import decides. */
	bool decided = false;
};
