#pragma once

#include <executor/core/Native/channel.hpp>
#include <executor/core/Native/pipe.hpp>

class ReadPipeChannel final : public Channel {
public:
    ReadPipeChannel(Multiplexer& multiplexer, Pipe& pipe);
    void Read(std::span<char> buffer);
    void Complete(std::vector<std::int64_t>& ready);
    bool IsPending() const;
    void CheckError() const;
    virtual ~ReadPipeChannel() noexcept override;
private:
    Multiplexer& multiplexer_;
    Pipe& pipe_;
};