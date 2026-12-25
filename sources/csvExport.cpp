#include "../headers/csvExport.h"
#include "../exceptions/fileOperationException.h"

#include <charconv>
#include <cmath>
#include <fstream>

namespace
{
// Определяет, может ли значение CSV интерпретироваться табличным редактором как формула.
bool isFormulaLikeValue(std::string_view value)
{
    std::size_t first = 0;
    while (first < value.size() &&
           (value[first] == ' ' || value[first] == '\t' || value[first] == '\r' || value[first] == '\n'))
        ++first;

    if (first == value.size())
        return false;

    const char firstCharacter = value[first];
    if (firstCharacter == '=' || firstCharacter == '+' || firstCharacter == '@')
        return true;
    if (firstCharacter != '-')
        return false;

    // Чистые отрицательные числа остаются числами, а не превращаются в текст.
    double numericValue{};
    const char* begin = value.data() + static_cast<std::ptrdiff_t>(first);
    const char* end = value.data() + value.size();
    const auto [position, error] = std::from_chars(begin, end, numericValue, std::chars_format::general);
    return error != std::errc{} || position != end || !std::isfinite(numericValue);
}

// Экранирует значение для безопасной записи в CSV с учётом разделителей и кавычек.
std::string escapeCsv(std::string_view value)
{
    std::string result = "\"";
    if (isFormulaLikeValue(value))
        result += '\'';

    for (char character : value)
    {
        if (character == '\"') result += "\"\"";
        else result += character;
    }
    result += '\"';
    return result;
}
}

namespace CsvExport
{
// Записывает подготовленные строки в CSV-файл по указанному пути.
void write(const std::filesystem::path& filePath,
                        const std::vector<std::vector<std::string>>& rows)
{
    if (filePath.empty())
        throw FileOperationException("CSV destination path cannot be empty");
    if (!filePath.parent_path().empty())
        std::filesystem::create_directories(filePath.parent_path());

    std::ofstream out(filePath, std::ios::out | std::ios::trunc);
    if (!out)
        throw FileOperationException("CSV file could not be opened");

    out << "\x{EF}\x{BB}\x{BF}";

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
} // namespace CsvExport
