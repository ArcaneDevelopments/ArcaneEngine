project "Arcane.Editor"
	kind "ConsoleApp"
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
		"./Source",
		"%{wks.location}/../Arcane.Core/Source"
	}

	links {
		"Arcane.Backend.Linux",
		"Arcane.Core"
	}

	filter "system:windows"
