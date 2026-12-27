#pragma once

#include <cstdint>

namespace platform::standby {

struct Lights {
    uint8_t lcd;
    uint8_t keyboard;
};

// Run on core 0 between frames, with the keyboard bus and display idle.
// A false result asks the caller to retry light restoration.
// Optional callback receives the real levels before either light is
// blanked and may substitute any edits still in the paced write queue.
// Check for a shutdown request after releasing the wake pin, while
// the panel and backlights are still off. Returning resumes the session.
bool run(Lights& resume, void (*before_sleep)(Lights&) = nullptr,
         void (*before_resume)() = nullptr);

// Core 0 only, when the keyboard bus is idle. Force a fresh check on wake.
bool shutdown_enabled();
bool shutdown_requested(bool wake = false);
void answer_shutdown(bool ready);
// Relinquish the optional shutdown handshake before a Pico-only reset.
bool leave_shutdown();

// Request shutdown once. A return means power is still present.
void power_off();

// Core 1 handles the reserved display FIFO message between DMA jobs.
void park_display();

}  // namespace platform::standby
