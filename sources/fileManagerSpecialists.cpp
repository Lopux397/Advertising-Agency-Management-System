#include "../headers/fileManager.h"
#include "../exceptions/fileOperationException.h"
#include "../exceptions/validationException.h"

#include <fstream>
#include <format>
#include <utility>

void FileManager::saveSpecialists(const Collection<Specialist>& specialists, const std::filesystem::path& path) const
{
    std::ofstream out(path, std::ios::out | std::ios::trunc);

    if (!out.is_open())
        throw FileOperationException(std::format("The file at the path '{}' could not be opened", path.string()));

    for (const auto& specialist : specialists)
    {
        specialist.save(out);
        out << '\n';
    }

    if (!out)
        throw FileOperationException(std::format("The file at the path '{}' could not record", path.string()));

    out.close();

    if (out.fail())
        throw FileOperationException(std::format("The file at the path '{}' could not be closed", path.string()));
}

void FileManager::loadSpecialists(Collection<Specialist>& specialists) const
{
    std::ifstream in(pathSpecialists, std::ios::in);

    if (!in.is_open())
        throw FileOperationException(std::format("The file at the path '{}' could not be opened", pathSpecialists.string()));

    Collection<Specialist> loadedSpecialists;

    std::string line;
    std::size_t lineNumber{};

    while (std::getline(in, line))
    {
        ++lineNumber;
        removeCarriageReturn(line);

        if (line.empty())
            continue;

        try
        {
            std::vector<std::string> fields = splitFields(line);

            if (fields.size() != 5)
                throw FileOperationException("Invalid number of fields");

            int id = parseInt(fields[0], lineNumber);
            int specializationValue = parseInt(fields[2], lineNumber);

            if (specializationValue < std::to_underlying(SpecialistType::Unspecified) ||
                specializationValue > std::to_underlying(SpecialistType::Copywriter))
                throw FileOperationException("Invalid specialist type");

            Specialist specialist = Specialist::restore(
                id,
                fields[1],
                static_cast<SpecialistType>(specializationValue),
                fields[3],
                fields[4]
            );

            if (!loadedSpecialists.add(std::move(specialist)))
                throw FileOperationException(std::format("Duplicate specialist ID {}", id));
        }
        catch (const FileOperationException& e)
        {
            throw FileOperationException(std::format("Invalid specialist record at line {} in '{}': {}", lineNumber, pathSpecialists.string(), e.what()));
        }
        catch (const ValidationException& e)
        {
            throw FileOperationException(std::format("Invalid specialist record at line {} in '{}': {}", lineNumber, pathSpecialists.string(), e.what()));
        }
    }

    if (in.bad())
        throw FileOperationException(std::format("Read error in file '{}'", pathSpecialists.string()));

    specialists = std::move(loadedSpecialists);
}
