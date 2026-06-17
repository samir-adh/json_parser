#include "json_value.h"
#include <variant>

namespace JsonParser {
	JsonValue::JsonValue(std::string value): value(value) {}; 
}