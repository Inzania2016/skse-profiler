#include "CRTScan/ReportWriter.h"

#include <fstream>

namespace CRTScan
{
    bool ReportWriter::WriteTextReport(const CaptureReport& report, const std::filesystem::path& path) const
    {
        std::error_code errorCode;
        std::filesystem::create_directories(path.parent_path(), errorCode);

        std::ofstream output(path, std::ios::out | std::ios::trunc);
        if (!output.is_open())
        {
            return false;
        }

        output << "CRT-Scan Capture Report\n";
        output << "Start: " << report.startedAtUtc << "\n";
        output << "End: " << report.endedAtUtc << "\n";
        output << "TotalSamples: " << report.totalSamples << "\n\n";

        output << "ModuleStats\n";
        for (const auto& module : report.moduleStats)
        {
            output << "  " << module.moduleName << " : " << module.sampleCount << "\n";
        }

        output << "\nThreadStats\n";
        for (const auto& thread : report.threadStats)
        {
            output << "  TID " << thread.threadId << " : " << thread.sampleCount << "\n";
        }

        if (!report.warnings.empty())
        {
            output << "\nWarnings\n";
            for (const auto& warning : report.warnings)
            {
                output << "  - " << warning << "\n";
            }
        }

        return true;
    }

    bool ReportWriter::WriteJsonReport(const CaptureReport& report, const std::filesystem::path& path) const
    {
        std::error_code errorCode;
        std::filesystem::create_directories(path.parent_path(), errorCode);

        std::ofstream output(path, std::ios::out | std::ios::trunc);
        if (!output.is_open())
        {
            return false;
        }

        output << "{\n";
        output << "  \"startedAtUtc\": \"" << report.startedAtUtc << "\",\n";
        output << "  \"endedAtUtc\": \"" << report.endedAtUtc << "\",\n";
        output << "  \"totalSamples\": " << report.totalSamples << ",\n";

        output << "  \"moduleStats\": [\n";
        for (std::size_t i = 0; i < report.moduleStats.size(); ++i)
        {
            const auto& module = report.moduleStats[i];
            output << "    { \"moduleName\": \"" << module.moduleName << "\", \"sampleCount\": " << module.sampleCount << " }";
            output << (i + 1 < report.moduleStats.size() ? "," : "") << "\n";
        }
        output << "  ],\n";

        output << "  \"threadStats\": [\n";
        for (std::size_t i = 0; i < report.threadStats.size(); ++i)
        {
            const auto& thread = report.threadStats[i];
            output << "    { \"threadId\": " << thread.threadId << ", \"sampleCount\": " << thread.sampleCount << " }";
            output << (i + 1 < report.threadStats.size() ? "," : "") << "\n";
        }
        output << "  ],\n";

        output << "  \"warnings\": [\n";
        for (std::size_t i = 0; i < report.warnings.size(); ++i)
        {
            output << "    \"" << report.warnings[i] << "\"";
            output << (i + 1 < report.warnings.size() ? "," : "") << "\n";
        }
        output << "  ]\n";
        output << "}\n";

        return true;
    }
}
