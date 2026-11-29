#include "../headers/fileManager.h"
#include "../exceptions/fileOperationException.h"
#include "../exceptions/validationException.h"

#include <fstream>
#include <format>
#include <utility>

void FileManager::saveCampaigns(const Collection<AdvertisingCampaign>& campaigns, const std::filesystem::path& path) const
{
    std::ofstream out(path, std::ios::out | std::ios::trunc);

    if (!out.is_open())
        throw FileOperationException(std::format("The file at the path '{}' could not be opened", path.string()));

    for (const auto& campaign : campaigns)
    {
        campaign.save(out);
        out << '\n';
    }

    if (!out)
        throw FileOperationException(std::format("The file at the path '{}' could not record", path.string()));

    out.close();

    if (out.fail())
        throw FileOperationException(std::format("The file at the path '{}' could not be closed", path.string()));
}

void FileManager::loadCampaigns(Collection<AdvertisingCampaign>& campaigns) const
{
    std::ifstream in(pathCampaigns, std::ios::in);

    if (!in.is_open())
        throw FileOperationException(std::format("The file at the path '{}' could not be opened", pathCampaigns.string()));

    Collection<AdvertisingCampaign> loadedCampaigns;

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

            if (fields.size() != 13)
                throw FileOperationException("Invalid number of fields");

            int id = parseInt(fields[0], lineNumber);
            int clientId = parseInt(fields[1], lineNumber);
            double allocatedAmount = parseDouble(fields[2], lineNumber);
            double spentAmount = parseDouble(fields[3], lineNumber);
            int statusValue = parseInt(fields[12], lineNumber);

            if (clientId <= 0)
                throw FileOperationException("Invalid client ID in campaign");

            if (statusValue < std::to_underlying(CampaignStatus::Planned) ||
                statusValue > std::to_underlying(CampaignStatus::Suspended))
                throw FileOperationException("Invalid campaign status");

            Budget budget(allocatedAmount, spentAmount);
            int startDay = parseInt(fields[6], lineNumber);
            int startMonth = parseInt(fields[7], lineNumber);
            int startYear = parseInt(fields[8], lineNumber);
            Date startDate(startDay, startMonth, startYear);

            int endDay = parseInt(fields[9], lineNumber);
            int endMonth = parseInt(fields[10], lineNumber);
            int endYear = parseInt(fields[11], lineNumber);
            Date endDate(endDay, endMonth, endYear);

            AdvertisingCampaign::RestoreData data{
                id,
                clientId,
                std::move(budget),
                fields[4],
                fields[5],
                startDate,
                endDate,
                static_cast<CampaignStatus>(statusValue)
            };

            AdvertisingCampaign campaign = AdvertisingCampaign::restore(std::move(data));

            if (!loadedCampaigns.add(std::move(campaign)))
                throw FileOperationException(std::format("Duplicate campaign ID {}", id));
        }
        catch (const FileOperationException& e)
        {
            throw FileOperationException(std::format("Invalid campaign record at line {} in '{}': {}", lineNumber, pathCampaigns.string(), e.what()));
        }
        catch (const ValidationException& e)
        {
            throw FileOperationException(std::format("Invalid campaign record at line {} in '{}': {}", lineNumber, pathCampaigns.string(), e.what()));
        }
    }

    if (in.bad())
        throw FileOperationException(std::format("Read error in file '{}'", pathCampaigns.string()));

    campaigns = std::move(loadedCampaigns);
}
