#include <cmath>
#include <cstdint>
#include <cstring>
#include <type_traits>

#include "platform/io_scratch.hpp"
#include "platform/storage.hpp"
#if !PICOCALC_HOST
#include "platform/flash_store.hpp"
#include "platform/power.hpp"
#endif
#include "math/lists.hpp"
#include "math/named_lists.hpp"
#include "graph/graph_state.hpp"

namespace graph {

namespace {

constexpr const char* kPath = "/picocalc/graphstate.dat";

// Bump when the GraphState layout changes ("PCG7", ...): old images
// then fail to load and callers fall back to defaults/migration.
// PCG3 (2026-07-18): + axis_labels. PCG4 (2026-07-19): + stat_plots.
// PCG5 (2026-07-20): + number (Phase 4C NumberMode).
// PCG6 (2026-07-26): + sequence mode (SeqFunctions, n range, style)
// and the reserved Batch 4 shading fields (one reset, not two — D38).
constexpr char kMagic[4] = {'P', 'C', 'G', '6'};

struct Image {
    char magic[4] = {};
    uint32_t size = 0;
    GraphState state;
};

static_assert(std::is_trivially_copyable_v<GraphState>, "raw image dump requires POD state");

// ~7.5 KB (7,496 B) — far too big for the stack; reused by save and load.
// D70 lever A: a view over the shared one-shot I/O region rather than
// its own static. Note this also moves it out of .data (GraphState has
// non-zero default member initialisers), so it costs no flash either.
static_assert(sizeof(Image) <= platform::kIoScratchBytes,
              "graph state image must fit the shared I/O scratch region");
Image& g_image = *reinterpret_cast<Image*>(platform::io_scratch());

bool validate_state(GraphState& s) {
    const auto mode_v = static_cast<int>(s.mode);
    const auto angle_v = static_cast<int>(s.angle);
    const auto disp_v = static_cast<int>(s.display);
    const auto num_v = static_cast<int>(s.number);
    if (mode_v < 0 || mode_v > static_cast<int>(Mode::kSeq) || angle_v < 0 ||
        angle_v > static_cast<int>(math::AngleMode::kDegrees) || disp_v < 0 ||
        disp_v > static_cast<int>(math::DisplayMode::kEng) || num_v < 0 ||
        num_v > static_cast<int>(math::NumberMode::kPolar)) {
        return false;
    }
    const auto& w = s.window;
    if (!std::isfinite(w.x_min) || !std::isfinite(w.x_max) || !(w.x_min < w.x_max) ||
        !std::isfinite(w.y_min) || !std::isfinite(w.y_max) || !(w.y_min < w.y_max) ||
        !std::isfinite(w.x_scl) || !(w.x_scl > 0) || !std::isfinite(w.y_scl) || !(w.y_scl > 0)) {
        return false;
    }
    if (!std::isfinite(s.t_step) || !(s.t_step > 0) || !std::isfinite(s.theta_step) ||
        !(s.theta_step > 0) || !std::isfinite(s.plot_step) || !(s.plot_step > 0)) {
        return false;
    }
    if (s.seq_style > 1) {
        s.seq_style = 0;
    }
    if (s.fix_digits < 0 || s.fix_digits > 9) {
        s.fix_digits = 2;
    }
    for (uint8_t& sm : s.shade_mode) {
        if (sm > 2) {
            sm = 0;
        }
    }
    constexpr int kMaxListRef = math::kNamedRefBase + math::NamedLists::kMax;
    for (StatPlotConfig& sp : s.stat_plots) {
        if (static_cast<int>(sp.type) >= kStatPlotTypeCount) {
            sp.type = StatPlotType::kScatter;
            sp.enabled = false;
        }
        if (sp.mark > 2) {
            sp.mark = 0;
        }
        if (sp.x_list >= kMaxListRef) {
            sp.x_list = 0;
        }
        if (sp.y_list >= kMaxListRef) {
            sp.y_list = 1;
        }
    }
    for (auto& expr : s.y.expr) {
        expr[config::kMaxExprLen - 1] = 0;
    }
    for (int i = 0; i < kParametricSlots; ++i) {
        s.param.x_expr[i][config::kMaxExprLen - 1] = 0;
        s.param.y_expr[i][config::kMaxExprLen - 1] = 0;
    }
    for (auto& expr : s.polar.expr) {
        expr[config::kMaxExprLen - 1] = 0;
    }
    for (auto& expr : s.seq.expr) {
        expr[config::kMaxExprLen - 1] = 0;
    }
    return true;
}

}  // namespace

#if !PICOCALC_HOST
namespace {
using platform::flash::Preference;

struct Modes {
    uint8_t version = 1;
    uint8_t mode = static_cast<uint8_t>(Mode::kFunction);
    uint8_t angle = static_cast<uint8_t>(math::AngleMode::kRadians);
    uint8_t display = static_cast<uint8_t>(math::DisplayMode::kFloat);
    uint8_t number = static_cast<uint8_t>(math::NumberMode::kReal);
    uint8_t digits = 2;
    uint8_t style = 0;
    uint8_t labels = 1;

