#include "CRTScan/ModuleRegistry.h"

#include <algorithm>

namespace CRTScan
{
    void ModuleRegistry::RefreshModules()
    {
        // TODO: Enumerate process modules using Win32 APIs.
        // Suggested starting points: CreateToolhelp32Snapshot, Module32First/Next,
        // or PSAPI equivalents with robust filtering.
        modules_.clear();

        // Keep ranges sorted by base address for lower_bound lookup.
        std::sort(modules_.begin(), modules_.end(), [](const ModuleInfo& left, const ModuleInfo& right)
        {
            return left.baseAddress < right.baseAddress;
        });
    }

    std::optional<ModuleInfo> ModuleRegistry::FindModuleForAddress(std::uintptr_t address) const
    {
        if (modules_.empty())
        {
            return std::nullopt;
        }

        const auto it = std::lower_bound(modules_.begin(), modules_.end(), address, [](const ModuleInfo& module, std::uintptr_t value)
        {
            return module.baseAddress < value;
        });

        if (it != modules_.end() && address >= it->baseAddress && address < it->endAddress)
        {
            return *it;
        }

        if (it == modules_.begin())
        {
            return std::nullopt;
        }

        const auto previous = std::prev(it);
        if (address >= previous->baseAddress && address < previous->endAddress)
        {
            return *previous;
        }

        return std::nullopt;
    }

    const std::vector<ModuleInfo>& ModuleRegistry::GetModules() const
    {
        return modules_;
    }
}
