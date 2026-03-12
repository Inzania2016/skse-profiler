#include "CRTScan/SampleAggregator.h"

#include <algorithm>
#include <unordered_map>

namespace CRTScan
{
    void SampleAggregator::Reset()
    {
        totalSamples_ = 0;
        allSamples_.clear();
        warnings_.clear();
    }

    void SampleAggregator::AddSamples(const std::vector<ThreadSample>& samples)
    {
        totalSamples_ += static_cast<std::uint64_t>(samples.size());
        allSamples_.insert(allSamples_.end(), samples.begin(), samples.end());
    }

    void SampleAggregator::AddWarnings(const std::vector<std::string>& warnings)
    {
        warnings_.insert(warnings_.end(), warnings.begin(), warnings.end());
    }

    CaptureReport SampleAggregator::BuildReport(const std::string& startedAtUtc, const std::string& endedAtUtc) const
    {
        CaptureReport report;
        report.startedAtUtc = startedAtUtc;
        report.endedAtUtc = endedAtUtc;
        report.totalSamples = totalSamples_;
        report.warnings = warnings_;

        std::unordered_map<std::string, ModuleSampleStats> moduleMap;
        std::unordered_map<std::uint32_t, ThreadSampleStats> threadMap;

        for (const auto& sample : allSamples_)
        {
            const std::string moduleKey = sample.moduleName.empty() ? "<unknown>" : sample.moduleName;

            auto& moduleStats = moduleMap[moduleKey];
            moduleStats.moduleName = moduleKey;
            moduleStats.moduleKind = sample.moduleKind;
            moduleStats.sampleCount += 1;

            auto& threadStats = threadMap[sample.threadId];
            threadStats.threadId = sample.threadId;
            threadStats.sampleCount += 1;
        }

        report.moduleStats.reserve(moduleMap.size());
        for (const auto& entry : moduleMap)
        {
            report.moduleStats.push_back(entry.second);
        }

        report.threadStats.reserve(threadMap.size());
        for (const auto& entry : threadMap)
        {
            report.threadStats.push_back(entry.second);
        }

        std::sort(report.moduleStats.begin(), report.moduleStats.end(), [](const ModuleSampleStats& left, const ModuleSampleStats& right)
        {
            return left.sampleCount > right.sampleCount;
        });

        std::sort(report.threadStats.begin(), report.threadStats.end(), [](const ThreadSampleStats& left, const ThreadSampleStats& right)
        {
            return left.sampleCount > right.sampleCount;
        });

        return report;
    }
}
