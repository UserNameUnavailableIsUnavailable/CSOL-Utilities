#pragma once

#include <cstdint>
#include <string>
#include <expected>
#include <system_error>
#include <span>

class Pipe {
public:
    Pipe(std::size_t read_buffer_size, std::size_t write_buffer_size); // anonymous
    explicit Pipe(std::string name, std::size_t read_buffer_size, std::size_t write_buffer_size); // named
    ~Pipe() noexcept;
    std::expected<std::size_t, std::error_code> Read(std::span<char> buffer) noexcept;
    std::expected<std::size_t, std::error_code> Write(std::span<const char> buffer) noexcept;
    std::uintptr_t read_handle() const noexcept { return read_handle_; }
    std::uintptr_t write_handle() const noexcept { return write_handle_; }

private:
    std::uintptr_t read_handle_;
    std::uintptr_t write_handle_;
};