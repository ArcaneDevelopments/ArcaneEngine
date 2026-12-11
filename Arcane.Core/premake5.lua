project "Arcane.Core"
	kind "StaticLib"
	location "./Build"

	language "C++"
	cppdialect "C++20"

	targetdir "./Binaries/Output/%{cfg.buildcfg}/"
	objdir "./Binaries/Intermediate/%{cfg.buildcfg}/"
	
	stl "None"
	warnings "Extra"

	files {
		"./Source/**.cpp"
	}

	includedirs {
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

	filter "system:windows"
		links {
			"Arcane.Backend.Windows"
		}

	filter "system:linux"
		buildoptions { "-pthread" }
		linkoptions { "-pthread" }

		links {
			"Arcane.Backend.Linux"
		}
