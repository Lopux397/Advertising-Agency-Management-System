#pragma once

#include "../headers/collection.h"
#include "../headers/client.h"
#include "../headers/specialist.h"
#include "../headers/advertisingCampaign.h"
#include "../headers/project.h"

#include <cstddef>
#include <filesystem>
#include <string>
#include <string_view>
#include <unordered_set>
#include <vector>

class FileManager
{
private:
    std::filesystem::path filePath;

    // Данные, собираемые во время загрузки. Основные коллекции заменяются ими только после
    // успешной загрузки всего файла, поэтому ошибка не оставляет приложение с частичным состоянием.
    struct LoadState
    {
        Collection<Client> clients;
        Collection<Specialist> specialists;
        Collection<AdvertisingCampaign> campaigns;
        Collection<Project> projects;
        std::unordered_set<int> serviceIds;
    };

    // Последовательное чтение полей записи переменной длины (проект с услугами).
    class FieldReader;

    void writeRecords(const std::filesystem::path& path, const Collection<Client>& clients, const Collection<Specialist>& specialists, const Collection<AdvertisingCampaign>& campaigns, const Collection<Project>& projects) const;

    void loadLine(LoadState& state, const std::string& line, int lineNumber) const;
    void loadClient(LoadState& state, const std::vector<std::string>& fields, int lineNumber) const;
    void loadSpecialist(LoadState& state, const std::vector<std::string>& fields, int lineNumber) const;
    void loadCampaign(LoadState& state, const std::vector<std::string>& fields, int lineNumber) const;
    void loadProject(LoadState& state, const std::vector<std::string>& fields, int lineNumber) const;
    ServicePtr loadService(LoadState& state, FieldReader& reader) const;

    void checkFields(const std::vector<std::string>& fields, std::size_t expected, int lineNumber, std::string_view type) const;

    int parseInt(const std::string& text, int lineNumber, std::string_view fieldName) const;
    double parseDouble(const std::string& text, int lineNumber, std::string_view fieldName) const;
    Date parseDate(const std::string& day, const std::string& month, const std::string& year, int lineNumber, std::string_view fieldName) const;
public:
    explicit FileManager(const std::filesystem::path& filePathTemp);

    void save(const Collection<Client>& clients, const Collection<Specialist>& specialists, const Collection<AdvertisingCampaign>& campaigns, const Collection<Project>& projects) const;

    // Возвращает false, если файла данных ещё нет (первый запуск): коллекции при этом очищаются.
    // При любой ошибке выбрасывает исключение и не изменяет переданные коллекции.
    bool load(Collection<Client>& clients, Collection<Specialist>& specialists, Collection<AdvertisingCampaign>& campaigns, Collection<Project>& projects) const;
};
