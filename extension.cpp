// FX III: the controls of the SDK's third send on Aux 5 (opxy/third_send.hpp). The SDK runs
// the send, its effect and its pages; this decides what Aux 5's gestures do on send.
#include <opxy/extension.hpp>
#include <opxy/third_send.hpp>
#include "gestures.hpp"

namespace opxy { namespace extensions { namespace fx3 {

extern constexpr Hooks hooks = Hooks();
// The list is titled as FX I and II's are, lower case; the FX page's badge reads III.
extern constexpr third_send::Controls send_controls = {gesture, "fx III", "III"};

}}}
