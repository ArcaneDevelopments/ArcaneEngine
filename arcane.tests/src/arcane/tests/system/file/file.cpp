#include "./file.hpp"

#include <arcane/system/allocator.hpp>

#include <arcane/system/file.hpp>

namespace arcane::tests {

	i32 run_file_tests() {
		using namespace file_tests;

		TestGroup file_tests{ "File" };

		file_tests.begin();
		AR_RUN_TEST(file_tests, normal_creation_and_deletion_succeeds);	
		AR_RUN_TEST(file_tests, creation_with_existent_file_fails);	
		AR_RUN_TEST(file_tests, normal_opening_succeeds);	
		AR_RUN_TEST(file_tests, opening_with_non_existent_file_fails);	
		AR_RUN_TEST(file_tests, normal_writing_and_reading_succeeds);	
		AR_RUN_TEST(file_tests, reading_with_invalid_access_fails);
		AR_RUN_TEST(file_tests, writing_with_invalid_access_fails);
		AR_RUN_TEST(file_tests, normal_jumping_succeeds);	
		file_tests.end();

		return file_tests.failed_test_count;
	}

	namespace file_tests {

		constexpr StringView NON_EXISTENT_FILEPATH = String<>::view_of("./Arcane.Tests/res/files/test-create.txt");
		constexpr StringView EXISTENT_FILEPATH = String<>::view_of("./Arcane.Tests/res/files/test-open.txt");
		constexpr StringView CONTENT = String<>::view_of("Hello World!");

		Result<void> normal_creation_and_deletion_succeeds() {
			Result<HeapAllocator> allocator_create_result = HeapAllocator::create(1024 * 1024);
			AR_EXPECT_SUCCESS(allocator_create_result);

			HeapAllocator allocator = move(allocator_create_result.value());

			Result<UniquePtr<IFile>> file_create_result = IFile::open(allocator, NON_EXISTENT_FILEPATH, IFile::AccessRights::READ_ONLY, IFile::CREATE_NEW);
			AR_EXPECT_SUCCESS(file_create_result);

			AR_ASSERT(is_file(NON_EXISTENT_FILEPATH), ErrorCode::UNEXPECTED_VALUE);

			file_create_result.value()->close();

			Result<void> remove_result = IFile::remove(NON_EXISTENT_FILEPATH);
			AR_EXPECT_SUCCESS(remove_result);
			
			AR_ASSERT(!is_file(NON_EXISTENT_FILEPATH), ErrorCode::UNEXPECTED_VALUE);

			return Result<void>::success();
		}

		Result<void> creation_with_existent_file_fails() {
			Result<HeapAllocator> allocator_create_result = HeapAllocator::create(1024 * 1024);
			AR_EXPECT_SUCCESS(allocator_create_result);

			HeapAllocator allocator = move(allocator_create_result.value());

			Result<UniquePtr<IFile>> other_file_create_result = IFile::open(allocator, EXISTENT_FILEPATH, IFile::AccessRights::READ_ONLY, IFile::CREATE_NEW);
			AR_EXPECT_ERROR(other_file_create_result, ErrorCode::FILE_EXISTS);

			return Result<void>::success();
		}

		Result<void> normal_opening_succeeds() {
			Result<HeapAllocator> allocator_create_result = HeapAllocator::create(1024 * 1024);
			AR_EXPECT_SUCCESS(allocator_create_result);

			HeapAllocator allocator = move(allocator_create_result.value());

			Result<UniquePtr<IFile>> file_open_result = IFile::open(allocator, EXISTENT_FILEPATH, IFile::AccessRights::READ_WRITE, 0);
			AR_EXPECT_SUCCESS(file_open_result);

			file_open_result.value()->close();

			return Result<void>::success();
		}

		Result<void> opening_with_non_existent_file_fails() {
			Result<HeapAllocator> allocator_create_result = HeapAllocator::create(1024 * 1024);
			AR_EXPECT_SUCCESS(allocator_create_result);

			HeapAllocator allocator = move(allocator_create_result.value());

			Result<UniquePtr<IFile>> file_open_result = IFile::open(allocator, NON_EXISTENT_FILEPATH, IFile::AccessRights::READ_ONLY, 0);
			AR_EXPECT_ERROR(file_open_result, ErrorCode::FILE_DOES_NOT_EXIST);

			return Result<void>::success();
		}

