#pragma once

#include <optional>

#include "ui/screen.hpp"
#include "math/scratch.hpp"

namespace apps {

// Built-in help browser (tasks 2.27/2.28, spec §10): three tabs —
// function catalog (driven by math::catalog, the same table the parser
// registers from), per-screen key reference, and syntax notes. English
// ships in flash. A compatible French SD pack enables L to switch languages.
//
// Keys: LEFT/RIGHT switch tabs, UP/DOWN scroll, ESC exits.
// Type help or ? on HOME.
class HelpScreen : public ui::Screen {
public:
    void refresh_language();
    void on_activate() override;
    void on_deactivate() override;
    bool on_key(const platform::KeyEvent& ev) override;
    void render(gfx::Framebuffer& fb) override;
    const char* status_title(char* /*buf*/, std::size_t /*cap*/) const override { return "HELP"; }

private:
    std::optional<math::scratch::ComputeLease> lease_;
    bool have_pack_ = false;
    bool refresh_on_exit_ = false;
    int tab_ = 0;
    int scroll_ = 0;

    int line_count() const;
    int max_scroll() const;
};

HelpScreen& help_screen();

}  // namespace apps
