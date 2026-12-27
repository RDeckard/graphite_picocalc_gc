#include "apps/help_screen.hpp"
#include "ui/language.hpp"

#include <cstdio>
#include <cstring>

#include "platform/storage.hpp"
#include "gfx/font.hpp"
#include "gfx/fonts/help8x16.h"
#include "ui/chrome.hpp"
#include "ui/screen_manager.hpp"
#include "math/catalog.hpp"

namespace apps {

namespace {

constexpr int kTabCount = 3;
const char* const kTabNames[kTabCount] = {"FUNC", "KEYS", "SYNTAX"};

// Content starts below BOTH the shared status bar (0..16) and the tab
// row (16..34). The tabs used to live inside the title bar; they moved
// down when this screen stopped hand-rolling that bar (#62), because the
// bar's own right-hand block and D26's health indicators leave no room
// for a tab strip beside them. 36 + 16*16 = 292, still clear of the
// softkey band at 300, so no help line was lost to the change.
constexpr int kTopY = 36;
constexpr int kTabY = 18;
constexpr int kLineH = 16;
constexpr int kVisibleLines = 16;  // kTopY + 16*16 = 280, above softkeys

// Lines starting with '#' render as green section headers.
const char* const kKeysLines[] = {
    "#CALCULATOR KEYS",
    "F1 EDIT  Y=, PAR, POL, SEQ",
    "F2 WIN   window settings",
    "F3 MODE  modes and boot menu",
    "F4 TRC   trace (opens graph)",
    "F5 GRPH  graph <-> table",
    "F6 APPS  Shift+F1 at HOME (or apps)",
    "HOME     back to home screen",
    "ESC      back / cancel edit",
    "Alt+P    screenshot (SD only)",
    "#COMMANDS (type on home)",
    "help (?) with SD pack, L toggles EN/FR",
    "settings lights and standby timer",
    "Alt+, dim  Alt+. brighten the LCD",
    "Alt+Space cycle the keyboard light",
    "standby  pause until ON/OFF",
    "poweroff save work before shutdown",
    "bootloader SD menu (F3 MODE)",
    "diag     diagnostics screen",
    "apps     launcher (or app, Shift+F1)",
    "files    SD at boot, else internal.",
    "  Restart to change drives.",
    "matrix   matrices   const   constants",
    "cas      CAS operations menu",
    "lists    data list editor",
    "stats    statistics (list/stat too)",
    "solve    numerical equation solver",
    "dist     distribution helper",
    "test     inference (infer ok)",
    "plot     stat plot setup",
    "calc     graph analysis menu",
    "py <stmt> run one line of",
    "         Python; state is kept",
    "cls      clear screen (keeps",
    "         input history)",
    "clrhist  erase all history",
    "#HOME",
    "UP       recall last entry",
    "UP/DOWN  walk input history",
    "Alt/Ctrl+UP/DOWN scroll view",
    "Alt+ENTER  decimal result;",
    "  on an empty line, redo the",
    "  last exact one as decimal",
    "#GRAPH",
    "F4 TRC   toggle trace",
    "F5 TBL   value table",
    "Alt+F5   split graph|table",
    "- / =    zoom out / in",
    "S / T    ZStandard / ZTrig",
    "F        ZoomFit (y to curves)",
    "Z        ZoomStat (stat plots)",
    "D / Q    ZDecimal / ZSquare",
    "B        ZBox (2-corner zoom)",
    "H        Shade(lower,upper);",
    "Y= 'S'   shade above/below",
    "L        toggle axis labels",
    "LT/RT    move trace cursor",
    "UP/DOWN  next curve (trace)",
    "F6 CALC  Shift+F1 except in SEQ",
    "Zero/min/max: two bounds,",
    "then a guess. Intersect:",
    "two curves, then a guess.",
    "ENTER confirms, ESC cancels",
    "#TABLE",
    "UP/DOWN  scroll rows",
    "LT/RT    scroll columns",
    "ENTER    add value (ASK mode)",
    "DEL      delete row (ASK)",
    "F2 SETP  table setup",
    "Alt+F5   split graph|table",
    "#SPLIT (graph|table)",
    "F5       switch focused pane",
    "Alt+F5 / ESC  back to full",
    "F4       trace (graph pane)",
    "trace <-> table row sync",
    "#EDITORS (Y=, PAR, POLAR, SEQ)",
    "ENTER    edit field",
    "SPACE    toggle enable",
    "DEL      clear field",
    "F5       graph",
    "#APPS (F6 or apps cmd)",
    "UP/DOWN  select app",
    "ENTER    open (1-9 also ok)",
    "ESC      back to home",
    "in an app, ESC returns to",
    "the launcher, HOME to home",
    "#NOTEPAD (Apps > Notepad)",
    "arrows   move cursor",
    "F2 SAVE  F3 LOAD  F4 NEW",
    "Save before LOAD or NEW.",
    "ESC      leave (twice if",
    "         unsaved)",
    "notes are .txt files in",
    "/picocalc/notes",
    "#FILES (files cmd)",
    "UP/DOWN  select entry",
    "ENTER    open folder, or",
    "         open a file in",
    "         its app",
    "LEFT/ESC up one folder;",
    "         ESC at the top",
    "         leaves",
    "HOME     leave from any",
    "         depth",
    "F2 CUT   mark for moving",
    "F3 MOVE  move it here",
    "F4 REN   rename",
    "F5 MKDIR new folder",
    "DEL  delete file or empty folder",
    "Y then ENTER deletes. N then ENTER",
    "or ESC cancels.",
    "#LIST EDITOR (lists cmd)",
    "arrows   move cell",
    "ENTER/type  edit or append",
    "DEL      delete row",
    "F6/F7 (Shift+F1/F2) sort",
    "F8 (Shift+F3) clear list",
    "#STATS (stats cmd)",
    "UP/DOWN  select row",
    "LT/RT    change value",
    "ENTER    calculate (last row)",
    "results: UP/DOWN scroll",
    "#DIST (dist cmd)",
    "LT/RT    distribution / fn",
    "ENTER    edit param field",
    "DEL      clear + edit empty",
    "ENTER    calculate (last row)",
    "result -> ans; call shown",
    "#TEST (test cmd)",
    "LT/RT    test / option cycle",
    "ENTER    edit field / calc",
    "Data/Stats source where avail",
    "#STAT PLOTS (plot cmd)",
    "3 slots: scatter, xy-line,",
    "histogram, box, norm prob",
    "draw with funcs on graph;",
    "Z on graph = ZoomStat",
    "#WINDOW / TABLE SETUP",
    "ENTER    edit value",
    "DEL      clear + edit empty",
    "#MODE (F3)",
    "LT/RT    change value",
    "ENTER    select or reboot",
    "USB BOOTSEL for USB flashing",
    "Bootloader (SD) opens the OS menu.",
    "Save notes and scripts with F2 first.",
    "Keep the same card. An OS switch",
    "backs up internal storage to SD.",
};
constexpr int kKeysCount = sizeof(kKeysLines) / sizeof(kKeysLines[0]);

const char* const kSyntaxLines[] = {
    "#CASE",
    "input is case-sensitive:",
    "functions, vars, commands",
    "are all lowercase",
    "#STORE",
    "expr->a     store result in a",
    "a-z except e and i, plus theta",
    "#CONSTANTS",
    "pi, e (Euler's number)",
    "e is not a variable; 1e10 or",
    "1E10 = scientific literal",
    "#VARIABLES",
    "a-z except e and i, theta, ans",
    "ans = last result",
    "#FACTORIAL",
    "n! or fac(n)",
    "#DISPLAY",
    "MODE > Display: FLOAT/FIX/",
    "SCI/ENG (eng: exp mult of 3)",
    "expr>frac shows a fraction",
    "(den <= 10000), >dec decimal",
    // Glyphs are written as 3-digit octal escapes (\214 = kGlyphSqrt 0x8C,
    // \177 = kGlyphPi 0x7F) so a following digit can't be swallowed into the
    // escape the way it would with \x — no string concatenation needed.
    "#EXACT FORMS",
    "Results with a closed form",
    "show in amber: sqrt(8) as",
    "2\2142, pi*2 as 2\177, 1/3, and",
    "sin(pi/3) = \2143/2 in RAD.",
    "Use >dec or Alt+ENTER.",
    "#ANGLE MODE",
    "MODE sets RADIAN or DEGREE;",
    "trig functions follow it",
    "#GRAPH MODES",
    "MODE > Graph mode:",
    "FUNC / PARAM / POLAR / SEQ",
    "PARAM plots X1T(t), Y1T(t)",
    "over Tmin..Tmax (see WINDOW)",
    "POLAR plots r(theta) over",
    "THmin..THmax; angle mode",
    "applies to theta",
    "SEQ plots u/v/w(n): e.g.",
    "u(n)=u(n-1)+1 with seed",
    "u(nMin); lags n-1, n-2;",
    "MODE > Seq plot: TIME/WEB",
    "#POWER",
    "At home, type standby or",
    "tap ON/OFF to pause.",
    "Tap ON/OFF to resume.",
    "settings sets lights and timeout.",
    "Alt+, dims. Alt+. brightens.",
    "LCD off is temporary. Stock BIOS",
    "stops at 16. Wake restores the",
    "last visible level.",
    "Alt+Space changes key lighting.",
    "Keys start unlit, resume on wake.",
    "F2 saves notes and scripts.",
    "Unsaved edits can block shutdown",
    "with a compatible BIOS (RD4+).",
    "Type poweroff at home",
    "or hold ON/OFF.",
    "#HISTORY",
    "UP on empty input recalls;",
    "UP/DOWN walks past entries",
    "#LISTS (l1..l6)",
    "{1,2,3}->l1  store a list",
    "l1+2*l2      element-wise",
    "{1,2,3}+2    literals too",
    "range(1,9)   list 1..9",
    "range(0,1,.1) with step",
    "sum/prod/length(l) scalar",
    "mean/median/stdev(l)",
    "args: l1..l6, range(...),",
    "{...} or any list expr",
    "sort_asc(l1) sorts in place",
    "cumsum(l1), delta_list(l1)",
    "seq(x^2,x,1,10,1)->l1",
    "#NAMED LISTS",
    "{1,2}->costs  creates it",
    "(2-5 chars, letter first)",
    "usable anywhere l1 works;",
    "editor: Alt+N new, Alt+R",
    "rename, Alt+X delete",
    "type list(s) for the editor",
    "#STATS (stat cmd)",
    "1-Var/2-Var over l1..l6,",
    "optional freq list (1-Var)",
    "10 regressions: Lin Quad",
    "Cubic Quart Ln Exp Pwr",
    "Logistic Sin Med-Med",
    "Store to fills a y slot",
    "with the fitted model",
    "#DISTRIBUTIONS (dist cmd)",
    "normal, t, chisq, f:",
    " _pdf, _cdf(lo,hi,..), _inv",
    "cdf is P(lo<=X<=hi); use",
    "-1e99/1e99 for open tails",
    "inv takes lower-tail area",
    "binomial, poisson,",
    "geometric: _pmf, _cdf(k..)",
    "k, n must be integers",
    "see FUNC tab for signatures",
};
constexpr int kSyntaxCount = sizeof(kSyntaxLines) / sizeof(kSyntaxLines[0]);

// Column where the function summary starts ("seq(f,v,lo,hi,st)" = 17
// chars is the widest signature; summaries then get ~20 chars).
constexpr int kSummaryCol = 19;

constexpr int kMaxColumns = (platform::kScreenW - 4) / 8;
constexpr char kFooter[] = "LT/RT:TAB  UP/DN:SCROLL  ESC:BACK";
constexpr int kFunction = 1;  // Line zero is the translated footer.
constexpr int kKeys = kFunction + math::kMaxCatalogEntries;
constexpr int kSyntax = kKeys + kKeysCount;

// Borrow the idle compute arena on mount and while HELP is modal. Keep
// single-byte cells followed by little-endian 16-bit offsets. A byte
// view avoids constructing typed objects over shared scratch storage.
// io_scratch must stay available for Alt+P even while HELP is open.
constexpr int kMaxBytes = 20 * 1024;
constexpr int kIndex = kMaxBytes + 1;  // Read one extra byte to detect oversize input.
static_assert(kIndex + 2 * (kSyntax + kSyntaxCount) <= math::scratch::kComputeBytes);

const char* pack_line(int index) {
    const auto* bytes = math::scratch::compute_region();
    const int at = kIndex + 2 * index;
    const int start = bytes[at] | (bytes[at + 1] << 8);
    return reinterpret_cast<const char*>(bytes + start);
}

// Match only printable ASCII and complete UTF-8 spellings from the two
// fonts. Raw high slots and controls can never enter the rendered text.
char decode(const char*& p, const char* end) {
    if (*p >= ' ' && *p <= '~') {
        return *p++;
    }
    const auto left = static_cast<std::size_t>(end - p);
    if (left >= 2 && std::memcmp(p, "π", 2) == 0) {
        p += 2;
        return gfx::kGlyphPi;
    }
    if (left >= 2 && std::memcmp(p, "²", 2) == 0) {
        p += 2;
        return gfx::kGlyphSuperTwo;
    }
    if (left >= 3 && std::memcmp(p, "√", 3) == 0) {
        p += 3;
        return gfx::kGlyphSqrt;
    }
    const char* q = gfx::kHelpLetters;
    for (int i = 0; i < gfx::kHelpGlyphs[3]; ++i) {
        // Precomposed French letters have two bytes, the arrows three.
        const std::size_t n = static_cast<uint8_t>(*q) < 0xe0 ? 2 : 3;
        if (left >= n && std::memcmp(p, q, n) == 0) {
            p += n;
            return static_cast<char>(gfx::kHelpGlyphs[2] + i);
        }
        q += n;
    }
    return 0;
}

bool load_pack() {
    ui::clear_messages();
    const auto& sd = platform::sd_storage();
    if (!sd.mounted()) {
        return false;
    }
    auto* area = math::scratch::compute_region();
    char* text = reinterpret_cast<char*>(area);
    const int bytes = sd.read_file("/Graphite/i18n.fr.txt", area, kIndex);
    if (bytes <= 0 || bytes > kMaxBytes || text[bytes - 1] != '\n') {
        return false;
    }
    const char* p = text;
    const char* end = text + bytes;
    char* out = text;
    while (p < end) {
        if (*p == '\r' && end - p >= 2 && p[1] == '\n') {
            ++p;
        }
        if (*p == '\n') {
            ++p;
            *out++ = '\0';
        } else {
            const char ch = decode(p, end);
            if (ch == 0) {
                return false;
            }
            *out++ = ch;
        }
    }

    // Every row is now terminated. Check counts, section order, names,
    // headings and LCD widths before enabling the translation.
    p = text;
    auto expect = [&](const char* marker) {
        if (p == out || std::strcmp(p, marker) != 0) {
            return false;
        }
        p += std::strlen(p) + 1;
        return true;
    };
    auto take = [&](int index, int limit, bool heading) {
        if (p == out || *p == '[' || (*p == '#') != heading) {
            return false;
        }
        const int length = static_cast<int>(std::strlen(p));
        const char* visible = p + static_cast<int>(heading);
        if (length > limit || visible[std::strspn(visible, " ")] == '\0') {
            return false;
        }
        const int at = kIndex + 2 * index;
        const auto start = static_cast<uint16_t>(p - text);
        area[at] = static_cast<uint8_t>(start);
        area[at + 1] = static_cast<uint8_t>(start >> 8);
        p += length + 1;
        return true;
    };
    if (!expect("Graphite i18n 3 fr") || !expect("[ui]") || !take(0, 34, false) || !expect("[/]") ||
        !expect("[functions]")) {
        return false;
    }
    int count = 0;
    const auto* cat = math::catalog(&count);
    for (int i = 0; i < count; ++i) {
        const auto n = std::strlen(cat[i].name);
        if (p == out || std::strncmp(p, cat[i].name, n) != 0 || p[n] != '=') {
            return false;
        }
        p += n + 1;
        const int col = static_cast<int>(std::strlen(cat[i].signature)) + 1;
        if (!take(kFunction + i, kMaxColumns - (col > kSummaryCol ? col : kSummaryCol), false)) {
            return false;
        }
    }
    auto topic = [&](const char* name, int base, const char* const* lines, int size) {
        if (!expect("[/]") || !expect(name)) {
            return false;
        }
        for (int i = 0; i < size; ++i) {
            const bool heading = lines[i][0] == '#';
            if (!take(base + i, heading ? kMaxColumns + 1 : kMaxColumns - 1, heading)) {
                return false;
            }
        }
        return true;
    };
    return topic("[keys]", kKeys, kKeysLines, kKeysCount) &&
           topic("[syntax]", kSyntax, kSyntaxLines, kSyntaxCount) && expect("[/]") &&
           ui::read_messages(p, out);
}

void draw_help(gfx::Framebuffer& fb, const gfx::Font& font, int x, int y, const char* text,
               gfx::Color fg) {
    if (y + font.height() <= fb.clip_y0() || y >= fb.clip_y1()) {
        return;
    }
    font.draw_string(fb, x, y, text, fg);
}

void draw_text_line(gfx::Framebuffer& fb, const gfx::Font& font, int y, const char* text) {
    using namespace platform::colors;
    if (text[0] == '#') {
        draw_help(fb, font, 4, y, text + 1, kGreen);
    } else {
        draw_help(fb, font, 12, y, text, kWhite);
    }
}

}  // namespace

void HelpScreen::refresh_language() {
    // A card change must not invalidate the current help page mid-read.
    if (lease_) {
        refresh_on_exit_ = true;
        return;
    }
    const math::scratch::ComputeLease lease(math::scratch::Owner::kHelp);
    (void)load_pack();
}

void HelpScreen::on_activate() {
    lease_.emplace(math::scratch::Owner::kHelp);
    have_pack_ = load_pack();
    if (!have_pack_) {
        lease_.reset();
    }
}

void HelpScreen::on_deactivate() {
    have_pack_ = false;
    lease_.reset();
    if (refresh_on_exit_) {
        refresh_on_exit_ = false;
        refresh_language();
    }
}

int HelpScreen::line_count() const {
    if (tab_ == 0) {
        int n = 0;
        math::catalog(&n);
        return n;
    }
    return tab_ == 1 ? kKeysCount : kSyntaxCount;
}

int HelpScreen::max_scroll() const {
    const int extra = line_count() - kVisibleLines;
    return extra > 0 ? extra : 0;
}

bool HelpScreen::on_key(const platform::KeyEvent& ev) {
    using platform::Key;
    if (!ev.pressed) {
        return false;
    }
    switch (ev.key) {
        case Key::kL:
            if (!have_pack_ || ev.alt_held || ev.ctrl_held) {
                return false;
            }
            ui::toggle_language();
            return true;
        case Key::kLeft:
            tab_ = (tab_ + kTabCount - 1) % kTabCount;
            scroll_ = 0;
            return true;
        case Key::kRight:
            tab_ = (tab_ + 1) % kTabCount;
            scroll_ = 0;
            return true;
        case Key::kUp:
            if (scroll_ > 0) {
                --scroll_;
            }
            return true;
        case Key::kDown:
            if (scroll_ < max_scroll()) {
                ++scroll_;
            }
            return true;
        case Key::kEscape:
            ui::screen_manager().pop();
            return true;
        default:
            return false;
    }
}

void HelpScreen::render(gfx::Framebuffer& fb) {
    using namespace platform::colors;
    const auto& font = gfx::main_font();

    fb.clear(kBlack);

    // Tabs on their own row; the active one is highlighted.
    int tx = 4;
    for (int t = 0; t < kTabCount; ++t) {
        const int w = font.text_width(kTabNames[t]);
        if (t == tab_) {
            fb.fill_rect(tx - 2, kTabY - 2, w + 4, 16, platform::Color::from_rgb(0, 0, 90));
        }
        font.draw_string(fb, tx, kTabY, kTabNames[t], t == tab_ ? kWhite : kGrayLine);
        tx += w + 12;
    }

    const bool french = have_pack_ && !ui::prefers_english();
    const int count = line_count();
    for (int row = 0; row < kVisibleLines; ++row) {
        const int i = scroll_ + row;
        if (i >= count) {
            break;
        }
        const int y = kTopY + row * kLineH;
        if (tab_ == 0) {
            int n = 0;
            const math::FnDescriptor* cat = math::catalog(&n);
            font.draw_string(fb, 4, y, cat[i].signature, kGreen);
            // Long signatures (normal_cdf(lo,hi,mu,sd) = 23 chars, 3C)
            // push their summary right instead of overlapping.
            const int sig = static_cast<int>(std::strlen(cat[i].signature));
            const char* summary = french ? pack_line(kFunction + i) : cat[i].summary;
            // Keep the two widest English summaries (cross, norm) on screen.
            const int last = kMaxColumns - static_cast<int>(std::strlen(summary));
            const int target = last < kSummaryCol ? last : kSummaryCol;
            const int col = sig + 1 > target ? sig + 1 : target;
            draw_help(fb, font, 4 + col * font.width(), y, summary, kWhite);
        } else if (french) {
            draw_text_line(fb, font, y, pack_line((tab_ == 1 ? kKeys : kSyntax) + i));
        } else {
            draw_text_line(fb, font, y, tab_ == 1 ? kKeysLines[i] : kSyntaxLines[i]);
        }
    }

    // Scroll indicator when content overflows. It followed the tabs down
    // out of the title bar: the right end of that bar is the battery's.
    if (max_scroll() > 0) {
        char pos[24];
        std::snprintf(pos, sizeof(pos), "%d/%d", scroll_ + 1, max_scroll() + 1);
        font.draw_string(fb, platform::kScreenW - 4 - font.text_width(pos), kTabY, pos, kGrayLine);
    }

    const int sk = platform::kScreenH - 20;
    fb.fill_rect(0, sk, platform::kScreenW, 20, ui::kBarBg);
    draw_help(fb, font, 2, sk + 4, french ? pack_line(0) : kFooter, kGrayLine);
    if (have_pack_) {
        font.draw_string(fb, platform::kScreenW - 36, sk + 4, french ? "L EN" : "L FR", kWhite);
    }
}

HelpScreen& help_screen() {
    static HelpScreen instance;
    return instance;
}

}  // namespace apps
