#include <executor/core/Native/waitable.hpp>

#include <algorithm>
#include <atomic>
#include <system_error>

#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <Windows.h>

struct Timer::Impl {
  static void CALLBACK Complete(PTP_CALLBACK_INSTANCE instance, void* context,
                                PTP_TIMER timer);

  ~Impl() {
    if (timer_ != nullptr) {
      CloseThreadpoolTimer(timer_);
    }
  }

  std::uintptr_t port_{0};
  std::uintptr_t key_{0};
  PTP_TIMER timer_{nullptr};
  std::atomic<DWORD> error_{ERROR_SUCCESS};
};

Timer::Timer(std::uintptr_t port, std::uintptr_t key)
    : impl_(std::make_unique<Impl>()) {
  impl_->port_ = port;
  impl_->key_ = key;
  impl_->timer_ = CreateThreadpoolTimer(Impl::Complete, impl_.get(), nullptr);
  if (impl_->timer_ == nullptr) {
    throw std::system_error(GetLastError(), std::system_category(),
                            "CreateThreadpoolTimer");
  }
}

Timer::~Timer() { Disarm(); }

void Timer::Arm(std::chrono::steady_clock::time_point due) {
  CheckError();
  const auto delay =
      (std::max)(std::chrono::duration_cast<std::chrono::nanoseconds>(
                     due - std::chrono::steady_clock::now()),
                 std::chrono::nanoseconds(100));
  LARGE_INTEGER relative;
  relative.QuadPart = -std::max<LONGLONG>(1, delay.count() / 100);
  FILETIME time{relative.LowPart, static_cast<DWORD>(relative.HighPart)};
  SetThreadpoolTimer(impl_->timer_, &time, 0, 0);
}

void Timer::Disarm() noexcept {
  SetThreadpoolTimer(impl_->timer_, nullptr, 0, 0);
  WaitForThreadpoolTimerCallbacks(impl_->timer_, TRUE);
}

void Timer::CheckError() const {
  const DWORD error = impl_->error_.load();
  if (error != ERROR_SUCCESS) {
    throw std::system_error(static_cast<int>(error), std::system_category(),
                            "PostQueuedCompletionStatus");
  }
}

void CALLBACK Timer::Impl::Complete(PTP_CALLBACK_INSTANCE, void* context,
                                    PTP_TIMER) {
  auto* impl = static_cast<Impl*>(context);
  if (!PostQueuedCompletionStatus(reinterpret_cast<HANDLE>(impl->port_), 0,
                                  static_cast<ULONG_PTR>(impl->key_), nullptr)) {
    impl->error_.store(GetLastError());
  }
}
