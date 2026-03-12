#pragma once

#include "CRTScan/Types.h"

#include <filesystem>

namespace CRTScan
{
    class ReportWriter
    {
    public:
        bool WriteTextReport(const CaptureReport& report, const std::filesystem::path& path) const;
        bool WriteJsonReport(const CaptureReport& report, const std::filesystem::path& path) const;
    };
}
