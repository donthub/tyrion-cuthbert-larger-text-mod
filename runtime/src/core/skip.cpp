#include "skip.h"

namespace ltm::skip {

void SeenLines::load(const std::string &text) {
    size_t start = 0;
    while (start < text.size()) {
        size_t end = text.find('\n', start);
        if (end == std::string::npos) break;  // unfinished last line
        std::string line = text.substr(start, end - start);
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (!line.empty()) keys_.insert(line);
        start = end + 1;
    }
}

bool SeenLines::add(const std::string &key) {
    if (key.empty()) return false;
    return keys_.insert(key).second;
}

std::string line_key(const std::string &project, const std::string &text_id) {
    if (text_id.empty()) return "";
    std::string key = project + "|" + text_id;
    for (char &c : key)
        if (c == '\n' || c == '\r') c = ' ';
    return key;
}

Action decide(const LineState &s) {
    if (!s.held || !s.has_line || !s.seen || s.no_skip || !s.skippable_box || s.advanced || !s.awaiting)
        return Action::None;
    if (s.typing) return Action::FinishText;
    return s.can_continue ? Action::Advance : Action::None;
}

}  // namespace ltm::skip