    bool valid() const {
        return version == 1 && static_cast<Mode>(mode) <= Mode::kSeq &&
               static_cast<math::AngleMode>(angle) <= math::AngleMode::kDegrees &&
               static_cast<math::DisplayMode>(display) <= math::DisplayMode::kEng &&
               static_cast<math::NumberMode>(number) <= math::NumberMode::kPolar && digits <= 9 &&
               style <= 1 && labels <= 1;
    }

    void apply(GraphState& s) const {
        s.mode = static_cast<Mode>(mode);
        s.angle = static_cast<math::AngleMode>(angle);
        s.display = static_cast<math::DisplayMode>(display);
        s.number = static_cast<math::NumberMode>(number);
        s.fix_digits = digits;
        s.seq_style = style;
        s.axis_labels = labels != 0;
    }
};
static_assert(sizeof(Modes) == 8);

Modes current(const GraphState& s) {
    return {1,
            static_cast<uint8_t>(s.mode),
            static_cast<uint8_t>(s.angle),
            static_cast<uint8_t>(s.display),
            static_cast<uint8_t>(s.number),
            static_cast<uint8_t>(s.fix_digits),
            s.seq_style,
            static_cast<uint8_t>(s.axis_labels)};
}

Modes saved_modes{};
bool dirty = false;
}  // namespace

void load_modes() {
    Modes value{};
    if (!dirty && platform::flash::get(Preference::kMode, &value, sizeof(value)) == sizeof(value) &&
        value.valid()) {
        value.apply(state());
        saved_modes = value;
    }
}

namespace {
bool flush_modes() {
    if (!dirty) {
        return true;
    }
    const auto value = current(state());
    Modes check{};
    if (value.valid() && platform::flash::set(Preference::kMode, &value, sizeof(value)) &&
        platform::flash::get(Preference::kMode, &check, sizeof(check)) == sizeof(check) &&
        std::memcmp(&check, &value, sizeof(value)) == 0) {
        saved_modes = value;
        dirty = false;
    }
    return !dirty;
}

}  // namespace

bool store_modes() {
    const auto value = current(state());
    if (!dirty && std::memcmp(&saved_modes, &value, sizeof(value)) == 0) {
        return true;
    }
    dirty = true;
    if (!flush_modes()) {
        platform::power::retry_on_exit(flush_modes);
        return false;
    }
    return true;
}
#endif

bool GraphState::save(platform::Storage& storage) const {
    if (!storage.mounted()) {
        return false;
    }
    std::memcpy(g_image.magic, kMagic, sizeof(kMagic));
    g_image.size = sizeof(GraphState);
    g_image.state = *this;
#if !PICOCALC_HOST
    // Keep PCG6 readable without exporting personal preferences to the SD.
    Modes{}.apply(g_image.state);
#endif
    return storage.write_file(kPath, reinterpret_cast<const uint8_t*>(&g_image), sizeof(g_image));
}

bool GraphState::load(platform::Storage& storage) {
    if (!storage.mounted()) {
        return false;
    }
    const int n = storage.read_file(kPath, reinterpret_cast<uint8_t*>(&g_image), sizeof(g_image));
    if (n != static_cast<int>(sizeof(g_image)) ||
        std::memcmp(g_image.magic, kMagic, sizeof(kMagic)) != 0 ||
        g_image.size != sizeof(GraphState)) {
        return false;
    }
#if !PICOCALC_HOST
    current(*this).apply(g_image.state);
#endif
    if (!validate_state(g_image.state)) {
        return false;
    }
    *this = g_image.state;
    return true;
}

}  // namespace graph
