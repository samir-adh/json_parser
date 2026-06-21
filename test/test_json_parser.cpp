#include "../src/json_parser.h"
#include <gtest/gtest.h>
#include <string>
#include <vector>

namespace JsonParser {

TEST(JsonParserTest, test_skip_whitespace) {
  auto parser = JsonParser("   c");
  ASSERT_EQ(parser.current(), ' ');
  parser.skip_whitespace();
  ASSERT_EQ(parser.current(), 'c');
};

TEST(JsonParserTest, test_advance) {
  auto parser = JsonParser("ab");
  ASSERT_EQ(parser.advance(), 'a');
  ASSERT_EQ(parser.advance(), 'b');
  ASSERT_EQ(parser.advance(), '\0');
};

TEST(JsonParserTest, test_handle_string) {
  auto parser = JsonParser("\"hello world\"");
  auto output_string = parser.handle_string();
  ASSERT_EQ(output_string, std::string("hello world"));
}

TEST(JsonParserTest, test_handle_string_unclosed_qmark) {
  auto parser = JsonParser("\"hello world");
  ASSERT_THROW(parser.handle_string(), std::runtime_error);
}

TEST(JsonParserTest, test_handle_array) {
  auto parser = JsonParser("[\"hello\", \"world\"]");
  std::vector<std::string> expected_output{"hello", "world"};
  auto output = parser.handle_array();
  ASSERT_EQ(output.size(), expected_output.size());
  // for (size_t i = 0; i < output.size(); i++) {
  //   ASSERT_EQ(output[i].value, expected_output[i]);
  // }
}
} // namespace JsonParser
