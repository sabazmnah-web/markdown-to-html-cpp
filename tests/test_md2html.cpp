#include "md2html.hpp"

#include <cassert>
#include <iostream>
#include <string>

int main() {
    // Headings
    assert(md2html::convert_markdown_to_html("# Title\n") == "<h1>Title</h1>\n");
    assert(md2html::convert_markdown_to_html("### Subheading\n") == "<h3>Subheading</h3>\n");

    // Bold, italic, inline code, and links
    assert(md2html::parse_inline("**bold** and *italic* and `x < 1`") ==
           "<strong>bold</strong> and <em>italic</em> and <code>x &lt; 1</code>");
    assert(md2html::parse_inline("[GitHub](https://github.com)") ==
           "<a href=\"https://github.com\">GitHub</a>");

    // Unordered & ordered lists
    std::string ul_html = md2html::convert_markdown_to_html("- Alpha\n- Beta\n");
    assert(ul_html == "<ul>\n  <li>Alpha</li>\n  <li>Beta</li>\n</ul>\n");

    std::string ol_html = md2html::convert_markdown_to_html("1. First\n2. Second\n");
    assert(ol_html == "<ol>\n  <li>First</li>\n  <li>Second</li>\n</ol>\n");

    // Fenced code block
    std::string code_html = md2html::convert_markdown_to_html("```cpp\nint x = 1;\n```\n");
    assert(code_html == "<pre><code class=\"language-cpp\">int x = 1;\n</code></pre>\n");

    // Blockquote and horizontal rule
    std::string quote_html = md2html::convert_markdown_to_html("> Note here\n\n---\n");
    assert(quote_html == "<blockquote>\n  <p>Note here</p>\n</blockquote>\n<hr>\n");

    std::cout << "All md2html tests passed.\n";
    return 0;
}
