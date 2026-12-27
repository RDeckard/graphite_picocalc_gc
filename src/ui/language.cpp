#include "ui/language.hpp"

#include <cstdint>
#include <cstring>

#if !PICOCALC_HOST
#include "platform/flash_store.hpp"
#include "ui/chrome.hpp"
#endif

namespace ui {
namespace {

// Sorted by the original literal. Reject mismatched keys and overlong
// translations before displaying any part of a new pack.
struct Source {
    const char* english;
    uint8_t columns;
};
constexpr Source kSources[] = {
    {"(empty)", 36},
    {"(no matching files)", 36},
    {"(trimmed)", 9},
    {"(unsaved)", 36},
    {"1-6/ENTER:INSERT ESC:BACK", 39},
    {"1-7/ENTER:SELECT ESC:BACK", 39},
    {"Already here", 36},
    {"Alt+, dim  Alt+. bright  Alt+Space keys", 39},
    {"Ans is read-only", 35},
    {"At HOME, type files to browse.", 38},
    {"Atomic mass unit (kg)", 35},
    {"BIOS busy", 20},
    {"Bad SD menu", 20},
    {"Bad arguments", 35},
    {"Bad bounds", 35},
    {"Bad convert value", 35},
    {"Bad exponent", 35},
    {"Bad identity size", 35},
    {"Bad list element", 35},
    {"Bad matrix exponent", 35},
    {"Bad matrix literal", 35},
    {"Bad name", 18},
    {"Bad name (2-5 chars a-z)", 35},
    {"Bad order", 35},
    {"Bad range argument", 35},
    {"Bad seq argument", 35},
    {"Bad seq range", 35},
    {"Bad seq step", 35},
    {"Bad solve bound", 35},
    {"Bad source", 36},
    {"Bad store target", 35},
    {"Bad value", 35},
    {"Bad variable", 35},
    {"Calculator data", 36},
    {"Cannot evaluate", 35},
    {"Cannot integrate", 35},
    {"Column length mismatch", 35},
    {"Complex eigenvalues", 35},
    {"Complex lists not supported", 35},
    {"Complex max 5000 cells", 35},
    {"Computing...", 35},
    {"Counts must be >=0", 35},
    {"Cut", 36},
    {"Delete failed", 36},
    {"Deleted", 36},
    {"Dim mismatch", 35},
    {"Dir not empty", 36},
    {"Domain error", 35},
    {"ENT:EDIT SPC:SEL DEL:CLR S:SHD F5:GRPH", 39},
    {"ENTER adds a value", 36},
    {"ENTER edit/toggle   ESC back to table", 36},
    {"ENTER opens the OS menu on SD", 36},
    {"ENTER reboots for USB flashing", 36},
    {"ENTER:EDIT DEL:CLR ESC:BACK", 39},
    {"ENTER:EDIT DEL:CLR F5:GRPH ESC:BACK", 39},
    {"ENTER:EDIT DEL:ROW F6/F7:SORT Alt+N:NEW", 39},
    {"ENTER:EDIT SPC:SEL DEL:CLR F5:GRPH", 39},
    {"ENTER:EDIT/SOLVE DEL:CLEAR ESC:BACK", 39},
    {"ENTER:INSERT <>:DESC ESC:BACK", 39},
    {"ENTER:OPEN  ESC:BACK", 39},
    {"ESC exits.", 38},
    {"ESC:BACK", 39},
    {"Eigen limit is 10x10", 35},
    {"Eigenvalues did not converge", 35},
    {"Electron mass (kg)", 35},
    {"Elementary charge (C)", 35},
    {"Empty", 18},
    {"Empty column", 35},
    {"Empty list", 35},
    {"Empty row", 35},
    {"Enter an equation", 35},
    {"Error", 27},
    {"Exists", 18},
    {"Exists or failed", 18},
    {"Expected (row, col)", 35},
    {"Expected a list", 35},
    {"Expected a matrix", 35},
    {"Expected a number", 35},
    {"Expected counts must be >0", 35},
    {"Exponent out of range", 35},
    {"Expression too complex", 35},
    {"Expression too long", 35},
    {"F2: save first", 20},
    {"F7:DIM to create", 35},
    {"Failed", 18},
    {"First curve?", 13},
    {"Flash saves LCD and timeout.", 36},
    {"Flash write failed", 20},
    {"Folder created", 36},
    {"Freq must be int >= 0", 35},
    {"Freq total too large", 35},
    {"Gas const (J/mol K)", 35},
    {"Graph: plots draw with funcs;", 36},
    {"Gravitational const", 35},
    {"Guess?", 13},
    {"Index out of range", 35},
    {"Into itself", 36},
    {"Key light starts off.", 36},
    {"L/R:CHANGE ENTER:CALC ESC:BACK", 39},
    {"L/R:CHANGE ENTER:EDIT F5:GRPH ESC:BACK", 39},
    {"L/R:CHANGE ENTER:EDIT/CALC ESC:BACK", 39},
    {"LEFT/RIGHT change   ESC back", 36},
    {"Language not saved", 20},
    {"Left Bound?", 13},
    {"List full (10000)", 35},
    {"List full (5000)", 35},
    {"List is empty", 35},
    {"List length mismatch", 35},
    {"List literal too long", 35},
    {"List memory unavailable", 35},
    {"List too long (max 10000)", 35},
    {"Loaded", 36},
    {"Loaded (truncated)", 36},
    {"Lower Limit?", 13},
    {"Matrix division: use ^-1", 35},
    {"Matrix is empty", 35},
    {"Matrix literal too large", 35},
    {"Matrix not allowed here", 35},
    {"Matrix too large", 35},
    {"Max 6 columns", 35},
    {"Mode not saved", 20},
    {"Move failed", 36},
    {"Moved", 36},
    {"Name in use", 35},
    {"Name taken here", 36},
    {"Name too long", 18},
    {"Need 0<=x<=n", 35},
    {"Need 0<=x<=n, 0<conf<1", 35},
    {"Need 0<=x<=n, 0<p0<1", 35},
    {"Need 0<conf<1", 35},
    {"Need 2-6 groups", 35},
    {"Need >=2 columns", 35},
    {"Need >=2 rows", 35},
    {"Need equal lists, k>=2", 35},
    {"Need equal lists, n>=2", 35},
    {"Need equal lists, n>=3", 35},
    {"Need n>=2", 35},
    {"Need n>=2 per group", 35},
    {"Need n>=2 per sample", 35},
    {"Need n>=2 per sample, s>0", 35},
    {"Need n>=2, s>0", 35},
    {"Need n>=2, s>0, 0<conf<1", 35},
    {"Need rows,cols (1-99)", 35},
    {"Need sigma>0, n>=1", 35},
    {"Need sigma>0, n>=1, 0<conf<1", 35},
    {"Need sigmas>0, n>=1", 35},
    {"Need two lists", 35},
    {"Neutron mass (kg)", 35},
    {"New", 36},
    {"No SD card", 20},
    {"No SD menu", 20},
    {"No UF2 Loader", 20},
    {"No app for this", 36},
    {"No apps registered", 36},
    {"No curves. Press F1 for the editor.", 36},
    {"No extremum found", 35},
    {"No function", 27},
    {"No functions. Press F1 for Y=.", 36},
    {"No intersection", 27},
    {"No matrix result", 35},
    {"No real solutions", 35},
    {"No result", 35},
    {"No solution", 35},
    {"No solution found", 35},
    {"No unique eigenvector", 35},
    {"No zero in bounds", 27},
    {"Non-finite data", 35},
    {"Non-real list", 35},
    {"Non-real matrix", 35},
    {"Non-real result", 35},
    {"Non-real variable", 35},
    {"Not a matrix", 35},
    {"Not enough data", 35},
    {"Not square", 35},
    {"Out of list memory", 35},
    {"Out of matrix memory", 35},
    {"Parse error", 35},
    {"Path too long", 36},
    {"Perfect fit (se=0)", 35},
    {"Pooled p is 0 or 1", 35},
    {"Power off failed", 20},
    {"Powering off...", 20},
    {"Proton mass (kg)", 35},
    {"Read failed", 36},
    {"Reduced Planck (J s)", 35},
    {"Renamed", 36},
    {"Right Bound?", 13},
    {"SD read failed", 20},
    {"Same curve", 27},
    {"Save failed", 20},
    {"Saved", 10},
    {"Screenshot failed", 20},
    {"Second curve?", 13},
    {"Settings not saved", 20},
    {"Shots folder full", 20},
    {"Singular matrix", 35},
    {"Sort needs PSRAM", 35},
    {"Source gone", 36},
    {"Speed of light (m/s)", 35},
    {"Stat plot has no data.", 36},
    {"Std gravity (m/s2)", 35},
    {"Store target mismatch", 35},
    {"Store target needs a list", 35},
    {"Syntax error", 35},
    {"Syntax error in seq formula", 35},
    {"TAB:MAT ENTER:EDIT F7:DIM F8:CLR", 39},
    {"Tap ON/OFF again to resume.", 36},
    {"Tap ON/OFF for standby.", 36},
    {"Too big to edit", 36},
    {"Too complex", 35},
    {"Too deeply nested", 35},
    {"Too long", 18},
    {"Too many list terms", 35},
    {"Too many lists (20)", 35},
    {"Too many named lists", 35},
    {"Type on the keyboard to test input.", 38},
    {"UP/DOWN:SCROLL ESC:BACK", 39},
    {"Undefined at point", 35},
    {"Undefined in interval", 35},
    {"Undefined result", 35},
    {"Undefined slope", 27},
    {"Units don't match", 35},
    {"Unknown mode", 35},
    {"Unknown unit", 35},
    {"Unsaved! F2 saves, ESC again discards", 36},
    {"Upper Limit?", 13},
    {"Vacuum permeability", 35},
    {"Vacuum permittivity", 35},
    {"Values must be finite", 35},
    {"Variables are lowercase a-z", 35},
    {"Y=yes N=no ENTER", 17},
    {"Z on graph = ZoomStat", 36},
    {"ZBox: corner 1  ENTER set / ESC", 36},
    {"ZBox: corner 2  ENTER zoom / ESC", 36},
    {"Zero within-group variance", 35},
    {"[GRAPH] F4:TRC F5:PANE aF5/ESC:FULL", 39},
    {"[TABLE] F2:SETP F5:PANE aF5/ESC:FULL", 39},
    {"augment needs two matrices", 35},
    {"convert needs (value, from, to)", 36},
    {"delete dir?", 18},
    {"delete file?", 18},
    {"done", 8},
    {"e is reserved (Euler's e)", 35},
    {"empty input", 35},
    {"flash unavailable", 36},
    {"free", 5},
    {"heap", 4},
    {"i is reserved (imaginary unit)", 35},
    {"interpreter unavailable", 35},
    {"iterations", 20},
    {"l1-l6 are fixed", 35},
    {"list2mat takes l1-l6 args", 35},
    {"lower curve?", 20},
    {"mat2list needs ([A], l1, ...)", 35},
    {"model:", 20},
    {"n must be an integer", 35},
    {"name=", 18},
    {"newdir=", 18},
    {"no SD card", 36},
    {"norm takes one list", 35},
    {"raised", 8},
    {"read error", 36},
    {"read-only", 15},
    {"rename=", 18},
    {"rows,cols=", 14},
    {"settings (lights)", 20},
    {"solve needs (expr, var, guess) or (expr, var, lo, hi)", 36},
    {"solve var must be a-z (not e/i) or theta", 36},
    {"stopped", 8},
    {"stored", 20},
    {"type help for docs", 36},
    {"unexpected trailing input", 35},
    {"upper curve?", 20},
    {"usage: py <statement>", 35},
    {"warning: iteration cap hit", 36},
    {"x values are constant", 35},
    {"x, n must be integers", 35},
};
constexpr std::size_t kCount = sizeof(kSources) / sizeof(kSources[0]);
uint16_t offsets[kCount];
char labels[6400];
bool ready = false;
bool english = true;

#if !PICOCALC_HOST
constexpr auto kLanguage = platform::flash::Preference::kLanguage;

void save_language(const char* value) {
    char check[2]{};
    if (!platform::flash::set(kLanguage, value, sizeof(check)) ||
        platform::flash::get(kLanguage, check, sizeof(check)) != 2 ||
        std::memcmp(value, check, sizeof(check)) != 0) {
        set_notice("Language not saved", false);
    }
}
#endif

}  // namespace

void load_language(platform::MenuLanguage initial) {
    using platform::MenuLanguage;
    english = initial != MenuLanguage::kFrench;
#if !PICOCALC_HOST
    // Lowercase codes are explicit HELP choices, including existing volumes.
    // Uppercase codes are defaults a later OS switch may replace.
    char value[2]{};
    const int size = platform::flash::get(kLanguage, value, sizeof(value));
    if (size == 2 && (std::memcmp(value, "en", 2) == 0 || std::memcmp(value, "fr", 2) == 0)) {
        english = value[0] == 'e';
        return;
    }
    const bool saved_english = size != 2 || std::memcmp(value, "FR", 2) != 0;
    if (initial == MenuLanguage::kNone) {
        english = saved_english;
    } else if (size >= 0 && english != saved_english) {
        // Never overwrite a choice we couldn't read, or write for an unchanged default.
        save_language(english ? "EN" : "FR");
    }
#endif
}

void toggle_language() {
    english = !english;
#if !PICOCALC_HOST
    save_language(english ? "en" : "fr");
#endif
}

bool prefers_english() {
    return english;
}

void clear_messages() {
    ready = false;
}

bool read_messages(const char* p, const char* end) {
    ready = false;
    if (p == end || std::strcmp(p, "[messages]") != 0) {
        return false;
    }
    p += sizeof("[messages]");
    std::size_t used = 0;
    for (std::size_t i = 0; i < kCount; ++i) {
        const auto& src = kSources[i];
        const std::size_t n = std::strlen(src.english);
        if (p == end || std::strncmp(p, src.english, n) != 0 || p[n] != '|') {
            return false;
        }
        p += n + 1;
        const std::size_t len = std::strlen(p);
        if (len == 0 || len > src.columns || used + len + 1 > sizeof(labels) || *p == ' ' ||
            p[len - 1] == ' ' || std::strchr(p, '|') != nullptr || std::strchr(p, '%') != nullptr) {
            return false;
        }
        offsets[i] = static_cast<uint16_t>(used);
        std::memcpy(labels + used, p, len + 1);
        used += len + 1;
        p += len + 1;
    }
    ready = end - p == sizeof("[/]") && std::strcmp(p, "[/]") == 0;
    return ready;
}

const char* tr(const char* text) {
    if (text == nullptr) {
        return "";
    }
    if (ready && !english) {
        std::size_t lo = 0;
        std::size_t hi = kCount;
        while (lo < hi) {
            const std::size_t mid = lo + (hi - lo) / 2;
            const int cmp = std::strcmp(text, kSources[mid].english);
            if (cmp == 0) {
                return labels + offsets[mid];
            }
            if (cmp < 0) {
                hi = mid;
            } else {
                lo = mid + 1;
            }
        }
    }
    return text;
}

}  // namespace ui
