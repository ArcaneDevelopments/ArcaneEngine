#include <wayland-client-protocol.h>
#include <xdg-shell-client-protocol.h>
#include <xkbcommon/xkbcommon.h>
#include "./window.hpp"
#include "arcane/core/platform.hpp"

#if defined(AR_PLATFORM_OS_LINUX)

namespace arcane {

	void on_registry_global(
			void* data,
			struct wl_registry* registry,
			uint32_t name,
			const char* interface,
			uint32_t version) {

		linux::wayland::State* state =
			reinterpret_cast<linux::wayland::State*>(data);

		StringView interface_name = String<>::view_of(interface);

		AR_DISCARD(version);

		if (compare(
					interface_name,
					String<>::view_of(wl_shm_interface.name))) {

			state->shm = reinterpret_cast<wl_shm*>(
					wl_registry_bind(
						registry,
						name,
						&wl_shm_interface,
						wl_shm_interface.version));

		} else if (compare(
					interface_name,
					String<>::view_of(wl_compositor_interface.name))) {

			state->compositor = reinterpret_cast<wl_compositor*>(
					wl_registry_bind(
						registry,
						name,
						&wl_compositor_interface,
						wl_compositor_interface.version));
		} else if (compare(
					interface_name,
					String<>::view_of(xdg_wm_base_interface.name))) {

			state->xdg_wm_base = reinterpret_cast<xdg_wm_base*>(
					wl_registry_bind(
						registry,
						name,
						&xdg_wm_base_interface,
						xdg_wm_base_interface.version));
		}
	}

	void on_xdg_wm_base_ping(
			void* data,
			struct xdg_wm_base* wm_base,
			uint32_t serial) {

		linux::wayland::State* state =
			reinterpret_cast<linux::wayland::State*>(data); 

		AR_DISCARD(state);

		xdg_wm_base_pong(wm_base, serial);
	}

	void on_xdg_surface_configure(
			void* data,
			struct xdg_surface* surface,
			uint32_t serial) {

		linux::wayland::State* state =
			reinterpret_cast<linux::wayland::State*>(data); 

		AR_DISCARD(state);

		xdg_surface_ack_configure(surface, serial);
	}

	void on_xdg_toplevel_configure(
			void* data,
			struct xdg_toplevel* toplevel,
			int32_t width,
			int32_t height,
			struct wl_array* states) {

		AR_DISCARD(toplevel);
		AR_DISCARD(width);
		AR_DISCARD(height);
		AR_DISCARD(states);

		linux::wayland::State* state =
			reinterpret_cast<linux::wayland::State*>(data); 

		AR_DISCARD(state);
	}

	struct wl_registry_listener g_wayland_registry_listener = {
		.global = on_registry_global,
		.global_remove = nullptr
	};

	struct xdg_wm_base_listener g_xdg_wm_base_listener = {
		.ping = on_xdg_wm_base_ping
	};

	struct xdg_surface_listener g_xdg_surface_listener = {
		.configure = on_xdg_surface_configure
	};

	struct xdg_toplevel_listener g_xdg_toplevel_listener = {
		.configure = on_xdg_toplevel_configure,
		.close = nullptr,
		.configure_bounds = nullptr,
		.wm_capabilities = nullptr
	};

	Result<UniquePtr<IWindow>> IWindow::create(
			IAllocator& allocator,
			const Info& info) {

		if (!allocator.is_valid()) {
			return Result<UniquePtr<IWindow>>::error(
					ErrorCode::INVALID_ARGUMENT);
		}

		AR_DISCARD(info);

		wl_display* wayland_display = wl_display_connect(nullptr);
		if (wayland_display == nullptr) {
			return Result<UniquePtr<IWindow>>::error(ErrorCode::SYSTEM_ERROR);
		}

		wl_registry* wayland_registry =
			wl_display_get_registry(wayland_display);

		if (wayland_registry == nullptr) {
			return Result<UniquePtr<IWindow>>::error(ErrorCode::SYSTEM_ERROR);
		}

		linux::wayland::State wayland_state{};

		int registry_add_listener_result = wl_registry_add_listener(
			wayland_registry,
			&g_wayland_registry_listener,
			&wayland_state);

		if (registry_add_listener_result == -1) {
			return Result<UniquePtr<IWindow>>::error(ErrorCode::SYSTEM_ERROR);
		}

		wl_display_roundtrip(wayland_display);
		int xdg_wm_base_add_listener_result =
			xdg_wm_base_add_listener(
					wayland_state.xdg_wm_base,
					&g_xdg_wm_base_listener,
					&wayland_state);

		if (xdg_wm_base_add_listener_result == -1) {
			return Result<UniquePtr<IWindow>>::error(ErrorCode::SYSTEM_ERROR);
		}

		wl_surface* wayland_surface =
			wl_compositor_create_surface(wayland_state.compositor);

		if (wayland_surface == nullptr) {
			return Result<UniquePtr<IWindow>>::error(ErrorCode::SYSTEM_ERROR);
		}

		struct xdg_surface* xdg_surface =
			xdg_wm_base_get_xdg_surface(
					wayland_state.xdg_wm_base, wayland_surface);

		if (xdg_surface == nullptr) {
			return Result<UniquePtr<IWindow>>::error(ErrorCode::SYSTEM_ERROR);
		}

		int xdg_surface_add_listener_result =
			xdg_surface_add_listener(
					xdg_surface,
					&g_xdg_surface_listener,
					&wayland_state);

		if (xdg_surface_add_listener_result == -1) {
			return Result<UniquePtr<IWindow>>::error(ErrorCode::SYSTEM_ERROR);
		}

		xdg_toplevel* xdg_toplevel =
			xdg_surface_get_toplevel(xdg_surface);

		if (xdg_toplevel == nullptr) {
			return Result<UniquePtr<IWindow>>::error(ErrorCode::SYSTEM_ERROR);
		}

		int xdg_toplevel_add_listener_result =
			xdg_toplevel_add_listener(
					xdg_toplevel,
					&g_xdg_toplevel_listener,
					&wayland_state);

		if (xdg_toplevel_add_listener_result == -1) {
			return Result<UniquePtr<IWindow>>::error(ErrorCode::SYSTEM_ERROR);
		}

		Result<UniquePtr<linux::wayland::Window>> window_create_result =
			UniquePtr<linux::wayland::Window>::create(
					allocator,
					wayland_display,
					wayland_registry,
					wayland_surface,
					wayland_state.xdg_wm_base,
					xdg_surface,
					xdg_toplevel);

		if (window_create_result.is_error()) {
			return Result<UniquePtr<IWindow>>::error(window_create_result);
		}

		return Result<UniquePtr<IWindow>>::success(
				UniquePtr<IWindow>::from(
					move(window_create_result.value())));
	}

}

namespace arcane::linux::wayland {

	Window::Window(
			wl_display* display,
			wl_registry* registry,
			wl_surface* surface,
			xdg_wm_base* xdg_wm_base,
			xdg_surface* xdg_surface,
			xdg_toplevel* xdg_toplevel) :
		_wayland_display(display),
		_wayland_registry(registry),
		_wayland_surface(surface),
		_xdg_wm_base(xdg_wm_base),
		_xdg_surface(xdg_surface),
		_xdg_toplevel(xdg_toplevel) { }

	Window::~Window() {
		wl_surface_destroy(_wayland_surface);
		wl_display_disconnect(_wayland_display);
	}

}

#endif // AR_PLATFORM_OS_LINUX
