// Restoring the psychological profile bar after Move and after loading a save
// (FR-UI-56), a fix for a game bug. Engine-free part: which bar each location
// showed, which saves were made with a bar shown, and when to load it again.
#pragma once
#include <cstddef>
#include <map>
#include <string>
#include <unordered_map>

namespace ltm::psych {

// The game shows a person's profile bar when the story loads it
// (ProgressBars.LoadPsychProfileBar), usually in the dialogue on arriving at a
// location. Moving to another location destroys the bar, and on returning the
// story doesn't load it again. The tracker remembers the profile each location
// showed, keyed by the location moved to last, and asks for it again once
// after the player returns there.
class Tracker {
  public:
    // The player moved to `location` (empty: unknown).
    void travel(const std::string &location);
    // The game loaded the profile bar of `profile` here.
    void loaded(const std::string &profile);
    // The game removed the bar or showed another bar here: nothing to restore.
    void cleared();
    // A game was loaded or started: everything is forgotten.
    void reset();
    // A save made at `location` with the bar of `profile` shown was loaded:
    // everything else is forgotten and the bar is asked for once, as after a
    // return there.
    void restore(const std::string &location, const std::string &profile);
    // Called while the investigation choice has the focus, i.e. after any
    // arrival dialogue. Once per arrival: the profile to load again (the
    // location had one and no bar is shown), otherwise empty.
    std::string check(bool bar_shown);
    // The profile shown at the current location, if any.
    std::string here() const;

    const std::string &location() const { return location_; }
    bool pending() const { return pending_; }

  private:
    std::string location_;
    std::map<std::string, std::string> profiles_;  // by location
    bool pending_ = false;                         // arrived, not checked yet
};

// The bar a save was made with.
struct SavedBar {
    std::string profile, location;
};

// The saves made while a profile bar was shown, by the key of the save's text:
// the game's save format has no place for this bar (its ProgressBarType knows
// only the Insight bar). Kept in `psych_saves.txt` in the mod folder, one save
// per line ("key<TAB>profile<TAB>location"), appended, never rewritten; the
// game's save files are never read or written.
class SavedBars {
  public:
    // Reads the file's text. Malformed lines and a last line without a line
    // break (an interrupted write) are ignored; a key's last line counts.
    void load(const std::string &text);
    const SavedBar *find(const std::string &key) const;
    // Records a save; the line to append to the file (with its line break), or
    // empty when nothing is new.
    std::string add(const std::string &key, const SavedBar &bar);
    size_t size() const { return bars_.size(); }

  private:
    std::unordered_map<std::string, SavedBar> bars_;
};

// The key of a save's text (UTF-16, as the game holds it): 16 hex digits of its
// 64-bit FNV-1a hash.
std::string save_key(const char16_t *chars, size_t count);

}  // namespace ltm::psych
