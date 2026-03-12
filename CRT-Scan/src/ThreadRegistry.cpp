#include "CRTScan/ThreadRegistry.h"

namespace CRTScan
{
    void ThreadRegistry::RefreshThreads()
    {
        // TODO: Enumerate threads in current process with Win32 APIs.
        // Suggested starting points: CreateToolhelp32Snapshot + Thread32First/Next,
        // then mark main/profiler thread IDs.
        threads_.clear();
    }

    std::vector<ThreadInfo> ThreadRegistry::GetSampleTargets(bool mainThreadOnly) const
    {
        std::vector<ThreadInfo> targets;

        for (const auto& thread : threads_)
        {
            if (thread.isProfilerThread)
            {
                continue;
            }

            if (mainThreadOnly)
            {
                if (!thread.isMainThread)
                {
                    continue;
                }
            }

            targets.push_back(thread);
        }

        return targets;
    }

    void ThreadRegistry::SetProfilerThreadId(DWORD threadId)
    {
        profilerThreadId_ = threadId;

        for (auto& thread : threads_)
        {
            thread.isProfilerThread = (thread.threadId == profilerThreadId_);
        }
    }

    void ThreadRegistry::SetMainThreadId(DWORD threadId)
    {
        mainThreadId_ = threadId;

        for (auto& thread : threads_)
        {
            thread.isMainThread = (thread.threadId == mainThreadId_);
        }
    }
}
