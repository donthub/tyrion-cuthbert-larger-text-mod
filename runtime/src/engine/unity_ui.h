// The game implementation of ltm::Ui, backed by IL2CPP.
#pragma once
#include <cstdint>
#include <map>
#include <vector>

#include "../core/navigation.h"
#include "../core/ui.h"
#include "unity.h"

namespace ltm::engine {

struct UnityClasses {
    Class *Object = nullptr, *GameObject = nullptr, *Component = nullptr, *Transform = nullptr,
          *RectTransform = nullptr, *Behaviour = nullptr;
    Class *comp[static_cast<int>(Comp::Count)] = {};
    // Resolves everything; returns the names of missing classes.
    std::vector<std::string> resolve();
};

class UnityUi : public Ui {
  public:
    explicit UnityUi(const UnityClasses &classes) : k_(classes) {}

    // Handles returned to the core are pinned until end_call(), so the garbage
    // collector can't free a wrapper the core still refers to.
    void end_call();

    Handle find(Handle root, const std::string &path) override;
    std::string name(Handle go) override;
    void set_name(Handle go, const std::string &name) override;
    Handle parent(Handle go) override;
    int sibling_index(Handle go) override;
    int child_count(Handle go) override;
    Handle child(Handle go, int index) override;
    void set_parent(Handle go, Handle new_parent, int sibling_index) override;
    bool active_self(Handle go) override;
    bool active_in_hierarchy(Handle go) override;
    int instance_id(Handle go) override;
    bool alive(Handle go) override;
    void retain(Handle go) override;
    void release(Handle go) override;
    void set_active(Handle go, bool active) override;

    bool has(Handle go, Comp c) override;
    void add(Handle go, Comp c) override;
    void remove(Handle go, Comp c) override;
    double get(Handle go, Comp c, Prop p) override;
    void set(Handle go, Comp c, Prop p, double value) override;
    void set_color(Handle go, Comp c, const Rgba &color) override;
    Handle selected() override;

    RectData rect(Handle go) override;
    void set_rect(Handle go, const RectData &r) override;
    Vec2 rect_size(Handle go) override;
    Vec2 local_scale(Handle go) override;
    Bounds bounds_in(Handle go, Handle ref) override;

    Handle create(const std::string &name, Handle parent) override;
    Handle clone(Handle original, Handle parent, const std::string &name) override;
    void destroy(Handle go) override;

    Handle linked_text(Handle go) override;
    void set_linked_text(Handle go, Handle target) override;
    void update_text(Handle go, Comp c) override;
    const void *text_identity(Handle go, Comp c) override;
    std::string text(Handle go, Comp c) override;
    void show_text_until(Handle go, double read_time) override;
    int enum_value(Handle go, Comp c, Prop p, const std::string &member) override;
    void set_text(Handle go, const std::string &text) override;
    void set_dropdown_options(Handle go, const std::vector<std::string> &labels) override;
    std::string get_string(Handle go, Comp c, const std::string &field) override;
    void set_string(Handle go, Comp c, const std::string &field, const std::string &value) override;
    void set_strings(Handle go, Comp c, const std::string &field, const std::vector<std::string> &values) override;
    Handle holder() override;

    std::vector<std::string> settings_tabs(Handle menu) override;
    Handle settings_tab_prefab(Handle menu, const std::string &tab) override;
    void add_settings_tab(Handle menu, const std::string &tab, Handle prefab, Handle button) override;
    void remove_settings_tab(Handle menu, const std::string &tab) override;
    std::string current_settings_tab(Handle menu) override;
    Handle loaded_settings_tab(Handle menu) override;
    void set_settings_options(Handle tab, const std::vector<Handle> &options) override;

    // The GameObject a component belongs to.
    Handle game_object_of(Object *component);
    bool has_component(Object *game_object, Comp c) { return has(game_object, c); }

    // Directional navigation (FR-UI-51), outside the Ui interface: the core
    // only gets the plain facts (nav::Item).
    // Every enabled selectable in the scene (Selectable.allSelectablesArray).
    std::vector<Object *> all_selectables();
    // The first engine method or field navigation needs that this game build
    // lacks (stripped), or "" when all are there.
    std::string nav_missing();
    // Whether an active and enabled component `c` is on the selectable's object
    // or above it.
    bool inside(Object *selectable, Comp c);
    // The nearest active and enabled component `c` at or above `go`, nullptr
    // when none.
    Object *enclosing(Handle go, Comp c);
    // The same for a component reference: its GameObject, nullptr when none.
    Handle game_object_or_self(Object *component_or_object);
    // For a Save/Load slot button: the slot above or below it, empty or not,
    // wrapping at the ends of the list; nullptr for anything else.
    Object *save_slot_neighbour(Object *selectable, bool down);
    // For an entry of a GridLayoutGroup: the next entry in its row or column,
    // wrapping at the ends; nullptr for anything else.
    Object *grid_neighbour(Object *selectable, nav::Dir dir);
    // The root canvas that draws a selectable (its GameObject), nullptr when none.
    Handle root_canvas(Object *selectable);
    // A selectable's menu, rect, clipping and navigation settings, in `canvas`'s
    // space. Throws Mismatch for a selectable that is no UI object.
    nav::Item nav_item(Object *selectable, Handle canvas);

  private:
    Handle pin(Object *go);
    Object *transform(Handle go);
    Object *rect_transform(Handle go);
    Object *component(Handle go, Comp c);  // throws when missing
    Class *klass(Comp c);
    Object *settings_tab_array(Handle menu);
    struct NavClasses {
        Class *selectable = nullptr, *navigation = nullptr, *raycaster = nullptr, *rect_mask = nullptr,
              *mask = nullptr, *scroll = nullptr, *canvas = nullptr, *grid = nullptr;
    };
    const NavClasses &nav_classes();
    Object *active_component(Object *component, Class *c);

    const UnityClasses &k_;
    std::vector<il2cpp::GCHandle> temp_;
    std::map<Handle, std::pair<il2cpp::GCHandle, int>> retained_;
    Object *holder_ = nullptr;
    il2cpp::GCHandle holder_handle_ = 0;
    NavClasses nav_;
    Class *event_system_ = nullptr;
};

}  // namespace ltm::engine
