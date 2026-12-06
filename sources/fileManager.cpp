#include "../headers/fileManager.h"
#include "../headers/textFieldCodec.h"
#include "../headers/designService.h"
#include "../headers/copywritingService.h"
#include "../headers/promotionService.h"
#include "../exceptions/fileOperationException.h"
#include "../exceptions/inputFormatException.h"
#include "../exceptions/duplicateEntityException.h"
#include "../exceptions/entityNotFoundException.h"
#include "../exceptions/validationException.h"

#include <charconv>
#include <cmath>
#include <format>
#include <fstream>
#include <optional>
#include <system_error>
#include <utility>

namespace
{
// Временный файл удаляется при любом выходе из save(), в том числе при исключении.
class TemporaryFileCleanup
{
private:
    const std::filesystem::path& path;

public:
    explicit TemporaryFileCleanup(const std::filesystem::path& pathTemp) noexcept
        : path(pathTemp)
    {
    }

    TemporaryFileCleanup(const TemporaryFileCleanup&) = delete;
    TemporaryFileCleanup& operator=(const TemporaryFileCleanup&) = delete;

    ~TemporaryFileCleanup() noexcept
    {
        std::error_code error;
        std::filesystem::remove(path, error);
    }
};
} // анонимное пространство имён

class FileManager::FieldReader
{
private:
    const std::vector<std::string>& fields;
    std::size_t position{};
    int lineNumber;

public:
    FieldReader(const std::vector<std::string>& fieldsTemp, int lineNumberTemp)
        : fields(fieldsTemp), lineNumber(lineNumberTemp)
    {
    }

    const std::string& next(std::string_view fieldName)
    {
        if (position >= fields.size())
            throw InputFormatException(std::format("Line {}: the record ended before the field '{}'", lineNumber, fieldName));

        return fields[position++];
    }

    std::size_t remaining() const { return fields.size() - position; }
    int line() const { return lineNumber; }

    void expectEnd(std::string_view type) const
    {
        if (position != fields.size())
            throw InputFormatException(std::format("Line {}: {} has unexpected extra fields", lineNumber, type));
    }
};

FileManager::FileManager(const std::filesystem::path& filePathTemp) : filePath(filePathTemp)
{
    if (filePath.empty())
        throw FileOperationException("File path cannot be empty");

    const std::filesystem::path directory = filePath.parent_path();

    if (!directory.empty())
    {
        std::error_code error;
        std::filesystem::create_directories(directory, error);

        if (error)
            throw FileOperationException(std::format("Cannot create directory '{}': {}", directory.string(), error.message()));
    }
}

void FileManager::writeRecords(const std::filesystem::path& path, const Collection<Client>& clients, const Collection<Specialist>& specialists, const Collection<AdvertisingCampaign>& campaigns, const Collection<Project>& projects) const
{
    std::ofstream out(path, std::ios::out | std::ios::trunc);

    if (!out.is_open())
        throw FileOperationException(std::format("The file at the path '{}' could not be opened", path.string()));

    // Порядок записей важен при загрузке: запись может ссылаться только на уже прочитанные сущности.
    for (const auto& client : clients)
    {
        client.save(out);
        out << '\n';
    }

    for (const auto& specialist : specialists)
    {
        specialist.save(out);
        out << '\n';
    }

    for (const auto& campaign : campaigns)
    {
        campaign.save(out);
        out << '\n';
    }

    for (const auto& project : projects)
    {
        project.save(out);
        out << '\n';
    }

    if (!out)
        throw FileOperationException(std::format("The file at the path '{}' could not record", path.string()));

    out.close();

    if (out.fail())
        throw FileOperationException(std::format("The file at the path '{}' could not be closed", path.string()));
}

void FileManager::save(const Collection<Client>& clients, const Collection<Specialist>& specialists, const Collection<AdvertisingCampaign>& campaigns, const Collection<Project>& projects) const
{
    std::filesystem::path tempPath = filePath;
    tempPath += ".tmp";
    std::filesystem::path backupPath = filePath;
    backupPath += ".bak";

    const TemporaryFileCleanup cleanupTemporaryFile(tempPath);

    // Сначала всё записывается во временный файл: ошибка записи не повреждает существующие данные.
    writeRecords(tempPath, clients, specialists, campaigns, projects);

    bool backupCreated = false;

    try
    {
        if (std::filesystem::exists(filePath))
        {
            std::filesystem::remove(backupPath);
            std::filesystem::rename(filePath, backupPath);
            backupCreated = true;
        }

        std::filesystem::rename(tempPath, filePath);
    }
    catch (const std::filesystem::filesystem_error& e)
    {
        if (backupCreated)
        {
            std::error_code error;
            std::filesystem::remove(filePath, error);
            error.clear();
            std::filesystem::rename(backupPath, filePath, error);
        }

        throw FileOperationException(std::format("Failed to replace the saved data file: {}", e.what()));
    }

    if (backupCreated)
    {
        std::error_code error;
        std::filesystem::remove(backupPath, error);
    }
}

