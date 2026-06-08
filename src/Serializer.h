#ifndef PASSMAN_SERIALIZER_H
#define PASSMAN_SERIALIZER_H

#include <string>
#include <vector>

namespace passman {

std::string escapeField(const std::string& value);
std::string unescapeField(const std::string& value);
std::vector<std::string> splitEscaped(const std::string& line);
std::string joinEscaped(const std::vector<std::string>& fields);
std::vector<std::string> splitTags(const std::string& tagsLine);
std::string joinTags(const std::vector<std::string>& tags);

} // namespace passman

#endif
