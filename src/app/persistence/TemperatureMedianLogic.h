#pragma once

#include <stdint.h>

// The median of a session's temperatures: a short hot moment does not move it, so
// it tells how warm the remote usually was. Kept as a count for each whole degree, which
// needs no list of samples however long the remote is on.
class TemperatureMedian {
public:
    static constexpr int LOWEST_CELSIUS = 1; // 0 means that nothing was measured
    static constexpr int HIGHEST_CELSIUS = 125;

    void add(int celsius, uint32_t times = 1) {
        if (celsius < LOWEST_CELSIUS) celsius = LOWEST_CELSIUS;
        if (celsius > HIGHEST_CELSIUS) celsius = HIGHEST_CELSIUS;
        _counts[celsius] += times;
        _total += times;
    }

    uint8_t getCelsius() const {
        uint32_t seen = 0;
        for (int degree = LOWEST_CELSIUS; degree <= HIGHEST_CELSIUS; degree++) {
            seen += _counts[degree];
            if (seen * 2 > _total) return static_cast<uint8_t>(degree);
        }
        return 0;
    }

private:
    uint32_t _counts[HIGHEST_CELSIUS + 1]{};
    uint32_t _total = 0;
};
