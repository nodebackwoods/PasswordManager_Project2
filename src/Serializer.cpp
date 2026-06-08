#include "Serializer.h"

#include <sstream>

namespace passman {

std::string escapeField(const std::string& value) {
    std::string out;
    for (char c : value) {
        if (c == '\\') out += "\\\\";
        else if (c == '|') out += "\\p";
        else if (c == '\n') out += "\\n";
        else if (c == ',') out += "\\c";
        else out += c;
    }
    return out;
}

std::string unescapeField(const std::string& value) {
    std::string out;
    bool escaped = false;
    for (char c : value) {
        if (!escaped && c == '\\') {
            escaped = true;
            continue;
        }
        if (escaped) {
            if (c == 'p') out += '|';
            else if (c == 'n') out += '\n';
            else if (c == 'c') out += ',';
            else out += c;
            escaped = false;
        } else {
            out += c;
        }
    }
    if (escaped) out += '\\';
    return out;
}

std::vector<std::string> splitEscaped(const std::string& line) {
    std::vector<std::string> fields;
    std::string current;
    bool escaped = false;
    for (char c : line) {
        if (!escaped && c == '\\') {
            current += c;
            escaped = true;
            continue;
        }
        if (!escaped && c == '|') {
            fields.push_back(unescapeField(current));
            current.clear();
        } else {
            current += c;
        }
        escaped = false;
    }
    fields.push_back(unescapeField(current));
    return fields;
}

std::string joinEscaped(const std::vector<std::string>& fields) {
    std::ostringstream out;
    for (std::size_t i = 0; i < fields.size(); ++i) {
        if (i > 0) out << '|';
        out << escapeField(fields[i]);
    }
    return out.str();
}

std::vector<std::string> splitTags(const std::string& tagsLine) {
    std::vector<std::string> tags;
    std::string current;
    bool escaped = false;
    for (char c : tagsLine) {
        if (!escaped && c == '\\') {
            current += c;
            escaped = true;
            continue;
        }
        if (!escaped && c == ',') {
            if (!current.empty()) tags.push_back(unescapeField(current));
            current.clear();
        } else {
            current += c;
        }
        escaped = false;
    }
    if (!current.empty()) tags.push_back(unescapeField(current));
    return tags;
}

std::string joinTags(const std::vector<std::string>& tags) {
    std::ostringstream out;
    for (std::size_t i = 0; i < tags.size(); ++i) {
        if (i > 0) out << ',';
        out << escapeField(tags[i]);
    }
    return out.str();
}

} // namespace passman
