project "Arcane.Backend.Linux"
	kind "StaticLib"
	location "./Build"

	language "C++"
	cppdialect "C++20"

	targetdir "./Binaries/Output/%{cfg.buildcfg}/%{cfg.architecture}/"
	objdir "./Binaries/Intermediate/%{cfg.buildcfg}/%{cfg.architecture}/"
	
	stl "None"
	warnings "Extra"

	files {
		"./Source/**.cpp"
	}

	includedirs {
		"%{wks.location}/../Arcane.Core/Source",
		"./Source"
	}

	filter "configurations:Debug"
		defines {
			"AR_PLATFORM_BUILD_CONFIG_DEBUG=1"
		}
		symbols "On"

	filter "configurations:Release"
		defines {
			"AR_PLATFORM_BUILD_CONFIG_RELEASE=1"
		}
		optimize "Speed"

	filter "system:linux"
		buildoptions { "-pthread" }
		linkoptions { "-pthread" }
