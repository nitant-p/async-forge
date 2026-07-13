#pragma once

#include <string>

namespace async_forge {

enum class CommandType {
    Set,
    Get,
    Del,
    Exists,
    Unknown
};

struct Command {
    CommandType type{CommandType::Unknown};
    std::string key;
    std::string value;
};

struct CommandResult {
    bool ok{false};
    std::string response;
};

Command parseCommand(const std::string& input);

} // namespace async_forge
