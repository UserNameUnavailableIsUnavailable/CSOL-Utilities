#include <executor/core/Native/read_pipe_channel.hpp>
#include <executor/core/Native/multiplexer.hpp>

ReadPipeChannel::ReadPipeChannel(Multiplexer& multiplexer, Pipe& pipe) :
    Channel(ChannelType::kReadPipe),
    multiplexer_(multiplexer),
    pipe_(pipe)
{
    multiplexer_.AddChannel(this);
}

ReadPipeChannel::~ReadPipeChannel() noexcept {
    multiplexer_.DeleteChannel(this);
}

void ReadPipeChannel::Read(std::span<char> buffer) {
    
}