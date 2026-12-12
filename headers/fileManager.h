#pragma once

#include "../headers/collection.h"
#include "../headers/client.h"
#include "../headers/specialist.h"
#include "../headers/advertisingCampaign.h"
#include "../headers/project.h"
#include "../headers/user.h"
#include "../headers/clientInteraction.h"
#include "../headers/campaignExpense.h"
#include "../headers/task.h"
#include "../headers/taskComment.h"
#include "../headers/timeEntry.h"
#include "../headers/notification.h"

#include <cstddef>
#include <filesystem>
#include <functional>
#include <string>
#include <string_view>
#include <unordered_set>
#include <vector>

class FileManager
{
public:
    struct CollectionsView
    {
        const Collection<Client>& clients;
        const Collection<Specialist>& specialists;
        const Collection<AdvertisingCampaign>& campaigns;
        const Collection<Project>& projects;
        const Collection<User>& users;
        const Collection<ClientInteraction>& interactions;
        const Collection<CampaignExpense>& expenses;
        const Collection<Task>& tasks;
        const Collection<TaskComment>& comments;
        const Collection<TimeEntry>& timeEntries;
        const Collection<Notification>& notifications;
    };

    struct MutableCollectionsView
    {
        Collection<Client>& clients;
        Collection<Specialist>& specialists;
        Collection<AdvertisingCampaign>& campaigns;
        Collection<Project>& projects;
        Collection<User>& users;
        Collection<ClientInteraction>& interactions;
        Collection<CampaignExpense>& expenses;
        Collection<Task>& tasks;
        Collection<TaskComment>& comments;
        Collection<TimeEntry>& timeEntries;
        Collection<Notification>& notifications;
    };

private:
    struct TransparentStringHash
    {
        using is_transparent = void;

        std::size_t operator()(std::string_view value) const noexcept
        {
            return std::hash<std::string_view>{}(value);
        }
    };
    std::filesystem::path filePath;

    // Данные, собираемые во время загрузки. Основные коллекции заменяются ими только после
    // успешной загрузки всего файла, поэтому ошибка не оставляет приложение с частичным состоянием.
    struct LoadState
    {
        Collection<Client> clients;
        Collection<Specialist> specialists;
        Collection<AdvertisingCampaign> campaigns;
        Collection<Project> projects;
        Collection<User> users;
        Collection<ClientInteraction> clientInteractions;
        Collection<CampaignExpense> campaignExpenses;
        Collection<Task> tasks;
        Collection<TaskComment> taskComments;
        Collection<TimeEntry> timeEntries;
        Collection<Notification> notifications;
        std::unordered_set<int> serviceIds;
        std::unordered_set<std::string, TransparentStringHash, std::equal_to<>> usernames;
    };

    // Последовательное чтение полей записи переменной длины (проект с услугами).
    class FieldReader;

    void writeRecords(const std::filesystem::path& path, const CollectionsView& data) const;

    void loadLine(LoadState& state, const std::string& line, int lineNumber) const;
    void loadClient(LoadState& state, const std::vector<std::string>& fields, int lineNumber) const;
    void loadSpecialist(LoadState& state, const std::vector<std::string>& fields, int lineNumber) const;
    void loadCampaign(LoadState& state, const std::vector<std::string>& fields, int lineNumber) const;
    void loadProject(LoadState& state, const std::vector<std::string>& fields, int lineNumber) const;
    void loadUser(LoadState& state, const std::vector<std::string>& fields, int lineNumber) const;
    void loadClientInteraction(LoadState& state, const std::vector<std::string>& fields, int lineNumber) const;
    void loadCampaignExpense(LoadState& state, const std::vector<std::string>& fields, int lineNumber) const;
    void loadTask(LoadState& state, const std::vector<std::string>& fields, int lineNumber) const;
    void loadTaskComment(LoadState& state, const std::vector<std::string>& fields, int lineNumber) const;
    void loadTimeEntry(LoadState& state, const std::vector<std::string>& fields, int lineNumber) const;
    void loadNotification(LoadState& state, const std::vector<std::string>& fields, int lineNumber) const;
    ServicePtr loadService(LoadState& state, FieldReader& reader) const;
    void validateExtendedRelations(const LoadState& state, int lineNumber) const;
    void validateUsers(const LoadState& state, int lineNumber) const;
    void validateClientInteractions(const LoadState& state, int lineNumber) const;
    void validateCampaignExpenses(const LoadState& state, int lineNumber) const;
    void validateTasks(const LoadState& state, int lineNumber) const;
    void validateTaskComments(const LoadState& state, int lineNumber) const;
    void validateTimeEntries(const LoadState& state, int lineNumber) const;
    void validateNotifications(const LoadState& state, int lineNumber) const;

    LoadState readDataFile(const std::filesystem::path& path) const;
    LoadState readBackupAfterFailure(const std::filesystem::path& backupPath, std::string_view mainError) const;
    void clearCollections(const MutableCollectionsView& data) const;
    void restoreFromBackup(const std::filesystem::path& backupPath, bool mainFileExists) const;
    void assignLoadedData(const MutableCollectionsView& data, LoadState&& state) const;

    void checkFields(const std::vector<std::string>& fields, std::size_t expected, int lineNumber, std::string_view type) const;

    int parseInt(const std::string& text, int lineNumber, std::string_view fieldName) const;
    double parseDouble(const std::string& text, int lineNumber, std::string_view fieldName) const;
    Date parseDate(const std::string& day, const std::string& month, const std::string& year, int lineNumber, std::string_view fieldName) const;
public:
    explicit FileManager(const std::filesystem::path& filePathTemp);

    void setFilePath(const std::filesystem::path& filePathTemp);
    const std::filesystem::path& getFilePath() const noexcept { return filePath; }

    void save(const Collection<Client>& clients, const Collection<Specialist>& specialists,
              const Collection<AdvertisingCampaign>& campaigns, const Collection<Project>& projects) const;
    void save(const CollectionsView& data) const;

    // Возвращает false, если файла данных ещё нет (первый запуск): коллекции при этом очищаются.
    // При любой ошибке выбрасывает исключение и не изменяет переданные коллекции.
    bool load(Collection<Client>& clients, Collection<Specialist>& specialists,
              Collection<AdvertisingCampaign>& campaigns, Collection<Project>& projects) const;
    bool load(MutableCollectionsView data) const;
};
