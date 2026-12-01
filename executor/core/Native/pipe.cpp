#include <executor/core/Native/pipe.hpp>
#include <utilities/string.hpp>
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <Windows.h>

Pipe::Pipe(std::size_t read_buffer_size, std::size_t write_buffer_size) {
    if (read_buffer_size >= std::numeric_limits<DWORD>::max() || write_buffer_size >= std::numeric_limits<DWORD>::max()) {
        throw std::invalid_argument("Buffer sizes must be less than the maximum DWORD value");
    }
    BOOL ok = ::CreatePipe(
        reinterpret_cast<HANDLE*>(&read_handle_),
        reinterpret_cast<HANDLE*>(&write_handle_),
        nullptr,
        static_cast<DWORD>(read_buffer_size)
    );
    if (!ok) {
        throw std::system_error(::GetLastError(), std::system_category());
    }
}

Pipe::Pipe(std::string name, std::size_t read_buffer_size, std::size_t write_buffer_size) {
    if (name.empty()) {
        throw std::invalid_argument("Pipe name cannot be empty");
    }
    if (read_buffer_size == 0 || write_buffer_size == 0) {
        throw std::invalid_argument("Buffer sizes must be greater than zero");
    }
    if (read_buffer_size >= std::numeric_limits<DWORD>::max() || write_buffer_size >= std::numeric_limits<DWORD>::max()) {
        throw std::invalid_argument("Buffer sizes must be less than the maximum DWORD value");
    }
    std::wstring wname = utilities::Utf8ToUtf16(name);
    HANDLE h = ::CreateNamedPipeW(
        wname.c_str(),
        PIPE_ACCESS_DUPLEX | FILE_FLAG_OVERLAPPED,
        PIPE_TYPE_MESSAGE | PIPE_READMODE_MESSAGE | PIPE_WAIT,
        PIPE_UNLIMITED_INSTANCES,
        static_cast<DWORD>(read_buffer_size),
        static_cast<DWORD>(write_buffer_size),
        0,
        nullptr
    );
    if (h == INVALID_HANDLE_VALUE) {
        throw std::system_error(::GetLastError(), std::system_category());
    }
    read_handle_ = reinterpret_cast<std::uintptr_t>(h);
    write_handle_ = reinterpret_cast<std::uintptr_t>(h);
}

std::expected<std::size_t, std::error_code> Pipe::Read(std::span<char> buffer) noexcept {
    auto ok = ::ReadFile(
        reinterpret_cast<HANDLE>(read_handle_),
        buffer.data(),
        static_cast<DWORD>(buffer.size()),
        nullptr,
        nullptr
    );
    if (!ok) {
        return std::unexpected(std::error_code(::GetLastError(), std::system_category()));
    }
    return buffer.size();
}

std::expected<std::size_t, std::error_code> Pipe::Write(std::span<const char> buffer) noexcept {
    auto ok = ::WriteFile(
        reinterpret_cast<HANDLE>(write_handle_),
        buffer.data(),
        static_cast<DWORD>(buffer.size()),
        nullptr,
        nullptr
    );
    if (!ok) {
        return std::unexpected(std::error_code(::GetLastError(), std::system_category()));
    }
    return buffer.size();
}

Pipe::~Pipe() noexcept {
    // We throw exception if pipe creation fails, so read_handle_ and write_handle_ are always valid here.
    if (read_handle_ != write_handle_) {
        ::CloseHandle(reinterpret_cast<HANDLE>(read_handle_));
        ::CloseHandle(reinterpret_cast<HANDLE>(write_handle_));
    } else {
        ::CloseHandle(reinterpret_cast<HANDLE>(read_handle_));
    }
}