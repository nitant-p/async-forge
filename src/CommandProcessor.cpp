#include "async_forge/CommandProcessor.hpp"

using namespace std;

namespace async_forge {

CommandProcessor::CommandProcessor(KeyValueStore& store)
    : store_(store) {
}

CommandResult CommandProcessor::process(const std::string& input) {
    const Command command = parseCommand(input);
    return execute(command);
}

CommandResult CommandProcessor::execute(const Command& command) {
    const string& key = command.key;
    const string& value = command.value;

    CommandResult commandResult;
    commandResult.response = "";

    switch (command.type) {
        case CommandType::Set: {
            store_.set(key, value);
            commandResult.ok = true;
            break;
        }

        case CommandType::Get: {
            optional<string> res = store_.get(key);
            if (res.has_value()) commandResult.response = res.value();
            else commandResult.response = "NOT_FOUND";
            commandResult.ok = true;
            break;
        }

        case CommandType::Del: {
            if (store_.erase(key)) {
                commandResult.ok = true;
                commandResult.response = "DELETED";
            } else {
                commandResult.ok = false;
                commandResult.response = "NOT_FOUND";
            }
            break;
        }

        case CommandType::Exists: {
            if (store_.exists(key)) {
                commandResult.ok = true;
                commandResult.response = "YES";
            } else {
                commandResult.ok = false;
                commandResult.response = "NO";
            }
            break;
        }

        case CommandType::Unknown: {
            commandResult.ok = false;
            break;
        }

    }

    return commandResult;
}

} // namespace async_forge
