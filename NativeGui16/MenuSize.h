#pragma once
#include <cmath>
// Small non-zero minimum for the host's 0x0 resizeability probe.
// A real positive offer must not be replaced with a preferred menu size.
namespace menu_size {
inline float axis(float offered) noexcept {
    return std::isfinite(offered) && offered > 0.0f ? offered : 16.0f;
}
}
