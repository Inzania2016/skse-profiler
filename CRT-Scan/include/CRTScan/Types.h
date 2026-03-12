#pragma once

#include <cstdint>
#include <string>
#include <vector>

namespace CRTScan
{
    enum class ModuleKind
    {
        kGameExe,
        kSkseCore,
        kSksePlugin,
        kSystem,
        kGraphicsOverlay,
        kUnknown
    };

    struct ModuleInfo
    {
        std::string name;
        std::string path;
        std::uintptr_t baseAddress{ 0 };
        std::uintptr_t endAddress{ 0 };
        ModuleKind kind{ ModuleKind::kUnknown };
    };

    struct ThreadInfo
    {
        std::uint32_t threadId{ 0 };
        bool isMainThread{ false };
        bool isProfilerThread{ false };
        std::string debugName;
    };

    struct ThreadSample
    {
        std::uint32_t threadId{ 0 };
        std::uintptr_t instructionPointer{ 0 };
        std::string moduleName;
        ModuleKind moduleKind{ ModuleKind::kUnknown };
        bool resolvedModule{ false };
    };

    struct ModuleSampleStats
    {
        std::string moduleName;
        ModuleKind moduleKind{ ModuleKind::kUnknown };
        std::uint64_t sampleCount{ 0 };
    };

    struct ThreadSampleStats
    {
        std::uint32_t threadId{ 0 };
        std::uint64_t sampleCount{ 0 };
    };

    struct CaptureReport
    {
        std::string startedAtUtc;
        std::string endedAtUtc;
        std::uint64_t totalSamples{ 0 };
        std::vector<ModuleSampleStats> moduleStats;
        std::vector<ThreadSampleStats> threadStats;
        std::vector<std::string> warnings;
    };
}
