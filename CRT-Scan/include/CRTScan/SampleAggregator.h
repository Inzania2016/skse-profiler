#pragma once

#include "CRTScan/Types.h"

#include <cstdint>
#include <string>
#include <vector>

namespace CRTScan
{
    class SampleAggregator
    {
    public:
        void Reset();
        void AddSamples(const std::vector<ThreadSample>& samples);
        void AddWarnings(const std::vector<std::string>& warnings);
        CaptureReport BuildReport(const std::string& startedAtUtc, const std::string& endedAtUtc) const;

    private:
        std::uint64_t totalSamples_{ 0 };
        std::vector<ThreadSample> allSamples_;
        std::vector<std::string> warnings_;
    };
}
