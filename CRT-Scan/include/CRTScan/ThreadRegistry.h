#pragma once

#include "CRTScan/Types.h"

#include <Windows.h>

#include <vector>

namespace CRTScan
{
    class ThreadRegistry
    {
    public:
        void RefreshThreads();
        std::vector<ThreadInfo> GetSampleTargets(bool mainThreadOnly) const;

        void SetProfilerThreadId(DWORD threadId);
        void SetMainThreadId(DWORD threadId);

    private:
        std::vector<ThreadInfo> threads_;
        DWORD profilerThreadId_{ 0 };
        DWORD mainThreadId_{ 0 };
    };
}
