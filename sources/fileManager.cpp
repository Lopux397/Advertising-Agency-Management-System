#include "../headers/fileManager.h"
#include "../headers/textFieldCodec.h"
#include "../headers/designService.h"
#include "../headers/copywritingService.h"
#include "../headers/promotionService.h"
#include "../headers/user.h"
#include "../headers/clientInteraction.h"
#include "../headers/campaignExpense.h"
#include "../headers/task.h"
#include "../headers/taskComment.h"
#include "../headers/timeEntry.h"
#include "../headers/notification.h"
#include "../exceptions/fileOperationException.h"
#include "../exceptions/inputFormatException.h"
#include "../exceptions/duplicateEntityException.h"
#include "../exceptions/entityNotFoundException.h"
#include "../exceptions/validationException.h"
#include "../exceptions/dateTimeException.h"

#include <algorithm>
#include <charconv>
#include <cmath>
#include <format>
#include <fstream>
#include <optional>
#include <system_error>
#include <unordered_map>
#include <utility>

namespace
{
// Временный файл удаляется при любом выходе из save(), в том числе при исключении.
class TemporaryFileCleanup
{
private:
    const std::filesystem::path& path;

public:
    // Обеспечивает автоматическую очистку временного файла при выходе объекта из области видимости.
    explicit TemporaryFileCleanup(const std::filesystem::path& pathTemp) noexcept
        : path(pathTemp)
    {
    }

    TemporaryFileCleanup(const TemporaryFileCleanup&) = delete;
    TemporaryFileCleanup& operator=(const TemporaryFileCleanup&) = delete;

    // Освобождает ресурсы объекта и выполняет необходимые завершающие действия.
    ~TemporaryFileCleanup() noexcept
    {
        std::error_code error;
        std::filesystem::remove(path, error);
    }
};

// Проверяет количество и структуру полей записи перед её разбором.
void checkFields(const std::vector<std::string>& fields, std::size_t expected,
                 int lineNumber, std::string_view type)
{
    if (fields.size() != expected)
        throw InputFormatException(std::format("Line {}: {} needs {} fields, got {}", lineNumber, type, expected, fields.size()));
}

// Преобразует текстовое поле в целое число и сообщает об ошибке при неверном формате.
int parseInt(const std::string& text, int lineNumber, std::string_view fieldName)
{
    int value{};
    const char* first = text.data();
    const char* last = first + text.size();

    const auto [end, error] = std::from_chars(first, last, value);

    if (text.empty() || error != std::errc{} || end != last)
        throw InputFormatException(std::format("Line {}: {} must be an integer, got '{}'", lineNumber, fieldName, text));

    return value;
}

// Преобразует текстовое поле в вещественное число и проверяет корректность значения.
double parseDouble(const std::string& text, int lineNumber, std::string_view fieldName)
{
    double value{};
    const char* first = text.data();
    const char* last = first + text.size();

    const auto [end, error] = std::from_chars(first, last, value);

    if (text.empty() || error != std::errc{} || end != last || !std::isfinite(value))
        throw InputFormatException(std::format("Line {}: {} must be a number, got '{}'", lineNumber, fieldName, text));

    return value;
}

// Разбирает строковое представление даты и проверяет её допустимость.
Date parseDate(const std::string& day, const std::string& month, const std::string& year,
               int lineNumber, std::string_view fieldName)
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

} // анонимное пространство имён

class FileManager::FieldReader
{
private:
    const std::vector<std::string>& fields;
    std::size_t position{};
    int lineNumber;

public:
    // Подготавливает последовательное чтение полей из одной строки файла.
    FieldReader(const std::vector<std::string>& fieldsTemp, int lineNumberTemp)
        : fields(fieldsTemp), lineNumber(lineNumberTemp)
    {
    }

    // Читает и возвращает следующее поле текущей записи.
    const std::string& next(std::string_view fieldName)
    {
        if (position >= fields.size())
            throw InputFormatException(std::format("Line {}: the record ended before the field '{}'", lineNumber, fieldName));

        return fields[position++];
    }

    // Возвращает оставшуюся часть строки, ещё не обработанную считывателем полей.
    std::size_t remaining() const { return fields.size() - position; }
    // Возвращает исходную строку, которую в данный момент разбирает считыватель.
    int line() const { return lineNumber; }

