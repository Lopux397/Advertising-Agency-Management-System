#include "../headers/fileManager.h"
#include "../exceptions/fileOperationException.h"

#include <fstream>
#include <format>
#include <utility>

void FileManager::saveSpecialists(const Collection<Specialist>& specialists) const
{
    std::ofstream out(pathSpecialists, std::ios::out);

    if (!out.is_open())
        throw FileOperationException(std::format("The file at the path '{}' could not be opened", pathSpecialists));

    for (const auto& specialist : specialists)
    {
        specialist.save(out);
        out << std::endl;
    }

    if (!out)
        throw FileOperationException(std::format("The file at the path '{}' could not record", pathSpecialists));

    out.close();
}

void FileManager::loadSpecialists(Collection<Specialist>& specialists) const
{
    std::ifstream in(pathSpecialists, std::ios::in);

    if (!in.is_open())
        throw FileOperationException(std::format("The file at the path '{}' could not be opened", pathSpecialists));

    Collection<Specialist> loadedSpecialists;

    std::string line;
    std::size_t lineNumber{};

    while (std::getline(in, line))
    {
        ++lineNumber;
        removeCarriageReturn(line);

        if (line.empty())
            continue;

        std::vector<std::string> fields = splitFields(line);

        if (fields.size() != 5)
            throw FileOperationException(std::format("Invalid specialist record at line {}", lineNumber));

        int id = parseInt(fields[0], lineNumber);
        int specializationValue = parseInt(fields[2], lineNumber);

        if (specializationValue < std::to_underlying(SpecialistType::Unspecified) ||
            specializationValue > std::to_underlying(SpecialistType::Copywriter))
            throw FileOperationException(std::format("Invalid specialist type at line {}", lineNumber));

        Specialist specialist = Specialist::restore(
            id,
            fields[1],
            static_cast<SpecialistType>(specializationValue),
            fields[3],
            fields[4]
        );

        if (!loadedSpecialists.add(std::move(specialist)))
            throw FileOperationException(std::format("Duplicate specialist ID {} at line {}", id, lineNumber));
    }

    if (in.bad())
        throw FileOperationException(std::format("Read error in file '{}'", pathSpecialists));

    specialists = std::move(loadedSpecialists);
}
