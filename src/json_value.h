#pragma once

#include <string>
#include <unordered_map>
#include <variant>
#include <vector>
namespace JsonParser {
class JsonValue {
  public:
    using Array = std::vector<JsonValue>;
    using Object = std::unordered_map<std::string, JsonValue>;

    JsonValue(std::string value);

    std::variant<std::monostate, double, std::string, bool, Array, Object>
        value;
};
} // namespace JsonParser
