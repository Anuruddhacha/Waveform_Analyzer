#pragma once

namespace forge
{
    constexpr int fftOrder            = 11;
    constexpr int fftSize             = 1 << fftOrder;
    constexpr int fftBinCount         = fftSize / 2;
    constexpr int spectrogramHistory  = 256;
    constexpr int controlBarHeight    = 80;
    constexpr int statusBarHeight     = 26;
    constexpr int meterBarWidth       = 72;
    constexpr int displayRefreshHz    = 60;
}
