#include "CRTScan/CaptureSession.h"

#include <chrono>
#include <ctime>
#include <iomanip>
#include <sstream>
#include <utility>
#include <vector>

namespace CRTScan
{
    namespace
    {
        std::string ToUtcTimestamp(const std::chrono::system_clock::time_point& timePoint)
        {
            const std::time_t timeValue = std::chrono::system_clock::to_time_t(timePoint);
            std::tm utcTime{};
#if defined(_WIN32)
            gmtime_s(&utcTime, &timeValue);
#else
            gmtime_r(&timeValue, &utcTime);
#endif

            std::ostringstream stream;
            stream << std::put_time(&utcTime, "%Y-%m-%dT%H:%M:%SZ");
            return stream.str();
        }
    }

    CaptureSession::CaptureSession(
        const ProfilerConfig& config,
        ModuleRegistry& moduleRegistry,
        ThreadRegistry& threadRegistry,
        ThreadSampler& threadSampler,
        SampleAggregator& sampleAggregator) :
        config_(config),
        moduleRegistry_(moduleRegistry),
        threadRegistry_(threadRegistry),
        threadSampler_(threadSampler),
        sampleAggregator_(sampleAggregator)
    {
    }

    CaptureSession::~CaptureSession()
    {
        StopCapture();
    }

    void CaptureSession::StartTimedCapture()
    {
        if (isCapturing_.exchange(true))
        {
            return;
        }

        sampleAggregator_.Reset();

        if (config_.refreshModuleSnapshotOnCaptureStart)
        {
            moduleRegistry_.RefreshModules();
        }

        if (config_.refreshThreadSnapshotOnCaptureStart)
        {
            threadRegistry_.RefreshThreads();
        }

        captureThread_ = std::thread(&CaptureSession::CaptureLoop, this);
    }

    void CaptureSession::StopCapture()
    {
        if (!isCapturing_.exchange(false))
        {
            return;
        }

        if (captureThread_.joinable())
        {
            captureThread_.join();
        }
    }

    bool CaptureSession::IsCapturing() const
    {
        return isCapturing_.load();
    }

    void CaptureSession::CaptureLoop()
    {
        const auto captureStart = std::chrono::system_clock::now();
        const auto captureEnd = captureStart + std::chrono::seconds(config_.captureDurationSeconds);

        const auto interval = std::chrono::milliseconds(config_.sampleIntervalMs);

        while (isCapturing_.load() && std::chrono::system_clock::now() < captureEnd)
        {
            const auto targets = threadRegistry_.GetSampleTargets(config_.mainThreadOnly);
            const auto samples = threadSampler_.SampleThreads(targets);

            sampleAggregator_.AddSamples(samples);

            // TODO: Add warning capture for sampling failures and partial reads.
            sampleAggregator_.AddWarnings(std::vector<std::string>{});

            std::this_thread::sleep_for(interval);
        }

        isCapturing_.store(false);

        const auto report = sampleAggregator_.BuildReport(
            ToUtcTimestamp(captureStart),
            ToUtcTimestamp(std::chrono::system_clock::now()));

        (void)report;
        // TODO: Route built report to ReportWriter once orchestration is connected.
    }
}
