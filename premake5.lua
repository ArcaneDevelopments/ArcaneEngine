workspace "Arcane Engine"
	configurations { "Debug", "Release" }
	platforms { "x86_64", "arm64" }

	location "./Build"

	toolset "gcc"

	include "./Arcane.Core"
	include "./Arcane.Editor"
	include "./Arcane.Tests"

	filter "platforms:x86_64"
		architecture "x86_64"
	
	filter "platforms:arm64"
		architecture "aarch64"

	filter "system:linux"
		include "./Arcane.Backend.Linux"