    // Проверяет, что после ожидаемых полей не осталось лишних данных.
    void expectEnd(std::string_view type) const
    {
        if (position != fields.size())
            throw InputFormatException(std::format("Line {}: {} has unexpected extra fields", lineNumber, type));
    }
};

// Инициализирует файловый менеджер и задаёт путь, используемый для хранения данных.
FileManager::FileManager(const std::filesystem::path& filePathTemp)
{
    setFilePath(filePathTemp);
}

// Изменяет путь к файлу, используемому для сохранения и загрузки данных.
void FileManager::setFilePath(const std::filesystem::path& filePathTemp)
{
    if (filePathTemp.empty())
        throw FileOperationException("File path cannot be empty");

    if (const std::filesystem::path directory = filePathTemp.parent_path();
        !directory.empty())
    {
        std::error_code error;
        std::filesystem::create_directories(directory, error);
        if (error)
            throw FileOperationException(std::format("Cannot create directory '{}': {}", directory.string(), error.message()));
    }

    filePath = filePathTemp;
}

// Записывает подготовленные записи всех типов объектов в указанный файл.
void FileManager::writeRecords(const std::filesystem::path& path, const CollectionsView& data) const
{
    std::ofstream out(path, std::ios::out | std::ios::trunc);

    if (!out.is_open())
        throw FileOperationException(std::format("The file at the path '{}' could not be opened", path.string()));

    // Версия формата позволяет расширять набор записей и сохранять совместимость со старыми файлами.
    out << "FORMAT#1\n";

    // Порядок записей важен при загрузке: запись может ссылаться только на уже прочитанные сущности.
    for (const auto& client : data.clients)
    {
        client.save(out);
        out << '\n';
    }

    for (const auto& specialist : data.specialists)
    {
        specialist.save(out);
        out << '\n';
    }

    for (const auto& campaign : data.campaigns)
    {
        campaign.save(out);
        out << '\n';
    }

    for (const auto& project : data.projects)
    {
        project.save(out);
        out << '\n';
    }

    for (const auto& user : data.users)
    {
        user.save(out);
        out << '\n';
    }
    for (const auto& interaction : data.interactions)
    {
        interaction.save(out);
        out << '\n';
    }
    for (const auto& expense : data.expenses)
    {
        expense.save(out);
        out << '\n';
    }
    for (const auto& task : data.tasks)
    {
        task.save(out);
        out << '\n';
    }
    for (const auto& comment : data.comments)
    {
        comment.save(out);
        out << '\n';
    }
    for (const auto& entry : data.timeEntries)
    {
        entry.save(out);
        out << '\n';
    }
    for (const auto& notification : data.notifications)
    {
        notification.save(out);
        out << '\n';
    }

    if (!out)
        throw FileOperationException(std::format("The file at the path '{}' could not record", path.string()));

    out.close();

    if (out.fail())
        throw FileOperationException(std::format("The file at the path '{}' could not be closed", path.string()));
}

// Объединяет переданные коллекции в общий набор и передаёт его процедуре сохранения.
void FileManager::save(const Collection<Client>& clients, const Collection<Specialist>& specialists,
                       const Collection<AdvertisingCampaign>& campaigns, const Collection<Project>& projects) const
{
    const Collection<User> users;
    const Collection<ClientInteraction> interactions;
    const Collection<CampaignExpense> expenses;
    const Collection<Task> tasks;
    const Collection<TaskComment> comments;
    const Collection<TimeEntry> timeEntries;
    const Collection<Notification> notifications;
    save({clients, specialists, campaigns, projects, users, interactions, expenses,
          tasks, comments, timeEntries, notifications});
}

