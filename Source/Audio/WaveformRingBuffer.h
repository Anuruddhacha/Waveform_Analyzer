#pragma once
#include <JuceHeader.h>
#include <mutex>
#include <vector>

namespace forge
{
    class WaveformRingBuffer
    {
    public:
        void setCapacity (int newCapacity);
        void write (float sample);
        void clear();

        std::vector<float> copyChronological() const;

    private:
        std::vector<float> buffer;
        int capacity      = 44100;
        int writeIndex    = 0;
        int sampleCount   = 0;
        mutable std::mutex mutex;
    };
}
