#include "md2html.hpp"

#include <cctype>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

namespace md2html {

namespace {

std::string trim_left(const std::string& s) {
    size_t i = 0;
    while (i < s.size() && std::isspace(static_cast<unsigned char>(s[i]))) {
        ++i;
    }
    return s.substr(i);
}

std::string trim_right(const std::string& s) {
    size_t i = s.size();
    while (i > 0 && std::isspace(static_cast<unsigned char>(s[i - 1]))) {
        --i;
    }
    return s.substr(0, i);
}

bool starts_with(const std::string& s, const std::string& prefix) {
    return s.size() >= prefix.size() && s.compare(0, prefix.size(), prefix) == 0;
}

bool is_horizontal_rule(const std::string& trimmed_line) {
    if (trimmed_line.size() < 3) {
        return false;
    }
    char marker = trimmed_line[0];
    if (marker != '-' && marker != '*' && marker != '_') {
        return false;
    }
    size_t count = 0;
    for (char c : trimmed_line) {
        if (c == marker) {
            ++count;
        } else if (!std::isspace(static_cast<unsigned char>(c))) {
            return false;
        }
    }
    return count >= 3;
}

bool is_blockquote(const std::string& trimmed_line, std::string& quote_text) {
    if (!trimmed_line.empty() && trimmed_line[0] == '>') {
        quote_text = (trimmed_line.size() > 1 && trimmed_line[1] == ' ')
                         ? trimmed_line.substr(2)
                         : trimmed_line.substr(1);
        return true;
    }
    return false;
}

bool is_unordered_item(const std::string& line, std::string& item_text) {
    std::string t = trim_left(line);
    if (t.size() >= 2 && (t[0] == '-' || t[0] == '*' || t[0] == '+') && t[1] == ' ') {
        item_text = t.substr(2);
        return true;
    }
    return false;
}

bool is_ordered_item(const std::string& line, std::string& item_text) {
    std::string t = trim_left(line);
    size_t i = 0;
    while (i < t.size() && std::isdigit(static_cast<unsigned char>(t[i]))) {
        ++i;
    }
    if (i > 0 && i + 1 < t.size() && t[i] == '.' && t[i + 1] == ' ') {
        item_text = t.substr(i + 2);
        return true;
    }
    return false;
}

int heading_level(const std::string& line, std::string& heading_text) {
    size_t i = 0;
    while (i < line.size() && line[i] == '#') {
        ++i;
    }
    if (i >= 1 && i <= 6 && i < line.size() && line[i] == ' ') {
        heading_text = trim_right(line.substr(i + 1));
        return static_cast<int>(i);
    }
    return 0;
}

} // namespace

std::string escape_html(const std::string& text) {
    std::string out;
    out.reserve(text.size());
    for (char c : text) {
        switch (c) {
            case '&':  out += "&amp;"; break;
            case '<':  out += "&lt;"; break;
            case '>':  out += "&gt;"; break;
            case '"':  out += "&quot;"; break;
            default:   out += c; break;
        }
    }
    return out;
}

std::string parse_inline(const std::string& text) {
    std::string out;
    out.reserve(text.size() * 2);

    size_t i = 0;
    const size_t n = text.size();

    while (i < n) {
        // Inline code: `code`
        if (text[i] == '`') {
            size_t end = text.find('`', i + 1);
            if (end != std::string::npos) {
                out += "<code>" + escape_html(text.substr(i + 1, end - (i + 1))) + "</code>";
                i = end + 1;
                continue;
            }
        }

        // Link: [label](url)
        if (text[i] == '[') {
            size_t close_bracket = text.find(']', i + 1);
            if (close_bracket != std::string::npos &&
                close_bracket + 1 < n && text[close_bracket + 1] == '(') {
                size_t close_paren = text.find(')', close_bracket + 2);
                if (close_paren != std::string::npos) {
                    std::string label = text.substr(i + 1, close_bracket - (i + 1));
                    std::string url = text.substr(close_bracket + 2, close_paren - (close_bracket + 2));
                    out += "<a href=\"" + escape_html(url) + "\">" + parse_inline(label) + "</a>";
                    i = close_paren + 1;
                    continue;
                }
            }
        }

        // Bold: **text** or __text__
        if (i + 1 < n &&
            ((text[i] == '*' && text[i + 1] == '*') || (text[i] == '_' && text[i + 1] == '_'))) {
            std::string delim = text.substr(i, 2);
            size_t end = text.find(delim, i + 2);
            if (end != std::string::npos && end > i + 2) {
                out += "<strong>" + parse_inline(text.substr(i + 2, end - (i + 2))) + "</strong>";
                i = end + 2;
                continue;
            }
        }

        // Italic: *text* or _text_
        if (text[i] == '*' || text[i] == '_') {
            char delim = text[i];
            size_t end = text.find(delim, i + 1);
            if (end != std::string::npos && end > i + 1) {
                out += "<em>" + parse_inline(text.substr(i + 1, end - (i + 1))) + "</em>";
                i = end + 1;
                continue;
            }
        }

        out += escape_html(std::string(1, text[i]));
        ++i;
    }

    return out;
}

std::string convert_markdown_to_html(const std::string& markdown) {
    std::istringstream iss(markdown);
    std::ostringstream html;

    std::string line;
    bool in_code_block = false;
    bool in_ul = false;
    bool in_ol = false;
    bool in_blockquote = false;
    std::vector<std::string> paragraph_lines;

    auto flush_paragraph = [&]() {
        if (!paragraph_lines.empty()) {
            std::string combined;
            for (size_t idx = 0; idx < paragraph_lines.size(); ++idx) {
                if (idx > 0) combined += " ";
                combined += trim_right(paragraph_lines[idx]);
            }
            html << "<p>" << parse_inline(combined) << "</p>\n";
            paragraph_lines.clear();
        }
    };

    auto close_lists = [&]() {
        if (in_ul) {
            html << "</ul>\n";
            in_ul = false;
        }
        if (in_ol) {
            html << "</ol>\n";
            in_ol = false;
        }
    };

    auto close_blockquote = [&]() {
        if (in_blockquote) {
            html << "</blockquote>\n";
            in_blockquote = false;
        }
    };

    while (std::getline(iss, line)) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }

