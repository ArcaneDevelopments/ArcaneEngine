#include <xdg-shell-client-protocol.h>
#if !defined(AR_BACKEND_LINUX_BACKEND_LINUX_WAYLAND_WINDOW_HPP_)
#define AR_BACKEND_LINUX_BACKEND_LINUX_WAYLAND_WINDOW_HPP_ 1

#include <arcane/core/platform.hpp>

#if defined(AR_PLATFORM_OS_LINUX)

#include <arcane/core/core.hpp>
#include <arcane/system/window.hpp>

#include <wayland-client.h>
#include <xdg-shell-client-protocol.h>

namespace arcane::linux::wayland {

	struct State {
		wl_shm* shm;	
		wl_compositor* compositor;
		struct xdg_wm_base* xdg_wm_base;
	};

	class Window : public IWindow {
	public:
		Window();
		Window(
				wl_display* wayland_display,
				wl_registry* wayland_registry,
				wl_surface* wayland_surface,
				xdg_wm_base* xdg_wm_base,
				xdg_surface* xdg_surface,
				xdg_toplevel* xdg_toplevel);
		~Window();

		

	private:
		wl_display* _wayland_display;
		wl_registry* _wayland_registry;
		wl_surface* _wayland_surface;

		xdg_wm_base* _xdg_wm_base;
		xdg_surface* _xdg_surface;
		xdg_toplevel* _xdg_toplevel;
	};

}

#endif // AR_PLATFORM_OS_LINUX

#endif // AR_BACKEND_LINUX_BACKEND_LINUX_WAYLAND_WINDOW_HPP_
