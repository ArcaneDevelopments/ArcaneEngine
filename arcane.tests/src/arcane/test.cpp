#include "./test.hpp"

#include <csetjmp>
#include <signal.h>
#include <arcane/system/time.hpp>
#include <arcane/data/string.hpp>

#include <cstdio>

#define OUTPUT_COLOR_YELLOW(str) "\033[33m" str "\033[0m"
#define OUTPUT_COLOR_GREEN(str) "\033[32m" str "\033[0m"
#define OUTPUT_COLOR_RED(str) "\033[31m" str "\033[0m"

namespace arcane {

	std::jmp_buf g_restore_point; 

	StringView error_code_to_string(ErrorCode code) {
		switch (code) {
			case ErrorCode::NO_ERROR: return String<>::view_of("No error");
			case ErrorCode::INVALID_OBJECT: return String<>::view_of("Object is invalid");
			case ErrorCode::INVALID_ARGUMENT: return String<>::view_of("An argument is invalid");
			case ErrorCode::UNREACHABLE: return String<>::view_of("Reached an unreachable state");
			case ErrorCode::UNEXPECTED_VALUE: return String<>::view_of("An assertion failed");
			case ErrorCode::OUT_OF_MEMORY: return String<>::view_of("Out of memory");
			case ErrorCode::SYSTEM_ERROR: return String<>::view_of("An unknown system error occurred.");
			case ErrorCode::NO_PERMISSION: return String<>::view_of("No permission");
			case ErrorCode::FILE_EXISTS: return String<>::view_of("File already exists");
			case ErrorCode::FILE_DOES_NOT_EXIST: return String<>::view_of("File does not exist");
			case ErrorCode::FILE_IN_USE: return String<>::view_of("File is in use by another program");
			case ErrorCode::DEADLOCK: return String<>::view_of("A deadlock has been detected");
			default: return String<>::view_of("Unknown error");
		}
	}

	void signal_handler(int sig) {
		signal(sig, &signal_handler);
		longjmp(g_restore_point, sig);
	}

	TestGroup::TestGroup(const c8* name) : test_count(0), passed_test_count(0), failed_test_count(0) {
		u64 length = 0;
		for (; name[length] != 0; length++);

		if (length > MAX_TEST_GROUP_NAME_LENGTH) return;

		for (u64 i = 0; i < length; i++) this->name[i] = name[i];
		this->name[length] = 0;
	}

	void TestGroup::begin() {
		std::printf("\n" OUTPUT_COLOR_YELLOW("TEST GROUP") ": %s\n", name);
	}

	void TestGroup::end() {
		std::printf(OUTPUT_COLOR_YELLOW("TEST GROUP RESULTS") ": %u/%u tests passed.\n", passed_test_count, test_count);
	}

	Test::Test() { }

	Test::Test(TestGroup& group, const c8* name, const Function& function) {
		u64 length = 0;
		for (; name[length] != 0; length++);

		if (length > MAX_TEST_NAME_LENGTH) return; 

		for (u64 i = 0; i < length; i++) _name[i] = name[i];
		_name[length] = 0;

		_function = function;
		_group = &group;
		_group->test_count += 1;
	}

	Result<void> Test::run() {
		int faultCode = setjmp(g_restore_point);
		if (faultCode == 0) {
			Time begin = Time::now();
			Result<void> result = _function();
			Time end = Time::now();

			if (result.is_error()) {
				StringView error_code_description = error_code_to_string(result.error_code());
				std::fprintf(stderr, "* TEST " OUTPUT_COLOR_RED("FAILED") ": %s (%.4fms)\n\t%.*s\n", _name, (end.to_millis() - begin.to_millis()), static_cast<int>(error_code_description.length()), error_code_description.data());
				_group->failed_test_count += 1;
				return result;
			}

			_group->passed_test_count += 1;
			std::fprintf(stdout, "* TEST " OUTPUT_COLOR_GREEN("PASSED") ": %s (%.4fms)\n", _name, (end.to_millis() - begin.to_millis()));

			return result;
		} else {
			_group->failed_test_count += 1;
			switch (faultCode) {
				case SIGILL: { std::fprintf(stderr, "* TEST " OUTPUT_COLOR_RED("FAILED") ": %s -> SIGNAL: ILLEGAL INSTRUCTION!\n", _name); } break;
				case SIGTRAP: { std::fprintf(stderr, "* TEST " OUTPUT_COLOR_RED("FAILED") ":  %s -> SIGNAL: BREAKPOINT!\n", _name); } break;
				case SIGBUS: { std::fprintf(stderr, "* TEST " OUTPUT_COLOR_RED("FAILED") ":  %s -> SIGNAL: BUS ERROR!\n", _name); } break;
				case SIGSEGV: { std::fprintf(stderr, "* TEST " OUTPUT_COLOR_RED("FAILED") ":  %s -> SIGNAL: SEGMENTATION FAULT!\n", _name); } break;
				case SIGSTKFLT: { std::fprintf(stderr, "* TEST " OUTPUT_COLOR_RED("FAILED") ":  %s -> SIGNAL: STACK FAULT!\n", _name); } break;
				case SIGSYS: { std::fprintf(stderr, "* TEST " OUTPUT_COLOR_RED("FAILED") ":  %s -> SIGNAL: BAD SYSTEM CALL!\n", _name); } break;
				default: { std::fprintf(stderr, "* TEST " OUTPUT_COLOR_RED("FAILED") ":  %s -> UNKOWN SIGNAL: %d!\n", _name, faultCode); } break;
			}
			return Result<void>::error(ErrorCode::SYSTEM_ERROR);
		}
	}

}
