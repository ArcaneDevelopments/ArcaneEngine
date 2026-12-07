workspace "Arcane Engine"
	configurations { "Debug", "Release" }
	location "./Build"

	toolset "gcc"

	include "./Arcane.Core"
	include "./Arcane.Editor"
	include "./Arcane.Tests"

	filter "system:linux"
		include "./Arcane.Backend.Linux"