bool FileManager::load(Collection<Client>& clients, Collection<Specialist>& specialists, Collection<AdvertisingCampaign>& campaigns, Collection<Project>& projects) const
{
    std::error_code error;
    const bool exists = std::filesystem::exists(filePath, error);

    if (error)
        throw FileOperationException(std::format("Cannot check data file '{}': {}", filePath.string(), error.message()));

    if (!exists)
    {
        // Первый запуск: сохранённых данных ещё нет, это не ошибка.
        clients.clear();
        specialists.clear();
        campaigns.clear();
        projects.clear();
        return false;
    }

    std::ifstream in(filePath, std::ios::in);

    if (!in.is_open())
        throw FileOperationException(std::format("The file at the path '{}' could not be opened", filePath.string()));

    LoadState state;
    std::string line;
    int lineNumber = 0;

    while (std::getline(in, line))
    {
        ++lineNumber;

        if (!line.empty() && line.back() == '\r')
            line.pop_back();

        if (line.empty()) continue;

        try
        {
            loadLine(state, line, lineNumber);
        }
        catch (const InputFormatException&)
        {
            throw;
        }
        catch (const std::exception& e)
        {
            // любая другая проблема (дубликат, неверное значение, отсутствующая ссылка, ...) получает номер строки
            throw InputFormatException(std::format("Line {}: {}", lineNumber, e.what()));
        }
    }

    if (in.bad())
        throw FileOperationException(std::format("Read error in file '{}'", filePath.string()));

    in.close();

    clients = std::move(state.clients);
    specialists = std::move(state.specialists);
    campaigns = std::move(state.campaigns);
    projects = std::move(state.projects);

    return true;
}

void FileManager::loadLine(LoadState& state, const std::string& line, int lineNumber) const
{
    std::vector<std::string> fields = TextFieldCodec::split(line);

    const std::string type = std::move(fields.front());
    fields.erase(fields.begin());

    if (type == "CLIENT")
        loadClient(state, fields, lineNumber);
    else if (type == "SPECIALIST")
        loadSpecialist(state, fields, lineNumber);
    else if (type == "CAMPAIGN")
        loadCampaign(state, fields, lineNumber);
    else if (type == "PROJECT")
        loadProject(state, fields, lineNumber);
    else
        throw InputFormatException(std::format("Line {}: unknown record type '{}'", lineNumber, type));
}

void FileManager::loadClient(LoadState& state, const std::vector<std::string>& fields, int lineNumber) const
{
    checkFields(fields, 5, lineNumber, "CLIENT");

    const int id = parseInt(fields[0], lineNumber, "client id");

    Client client = Client::restore(id, fields[1], fields[2], fields[3], fields[4]);

    if (!state.clients.add(std::move(client)))
        throw DuplicateEntityException(std::format("Duplicate client ID {}", id));
}

void FileManager::loadSpecialist(LoadState& state, const std::vector<std::string>& fields, int lineNumber) const
{
    checkFields(fields, 5, lineNumber, "SPECIALIST");

    const int id = parseInt(fields[0], lineNumber, "specialist id");
    const int typeValue = parseInt(fields[2], lineNumber, "specialist type");

    if (typeValue < std::to_underlying(SpecialistType::Unspecified) ||
        typeValue > std::to_underlying(SpecialistType::Copywriter))
        throw InputFormatException(std::format("Line {}: invalid specialist type {}", lineNumber, typeValue));

    Specialist specialist = Specialist::restore(id, fields[1], static_cast<SpecialistType>(typeValue), fields[3], fields[4]);

    if (!state.specialists.add(std::move(specialist)))
        throw DuplicateEntityException(std::format("Duplicate specialist ID {}", id));
}

