project "Arcane.Tests"
	kind "ConsoleApp"
	location "./Build"

	language "C++"
	cppdialect "C++20"

	targetdir "./Binaries/Output/%{cfg.buildcfg}/%{cfg.architecture}/"
	objdir "./Binaries/Intermediate/%{cfg.buildcfg}/%{cfg.architecture}/"
	
	warnings "Extra"

	files {
		"./Source/**.cpp"
	}

	includedirs {
		"./Source",
		"%{wks.location}/../Arcane.Core/Source"
	}

	links {
		"Arcane.Backend.Linux",
		"Arcane.Core"
	}

	filter "system:windows"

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
