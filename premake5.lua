workspace "Arcane Engine"
	configurations { "Debug", "Release" }
	location "./Build"

	include "./Arcane.Core"

	filter "system:windows"
		include "./Arcane.Backend.Windows"

	filter "system:linux"
		include "./Arcane.Backend.Linux"
