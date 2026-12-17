project 'arcane.graphics.vulkan'
	kind 'StaticLib'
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
		'%{wks.location}/../arcane.core/src',
		'./src',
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
