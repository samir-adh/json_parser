#pragma once
#include "json_value.h"
#include <gtest/gtest_prod.h>
#include <string>
#include <string_view>

namespace JsonParser {
class JsonParser {
public:
  JsonParser(std::string_view source_code);
  JsonValue parse();

  void skip_whitespace();
  char advance();
  char current();
  bool is_at_end();
  std::string handle_string();
  JsonValue::Array handle_array();
  void consume(char c, std::string_view msg);
  // properties
  std::string m_source_code{};
  size_t m_current{};
};

} // namespace JsonParser
