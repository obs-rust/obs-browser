#include "../browser-hwaccel.hpp"

#include <cstdio>
#include <initializer_list>
#include <string_view>

namespace {

int failures = 0;

void Expect(const char *name, const char *gl_version, const char *renderer, bool blocked)
{
	const char *reason = browser_hwaccel_blocked(gl_version, renderer);
	if ((reason != nullptr) != blocked) {
		std::fprintf(stderr, "FAIL %s: %s (expected %s)\n", name, reason ? reason : "allowed",
			     blocked ? "blocked" : "allowed");
		failures++;
	} else {
		std::printf("ok   %s\n", name);
	}
}

void ExpectAngle(const char *name, bool shared_textures, bool wayland, bool user_choice, const char *expected)
{
	const char *backend = browser_angle_backend(shared_textures, wayland, user_choice);
	const std::string_view actual = backend ? backend : "default";
	if (actual != expected) {
		std::fprintf(stderr, "FAIL %s: %s (expected %s)\n", name, actual.data(), expected);
		failures++;
	} else {
		std::printf("ok   %s\n", name);
	}
}

void ExpectFallBack(const char *name, std::initializer_list<bool> imports, int expected_at)
{
	BrowserTextureImports state;
	int at = -1;
	int count = 0;
	int index = 0;
	for (const bool imported : imports) {
		if (state.MustFallBack(imported)) {
			at = index;
			count++;
		}
		index++;
	}
	if (at != expected_at || count != (expected_at < 0 ? 0 : 1)) {
		std::fprintf(stderr, "FAIL %s: %d time(s), last at import %d (expected import %d)\n", name, count, at,
			     expected_at);
		failures++;
	} else {
		std::printf("ok   %s\n", name);
	}
}

} // namespace

int main()
{
	const char *mesa = "4.6 (Core Profile) Mesa 25.2.3";

	/* With a GPU, nothing changes. */
	Expect("Intel", mesa, "Mesa Intel(R) HD Graphics 630 (KBL GT2)", false);
	Expect("AMD", mesa, "AMD Radeon RX 6800 (radeonsi, navi21, LLVM 20.1.8, DRM 3.64, 6.17.0)", false);
	Expect("NVIDIA", "4.6.0 NVIDIA 580.95.05", "NVIDIA GeForce RTX 4050 Laptop GPU/PCIe/SSE2", true);
	Expect("NVIDIA on nouveau", mesa, "NV137", false);

	/* Without a GPU, Chromium paints on the CPU and shares no texture
	 * (obs-rust/obs-studio#7268). */
	Expect("llvmpipe", mesa, "llvmpipe (LLVM 20.1.8, 256 bits)", true);
	Expect("softpipe", mesa, "softpipe", true);
	Expect("zink on lavapipe", mesa, "zink Vulkan 1.4(llvmpipe (LLVM 20.1.8, 256 bits) (MESA_LLVMPIPE))", true);
	Expect("classic swrast", "3.3 Mesa 20.3.5", "Software Rasterizer", true);
	Expect("SwiftShader", "4.6", "ANGLE (Google, Vulkan 1.3.0 (SwiftShader Device (Subzero)))", true);

	/* A driver without one of the strings decides on the other. */
	Expect("no strings", nullptr, nullptr, false);
	Expect("no version, llvmpipe", nullptr, "llvmpipe (LLVM 20.1.8, 256 bits)", true);
	Expect("no renderer, NVIDIA", "4.6.0 NVIDIA 580.95.05", nullptr, true);

	/* On X11, Chromium's default backend does not submit a finished frame, and
	 * the source shows old or black frames (obs-rust/obs-studio#7208). */
	ExpectAngle("X11, shared textures", true, false, false, "gl-egl");
	ExpectAngle("X11, the user selects the backend", true, false, true, "default");
	ExpectAngle("X11, no shared textures", false, false, false, "default");
	ExpectAngle("Wayland, shared textures", true, true, false, "default");
	ExpectAngle("Wayland, no shared textures", false, true, false, "default");

	/* A source that never imported a texture changes to CPU painting, one time.
	 * A later failure keeps shared textures: the change reloads the page. */
	ExpectFallBack("imports work", {true, true, true}, -1);
	ExpectFallBack("the first import fails", {false}, 0);
	ExpectFallBack("all imports fail", {false, false, false}, 0);
	ExpectFallBack("an import fails after a good one", {true, false, false}, -1);

	if (failures) {
		std::fprintf(stderr, "%d case(s) failed\n", failures);
		return 1;
	}
	return 0;
}
