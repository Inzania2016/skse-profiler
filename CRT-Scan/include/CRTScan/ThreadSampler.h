#pragma once

#include "CRTScan/ModuleRegistry.h"
#include "CRTScan/Types.h"

#include <vector>

namespace CRTScan
{
    class ThreadSampler
    {
    public:
        explicit ThreadSampler(ModuleRegistry& moduleRegistry);

        std::vector<ThreadSample> SampleThreads(const std::vector<ThreadInfo>& targets);

    private:
        ModuleRegistry& moduleRegistry_;
    };
}
