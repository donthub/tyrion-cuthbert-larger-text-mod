// Skipping text the player has read before (FR-UI-55). Engine-free parts: the
// store of read lines and the per-frame decision.
#pragma once
#include <string>
#include <unordered_set>

namespace ltm::skip {

// The lines the player has read in full, in any save or playthrough. Kept in
// `seen_lines.txt` in the mod folder: one line key per text line, appended when
// a line is first read. The file is never rewritten, so a crash can only lose
// the last, unfinished line.
class SeenLines {
  public:
    // Reads the file's text. Blank lines and a last line without a line break
    // (an interrupted write) are ignored.
    void load(const std::string &text);
    bool contains(const std::string &key) const { return keys_.count(key) != 0; }
    // Adds a key; true when it is new (and must be appended to the file).
    bool add(const std::string &key);
    size_t size() const { return keys_.size(); }

  private:
    std::unordered_set<std::string> keys_;
};

// The key of a line: the Yarn project and the line's id ("line:..."), so ids that
// repeat in different projects don't mix. An empty id has no key (empty).
// Keys never contain line breaks.
std::string line_key(const std::string &project, const std::string &text_id);

// What the dialogue controller shows this frame.
struct LineState {
    bool held = false;        // a skip input is held and the dialogue has the focus
    bool has_line = false;    // a line is shown
    bool seen = false;        // read in full before this line started
    bool no_skip = false;     // the line has the game's no-skip tag
    bool skippable_box = false;  // dialogue or narrator box (not the testimony)
    bool typing = false;      // the line is being revealed
    bool awaiting = false;    // the line takes the player's input (while revealed and after)
    bool can_continue = false;  // the game has a continuation for the line
    bool advanced = false;    // the mod already continued this line
};

enum class Action { None, FinishText, Advance };

// One step per frame, as the game handles A: while the line takes input, a
// reveal is finished first; once revealed, the game continues.
Action decide(const LineState &s);

}  // namespace ltm::skip
