/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2024 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#include <stdint.h>
#include <gtest/gtest.h>
#include <wayland-client.h>
#include <wayland-egl.h>
#include <iostream>
#include "api_test_common.hpp"
#include "api_test_common_flag.hpp"

namespace test_wayland_egl_api {
class wayland_surface_initialization {
	public:
	using wayland_global = void (*)(void *data, struct wl_registry *wl_registry, uint32_t name, const char *interface, uint32_t version);
	using wayland_global_remove = void (*)(void *data, struct wl_registry *wl_registry, uint32_t name);

	enum {
		INIT_SUCCESS,
		DISPLAY_CONNECT_FAILED,
		GET_REGISTRY_FAILED,
		FIND_COMPOSITOR_FAILED,
		WAYLAND_SURFACE_CREATE_FAILED
	};

	static const char *wl_compositor_str;

	wayland_surface_initialization(void)
		: registry_listener()
		, display(nullptr)
		, registry(nullptr)
		, surface(nullptr)
	{}

	int32_t init(void) {
		registry_listener = {
			(wayland_global)&global_registry_handler,
			(wayland_global_remove)&global_registry_remover,
		};

		display = wl_display_connect(NULL);
		if (display == nullptr) {
			return -DISPLAY_CONNECT_FAILED;
		}

		registry = wl_display_get_registry(display);
		if (registry == nullptr) {
			return -GET_REGISTRY_FAILED;
		}

		wl_registry_add_listener(registry, &registry_listener, NULL);

		wl_display_dispatch(display);
		wl_display_roundtrip(display);

		if (compositor == nullptr) {
			return -FIND_COMPOSITOR_FAILED;
		}

		surface = wl_compositor_create_surface(compositor);
		if (surface == nullptr) {
			return -WAYLAND_SURFACE_CREATE_FAILED;
		}

		return INIT_SUCCESS;
	}

	void de_init(void) {
		if (surface != nullptr) {
			wl_surface_destroy(surface);
			surface = nullptr;
		}
		if (compositor != nullptr) {
			wl_compositor_destroy(compositor);
			compositor = nullptr;
		}
		if (display != nullptr) {
			wl_display_disconnect(display);
			display = nullptr;
		}
	}

	struct wl_registry_listener registry_listener;
	struct wl_display *display;
	struct wl_registry *registry;
	struct wl_surface *surface;
	static struct wl_compositor *compositor;

	private:
	static void global_registry_handler(void *data, struct wl_registry *registry, uint32_t id, const char *interface, uint32_t version) {
		if (strlen(wl_compositor_str) == strlen(interface) &&
			strncmp(interface, wl_compositor_str, strlen(wl_compositor_str)) == 0) {
			compositor = (wl_compositor *)wl_registry_bind(registry, id, &wl_compositor_interface, version);
		}
	}

	static void global_registry_remover(void *data, struct wl_registry *registry, uint32_t id) {
		// Do nothing
	}
};

const char *wayland_surface_initialization::wl_compositor_str = "wl_compositor";
struct wl_compositor *wayland_surface_initialization::compositor = nullptr;

class test_wayland_egl_win : public wayland_surface_initialization {
	public:
	enum {
		WIN_INIT_SUCCESS,
		WIN_INIT_FAILED
	};
	const struct {
		int32_t width = 10;
		int32_t height = 10;
	} win_size_info;

	test_wayland_egl_win(void)
		: egl_window(nullptr)
	{}

	int32_t init(void) {
		if (debug_option == TEST_WITH_WAYLAND) {
			if (wayland_surface_initialization::init() != wayland_surface_initialization::INIT_SUCCESS) {
				return -WIN_INIT_FAILED;
			}
		} else {
			/* This is a fake wl_surface, only used to test wayland-egl api */
			surface = (struct wl_surface *)1;
		}

		egl_window = wl_egl_window_create(surface, win_size_info.width, win_size_info.height);
		if (egl_window == nullptr) {
			return -WIN_INIT_FAILED;
		}

		return WIN_INIT_SUCCESS;
	}
	void de_init(void) {
		if (egl_window) {
			wl_egl_window_destroy(egl_window);
			egl_window = nullptr;
		}
		if (debug_option == TEST_WITH_WAYLAND) {
			wayland_surface_initialization::de_init();
		}
	}

	struct wl_egl_window *egl_window;
};

class api_wl_egl_window_create : public wayland_surface_initialization, public ::testing::Test {
	public:
	const struct {
		int32_t width = 10;
		int32_t height = 10;
	} win_size_info;

	api_wl_egl_window_create(void)
		: egl_window(nullptr)
	{}
	struct wl_egl_window *egl_window;

