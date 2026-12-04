#pragma once

#include <string>

namespace md2html {

std::string escape_html(const std::string& text);
std::string parse_inline(const std::string& text);
std::string convert_markdown_to_html(const std::string& markdown);

} // namespace md2html
