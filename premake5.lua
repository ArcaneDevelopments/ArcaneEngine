newoption {
	trigger = 'headless',
	description = 'Build the project without any frontend logic'
}

workspace 'arcane'
	configurations { 'debug', 'release' }
	platforms { 'x86_64', 'arm64' }

	location './build'

	toolset 'gcc'

	include './arcane.core'
	include './arcane.editor'
	include './arcane.tests'
	include './arcane.server'

	-- filter 'not options:headless'
	-- 	include './arcane.graphics.vulkan'

	filter 'platforms:x86_64'
		architecture 'x86_64'
	
	filter 'platforms:arm64'
		architecture 'arm64'

	filter 'system:linux'
		include './arcane.backend.linux'