// Записывает все коллекции системы во временный файл и безопасно заменяет основной файл, используя резервную копию.
void FileManager::save(const CollectionsView& data) const
{
    std::filesystem::path tempPath = filePath;
    tempPath += ".tmp";
    std::filesystem::path backupPath = filePath;
    backupPath += ".bak";

    const TemporaryFileCleanup cleanupTemporaryFile(tempPath);

    // Сначала всё записывается во временный файл: ошибка записи не повреждает существующие данные.
    writeRecords(tempPath, data);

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

// Подготавливает временные коллекции и передаёт их основной процедуре загрузки данных.
bool FileManager::load(Collection<Client>& clients, Collection<Specialist>& specialists,
                       Collection<AdvertisingCampaign>& campaigns, Collection<Project>& projects) const
{
    Collection<User> users;
    Collection<ClientInteraction> interactions;
    Collection<CampaignExpense> expenses;
    Collection<Task> tasks;
    Collection<TaskComment> comments;
    Collection<TimeEntry> timeEntries;
    Collection<Notification> notifications;
    return load({clients, specialists, campaigns, projects, users, interactions, expenses,
                 tasks, comments, timeEntries, notifications});
}

// Загружает и проверяет записи основного файла, а при необходимости использует резервную копию; рабочие коллекции обновляются только после успешной проверки.
bool FileManager::load(const MutableCollectionsView& data) const
{
    std::filesystem::path backupPath = filePath;
    backupPath += ".bak";

    std::error_code error;
    const bool mainFileExists = std::filesystem::exists(filePath, error);
    if (error)
        throw FileOperationException(std::format("Cannot check data file '{}': {}", filePath.string(), error.message()));

    error.clear();
    const bool backupFileExists = std::filesystem::exists(backupPath, error);
    if (error)
        throw FileOperationException(std::format("Cannot check backup file '{}': {}", backupPath.string(), error.message()));

    if (!mainFileExists && !backupFileExists)
    {
        clearCollections(data);
        return false;
    }

    LoadState state;
    bool loadedFromBackup = false;
    if (mainFileExists)
    {
        try
        {
            state = readDataFile(filePath);
        }
        catch (const InputFormatException& mainError)
        {
            if (!backupFileExists)
                throw;
            state = readBackupAfterFailure(backupPath, mainError.what());
            loadedFromBackup = true;
        }
        catch (const FileOperationException& mainError)
        {
            if (!backupFileExists)
                throw;
            state = readBackupAfterFailure(backupPath, mainError.what());
            loadedFromBackup = true;
        }
    }
    else
    {
        state = readDataFile(backupPath);
        loadedFromBackup = true;
    }

    if (loadedFromBackup)
        restoreFromBackup(backupPath, mainFileExists);

    assignLoadedData(data, std::move(state));
    return true;
}

// Читает основной файл данных и подготавливает его записи к загрузке.
FileManager::LoadState FileManager::readDataFile(const std::filesystem::path& path) const
{
    std::ifstream in(path, std::ios::in);
    if (!in.is_open())
        throw FileOperationException(std::format("The file at the path '{}' could not be opened", path.string()));

    LoadState state;
    std::string line;
    int lineNumber = 0;
    while (std::getline(in, line))
    {
        ++lineNumber;
        if (!line.empty() && line.back() == '\r')
            line.pop_back();
        if (line.empty())
            continue;

        try
        {
            loadLine(state, line, lineNumber);
        }
        catch (const ValidationException& exception)
        {
            throw InputFormatException(std::format("Line {}: {}", lineNumber, exception.what()));
        }
        catch (const DuplicateEntityException& exception)
        {
            throw InputFormatException(std::format("Line {}: {}", lineNumber, exception.what()));
        }
        catch (const EntityNotFoundException& exception)
        {
            throw InputFormatException(std::format("Line {}: {}", lineNumber, exception.what()));
        }
        catch (const DateTimeException& exception)
        {
            throw InputFormatException(std::format("Line {}: {}", lineNumber, exception.what()));
        }
    }

    if (in.bad())
        throw FileOperationException(std::format("Read error in file '{}'", path.string()));

    in.close();
    validateExtendedRelations(state, lineNumber);
    return state;
}

// Пытается восстановить данные из резервной копии, если чтение основного файла завершилось ошибкой.
FileManager::LoadState FileManager::readBackupAfterFailure(const std::filesystem::path& backupPath,
                                                            std::string_view mainError) const
{
    try
    {
        return readDataFile(backupPath);
    }
    catch (const InputFormatException& backupError)
    {
        throw FileOperationException(std::format(
            "The main data file '{}' is invalid ({}), and its backup '{}' is also invalid ({})",
            filePath.string(), mainError, backupPath.string(), backupError.what()));
    }
    catch (const FileOperationException& backupError)
    {
        throw FileOperationException(std::format(
            "The main data file '{}' could not be read ({}), and its backup '{}' could not be read ({})",
            filePath.string(), mainError, backupPath.string(), backupError.what()));
    }
}

// Очищает рабочие коллекции перед переносом в них новой загруженной информации.
void FileManager::clearCollections(const MutableCollectionsView& data) const
{
    data.clients.clear();
    data.specialists.clear();
    data.campaigns.clear();
    data.projects.clear();
    data.users.clear();
    data.interactions.clear();
    data.expenses.clear();
    data.tasks.clear();
    data.comments.clear();
    data.timeEntries.clear();
    data.notifications.clear();
}

// Восстанавливает основной файл данных из резервной копии.
void FileManager::restoreFromBackup(const std::filesystem::path& backupPath, bool mainFileExists) const
{
    // Сохраняет повреждённый файл отдельно и восстанавливает основной файл из проверенной копии.
    std::filesystem::path recoveryTempPath = filePath;
    recoveryTempPath += ".restore.tmp";
    std::filesystem::path damagedPath = filePath;
    damagedPath += ".corrupt";

    std::error_code error;
    std::filesystem::remove(recoveryTempPath, error);
    if (error)
        throw FileOperationException(std::format("Cannot remove stale recovery file '{}': {}",
                                                 recoveryTempPath.string(), error.message()));

    std::filesystem::copy_file(backupPath, recoveryTempPath,
                               std::filesystem::copy_options::overwrite_existing);

    bool damagedFileMoved = false;
    try
    {
        if (mainFileExists)
        {
            std::filesystem::remove(damagedPath, error);
            if (error)
                throw FileOperationException(std::format("Cannot remove previous damaged file '{}': {}",
                                                         damagedPath.string(), error.message()));
            std::filesystem::rename(filePath, damagedPath);
            damagedFileMoved = true;
        }
        std::filesystem::rename(recoveryTempPath, filePath);
    }
    catch (const std::filesystem::filesystem_error& restoreError)
    {
        if (damagedFileMoved)
        {
            std::error_code restoreErrorCode;
            std::filesystem::rename(damagedPath, filePath, restoreErrorCode);
        }
        throw FileOperationException(std::format("Could not restore the data file from backup: {}",
                                                 restoreError.what()));
    }
}

// Переносит полностью проверенные временные данные в рабочие коллекции системы.
void FileManager::assignLoadedData(const MutableCollectionsView& data, LoadState&& state) const
{
    data.clients = std::move(state.clients);
    data.specialists = std::move(state.specialists);
    data.campaigns = std::move(state.campaigns);
    data.projects = std::move(state.projects);
    data.users = std::move(state.users);
    data.interactions = std::move(state.clientInteractions);
    data.expenses = std::move(state.campaignExpenses);
    data.tasks = std::move(state.tasks);
    data.comments = std::move(state.taskComments);
    data.timeEntries = std::move(state.timeEntries);
    data.notifications = std::move(state.notifications);
}

// Разбирает одну строку файла и направляет её в обработчик соответствующего типа записи.
void FileManager::loadLine(LoadState& state, const std::string& line, int lineNumber) const
{
    std::vector<std::string> fields = TextFieldCodec::split(line);

    const std::string type = std::move(fields.front());
    fields.erase(fields.begin());

    if (type == "FORMAT")
    {
        checkFields(fields, 1, lineNumber, "FORMAT");
        if (fields.front() != "1" && fields.front() != "2")
            throw InputFormatException(std::format("Line {}: unsupported data format version '{}'", lineNumber, fields.front()));
    }
    else if (type == "CLIENT")
        loadClient(state, fields, lineNumber);
    else if (type == "SPECIALIST")
        loadSpecialist(state, fields, lineNumber);
    else if (type == "CAMPAIGN")
        loadCampaign(state, fields, lineNumber);
    else if (type == "PROJECT")
        loadProject(state, fields, lineNumber);
    else if (type == "USER")
        loadUser(state, fields, lineNumber);
    else if (type == "CLIENT_INTERACTION")
        loadClientInteraction(state, fields, lineNumber);
    else if (type == "CAMPAIGN_EXPENSE")
        loadCampaignExpense(state, fields, lineNumber);
    else if (type == "TASK")
        loadTask(state, fields, lineNumber);
    else if (type == "TASK_COMMENT")
        loadTaskComment(state, fields, lineNumber);
    else if (type == "TIME_ENTRY")
        loadTimeEntry(state, fields, lineNumber);
    else if (type == "NOTIFICATION")
        loadNotification(state, fields, lineNumber);
    else
        throw InputFormatException(std::format("Line {}: unknown record type '{}'", lineNumber, type));
}

// Восстанавливает клиента из одной записи файла и проверяет его поля.
void FileManager::loadClient(LoadState& state, const std::vector<std::string>& fields, int lineNumber) const
{
    checkFields(fields, 5, lineNumber, "CLIENT");

    const int id = parseInt(fields[0], lineNumber, "client id");

    Client client = Client::restore(id, fields[1], fields[2], fields[3], fields[4]);

    if (!state.clients.add(std::move(client)))
        throw DuplicateEntityException(std::format("Duplicate client ID {}", id));
}

// Восстанавливает специалиста из записи файла с проверкой его параметров.
void FileManager::loadSpecialist(LoadState& state, const std::vector<std::string>& fields, int lineNumber) const
{
    if (fields.size() != 5 && fields.size() != 7)
        throw InputFormatException(std::format("Line {}: SPECIALIST needs 5 or 7 fields, got {}", lineNumber, fields.size()));

    const int id = parseInt(fields[0], lineNumber, "specialist id");
    const int typeValue = parseInt(fields[2], lineNumber, "specialist type");

    if (typeValue < std::to_underlying(SpecialistType::Unspecified) ||
        typeValue > std::to_underlying(SpecialistType::Copywriter))
        throw InputFormatException(std::format("Line {}: invalid specialist type {}", lineNumber, typeValue));

    bool active = true;
    int weeklyCapacityMinutes = 2400;
    if (fields.size() == 7)
    {
        const int activeValue = parseInt(fields[5], lineNumber, "specialist active flag");
        weeklyCapacityMinutes = parseInt(fields[6], lineNumber, "weekly capacity");
        if (activeValue != 0 && activeValue != 1)
            throw InputFormatException(std::format("Line {}: specialist active flag must be 0 or 1", lineNumber));
        active = activeValue == 1;
    }
    Specialist specialist = Specialist::restore(id, fields[1], static_cast<SpecialistType>(typeValue),
                                                  fields[3], fields[4], active, weeklyCapacityMinutes);

    if (!state.specialists.add(std::move(specialist)))
        throw DuplicateEntityException(std::format("Duplicate specialist ID {}", id));
}

// Восстанавливает рекламную кампанию и её бюджет из записи файла.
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

// Восстанавливает проект и входящие в него услуги из сохранённой записи.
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

// Создаёт объект нужного производного типа услуги по данным файла.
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


// Восстанавливает учётную запись пользователя и её параметры безопасности.
void FileManager::loadUser(LoadState& state, const std::vector<std::string>& fields, int lineNumber) const
{
    checkFields(fields, 7, lineNumber, "USER");
    const int id = parseInt(fields[0], lineNumber, "user id");
    const int roleValue = parseInt(fields[4], lineNumber, "user role");
    const int activeValue = parseInt(fields[6], lineNumber, "user active flag");
    if (roleValue < std::to_underlying(Role::Admin) || roleValue > std::to_underlying(Role::Specialist))
        throw InputFormatException(std::format("Line {}: invalid user role", lineNumber));
    if (activeValue != 0 && activeValue != 1)
        throw InputFormatException(std::format("Line {}: user active flag must be 0 or 1", lineNumber));
    std::optional<int> specialistId;
    if (fields[5] != "-")
        specialistId = parseInt(fields[5], lineNumber, "specialist id");
    const auto role = static_cast<Role>(roleValue);
    if ((role == Role::Specialist) != specialistId.has_value())
        throw InputFormatException(std::format("Line {}: user role and specialist link are inconsistent", lineNumber));
    if (!state.usernames.insert(fields[1]).second)
        throw DuplicateEntityException(std::format("Duplicate username '{}'", fields[1]));

    User user = User::restore({id, fields[1], fields[2], fields[3], role, specialistId, activeValue == 1});
    if (!state.users.add(std::move(user)))
        throw DuplicateEntityException(std::format("Duplicate user ID {}", id));
}

// Восстанавливает запись истории взаимодействия с клиентом.
void FileManager::loadClientInteraction(LoadState& state, const std::vector<std::string>& fields, int lineNumber) const
{
    checkFields(fields, 11, lineNumber, "CLIENT_INTERACTION");
    const int id = parseInt(fields[0], lineNumber, "interaction id");
    const int clientId = parseInt(fields[1], lineNumber, "client id");
    const int userId = parseInt(fields[2], lineNumber, "user id");
    const int typeValue = parseInt(fields[3], lineNumber, "interaction type");
    if (typeValue < std::to_underlying(InteractionType::PhoneCall) || typeValue > std::to_underlying(InteractionType::Note))
        throw InputFormatException(std::format("Line {}: invalid interaction type", lineNumber));
    const Date date = parseDate(fields[4], fields[5], fields[6], lineNumber, "interaction date");
    std::optional<Date> nextContactDate;
    if (fields[8] != "-" || fields[9] != "-" || fields[10] != "-")
        nextContactDate = parseDate(fields[8], fields[9], fields[10], lineNumber, "next contact date");
    auto item = ClientInteraction::restore(id, clientId, userId, static_cast<InteractionType>(typeValue),
                                           date, fields[7], nextContactDate);
    if (!state.clientInteractions.add(std::move(item)))
        throw DuplicateEntityException(std::format("Duplicate client interaction ID {}", id));
}

// Восстанавливает запись фактического расхода рекламной кампании.
void FileManager::loadCampaignExpense(LoadState& state, const std::vector<std::string>& fields, int lineNumber) const
{
    checkFields(fields, 9, lineNumber, "CAMPAIGN_EXPENSE");
    const int id = parseInt(fields[0], lineNumber, "expense id");
    const int campaignId = parseInt(fields[1], lineNumber, "campaign id");
    const double amount = parseDouble(fields[2], lineNumber, "expense amount");
    const int categoryValue = parseInt(fields[3], lineNumber, "expense category");
    if (categoryValue < std::to_underlying(ExpenseCategory::AdvertisingPlacement) ||
        categoryValue > std::to_underlying(ExpenseCategory::Other))
        throw InputFormatException(std::format("Line {}: invalid expense category", lineNumber));
    const Date date = parseDate(fields[5], fields[6], fields[7], lineNumber, "expense date");
    const int createdByUserId = parseInt(fields[8], lineNumber, "expense author id");
    auto item = CampaignExpense::restore(id, campaignId, amount, static_cast<ExpenseCategory>(categoryValue),
                                         fields[4], date, createdByUserId);
    if (!state.campaignExpenses.add(std::move(item)))
        throw DuplicateEntityException(std::format("Duplicate campaign expense ID {}", id));
}

// Восстанавливает задачу и её связи с проектом и исполнителем.
void FileManager::loadTask(LoadState& state, const std::vector<std::string>& fields, int lineNumber) const
{
    checkFields(fields, 16, lineNumber, "TASK");
    const int id = parseInt(fields[0], lineNumber, "task id");
    const int projectId = parseInt(fields[1], lineNumber, "project id");
    std::optional<int> serviceId;
    if (fields[2] != "-") serviceId = parseInt(fields[2], lineNumber, "service id");
    std::optional<int> specialistId;
    if (fields[5] != "-") specialistId = parseInt(fields[5], lineNumber, "assigned specialist id");
    const int createdBy = parseInt(fields[6], lineNumber, "task author id");
    const int statusValue = parseInt(fields[7], lineNumber, "task status");
    const int priorityValue = parseInt(fields[8], lineNumber, "task priority");
    if (statusValue < std::to_underlying(TaskStatus::New) || statusValue > std::to_underlying(TaskStatus::Cancelled))
        throw InputFormatException(std::format("Line {}: invalid task status", lineNumber));
    if (priorityValue < std::to_underlying(TaskPriority::Low) || priorityValue > std::to_underlying(TaskPriority::Urgent))
        throw InputFormatException(std::format("Line {}: invalid task priority", lineNumber));
    const Date startDate = parseDate(fields[9], fields[10], fields[11], lineNumber, "task start date");
    const Date dueDate = parseDate(fields[12], fields[13], fields[14], lineNumber, "task due date");
    const int estimatedMinutes = parseInt(fields[15], lineNumber, "estimated minutes");
    Task item = Task::restore({id, projectId, serviceId, fields[3], fields[4], specialistId,
                               createdBy, static_cast<TaskStatus>(statusValue),
                               static_cast<TaskPriority>(priorityValue), startDate, dueDate, estimatedMinutes});
    if (!state.tasks.add(std::move(item)))
        throw DuplicateEntityException(std::format("Duplicate task ID {}", id));
}

// Восстанавливает комментарий к задаче и его автора.
void FileManager::loadTaskComment(LoadState& state, const std::vector<std::string>& fields, int lineNumber) const
{
    checkFields(fields, 7, lineNumber, "TASK_COMMENT");
    const int id = parseInt(fields[0], lineNumber, "comment id");
    const int taskId = parseInt(fields[1], lineNumber, "task id");
    const int authorId = parseInt(fields[2], lineNumber, "comment author id");
    const Date date = parseDate(fields[3], fields[4], fields[5], lineNumber, "comment date");
    auto item = TaskComment::restore(id, taskId, authorId, date, fields[6]);
    if (!state.taskComments.add(std::move(item)))
        throw DuplicateEntityException(std::format("Duplicate task comment ID {}", id));
}

// Восстанавливает запись затраченного времени.
void FileManager::loadTimeEntry(LoadState& state, const std::vector<std::string>& fields, int lineNumber) const
{
    checkFields(fields, 8, lineNumber, "TIME_ENTRY");
    const int id = parseInt(fields[0], lineNumber, "time entry id");
    const int taskId = parseInt(fields[1], lineNumber, "task id");
    const int specialistId = parseInt(fields[2], lineNumber, "specialist id");
    const Date date = parseDate(fields[3], fields[4], fields[5], lineNumber, "work date");
    const int minutes = parseInt(fields[6], lineNumber, "duration minutes");
    auto item = TimeEntry::restore(id, taskId, specialistId, date, minutes, fields[7]);
    if (!state.timeEntries.add(std::move(item)))
        throw DuplicateEntityException(std::format("Duplicate time entry ID {}", id));
}

// Восстанавливает уведомление и его получателя.
void FileManager::loadNotification(LoadState& state, const std::vector<std::string>& fields, int lineNumber) const
{
    checkFields(fields, 9, lineNumber, "NOTIFICATION");
    const int id = parseInt(fields[0], lineNumber, "notification id");
    const int userId = parseInt(fields[1], lineNumber, "recipient user id");
    const int typeValue = parseInt(fields[2], lineNumber, "notification type");
    if (typeValue < std::to_underlying(NotificationType::TaskAssigned) ||
        typeValue > std::to_underlying(NotificationType::General))
        throw InputFormatException(std::format("Line {}: invalid notification type", lineNumber));
    const Date date = parseDate(fields[4], fields[5], fields[6], lineNumber, "notification date");
    const int readValue = parseInt(fields[7], lineNumber, "notification read flag");
    if (readValue != 0 && readValue != 1)
        throw InputFormatException(std::format("Line {}: notification read flag must be 0 or 1", lineNumber));
    const int relatedTaskId = parseInt(fields[8], lineNumber, "related task id");
    auto item = Notification::restore(id, userId, static_cast<NotificationType>(typeValue),
                                      fields[3], date, readValue == 1, relatedTaskId);
    if (!state.notifications.add(std::move(item)))
        throw DuplicateEntityException(std::format("Duplicate notification ID {}", id));
}

// Проверяет дополнительные связи между загруженными объектами системы.
void FileManager::validateExtendedRelations(const LoadState& state, int lineNumber) const
{
    validateUsers(state, lineNumber);
    validateClientInteractions(state, lineNumber);
    validateCampaignExpenses(state, lineNumber);
    validateTasks(state, lineNumber);
    validateTaskComments(state, lineNumber);
    validateTimeEntries(state, lineNumber);
    validateNotifications(state, lineNumber);
}

// Проверяет корректность пользователей и связей их учётных записей со специалистами.
void FileManager::validateUsers(const LoadState& state, int lineNumber) const
{
    if (!state.users.empty())
    {
        const bool hasActiveAdministrator = std::ranges::any_of(state.users, [](const User& user)
        {
            return user.getRole() == Role::Admin && user.isActive();
        });
        if (!hasActiveAdministrator)
            throw InputFormatException(std::format(
                "Line {}: the data file must contain at least one active administrator", lineNumber));
    }

    std::unordered_set<int> linkedSpecialists;
    for (const auto& user : state.users)
    {
        if (!user.getSpecialistId().has_value())
            continue;

        const int specialistId = *user.getSpecialistId();
        if (state.specialists.findById(specialistId) == nullptr)
            throw InputFormatException(std::format(
                "Line {}: user {} references a missing specialist", lineNumber, user.getId()));
        if (!linkedSpecialists.insert(specialistId).second)
            throw InputFormatException(std::format(
                "Line {}: multiple accounts reference the same specialist", lineNumber));
    }
}

// Проверяет ссылки и значения в истории взаимодействия с клиентами.
void FileManager::validateClientInteractions(const LoadState& state, int lineNumber) const
{
    for (const auto& interaction : state.clientInteractions)
    {
        const bool clientExists = state.clients.findById(interaction.getClientId()) != nullptr;
        const bool userExists = state.users.findById(interaction.getUserId()) != nullptr;
        if (!clientExists || !userExists)
            throw InputFormatException(std::format(
                "Line {}: client interaction references a missing client or user", lineNumber));
    }
}

// Проверяет корректность записей фактических расходов и их связь с кампаниями.
void FileManager::validateCampaignExpenses(const LoadState& state, int lineNumber) const
{
    std::unordered_map<int, double> expensesByCampaign;
    for (const auto& expense : state.campaignExpenses)
    {
        const bool campaignExists = state.campaigns.findById(expense.getCampaignId()) != nullptr;
        if (const bool authorExists = state.users.findById(expense.getCreatedByUserId()) != nullptr;
            !campaignExists || !authorExists)
            throw InputFormatException(std::format(
                "Line {}: campaign expense references a missing campaign or user", lineNumber));
        expensesByCampaign[expense.getCampaignId()] += expense.getAmount();
    }

    for (const auto& [campaignId, totalExpenses] : expensesByCampaign)
    {
        const AdvertisingCampaign& campaign = state.campaigns.getById(campaignId);
        const double recordedAmount = campaign.getBudget().getSpentAmount();
        constexpr double tolerance = 0.01;
        if (totalExpenses - recordedAmount > tolerance)
            throw InputFormatException(std::format(
                "Line {}: detailed expenses exceed the recorded campaign expenses for campaign {}",
                lineNumber, campaignId));
    }
}

// Проверяет задачи и корректность их связей с проектами, услугами и исполнителями.
void FileManager::validateTasks(const LoadState& state, int lineNumber) const
{
    for (const auto& task : state.tasks)
    {
        const Project* project = state.projects.findById(task.getProjectId());
        if (const bool authorExists = state.users.findById(task.getCreatedByUserId()) != nullptr;
            project == nullptr || !authorExists)
            throw InputFormatException(std::format(
                "Line {}: task references a missing project or author", lineNumber));

        if (task.getServiceId().has_value() &&
            project->findServiceById(*task.getServiceId()) == nullptr)
            throw InputFormatException(std::format(
                "Line {}: task references a service outside its project", lineNumber));

        if (task.getAssignedSpecialistId().has_value() &&
            state.specialists.findById(*task.getAssignedSpecialistId()) == nullptr)
            throw InputFormatException(std::format(
                "Line {}: task references a missing specialist", lineNumber));
    }
}

// Проверяет комментарии и ссылки на существующие задачи и авторов.
void FileManager::validateTaskComments(const LoadState& state, int lineNumber) const
{
    for (const auto& comment : state.taskComments)
    {
        const bool taskExists = state.tasks.findById(comment.getTaskId()) != nullptr;
        const bool authorExists = state.users.findById(comment.getAuthorUserId()) != nullptr;
        if (!taskExists || !authorExists)
            throw InputFormatException(std::format(
                "Line {}: task comment references a missing task or user", lineNumber));
    }
}

// Проверяет записи рабочего времени и их связи с задачами и специалистами.
void FileManager::validateTimeEntries(const LoadState& state, int lineNumber) const
{
    for (const auto& entry : state.timeEntries)
    {
        const Task* task = state.tasks.findById(entry.getTaskId());
        // Запись времени является исторической: исполнитель задачи может измениться позднее.
        if (task == nullptr || state.specialists.findById(entry.getSpecialistId()) == nullptr)
            throw InputFormatException(std::format(
                "Line {}: time entry references a missing task or specialist", lineNumber));
    }
}

// Проверяет получателей и связанные объекты в загруженных уведомлениях.
void FileManager::validateNotifications(const LoadState& state, int lineNumber) const
{
    for (const auto& notification : state.notifications)
    {
        if (const bool recipientExists = state.users.findById(notification.getRecipientUserId()) != nullptr;
            !recipientExists)
            throw InputFormatException(std::format(
                "Line {}: notification references a missing user", lineNumber));

        const int taskId = notification.getRelatedTaskId();
        if (taskId > 0 && state.tasks.findById(taskId) == nullptr)
            throw InputFormatException(std::format(
                "Line {}: notification references a missing task", lineNumber));
    }
}

