#include "json_parser.h"
#include "errors.h"
#include "json_value.h"
#include <cctype>
#include <stdexcept>
#include <string>

namespace JsonParser {

JsonParser::JsonParser(std::string_view source_code)
    : m_source_code(source_code) {};

void JsonParser::skip_whitespace() {
  while (std::isspace(current())) {
    advance();
  }
};
char JsonParser::advance() {
  if (is_at_end()) {
    return '\0';
  }
  return m_source_code[m_current++];
};
char JsonParser::current() { return m_source_code[m_current]; }
bool JsonParser::is_at_end() { return m_current >= m_source_code.size(); };
JsonValue JsonParser::parse() {
  skip_whitespace();
  char c{current()};
  switch (c) {
  case '"':
    return JsonValue{handle_string()};
    break;
  default:
    throw NotImplemetedError();
  }
};
std::string JsonParser::handle_string() {
  consume('"', std::string("Expected an opening quotation mark.") + "Got: '" +
                   current() + "'");
  auto start{m_current};
  while (current() != '"') {
    advance();
    if (is_at_end() || current() == '\n') {
      throw std::runtime_error("Expected a closing quotation mark.");
    }
  }
  auto end{m_current};
  consume('"', std::string("Expected a closing quotation mark.") + "Got: '" +
                   current() + "'");

  auto sub_str{m_source_code.substr(start, end - start)};
  return sub_str;
};
void JsonParser::consume(char c, std::string_view msg) {
  if (current() != c) {
    throw std::runtime_error(msg.data());
  }
  advance();
}

JsonValue::Array JsonParser::handle_array() {
  JsonValue::Array output{};
  consume('[', "Expected an opening square bracket.");
  while (current() != ']') {
    if (current() == ',') {
      advance();
      skip_whitespace();
    }
    output.push_back(handle_string());
  }
  return output;
};

} // namespace JsonParser
