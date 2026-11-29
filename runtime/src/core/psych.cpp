#include "psych.h"

#include <cstdint>
#include <cstdio>

namespace ltm::psych {

void Tracker::travel(const std::string &location) {
    location_ = location;
    pending_ = !location.empty();
}

void Tracker::loaded(const std::string &profile) {
    if (location_.empty() || profile.empty()) return;
    profiles_[location_] = profile;
}

void Tracker::cleared() {
    if (!location_.empty()) profiles_.erase(location_);
}

void Tracker::reset() {
    location_.clear();
    profiles_.clear();
    pending_ = false;
}

void Tracker::restore(const std::string &location, const std::string &profile) {
    reset();
    travel(location);
    loaded(profile);
}

std::string Tracker::check(bool bar_shown) {
    if (!pending_) return "";
    pending_ = false;
    if (bar_shown) return "";
    return here();
}

std::string Tracker::here() const {
    auto it = profiles_.find(location_);
    return it == profiles_.end() ? "" : it->second;
}

namespace {

// Tabs and line breaks would break the file's lines.
bool storable(const std::string &s) { return !s.empty() && s.find_first_of("\t\r\n") == std::string::npos; }

}  // namespace

void SavedBars::load(const std::string &text) {
    size_t start = 0;
    while (start < text.size()) {
        size_t end = text.find('\n', start);
        if (end == std::string::npos) break;  // unfinished last line
        std::string line = text.substr(start, end - start);
        start = end + 1;
        if (!line.empty() && line.back() == '\r') line.pop_back();
        size_t a = line.find('\t');
        size_t b = a == std::string::npos ? a : line.find('\t', a + 1);
        if (b == std::string::npos) continue;
        SavedBar bar{line.substr(a + 1, b - a - 1), line.substr(b + 1)};
        std::string key = line.substr(0, a);
        if (storable(key) && storable(bar.profile) && storable(bar.location)) bars_[key] = bar;
    }
}

const SavedBar *SavedBars::find(const std::string &key) const {
    auto it = bars_.find(key);
    return it == bars_.end() ? nullptr : &it->second;
}

std::string SavedBars::add(const std::string &key, const SavedBar &bar) {
    if (!storable(key) || !storable(bar.profile) || !storable(bar.location)) return "";
    const SavedBar *known = find(key);
    if (known && known->profile == bar.profile && known->location == bar.location) return "";
    bars_[key] = bar;
    return key + "\t" + bar.profile + "\t" + bar.location + "\n";
}

std::string save_key(const char16_t *chars, size_t count) {
    uint64_t h = 0xcbf29ce484222325ull;
    for (size_t i = 0; i < count; ++i) {
        uint16_t c = static_cast<uint16_t>(chars[i]);
        for (int byte = 0; byte < 2; ++byte) {
            h ^= static_cast<uint8_t>(c >> (8 * byte));
            h *= 0x100000001b3ull;
        }
    }
    char buf[17];
    std::snprintf(buf, sizeof(buf), "%016llx", static_cast<unsigned long long>(h));
    return buf;
}

}  // namespace ltm::psych