void FileManager::loadCampaign(LoadState& state, const std::vector<std::string>& fields, int lineNumber) const
{
    checkFields(fields, 13, lineNumber, "CAMPAIGN");

    const int id = parseInt(fields[0], lineNumber, "campaign id");
    const int clientId = parseInt(fields[1], lineNumber, "client id");
    const double allocatedAmount = parseDouble(fields[2], lineNumber, "allocated amount");
    const double spentAmount = parseDouble(fields[3], lineNumber, "spent amount");
    const Date startDate = parseDate(fields[6], fields[7], fields[8], lineNumber, "start date");
    const Date endDate = parseDate(fields[9], fields[10], fields[11], lineNumber, "end date");
    const int statusValue = parseInt(fields[12], lineNumber, "campaign status");

    if (statusValue < std::to_underlying(CampaignStatus::Planned) ||
        statusValue > std::to_underlying(CampaignStatus::Suspended))
        throw InputFormatException(std::format("Line {}: invalid campaign status {}", lineNumber, statusValue));

    AdvertisingCampaign::RestoreData data{
        id,
        clientId,
        Budget(allocatedAmount, spentAmount),
        fields[4],
        fields[5],
        startDate,
        endDate,
        static_cast<CampaignStatus>(statusValue)
    };

    AdvertisingCampaign campaign = AdvertisingCampaign::restore(std::move(data));

    if (state.clients.findById(clientId) == nullptr)
        throw EntityNotFoundException(std::format("Client with ID {} for campaign {} was not found", clientId, id));

    if (!state.campaigns.add(std::move(campaign)))
        throw DuplicateEntityException(std::format("Duplicate campaign ID {}", id));
}

void FileManager::loadProject(LoadState& state, const std::vector<std::string>& fields, int lineNumber) const
{
    FieldReader reader(fields, lineNumber);

    auto nextInt = [&](std::string_view fieldName)
    {
        return parseInt(reader.next(fieldName), lineNumber, fieldName);
    };

    // День, месяц и год читаются отдельными инструкциями: порядок вычисления аргументов функции не определён.
    auto nextDate = [&](std::string_view fieldName)
    {
        const std::string& day = reader.next(fieldName);
        const std::string& month = reader.next(fieldName);
        const std::string& year = reader.next(fieldName);

        return parseDate(day, month, year, lineNumber, fieldName);
    };

    const int id = nextInt("project id");
    const int campaignId = nextInt("campaign id");
    std::string name = reader.next("project name");
    std::string description = reader.next("project description");
    const Date startDate = nextDate("start date");
    const Date plannedEndDate = nextDate("planned end date");

    const int hasActualEndDate = nextInt("actual end date flag");
    std::optional<Date> actualEndDate;

    if (hasActualEndDate == 1)
        actualEndDate = nextDate("actual end date");
    else if (hasActualEndDate != 0)
        throw InputFormatException(std::format("Line {}: actual end date flag must be 0 or 1, got {}", lineNumber, hasActualEndDate));

    const int statusValue = nextInt("project status");

    if (statusValue < std::to_underlying(ProjectStatus::Planned) ||
        statusValue > std::to_underlying(ProjectStatus::Suspended))
        throw InputFormatException(std::format("Line {}: invalid project status {}", lineNumber, statusValue));

    const int serviceCount = nextInt("service count");

    if (serviceCount < 0 || static_cast<std::size_t>(serviceCount) > reader.remaining())
        throw InputFormatException(std::format("Line {}: invalid service count {}", lineNumber, serviceCount));

    ServiceList services;
    services.reserve(static_cast<std::size_t>(serviceCount));

    for (int i = 0; i < serviceCount; ++i)
        services.push_back(loadService(state, reader));

    reader.expectEnd("PROJECT");

    Project::RestoreData data{
        id,
        campaignId,
        std::move(name),
        std::move(description),
        startDate,
        plannedEndDate,
        std::move(actualEndDate),
        static_cast<ProjectStatus>(statusValue),
        std::move(services)
    };

    Project project = Project::restore(std::move(data));

    if (state.campaigns.findById(campaignId) == nullptr)
        throw EntityNotFoundException(std::format("Campaign with ID {} for project {} was not found", campaignId, id));

    if (!state.projects.add(std::move(project)))
        throw DuplicateEntityException(std::format("Duplicate project ID {}", id));
}

