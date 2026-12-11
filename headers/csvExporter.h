#pragma once

#include <filesystem>
#include <string_view>
#include <vector>

class CsvExporter
{
public:
    static void write(const std::filesystem::path& filePath,
                      const std::vector<std::vector<std::string>>& rows);
};