        std::string trimmed = trim_left(line);

        // Fenced code blocks ```
        if (starts_with(trimmed, "```")) {
            flush_paragraph();
            close_lists();
            close_blockquote();
            if (!in_code_block) {
                std::string lang = trim_right(trimmed.substr(3));
                in_code_block = true;
                if (!lang.empty()) {
                    html << "<pre><code class=\"language-" << escape_html(lang) << "\">";
                } else {
                    html << "<pre><code>";
                }
            } else {
                html << "</code></pre>\n";
                in_code_block = false;
            }
            continue;
        }

        if (in_code_block) {
            html << escape_html(line) << "\n";
            continue;
        }

        // Blank line
        if (trim_right(trimmed).empty()) {
            flush_paragraph();
            close_lists();
            close_blockquote();
            continue;
        }

        // Horizontal rule (---, ***, ___)
        if (is_horizontal_rule(trim_right(trimmed))) {
            flush_paragraph();
            close_lists();
            close_blockquote();
            html << "<hr>\n";
            continue;
        }

        // Blockquote (>)
        std::string quote_text;
        if (is_blockquote(trimmed, quote_text)) {
            flush_paragraph();
            close_lists();
            if (!in_blockquote) {
                html << "<blockquote>\n";
                in_blockquote = true;
            }
            html << "  <p>" << parse_inline(quote_text) << "</p>\n";
            continue;
        } else {
            close_blockquote();
        }

        // Headings (# to ######)
        std::string heading_content;
        int level = heading_level(trimmed, heading_content);
        if (level > 0) {
            flush_paragraph();
            close_lists();
            html << "<h" << level << ">" << parse_inline(heading_content) << "</h" << level << ">\n";
            continue;
        }

        // Unordered list items
        std::string item_text;
        if (is_unordered_item(line, item_text)) {
            flush_paragraph();
            if (in_ol) {
                html << "</ol>\n";
                in_ol = false;
            }
            if (!in_ul) {
                html << "<ul>\n";
                in_ul = true;
            }
            html << "  <li>" << parse_inline(item_text) << "</li>\n";
            continue;
        }

        // Ordered list items
        if (is_ordered_item(line, item_text)) {
            flush_paragraph();
            if (in_ul) {
                html << "</ul>\n";
                in_ul = false;
            }
            if (!in_ol) {
                html << "<ol>\n";
                in_ol = true;
            }
            html << "  <li>" << parse_inline(item_text) << "</li>\n";
            continue;
        }

        // Regular paragraph line
        close_lists();
        paragraph_lines.push_back(line);
    }

    if (in_code_block) {
        html << "</code></pre>\n";
    }
    flush_paragraph();
    close_lists();
    close_blockquote();

    return html.str();
}

} // namespace md2html

#ifndef MD2HTML_NO_MAIN
int main(int argc, char* argv[]) {
    std::string input;

    if (argc > 1) {
        std::ifstream file(argv[1], std::ios::in | std::ios::binary);
        if (!file) {
            std::cerr << "Error: could not open file '" << argv[1] << "'\n";
            return 1;
        }
        std::ostringstream buf;
        buf << file.rdbuf();
        input = buf.str();
    } else {
        std::ostringstream buf;
        buf << std::cin.rdbuf();
        input = buf.str();
    }

    std::cout << md2html::convert_markdown_to_html(input);
    return 0;
}
#endif
