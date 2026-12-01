#pragma once

#include <executor/core/Native/channel.hpp>
#include <executor/core/Native/pipe.hpp>

class PipeWriteChannel final : public Channel {
public:
    PipeWriteChannel(Multiplexer& multiplexer, Pipe& pipe);
    void Write(std::span<const char> buffer);
    void Complete(std::vector<std::int64_t>& ready);
    bool IsPending() const;
    void CheckError() const;
    ~PipeWriteChannel() override;  
private:
    Multiplexer& multiplexer_;
    Pipe& pipe_;
};
