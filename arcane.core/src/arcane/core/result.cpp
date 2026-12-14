#include "./result.hpp"

namespace arcane {

	Result<void> Result<void>::success() {
		Result<void> result;
		result._error_code = ErrorCode::NO_ERROR;

		return result;
	}

	Result<void> Result<void>::error(ErrorCode code) {
		Result<void> result;
		result._error_code = code;

		return result;
	}

}
