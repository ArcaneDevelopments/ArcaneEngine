project 'arcane.editor'
	kind 'ConsoleApp'
	location './build'

	language 'C++'
	cppdialect 'C++20'

	targetdir './bin/%{cfg.buildcfg}/%{cfg.architecture}/'
	objdir './bin-int/%{cfg.buildcfg}/%{cfg.architecture}/'

	stl 'None'
	warnings 'Extra'

	files {
		'./src/**.cpp'
	}

	includedirs {
		'./src',
		'%{wks.location}/../arcane.core/src'
	}

	links {
		'arcane.core',
		-- 'arcane.graphics.vulkan'
	}

	disablewarnings {
		'maybe-uninitialized'
	}

	filter 'configurations:debug'
		defines {
			'AR_PLATFORM_BUILD_CONFIG_DEBUG=1'
		}
		symbols 'On'

	filter 'configurations:release'
		defines {
			'AR_PLATFORM_BUILD_CONFIG_RELEASE=1'
		}
		optimize 'Speed'

	filter 'system:linux'
		buildoptions { '-pthread' }
		linkoptions { '-pthread' }

		links {
			'wayland-client',
			-- 'vulkan',
			'arcane.backend.linux'
		}
