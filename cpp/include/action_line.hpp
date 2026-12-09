#pragma once
#include <cstddef>
#include <string>
namespace meeting {
struct Proposal { std::string owner, action, due; std::size_t line=0; };
bool parse_action_line(const std::string& line, std::size_t line_number, Proposal& out);
}
