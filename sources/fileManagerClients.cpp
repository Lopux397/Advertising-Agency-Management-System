#include "../headers/fileManager.h"
#include "../exceptions/fileOperationException.h"
#include "../exceptions/validationException.h"

#include <fstream>
#include <format>
#include <utility>

void FileManager::saveClients(const Collection<Client>& clients, const std::filesystem::path& path) const
{
    std::ofstream out(path, std::ios::out | std::ios::trunc);

    if (!out.is_open())
        throw FileOperationException(std::format("The file at the path '{}' could not be opened", path.string()));

    for (const auto& client : clients)
    {
        client.save(out);
        out << '\n';
    }

    if (!out)
        throw FileOperationException(std::format("The file at the path '{}' could not record", path.string()));

    out.close();

    if (out.fail())
        throw FileOperationException(std::format("The file at the path '{}' could not be closed", path.string()));
}

void FileManager::loadClients(Collection<Client>& clients) const
{
    std::ifstream in(pathClients, std::ios::in);

    if (!in.is_open())
        throw FileOperationException(std::format("The file at the path '{}' could not be opened", pathClients.string()));

    Collection<Client> loadedClients;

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

            Client client = Client::restore(id, fields[1], fields[2], fields[3], fields[4]);

            if (!loadedClients.add(std::move(client)))
                throw FileOperationException(std::format("Duplicate client ID {}", id));
        }
        catch (const FileOperationException& e)
        {
            throw FileOperationException(std::format("Invalid client record at line {} in '{}': {}", lineNumber, pathClients.string(), e.what()));
        }
        catch (const ValidationException& e)
        {
            throw FileOperationException(std::format("Invalid client record at line {} in '{}': {}", lineNumber, pathClients.string(), e.what()));
        }
    }

    if (in.bad())
        throw FileOperationException(std::format("Read error in file '{}'", pathClients.string()));

    clients = std::move(loadedClients);
}
