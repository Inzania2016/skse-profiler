#pragma once

#include "CRTScan/Types.h"

#include <cstdint>
#include <optional>
#include <vector>

namespace CRTScan
{
    class ModuleRegistry
    {
    public:
        void RefreshModules();
        std::optional<ModuleInfo> FindModuleForAddress(std::uintptr_t address) const;
        const std::vector<ModuleInfo>& GetModules() const;

    private:
        std::vector<ModuleInfo> modules_;
    };
}
