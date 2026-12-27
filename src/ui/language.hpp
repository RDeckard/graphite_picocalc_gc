#pragma once

#include "platform/boot_menu.hpp"

namespace ui {

// An explicit choice in HELP takes priority over the menu's default.
void load_language(platform::MenuLanguage initial = platform::MenuLanguage::kNone);
void toggle_language();
bool prefers_english();

// The pack reader supplies complete, NUL-terminated rows in the help
// scratch area. Only short messages outlive the help screen.
void clear_messages();
bool read_messages(const char* p, const char* end);

// For fixed UI strings only. Never pass user text or a printf format.
const char* tr(const char* text);

}  // namespace ui