	private:
	void SetUp(void) override {
		if (debug_option == TEST_WITH_WAYLAND) {
			ASSERT_EQ(wayland_surface_initialization::init(), wayland_surface_initialization::INIT_SUCCESS);
		} else {
			surface = (struct wl_surface *)1;
		}
	}
	void TearDown(void) override {
		if (egl_window) {
			wl_egl_window_destroy(egl_window);
			egl_window = nullptr;
		}

		if (debug_option == TEST_WITH_WAYLAND) {
			wayland_surface_initialization::de_init();
		}
	}
};

TEST_F(api_wl_egl_window_create, valid_param) {
	egl_window = wl_egl_window_create(surface, win_size_info.width, win_size_info.height);
	ASSERT_NE(egl_window, nullptr);
}

TEST_F(api_wl_egl_window_create, repeat_call) {
	const uint32_t repeat_times = 10;
	struct wl_egl_window *tmp_wgl_win[repeat_times] = {nullptr};

	for (uint32_t i = 0; i < repeat_times; ++i) {
		tmp_wgl_win[i] = wl_egl_window_create(surface, win_size_info.width, win_size_info.height);
		EXPECT_NE(tmp_wgl_win[i], nullptr);
	}

	for (uint32_t i = 0; i < repeat_times; ++i) {
		if (tmp_wgl_win[i] != nullptr) {
			wl_egl_window_destroy(tmp_wgl_win[i]);
			tmp_wgl_win[i] = nullptr;
		}
	}
}

TEST_F(api_wl_egl_window_create, null_surface) {
	egl_window = wl_egl_window_create(nullptr, win_size_info.width, win_size_info.height);
	ASSERT_EQ(egl_window, nullptr);
}

TEST_F(api_wl_egl_window_create, minus_width) {
	egl_window = wl_egl_window_create(surface, -1, win_size_info.height);
	ASSERT_EQ(egl_window, nullptr);
}

TEST_F(api_wl_egl_window_create, minus_height) {
	egl_window = wl_egl_window_create(surface, win_size_info.width, -1);
	ASSERT_EQ(egl_window, nullptr);
}

class api_wl_egl_window_resize : public ::testing::Test {
	public:
	const struct {
		int32_t width = 11;
		int32_t height = 11;
		int32_t dx = 10;
		int32_t dy = 10;
	} valid_win_resize_info;

	api_wl_egl_window_resize(void)
		: egl_win_class()
	{}

	test_wayland_egl_win egl_win_class;

	private:
	void SetUp(void) override {
		ASSERT_EQ(egl_win_class.test_wayland_egl_win::init(),
				  egl_win_class.test_wayland_egl_win::INIT_SUCCESS);
	}
	void TearDown(void) override {
		egl_win_class.test_wayland_egl_win::de_init();
	}
};

TEST_F(api_wl_egl_window_resize, valid_param) {
	wl_egl_window_resize(egl_win_class.egl_window, valid_win_resize_info.width,
						 valid_win_resize_info.height, valid_win_resize_info.dx,
						 valid_win_resize_info.dy);
}

TEST_F(api_wl_egl_window_resize, null_win) {
	wl_egl_window_resize(nullptr, valid_win_resize_info.width,
						 valid_win_resize_info.height, valid_win_resize_info.dx,
						 valid_win_resize_info.dy);
}

TEST_F(api_wl_egl_window_resize, minus_height) {
	wl_egl_window_resize(egl_win_class.egl_window, valid_win_resize_info.width,
						 -1, valid_win_resize_info.dx,
						 valid_win_resize_info.dy);
}

TEST_F(api_wl_egl_window_resize, minus_width) {
	wl_egl_window_resize(egl_win_class.egl_window, -1,
						 valid_win_resize_info.height, valid_win_resize_info.dx,
						 valid_win_resize_info.dy);
}

class api_wl_egl_window_get_attached_size : public ::testing::Test {
	public:
	const int32_t NULL_WIN_SIZE_RET_VAL = 0;

	api_wl_egl_window_get_attached_size(void)
		: egl_win_class()
	{}
	test_wayland_egl_win egl_win_class;

	private:
	void SetUp(void) override {
		ASSERT_EQ(egl_win_class.test_wayland_egl_win::init(),
				  egl_win_class.test_wayland_egl_win::INIT_SUCCESS);
	}
	void TearDown(void) override {
		egl_win_class.test_wayland_egl_win::de_init();
	}
};

TEST_F(api_wl_egl_window_get_attached_size, valid_param) {
	int32_t width = -1;
	int32_t height = -1;
	// wl_egl_window_get_attached_size returns the attached_size
	// which can only be modified when specific egl api is called(eg: eglSwapBuffers)
	int32_t attached_size[2] = {0};

	wl_egl_window_get_attached_size(egl_win_class.egl_window, &width, &height);
	EXPECT_EQ(width, attached_size[0]);
	EXPECT_EQ(height, attached_size[1]);
}

TEST_F(api_wl_egl_window_get_attached_size, null_win) {
	int32_t width = -1;
	int32_t height = -1;

	wl_egl_window_get_attached_size(nullptr, &width, &height);
	EXPECT_EQ(width, NULL_WIN_SIZE_RET_VAL);
	EXPECT_EQ(height, NULL_WIN_SIZE_RET_VAL);
}

TEST_F(api_wl_egl_window_get_attached_size, null_width) {
	int32_t height = -1;

	wl_egl_window_get_attached_size(egl_win_class.egl_window, nullptr, &height);
	EXPECT_EQ(height, NULL_WIN_SIZE_RET_VAL);
}

TEST_F(api_wl_egl_window_get_attached_size, null_height) {
	int32_t width = -1;

	wl_egl_window_get_attached_size(egl_win_class.egl_window, &width, nullptr);
	EXPECT_EQ(width, NULL_WIN_SIZE_RET_VAL);
}

class api_wl_egl_window_destroy : public ::testing::Test {
	public:
	test_wayland_egl_win egl_win_class;

	private:
	void SetUp(void) override {
		ASSERT_EQ(egl_win_class.test_wayland_egl_win::init(),
				  egl_win_class.test_wayland_egl_win::INIT_SUCCESS);
	}
	void TearDown(void) override {
		egl_win_class.test_wayland_egl_win::de_init();
	}
};

TEST_F(api_wl_egl_window_destroy, valid_param) {
	wl_egl_window_destroy(egl_win_class.egl_window);
	egl_win_class.egl_window = nullptr;
}

TEST_F(api_wl_egl_window_destroy, null_win) {
	wl_egl_window_destroy(nullptr);
}

} // namespace test_wayland_egl_api