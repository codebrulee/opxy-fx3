// FX III's gestures against a stand-in for the SDK's third send: each gesture's effect on
// the list, the page and the bypass, and what it leaves alone.
#include "gestures.hpp"
#include <cstdio>

namespace {
unsigned lists, shown_page;
bool off, list_opens = true;
int failures;

void check(bool ok, const char* what) {
    if (!ok) {
        std::printf("FAIL: %s\n", what);
        ++failures;
    }
}
void reset() {
    lists = 0;
    shown_page = opxy::third_send::effect_page;
    off = false;
    list_opens = true;
}
}

namespace opxy { namespace third_send {
u32 effect_count() { return 8; }
const char* effect_label(u32) { return "delay"; }
u32 chosen() { return 0; }
bool choose(u32) { return true; }
bool open_list() {
    ++lists;
    return list_opens;
}
bool bypassed() { return off; }
void bypass(bool on) { off = on; }
u32 page() { return shown_page; }
void show(u32 page) { shown_page = page; }
}}

int main() {
    namespace send = opxy::third_send;
    using opxy::extensions::fx3::gesture;

    // Shift + M1 and Shift + Aux 5's key both open the list, as on FX I and II.
    reset();
    check(gesture(send::shift_m1) && lists == 1, "Shift + M1 opens the effect list");
    check(gesture(send::shift_track_key) && lists == 2, "Shift + the track key opens the effect list");
    check(shown_page == send::effect_page && !off, "opening the list changes neither the page nor the bypass");
    // A list that can't open (no effect available) leaves the gesture to the next owner.
    list_opens = false;
    check(!gesture(send::shift_m1), "a list that can't open leaves Shift + M1 to the next owner");

    // M1 again swaps between the effect page and the Input page.
    reset();
    check(gesture(send::m1_again) && shown_page == send::input_page, "M1 again shows the Input page");
    check(gesture(send::m1_again) && shown_page == send::effect_page, "M1 again returns to the effect page");
    check(lists == 0 && !off, "M1 again opens no list and keeps the bypass");

    // Aux 5's key again swaps the same way.
    reset();
    check(gesture(send::track_key_again) && shown_page == send::input_page, "Aux 5's key again shows the Input page");
    check(gesture(send::track_key_again) && shown_page == send::effect_page, "Aux 5's key again returns to the effect page");
    check(lists == 0 && !off, "Aux 5's key again opens no list and keeps the bypass");

    // Encoder 1's press on the Input page turns the send off and on.
    reset();
    check(gesture(send::encoder1_press) && off, "encoder 1's press turns the send off");
    check(gesture(send::encoder1_press) && !off, "a second press turns it back on");
    check(shown_page == send::effect_page && lists == 0, "the press changes neither the page nor the list");

    // A gesture the SDK adds later is left to it.
    reset();
    check(!gesture(send::gesture_count), "an unknown gesture is left alone");
    check(lists == 0 && !off && shown_page == send::effect_page, "and changes nothing");

    // The controls meet the SDK's limits.
    static constexpr send::Controls controls = {gesture, "fx III", "III"};
    static_assert(send::valid_controls(controls), "FX III's controls fit the SDK's limits");

    if (!failures) std::printf("fx3 gestures: ok\n");
    return failures ? 1 : 0;
}
