#include "WaveformRingBuffer.h"

namespace forge
{
    void WaveformRingBuffer::setCapacity (int newCapacity)
    {
        std::lock_guard<std::mutex> lock (mutex);
        capacity = juce::jmax (1, newCapacity);
        buffer.assign ((size_t) capacity, 0.0f);
        writeIndex = 0;
        sampleCount = 0;
    }

    void WaveformRingBuffer::write (float sample)
    {
        std::lock_guard<std::mutex> lock (mutex);

        if (capacity <= 0)
            return;

        buffer[(size_t) writeIndex] = sample;
        writeIndex = (writeIndex + 1) % capacity;
        sampleCount = juce::jmin (sampleCount + 1, capacity);
    }

    void WaveformRingBuffer::clear()
    {
        std::lock_guard<std::mutex> lock (mutex);
        writeIndex = 0;
        sampleCount = 0;
        std::fill (buffer.begin(), buffer.end(), 0.0f);
    }

    std::vector<float> WaveformRingBuffer::copyChronological() const
    {
        std::lock_guard<std::mutex> lock (mutex);

        std::vector<float> copy;

        if (sampleCount <= 0 || capacity <= 0)
            return copy;

        copy.resize ((size_t) sampleCount);
        const int start = (writeIndex - sampleCount + capacity) % capacity;

        for (int i = 0; i < sampleCount; ++i)
            copy[(size_t) i] = buffer[(size_t) ((start + i) % capacity)];

        return copy;
    }
}
