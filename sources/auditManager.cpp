#include "../headers/auditManager.h"
#include "../headers/textFieldCodec.h"
#include "../exceptions/auditLogException.h"

#include <chrono>
#include <charconv>
#include <ctime>
#include <deque>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <cstdio>
#include <sstream>
#include <stdexcept>

namespace
{
void reportAuditLogFailure(std::string_view message) noexcept
{
    constexpr std::string_view prefix = "Audit log write failed: ";

    // The fallback logger must not throw while handling another logging failure.
    (void)std::fwrite(prefix.data(), sizeof(char), prefix.size(), stderr);
    (void)std::fwrite(message.data(), sizeof(char), message.size(), stderr);
    (void)std::fputc('\n', stderr);
}
} // namespace

AuditManager::AuditManager(const std::filesystem::path& filePathTemp) : filePath(filePathTemp)
{
    if (filePath.empty())
        throw std::invalid_argument("Audit log path cannot be empty");
    if (!filePath.parent_path().empty())
        std::filesystem::create_directories(filePath.parent_path());
}

void AuditManager::recordChecked(int userId, std::string_view action, std::string_view entityType,
                                int entityId, std::string_view details) const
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
    if (!out.is_open())
        throw AuditLogException("Cannot open the audit log for writing");

    out << timestamp.str() << '#'
        << userId << '#'
        << TextFieldCodec::encode(action) << '#'
        << TextFieldCodec::encode(entityType) << '#'
        << entityId << '#'
        << TextFieldCodec::encode(details) << '\n';
    out.flush();
    if (!out)
        throw AuditLogException("Cannot write the audit record");
}

void AuditManager::record(int userId, std::string_view action, std::string_view entityType,
                          int entityId, std::string_view details) const noexcept
{
    try
    {
        recordChecked(userId, action, entityType, entityId, details);
    }
    catch (const std::exception& error)
    {
        reportAuditLogFailure(error.what());
    }
    catch (...)
    {
        reportAuditLogFailure("unknown error");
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

int AuditManager::getHighestDeletedUserId() const
{
    std::error_code fileError;
    const bool logExists = std::filesystem::exists(filePath, fileError);
    if (fileError)
        throw AuditLogException("Cannot inspect the audit log while restoring user identifiers");
    if (!logExists)
        return 0;

    std::ifstream in(filePath);
    if (!in.is_open())
        throw AuditLogException("Cannot read the audit log while restoring user identifiers");

    int highestDeletedId{};
    std::string line;
    while (std::getline(in, line))
    {
        const std::size_t timestampEnd = line.find('#');
        if (timestampEnd == std::string::npos)
            continue;
        const std::size_t actorEnd = line.find('#', timestampEnd + 1);
        if (actorEnd == std::string::npos)
            continue;
        const std::size_t actionEnd = line.find('#', actorEnd + 1);
        if (actionEnd == std::string::npos)
            continue;
        const std::size_t entityTypeEnd = line.find('#', actionEnd + 1);
        if (entityTypeEnd == std::string::npos)
            continue;
        const std::size_t entityIdEnd = line.find('#', entityTypeEnd + 1);
        if (entityIdEnd == std::string::npos)
            continue;

        const std::string_view action(line.data() + actorEnd + 1, actionEnd - actorEnd - 1);
        if (const std::string_view entityType(line.data() + actionEnd + 1,
                                              entityTypeEnd - actionEnd - 1);
            action != "DELETE" || entityType != "USER")
            continue;

        int deletedUserId{};
        const char* idBegin = line.data() + entityTypeEnd + 1;
        const char* idEnd = line.data() + entityIdEnd;
        const auto [parsedEnd, error] = std::from_chars(idBegin, idEnd, deletedUserId);
        if (error == std::errc{} && parsedEnd == idEnd && deletedUserId > highestDeletedId)
            highestDeletedId = deletedUserId;
    }

    if (in.bad())
        throw AuditLogException("The audit log could not be read completely while restoring user identifiers");

    return highestDeletedId;
}


int AuditManager::getHighestDeletedSpecialistId() const
{
    std::error_code fileError;
    const bool logExists = std::filesystem::exists(filePath, fileError);
    if (fileError)
        throw AuditLogException("Cannot inspect the audit log while restoring specialist identifiers");
    if (!logExists)
        return 0;

    std::ifstream in(filePath);
    if (!in.is_open())
        throw AuditLogException("Cannot read the audit log while restoring specialist identifiers");

    int highestDeletedId{};
    std::string line;
    while (std::getline(in, line))
    {
        const std::size_t timestampEnd = line.find('#');
        if (timestampEnd == std::string::npos)
            continue;
        const std::size_t actorEnd = line.find('#', timestampEnd + 1);
        if (actorEnd == std::string::npos)
            continue;
        const std::size_t actionEnd = line.find('#', actorEnd + 1);
        if (actionEnd == std::string::npos)
            continue;
        const std::size_t entityTypeEnd = line.find('#', actionEnd + 1);
        if (entityTypeEnd == std::string::npos)
            continue;
        const std::size_t entityIdEnd = line.find('#', entityTypeEnd + 1);
        if (entityIdEnd == std::string::npos)
            continue;

        const std::string_view action(line.data() + actorEnd + 1, actionEnd - actorEnd - 1);
        if (const std::string_view entityType(line.data() + actionEnd + 1,
                                              entityTypeEnd - actionEnd - 1);
            action != "DELETE" || entityType != "SPECIALIST")
            continue;

        int deletedSpecialistId{};
        const char* idBegin = line.data() + entityTypeEnd + 1;
        const char* idEnd = line.data() + entityIdEnd;
        const auto [parsedEnd, error] = std::from_chars(idBegin, idEnd, deletedSpecialistId);
        if (error == std::errc{} && parsedEnd == idEnd && deletedSpecialistId > highestDeletedId)
            highestDeletedId = deletedSpecialistId;
    }

    if (in.bad())
        throw AuditLogException("The audit log could not be read completely while restoring specialist identifiers");

    return highestDeletedId;
}

const std::filesystem::path& AuditManager::getFilePath() const noexcept { return filePath; }
