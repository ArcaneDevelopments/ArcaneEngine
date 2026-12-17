os.mkdir('./generated')
local xml = 
	os.outputof('pkg-config --variable=pkgdatadir wayland-protocols') ..
	'/stable/xdg-shell/xdg-shell.xml'

os.execute(
	'wayland-scanner client-header ' ..
	xml .. ' ./generated/xdg-shell-client-protocol.h')

os.execute(
	'wayland-scanner private-code ' ..
	xml .. ' ./generated/xdg-shell-client-protocol.c')

project 'arcane.backend.linux'
	kind 'StaticLib'
	location './build'

	language 'C++'
	cppdialect 'C++20'

	targetdir './bin/%{cfg.buildcfg}/%{cfg.architecture}/'
	objdir './bin-int/%{cfg.buildcfg}/%{cfg.architecture}/'
	
	stl 'None'
	warnings 'Extra'

	files {
		'./src/**.cpp',
		'./generated/**.c'
	}

	includedirs {
		'%{wks.location}/../arcane.core/src',
		'./src',
		'./generated'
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
