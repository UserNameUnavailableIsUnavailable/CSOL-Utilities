#pragma once

#include <chrono>
#include <cstdint>
#include <memory>

class Waitable {
 public:
  virtual ~Waitable() = default;
  virtual void Arm(std::chrono::steady_clock::time_point due) = 0;
  virtual void Disarm() noexcept = 0;
};

class Timer final : public Waitable {
 public:
  Timer(std::uintptr_t port, std::uintptr_t key);
  ~Timer() override;
  Timer(const Timer&) = delete;
  Timer& operator=(const Timer&) = delete;
  void Arm(std::chrono::steady_clock::time_point due) override;
  void Disarm() noexcept override;
  void CheckError() const;

 private:
  struct Impl;
  std::unique_ptr<Impl> impl_;
};
