#include "async_forge/Command.hpp"

#include <algorithm>
#include <cctype>
#include <sstream>

namespace async_forge {

namespace {

std::string toUpper(std::string value) {
    std::transform(
        value.begin(),
        value.end(),
        value.begin(),
        [](unsigned char c) {
            return static_cast<char>(std::toupper(c));
        });

    return value;
}

CommandType commandTypeFromWord(const std::string& word) {
    const std::string upper = toUpper(word);

    if (upper == "SET") {
        return CommandType::Set;
    }
    if (upper == "GET") {
        return CommandType::Get;
    }
    if (upper == "DEL") {
        return CommandType::Del;
    }
    if (upper == "EXISTS") {
        return CommandType::Exists;
    }

    return CommandType::Unknown;
}

bool hasNonWhitespace(const std::string& value) {
    return std::any_of(
        value.begin(),
        value.end(),
        [](unsigned char c) {
            return !std::isspace(c);
        });
}

std::string trimLeadingSpace(std::string value) {
    const auto firstNonSpace = std::find_if(
        value.begin(),
        value.end(),
        [](unsigned char c) {
            return !std::isspace(c);
        });

    value.erase(value.begin(), firstNonSpace);
    return value;
}

} // namespace

Command parseCommand(const std::string& input) {
    std::istringstream stream(input);

    std::string commandWord;
    stream >> commandWord;

    Command command;
    command.type = commandTypeFromWord(commandWord);

    switch (command.type) {
        case CommandType::Set: {
            stream >> command.key;

            std::string value;
            std::getline(stream, value);
            command.value = trimLeadingSpace(value);

            if (command.key.empty() || command.value.empty()) {
                command.type = CommandType::Unknown;
            }

            break;
        }

        case CommandType::Get:
        case CommandType::Del:
        case CommandType::Exists: {
            stream >> command.key;

            std::string extra;
            std::getline(stream, extra);

            if (command.key.empty() || hasNonWhitespace(extra)) {
                command.type = CommandType::Unknown;
                command.key.clear();
            }

            break;
        }

        case CommandType::Unknown:
            break;
    }

    return command;
}

} // namespace async_forge
