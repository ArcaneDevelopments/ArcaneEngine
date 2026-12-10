#include "./File.hpp"
#include "Arcane/System/Memory.hpp"
#include "Arcane/Test.hpp"

#include <Arcane/System/File.hpp>
#include <cstdio>

namespace Arcane::Tests {

	I32 RunFileTests() {
		using namespace FileTests;

		TestGroup fileTests{ "File" };

		fileTests.Begin();
		AR_RUN_TEST(fileTests, NormalCreationAndDeletionSucceeds);	
		AR_RUN_TEST(fileTests, CreationWithExistentFileFails);	
		AR_RUN_TEST(fileTests, NormalOpeningSucceeds);	
		AR_RUN_TEST(fileTests, OpeningWithNonExistentFileFails);	
		AR_RUN_TEST(fileTests, NormalWritingAndReadingSucceeds);	
		AR_RUN_TEST(fileTests, NormalJumpingSucceeds);	
		fileTests.End();

		return fileTests.FailedTests;
	}

	namespace FileTests {

		constexpr StringView FILEPATH = String<>::CreateView("./Test.txt");
		constexpr StringView CONTENT = String<>::CreateView("Hello World!");

		Result<void> NormalCreationAndDeletionSucceeds() {
			Result<HeapAllocator> allocatorCreateResult = HeapAllocator::Create(1024 * 1024);
			AR_EXPECT_SUCCESS(allocatorCreateResult);

			HeapAllocator allocator = Move(allocatorCreateResult.GetValue());

			Result<UniquePtr<IFile>> fileCreateResult = IFile::Open(allocator, FILEPATH, IFile::AccessRights::READ_ONLY, IFile::CREATE_NEW);
			AR_EXPECT_SUCCESS(fileCreateResult);

			AR_ASSERT(IsFile(FILEPATH), ErrorCode::UNEXPECTED_VALUE, "File does not exist after successfull creation.");

			fileCreateResult.GetValue()->Close();

			Result<void> deleteResult = IFile::Delete(FILEPATH);
			AR_EXPECT_SUCCESS(deleteResult);
			
			AR_ASSERT(!IsFile(FILEPATH), ErrorCode::UNEXPECTED_VALUE, "File still exists.");

			return Result<void>::Success();
		}

		Result<void> CreationWithExistentFileFails() {
			Result<HeapAllocator> allocatorCreateResult = HeapAllocator::Create(1024 * 1024);
			AR_EXPECT_SUCCESS(allocatorCreateResult);

			HeapAllocator allocator = Move(allocatorCreateResult.GetValue());

			Result<UniquePtr<IFile>> fileCreateResult = IFile::Open(allocator, FILEPATH, IFile::AccessRights::READ_ONLY, IFile::CREATE_NEW);
			AR_EXPECT_SUCCESS(fileCreateResult);

			fileCreateResult.GetValue()->Close();

			Result<UniquePtr<IFile>> otherFileCreateResult = IFile::Open(allocator, FILEPATH, IFile::AccessRights::READ_ONLY, IFile::CREATE_NEW);
			AR_EXPECT_ERROR(otherFileCreateResult, ErrorCode::FILE_EXISTS);

			Result<void> deleteResult = IFile::Delete(FILEPATH);
			AR_EXPECT_SUCCESS(deleteResult);

			return Result<void>::Success();
		}

		Result<void> NormalOpeningSucceeds() {
			Result<HeapAllocator> allocatorCreateResult = HeapAllocator::Create(1024 * 1024);
			AR_EXPECT_SUCCESS(allocatorCreateResult);

			HeapAllocator allocator = Move(allocatorCreateResult.GetValue());

			Result<UniquePtr<IFile>> fileCreateResult = IFile::Open(allocator, FILEPATH, IFile::AccessRights::READ_WRITE, IFile::CREATE_NEW);
			AR_EXPECT_SUCCESS(fileCreateResult);

			fileCreateResult.GetValue()->Close();

			Result<UniquePtr<IFile>> fileOpenResult = IFile::Open(allocator, FILEPATH, IFile::AccessRights::READ_WRITE, 0);
			AR_EXPECT_SUCCESS(fileOpenResult);

			fileOpenResult.GetValue()->Close();

			Result<void> deleteResult = IFile::Delete(FILEPATH);
			AR_EXPECT_SUCCESS(deleteResult);

			return Result<void>::Success();
		}

		Result<void> OpeningWithNonExistentFileFails() {
			Result<HeapAllocator> allocatorCreateResult = HeapAllocator::Create(1024 * 1024);
			AR_EXPECT_SUCCESS(allocatorCreateResult);

			HeapAllocator allocator = Move(allocatorCreateResult.GetValue());

			Result<UniquePtr<IFile>> fileOpenResult = IFile::Open(allocator, FILEPATH, IFile::AccessRights::READ_ONLY, 0);
			AR_EXPECT_ERROR(fileOpenResult, ErrorCode::FILE_DOES_NOT_EXIST);

			return Result<void>::Success();
		}

