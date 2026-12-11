#include "../headers/csvExporter.h"
#include "../exceptions/fileOperationException.h"

#include <fstream>

namespace
{
std::string escapeCsv(std::string_view value)
{
    std::string result = "\"";
    for (char character : value)
    {
        if (character == '\"') result += "\"\"";
        else result += character;
    }
    result += '\"';
    return result;
}
}

void CsvExporter::write(const std::filesystem::path& filePath,
                        const std::vector<std::vector<std::string>>& rows)
{
    if (filePath.empty())
        throw FileOperationException("CSV destination path cannot be empty");
    if (!filePath.parent_path().empty())
        std::filesystem::create_directories(filePath.parent_path());

    std::ofstream out(filePath, std::ios::out | std::ios::trunc);
    if (!out)
        throw FileOperationException("CSV file could not be opened");

    for (const auto& row : rows)
    {
        for (std::size_t i = 0; i < row.size(); ++i)
        {
            if (i > 0) out << ';';
            out << escapeCsv(row[i]);
        }
        out << '\n';
    }
    if (!out)
        throw FileOperationException("CSV file could not be written");
}
