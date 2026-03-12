#include "CRTScan/ProfilerConfig.h"

namespace CRTScan
{
    ProfilerConfig ProfilerConfig::LoadFromIni(const std::string& path)
    {
        (void)path;

        // TODO: Parse INI file at the provided path and populate the config.
        // For scaffold V1, return defaults from struct initialization.
        return ProfilerConfig{};
    }
}
