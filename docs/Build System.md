# Build system
The build system consists of two steps: generating the build scripts and building the projects.

## Generating the build scripts 
For a build script generator, [premake](premake.github.io) is used. It is a simple generator that can generate project files for Visual Studio, GNU Make, Xcode, CodeLite and more using the [Lua scripting engine](lua.org).

The repository has one root ```premake5.lua``` file that specifies the different build configurations and includes the needed projects. This is also the script that gets called when you run
```bash
premake5 gmake 
```
or when running any of the other premake actions. The engine currently only supports ```gmake``` for this, but will support other build systems in the future.

Each project also has it's own ```premake5.lua``` file that includes the necessary information to build that specific project (files, include directories, libraries, etc.). It also contains information like pre- and post-build commands.

When you run premake, it will generate the necessary project files in the ```Build``` directory of every project. The types of files it will generate depends on the action ran. For ```gmake```, these are Makefiles.

## Building the project
For building the project, use the build system you chose when calling ```premake5 {action}```.
For ```gmake``` this means running:
```bash
make -C ./Build config={build_configuration}
```
with ```{build_configuration}``` being ```debug``` or ```release```.
The engine should then fully build and generate binaries in ```{project_name}/Binaries/Output/{build_configuration}```.
