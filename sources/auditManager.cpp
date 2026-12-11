#include "../headers/auditManager.h"
#include "../headers/textFieldCodec.h"

#include <chrono>
#include <cstdio>
#include <ctime>
#include <filesystem>
#include <fstream>
#include <deque>
#include <stdexcept>
#include <iomanip>
#include <sstream>

AuditManager::AuditManager(const std::filesystem::path& filePathTemp) : filePath(filePathTemp)
{
    if (filePath.empty())
        throw std::invalid_argument("Audit log path cannot be empty");
    if (!filePath.parent_path().empty())
        std::filesystem::create_directories(filePath.parent_path());
}

void AuditManager::record(int userId, std::string_view action, std::string_view entityType,
                          int entityId, std::string_view details) const noexcept
{
    try
    {
        const auto now = std::chrono::system_clock::to_time_t(std::chrono::system_clock::now());
        std::tm localTime{};
#ifdef _WIN32
        localtime_s(&localTime, &now);
#else
        localtime_r(&now, &localTime);
#endif
        std::ostringstream timestamp;
        timestamp << std::put_time(&localTime, "%Y-%m-%d %H:%M:%S");
        std::ofstream out(filePath, std::ios::app);
        if (!out)
            return;
        out << timestamp.str() << '#'
            << userId << '#'
            << TextFieldCodec::encode(action) << '#'
            << TextFieldCodec::encode(entityType) << '#'
            << entityId << '#'
            << TextFieldCodec::encode(details) << '\n';
    }
    catch (const std::exception& error)
    {
        std::fprintf(stderr, "Audit log write failed: %s\\n", error.what());
    }
    catch (...)
    {
        std::fputs("Audit log write failed: unknown error\\n", stderr);
    }
}

std::vector<std::string> AuditManager::readRecentEntries(std::size_t limit) const
{
    std::ifstream in(filePath);
    if (!in)
        return {};

    std::deque<std::string> recent;
    std::string line;
    while (std::getline(in, line))
    {
        recent.push_back(std::move(line));
        if (recent.size() > limit)
            recent.pop_front();
    }

    std::vector<std::string> result;
    result.reserve(recent.size());
    for (auto it = recent.rbegin(); it != recent.rend(); ++it)
        result.push_back(*it);
    return result;
}

const std::filesystem::path& AuditManager::getFilePath() const noexcept { return filePath; }
