#pragma once

#include "CRTScan/ModuleRegistry.h"
#include "CRTScan/ProfilerConfig.h"
#include "CRTScan/SampleAggregator.h"
#include "CRTScan/ThreadRegistry.h"
#include "CRTScan/ThreadSampler.h"

#include <atomic>
#include <thread>

namespace CRTScan
{
    class CaptureSession
    {
    public:
        CaptureSession(
            const ProfilerConfig& config,
            ModuleRegistry& moduleRegistry,
            ThreadRegistry& threadRegistry,
            ThreadSampler& threadSampler,
            SampleAggregator& sampleAggregator);

        ~CaptureSession();

        void StartTimedCapture();
        void StopCapture();
        bool IsCapturing() const;

    private:
        void CaptureLoop();

        const ProfilerConfig& config_;
        ModuleRegistry& moduleRegistry_;
        ThreadRegistry& threadRegistry_;
        ThreadSampler& threadSampler_;
        SampleAggregator& sampleAggregator_;

        std::atomic<bool> isCapturing_{ false };
        std::thread captureThread_;
    };
}
