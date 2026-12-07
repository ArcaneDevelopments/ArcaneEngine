#include "./Result.hpp"

namespace Arcane {

	Result<void> Result<void>::Success() {
		Result<void> result;
		result.mErrorCode = ErrorCode::NO_ERROR;

		return result;
	}

	Result<void> Result<void>::Error(ErrorCode code, const C8* description) {
		U64 length = 0;
		for (length = 0; description[length] != 0; length++);
		if (length > MAX_ERROR_DESCRIPTION_LENGTH) length = MAX_ERROR_DESCRIPTION_LENGTH;

		Result<void> result;
		result.mErrorCode = code;
		for (U64 i = 0; i < length; i++) result.mErrorDescription[i] = description[i];	
		result.mErrorDescription[length] = 0;

		return result;
	}

}
