#pragma once

#include "../headers/auditEvent.h"
#include <filesystem>
#include <string_view>
#include <string>
#include <vector>

class AuditManager
{
private:
    std::filesystem::path filePath;
public:
    explicit AuditManager(const std::filesystem::path& filePathTemp = "logs/audit.log");
    void recordChecked(int userId, std::string_view action, std::string_view entityType,
                       int entityId, std::string_view details) const;
    void record(int userId, std::string_view action, std::string_view entityType,
                int entityId, std::string_view details) const noexcept;
    std::vector<std::string> readRecentEntries(std::size_t limit = 200) const;
    int getHighestDeletedUserId() const;
    int getHighestDeletedSpecialistId() const;
    const std::filesystem::path& getFilePath() const noexcept;
};
