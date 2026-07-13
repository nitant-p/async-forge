#pragma once

#include <string>

#include "async_forge/Command.hpp"
#include "async_forge/KeyValueStore.hpp"

namespace async_forge {

class CommandProcessor {
public:
    explicit CommandProcessor(KeyValueStore& store);

    CommandResult process(const std::string& input);
    CommandResult execute(const Command& command);

private:
    KeyValueStore& store_;
};

} // namespace async_forge
