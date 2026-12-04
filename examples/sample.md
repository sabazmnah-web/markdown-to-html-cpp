# markdown-to-html-cpp

A lightweight **C++17** Markdown-to-HTML converter with *inline formatting*, `code`, and [GitHub](https://github.com).

> Clean, dependency-free C++17 parsing for everyday Markdown.

---

## Checklist

- Headings (`#` to `######`)
- Unordered and ordered lists
- Fenced code blocks with language classes

1. Create repository `markdown-to-html-cpp`
2. Upload project files
3. Build with CMake

```cpp
#include "md2html.hpp"
#include <iostream>

int main() {
    std::cout << md2html::convert_markdown_to_html("# Hello\n");
    return 0;
}