		Result<void> NormalWritingAndReadingSucceeds() {
			Result<HeapAllocator> allocatorCreateResult = HeapAllocator::Create(1024 * 1024);
			AR_EXPECT_SUCCESS(allocatorCreateResult);

			HeapAllocator allocator = Move(allocatorCreateResult.GetValue());

			Result<UniquePtr<IFile>> fileCreateResult = IFile::Open(allocator, FILEPATH, IFile::AccessRights::READ_WRITE, IFile::CREATE_NEW);
			AR_EXPECT_SUCCESS(fileCreateResult);

			UniquePtr<IFile> file = Move(fileCreateResult.GetValue());
			AR_EXPECT_SUCCESS(file->Write(CONTENT.As<U8>()));
			AR_EXPECT_SUCCESS(file->Sync());
			AR_EXPECT_SUCCESS(file->Close());
			file.Release();

			Result<UniquePtr<IFile>> fileOpenResult = IFile::Open(allocator, FILEPATH, IFile::AccessRights::READ_ONLY, 0);
			AR_EXPECT_SUCCESS(fileOpenResult);

			Result<String<>> contentAllocateResult = String<>::Allocate(allocator, CONTENT.GetLength());
			AR_EXPECT_SUCCESS(contentAllocateResult);

			String<C8> content = Move(contentAllocateResult.GetValue());
			AR_EXPECT_SUCCESS(content.Resize(CONTENT.GetLength()));

			file = Move(fileOpenResult.GetValue());
			AR_EXPECT_SUCCESS(file->Read(content.GetSlice().As<U8>()));
			AR_EXPECT_SUCCESS(file->Sync());
			AR_EXPECT_SUCCESS(file->Close());

			AR_ASSERT(Compare(content.GetView(), CONTENT), ErrorCode::UNEXPECTED_VALUE, "File content is not the same as expected content.");

			Result<void> deleteResult = IFile::Delete(FILEPATH);
			AR_EXPECT_SUCCESS(deleteResult);

			return Result<void>::Success();
		}

		Result<void> ReadingWithInvalidAccessFails() {
			Result<HeapAllocator> allocatorCreateResult = HeapAllocator::Create(1024 * 1024);
			AR_EXPECT_SUCCESS(allocatorCreateResult);

			HeapAllocator allocator = Move(allocatorCreateResult.GetValue());

			Result<UniquePtr<IFile>> fileCreateResult = IFile::Open(allocator, FILEPATH, IFile::AccessRights::NONE, IFile::CREATE_NEW);
			AR_EXPECT_SUCCESS(fileCreateResult);

			Result<String<>> stringCreateResult = String<>::Allocate(allocator, 128);
			String<> string = Move(stringCreateResult.GetValue());

			UniquePtr<IFile> file = Move(fileCreateResult.GetValue());
			AR_EXPECT_ERROR(file->Read(string.GetSlice().As<U8>()), ErrorCode::NO_PERMISSION);
			
			return Result<void>::Success();
		}

		Result<void> WritingWithInvalidAccessFails() {
			Result<HeapAllocator> allocatorCreateResult = HeapAllocator::Create(1024 * 1024);
			AR_EXPECT_SUCCESS(allocatorCreateResult);

			HeapAllocator allocator = Move(allocatorCreateResult.GetValue());

			Result<UniquePtr<IFile>> fileCreateResult = IFile::Open(allocator, FILEPATH, IFile::AccessRights::READ_ONLY, IFile::CREATE_NEW);
			AR_EXPECT_SUCCESS(fileCreateResult);

			UniquePtr<IFile> file = Move(fileCreateResult.GetValue());
			AR_EXPECT_ERROR(file->Write(CONTENT.As<U8>()), ErrorCode::NO_PERMISSION);

			AR_EXPECT_SUCCESS(IFile::Delete(FILEPATH));

			return Result<void>::Success();
		}

		Result<void> NormalJumpingSucceeds() {
			Result<HeapAllocator> allocatorCreateResult = HeapAllocator::Create(1024 * 1024);
			AR_EXPECT_SUCCESS(allocatorCreateResult);

			HeapAllocator allocator = Move(allocatorCreateResult.GetValue());

			Result<UniquePtr<IFile>> fileCreateResult = IFile::Open(allocator, FILEPATH, IFile::AccessRights::WRITE_ONLY, IFile::CREATE_NEW);
			AR_EXPECT_SUCCESS(fileCreateResult);

			UniquePtr<IFile> file = Move(fileCreateResult.GetValue());
			AR_EXPECT_SUCCESS(file->Write(CONTENT.As<U8>()));
			AR_EXPECT_SUCCESS(file->Sync());
			AR_EXPECT_SUCCESS(file->Close());
			file.Release();

			Result<UniquePtr<IFile>> fileOpenResult = IFile::Open(allocator, FILEPATH, IFile::AccessRights::READ_ONLY, 0);
			AR_EXPECT_SUCCESS(fileOpenResult);

			file = Move(fileOpenResult.GetValue());

			Result<String<>> contentAllocateResult = String<>::Allocate(allocator, 5);
			AR_EXPECT_SUCCESS(contentAllocateResult);
			
			String<> content = Move(contentAllocateResult.GetValue());
			content.Resize(5);

			file->Jump(IFile::JumpOrigin::BEGIN, 6 * sizeof(C8));
			file->Read(content.GetSlice().As<U8>());
			file->Close();
			file.Release();

			const StringView expectedContent = String<>::CreateView("World");			
			AR_ASSERT(Compare(content.GetView(), expectedContent), ErrorCode::UNEXPECTED_VALUE, "Content after jump is not the same as expected content.");

			AR_EXPECT_SUCCESS(IFile::Delete(FILEPATH));

			return Result<void>::Success();
		}


	}

}
