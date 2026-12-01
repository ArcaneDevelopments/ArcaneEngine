# Platform Detection
The platform detection component detects what operating system, CPU architecture and compiler the engine is built on and defines the following macro's in the ```Platform.hpp``` file 

| Operating System | Macro                     |
|------------------|---------------------------|
| Linux            | ```AR_PLATFORM_OS_LINUX```|

| CPU Architecture | Macro                                |
|------------------|--------------------------------------|
| x86-64           | ```AR_PLATFORM_ARCHITECTURE_X86_64```|

| Compiler               | Macro                         |
|------------------------|-------------------------------|
| GNU Compiler Collection| ```AR_PLATFORM_COMPILER_GNU```|

If no supported platform is detected, any file that includes ```Platform.hpp``` will fail with a message indicating the operating system, CPU architecture or compiler is unsupported.
