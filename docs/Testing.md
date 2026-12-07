# [#19](https://github.com/ArcaneDevelopments/ArcaneEngine/issues/19) Testing Framework

## Purpose
The engine has its own testing framework, ```Arcane.Tests```, so that every change to the engine can be checked automatically against what the code is required to do.
It serves three goals
* **Continuous integration**. The tests run as a plain console program with no interaction so a CI pipeline can build and run them on every push.
* **Specification by example**. Each test shows how a Core API is meant to behave, including how it must fail.
* **Compliance with technical requirements**. The tests verify that the code meets the requirements set for it, so a requirement is only met when a test proves it.

### Why a custom framework
The engine aims to take as few third-party dependencies as possible, so GoogleTest, Catch2 and doctest wer not options. The framework The framework is built only on what the engine already provides: the C standard library, the engine's own types (```C8```, ```I32```, ```U64```, etc.) and its ```Result<T>``` error type. This also fits the build settings, which compile the test project with ```stl "None"```.

## Building Blocks
```Arcane.Tests``` is a separate console application in the workspace. It links agains ```Arcane.Core``` and the platform backend, so tests call the engine exactly as a game or the editor would.

A test is a free function with the signature ```Result<void> function()```. It passes when it returns ```Result<void>::Success()``` and fails when it returns ```Result<void>::Error(description)```. Using ```Result<void>``` means tests report errors the same way the engine itself does.

## How a test runs
A test is registered and ran via a call to the macro ```AR_RUN_TEST```, the Test class then sets a marker using ```setjmp``` before calling the test function. The test function is then ran and checked.
If a test failed, the test's error description is printed to ```stderr``` and a failed test is added to the ```TestGroup```.
If the test crashed, a signal handler catches the signal and ```longjmp```'s back to the marker set by ```setjmp```, a failed test is added to the ```TestGroup``` and the signal description is printed to ```stderr```.
If a test passes, ```PASSED``` is printed to ```stdout``` and a passed test is added to the ```TestGroup```.

## Writing tests
Tests live in ```Arcane.Tests/Source/Arcane/Tests/```, one header and a source file per test group. The build system picks up every ```.cpp``` file under ```Source/``` automatically, so no build script changes are needed.

1. Create ```Tests/<Group>.hpp```. Declare a run function for the group that returns the amount of tests failed in the ```Arcane::Tests``` namespace and declare the separate test functions in the ```Arcane::Tests::<Group>``` namespace.
2. Create ```Tests/<Group>.cpp```. Write each test as a ```Result<void>``` function. Name it after the behaviour it proves, such as ```OnePlusOneIsTwo```, ```ValidInputSucceeds``` or ```InvalidInputFails```, bnecause the name is what the output shows.
3. In the run function, create a ```TestGroup```, call ```group.Begin()```, run each test with ```AR_RUN_TEST```, then call ```group.End()```.
4. Include the header in ```Entry.cpp``` and call the run function from ```main```.

### Example
```cpp
#include "./Example.hpp"
#include <Arcane/Test.hpp>

namespace Arcane::Tests {

    I32 RunExampleTests() {
        using namespace Example;

        TestGroup exampleTests{ "Example" };

        exampleTests.Begin();
        AR_RUN_TEST(exampleTests, ValidInputSucceeds);
        AR_RUN_TEST(exampleTests, InvalidInputFails);
        exampleTests.End();

        return exampleTests.FailedTestCount;
    }

    namespace Example {

        Result<void> ValidInputSucceeds() {
            Result<F32> n = Divide(4, 2); 

            if (n.IsError()) {
                return Result<void>::Error("4 is not divisible by 2.");
            }

            return Result<void>::Succeess();
        }

        Result<void> InvalidInputFails() {
            Result<F32> n = Divide(4, 0); 

            if (n.IsError()) return Result<void>::Success();

            return Result<void>::Error("4 is not divisible by 0.");
        }

    }

}
```

Tests that expect an error, like ```InvalidInputFails``` above, invert the check: the engine's error is the test's success. Give the failure a description so the output explains what went wrong.

## Building and Running
The tests build with the rest of the workspace, as described in [Build System](./Build System.md). From the repository root:
```bash
premake5 gmake
make -C ./Build config=debug # or config=release for release builds
./Arcane.Tests/Binaries/Output/Debug/Arcane.Tests # or ./Arcane.Tests/Binaries/Output/Release/Arcane.Tests for release builds
```

Each test group prints a header, one line per test and a summary. Passed tests go to ```stdout``` and failures and crashes go to ```stderr```. The program exists with exit code 0 when all tests have passed and exit code 1 when a test has failed. 
