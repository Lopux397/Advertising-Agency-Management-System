#pragma once

#include <filesystem>
#include <string>
#include <string_view>
#include <vector>

namespace CsvExport
{
    void write(const std::filesystem::path& filePath,
                      const std::vector<std::vector<std::string>>& rows);
} // namespace CsvExport