ServicePtr FileManager::loadService(LoadState& state, FieldReader& reader) const
{
    const int lineNumber = reader.line();

    auto nextInt = [&](std::string_view fieldName)
    {
        return parseInt(reader.next(fieldName), lineNumber, fieldName);
    };

    auto nextDouble = [&](std::string_view fieldName)
    {
        return parseDouble(reader.next(fieldName), lineNumber, fieldName);
    };

    const std::string type = reader.next("service type");

    if (type != "DESIGN" && type != "COPYWRITING" && type != "PROMOTION")
        throw InputFormatException(std::format("Line {}: unknown service type '{}'", lineNumber, type));

    const int serviceId = nextInt("service id");
    const std::string name = reader.next("service name");
    const std::string description = reader.next("service description");
    const int specialistCount = nextInt("specialist count");

    if (specialistCount < 0 || static_cast<std::size_t>(specialistCount) > reader.remaining())
        throw InputFormatException(std::format("Line {}: invalid specialist count {}", lineNumber, specialistCount));

    std::vector<int> specialistIds;
    specialistIds.reserve(static_cast<std::size_t>(specialistCount));

    for (int i = 0; i < specialistCount; ++i)
    {
        const int specialistId = nextInt("specialist id");

        if (state.specialists.findById(specialistId) == nullptr)
            throw EntityNotFoundException(std::format("Specialist with ID {} for service {} was not found", specialistId, serviceId));

        specialistIds.push_back(specialistId);
    }

    ServicePtr service;

    if (type == "DESIGN")
    {
        const double pricePerUnit = nextDouble("price per unit");
        const int quantity = nextInt("quantity");
        const int complexityValue = nextInt("complexity");

        if (complexityValue < std::to_underlying(DifLevels::Simple) ||
            complexityValue > std::to_underlying(DifLevels::Complex))
            throw InputFormatException(std::format("Line {}: invalid complexity {}", lineNumber, complexityValue));

        service = DesignService::restore(serviceId, name, description, specialistIds, pricePerUnit, quantity, static_cast<DifLevels>(complexityValue));
    }
    else if (type == "COPYWRITING")
    {
        const double pricePerThousandWords = nextDouble("price per thousand words");
        const int wordCount = nextInt("word count");

        service = CopywritingService::restore(serviceId, name, description, specialistIds, pricePerThousandWords, wordCount);
    }
    else
    {
        const double pricePerChannel = nextDouble("price per channel");
        const int channelCount = nextInt("channel count");
        const int durationMonths = nextInt("duration in months");

        service = PromotionService::restore(serviceId, name, description, specialistIds, pricePerChannel, channelCount, durationMonths);
    }

    if (!state.serviceIds.insert(serviceId).second)
        throw DuplicateEntityException(std::format("Duplicate service ID {}", serviceId));

    return service;
}

void FileManager::checkFields(const std::vector<std::string>& fields, std::size_t expected, int lineNumber, std::string_view type) const
{
    if (fields.size() != expected)
        throw InputFormatException(std::format("Line {}: {} needs {} fields, got {}", lineNumber, type, expected, fields.size()));
}

int FileManager::parseInt(const std::string& text, int lineNumber, std::string_view fieldName) const
{
    int value{};
    const char* first = text.data();
    const char* last = first + text.size();

    const auto [end, error] = std::from_chars(first, last, value);

    if (text.empty() || error != std::errc{} || end != last)
        throw InputFormatException(std::format("Line {}: {} must be an integer, got '{}'", lineNumber, fieldName, text));

    return value;
}

double FileManager::parseDouble(const std::string& text, int lineNumber, std::string_view fieldName) const
{
    double value{};
    const char* first = text.data();
    const char* last = first + text.size();

    const auto [end, error] = std::from_chars(first, last, value);

    if (text.empty() || error != std::errc{} || end != last || !std::isfinite(value))
        throw InputFormatException(std::format("Line {}: {} must be a number, got '{}'", lineNumber, fieldName, text));

    return value;
}

Date FileManager::parseDate(const std::string& day, const std::string& month, const std::string& year, int lineNumber, std::string_view fieldName) const
{
    const int dayValue = parseInt(day, lineNumber, fieldName);
    const int monthValue = parseInt(month, lineNumber, fieldName);
    const int yearValue = parseInt(year, lineNumber, fieldName);

    try
    {
        return Date(dayValue, monthValue, yearValue);
    }
    catch (const ValidationException&)
    {
        throw InputFormatException(std::format("Line {}: {} is not a valid date ({}.{}.{})", lineNumber, fieldName, dayValue, monthValue, yearValue));
    }
}
