#pragma once

#include <cstdint>
#include <executor/core/Native/types.hpp>
#include <executor/core/Native/waitable.hpp>
#include <queue>
#include <unordered_set>
#include <vector>

class Multiplexer;

class Channel {
 public:
  virtual ~Channel() = default;
  Channel(const Channel&) = delete;
  Channel& operator=(const Channel&) = delete;
  ChannelType type() const noexcept {
    return type_;
  }

 protected:
  explicit Channel(ChannelType type);
  const ChannelType type_;
};

class TimerChannel final : public Channel {
 public:
  explicit TimerChannel(Multiplexer& multiplexer);
  ~TimerChannel() override;
  void Sleep(std::int64_t task_id, std::chrono::milliseconds delay);
  void Complete(std::vector<std::int64_t>& ready);
  bool IsPending() const;
  void CheckError() const;

 private:
  struct Entry {
    std::chrono::steady_clock::time_point due;
    std::int64_t task_id;
  };
  struct Later {
    bool operator()(const Entry& left, const Entry& right) const;
  };
  Multiplexer& multiplexer_;
  Timer timer_;
  std::priority_queue<Entry, std::vector<Entry>, Later> tasks_;
  std::unordered_set<std::int64_t> task_ids_;
};