		Result<void> normal_writing_and_reading_succeeds() {
			Result<HeapAllocator> allocator_create_result = HeapAllocator::create(1024 * 1024);
			AR_EXPECT_SUCCESS(allocator_create_result);

			HeapAllocator allocator = move(allocator_create_result.value());

			Result<UniquePtr<IFile>> file_create_result = IFile::open(allocator, NON_EXISTENT_FILEPATH, IFile::AccessRights::READ_WRITE, IFile::CREATE_NEW);
			AR_EXPECT_SUCCESS(file_create_result);

			UniquePtr<IFile> file = move(file_create_result.value());
			AR_EXPECT_SUCCESS(file->write(CONTENT.as<u8>()));
			AR_EXPECT_SUCCESS(file->sync());
			AR_EXPECT_SUCCESS(file->close());
			file.release();

			Result<UniquePtr<IFile>> file_open_result = IFile::open(allocator, NON_EXISTENT_FILEPATH, IFile::AccessRights::READ_ONLY, 0);
			AR_EXPECT_SUCCESS(file_open_result);

			Result<String<>> content_allocate_result = String<>::allocate(allocator, CONTENT.length());
			AR_EXPECT_SUCCESS(content_allocate_result);

			String<c8> content = move(content_allocate_result.value());
			AR_EXPECT_SUCCESS(content.resize(CONTENT.length()));

			file = move(file_open_result.value());
			AR_EXPECT_SUCCESS(file->read(content.slice().as<u8>()));
			AR_EXPECT_SUCCESS(file->sync());
			AR_EXPECT_SUCCESS(file->close());

			AR_ASSERT(compare(content.view(), CONTENT), ErrorCode::UNEXPECTED_VALUE);

			Result<void> remove_result = IFile::remove(NON_EXISTENT_FILEPATH);
			AR_EXPECT_SUCCESS(remove_result);

			return Result<void>::success();
		}

		Result<void> reading_with_invalid_access_fails() {
			Result<HeapAllocator> allocator_create_result = HeapAllocator::create(1024 * 1024);
			AR_EXPECT_SUCCESS(allocator_create_result);

			HeapAllocator allocator = move(allocator_create_result.value());

			Result<UniquePtr<IFile>> file_open_result = IFile::open(allocator, EXISTENT_FILEPATH, IFile::AccessRights::WRITE_ONLY, 0);
			AR_EXPECT_SUCCESS(file_open_result);

			UniquePtr<IFile> file = move(file_open_result.value());

			Result<String<>> string_create_result = String<>::allocate(allocator, 128);
			String<> string = move(string_create_result.value());
			string.resize(64);

			Result<u64> read_result = file->read(string.slice().as<u8>());
			AR_EXPECT_ERROR(read_result, ErrorCode::NO_PERMISSION);
			
			return Result<void>::success();
		}

		Result<void> writing_with_invalid_access_fails() {
			Result<HeapAllocator> allocator_create_result = HeapAllocator::create(1024 * 1024);
			AR_EXPECT_SUCCESS(allocator_create_result);

			HeapAllocator allocator = move(allocator_create_result.value());

			Result<UniquePtr<IFile>> file_open_result = IFile::open(allocator, EXISTENT_FILEPATH, IFile::AccessRights::READ_ONLY, 0);
			AR_EXPECT_SUCCESS(file_open_result);

			UniquePtr<IFile> file = move(file_open_result.value());
			AR_EXPECT_ERROR(file->write(CONTENT.as<u8>()), ErrorCode::NO_PERMISSION);

			return Result<void>::success();
		}

		Result<void> normal_jumping_succeeds() {
			Result<HeapAllocator> allocator_create_result = HeapAllocator::create(1024 * 1024);
			AR_EXPECT_SUCCESS(allocator_create_result);

			HeapAllocator allocator = move(allocator_create_result.value());

			Result<UniquePtr<IFile>> file_open_result = IFile::open(allocator, EXISTENT_FILEPATH, IFile::AccessRights::READ_ONLY, 0);
			AR_EXPECT_SUCCESS(file_open_result);

			UniquePtr<IFile> file = move(file_open_result.value());

			Result<String<>> content_allocate_result = String<>::allocate(allocator, 5);
			AR_EXPECT_SUCCESS(content_allocate_result);
			
			String<> content = move(content_allocate_result.value());
			content.resize(5);

			file->jump(IFile::JumpOrigin::BEGIN, 6 * sizeof(c8));
			file->read(content.slice().as<u8>());
			file->close();
			file.release();

			const StringView expected_content = String<>::view_of("World");			
			AR_ASSERT(compare(content.view(), expected_content), ErrorCode::UNEXPECTED_VALUE);

			return Result<void>::success();
		}


	}

}
