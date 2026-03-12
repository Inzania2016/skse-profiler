#include "CRTScan/CaptureSession.h"
#include "CRTScan/ModuleRegistry.h"
#include "CRTScan/ProfilerConfig.h"
#include "CRTScan/ReportWriter.h"
#include "CRTScan/SampleAggregator.h"
#include "CRTScan/ThreadRegistry.h"
#include "CRTScan/ThreadSampler.h"

#include <Windows.h>

namespace CRTScan
{
    namespace
    {
        void InitializeScaffold()
        {
            const auto config = ProfilerConfig::LoadFromIni("Data\\SKSE\\Plugins\\CRTScan.ini");

            ModuleRegistry moduleRegistry;
            ThreadRegistry threadRegistry;
            threadRegistry.SetProfilerThreadId(GetCurrentThreadId());

            // TODO: Set main thread ID from real game thread context once plugin init is wired.
            threadRegistry.SetMainThreadId(0);

            ThreadSampler threadSampler(moduleRegistry);
            SampleAggregator sampleAggregator;
            CaptureSession captureSession(config, moduleRegistry, threadRegistry, threadSampler, sampleAggregator);
            ReportWriter reportWriter;

            (void)captureSession;
            (void)reportWriter;

            // TODO: Wire this orchestration into actual SKSE/CommonLibSSE NG plugin lifecycle.
            // TODO: Add hotkey/input trigger integration and report persistence path management.
        }
    }

    void TouchScaffold()
    {
        // This function is intentionally small and side-effect free.
        // It exists to keep scaffold objects referenced during early development.
        InitializeScaffold();
    }
}
