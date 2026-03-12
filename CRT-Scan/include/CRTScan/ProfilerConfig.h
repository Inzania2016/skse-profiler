#pragma once

#include <string>

namespace CRTScan
{
    struct ProfilerConfig
    {
        bool enabled{ true };
        bool startCaptureOnLoad{ false };
        bool mainThreadOnly{ false };
        bool includeSystemModulesInSummary{ false };
        bool refreshModuleSnapshotOnCaptureStart{ true };
        bool refreshThreadSnapshotOnCaptureStart{ true };

        int sampleIntervalMs{ 10 };
        int captureDurationSeconds{ 30 };
        int maxTopModules{ 20 };

        std::string reportsDirectory{ "Data\\SKSE\\Plugins\\CRTScan\\Reports" };
        std::string hotkeyName{ "F10" };

        static ProfilerConfig LoadFromIni(const std::string& path);
    };
}
