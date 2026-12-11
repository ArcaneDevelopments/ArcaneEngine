workspace "Arcane Engine"
	configurations { "Debug", "Release" }
	architecture { "x86_64", "ARM64" }

	location "./Build"

	toolset "gcc"

	include "./Arcane.Core"
	include "./Arcane.Editor"
	include "./Arcane.Tests"

	filter "system:linux"
		include "./Arcane.Backend.Linux"
