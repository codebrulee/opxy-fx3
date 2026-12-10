// What Aux 5's gestures do while its Input is on send, so the third send works as FX I and
// II do: Shift + M1 and Shift + the track's key both open the effect list. M1 again, or Aux
// 5's key again, swaps between the effect and the Input page, where encoder 1's press turns
// the send off and on.
#pragma once
#include <opxy/third_send.hpp>

namespace opxy { namespace extensions { namespace fx3 {

inline bool gesture(u32 which) {
    namespace send = opxy::third_send;
    if (which == send::shift_m1 || which == send::shift_track_key) return send::open_list();
    if (which == send::m1_again || which == send::track_key_again) {
        send::show(send::page() == send::effect_page ? send::input_page : send::effect_page);
        return true;
    }
    if (which == send::encoder1_press) {
        send::bypass(!send::bypassed());
        return true;
    }
    return false;
}

}}}
