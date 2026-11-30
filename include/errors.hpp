#pragma once

#include <stdexcept>
#include <string>

namespace FishRPC {

// 错误码
enum ErrorCode : int {
  kErrorOK = 0,
  kErrorMethodNotFound = 1,
  kErrorHandlerError = 2,
  kErrorTimeout = 3,
  kErrorConnectionClosed = 4,
  kErrorSerializeError = 5,
  kErrorParseError = 6,
  kErrorNotConnected = 7,
};

// RPC 层统一异常：可跨协程传播（配合 task<T> 的异常支持）
class RpcException : public std::runtime_error {
public:
  explicit RpcException(ErrorCode code, const std::string& message)
    : std::runtime_error(message), code_(code) {}

  ErrorCode code() const noexcept { return code_; }

private:
  ErrorCode code_;
};

} // namespace FishRPC
