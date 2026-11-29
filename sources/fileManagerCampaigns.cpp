#include "../headers/fileManager.h"
#include "../exceptions/fileOperationException.h"

#include <fstream>
#include <format>
#include <utility>

void FileManager::saveCampaigns(const Collection<AdvertisingCampaign>& campaigns) const
{
    std::ofstream out(pathCampaigns, std::ios::out);

    if (!out.is_open())
        throw FileOperationException(std::format("The file at the path '{}' could not be opened", pathCampaigns));

    for (const auto& campaign : campaigns)
    {
        campaign.save(out);
        out << std::endl;
    }

    if (!out)
        throw FileOperationException(std::format("The file at the path '{}' could not record", pathCampaigns));

    out.close();
}

void FileManager::loadCampaigns(Collection<AdvertisingCampaign>& campaigns) const
{
    std::ifstream in(pathCampaigns, std::ios::in);

    if (!in.is_open())
        throw FileOperationException(std::format("The file at the path '{}' could not be opened", pathCampaigns));

    Collection<AdvertisingCampaign> loadedCampaigns;

    std::string line;
    std::size_t lineNumber{};

    while (std::getline(in, line))
    {
        ++lineNumber;
        removeCarriageReturn(line);

        if (line.empty())
            continue;

        std::vector<std::string> fields = splitFields(line);

        if (fields.size() != 13)
            throw FileOperationException(std::format("Invalid campaign record at line {}", lineNumber));

        int id = parseInt(fields[0], lineNumber);
        int clientId = parseInt(fields[1], lineNumber);
        double allocatedAmount = parseDouble(fields[2], lineNumber);
        double spentAmount = parseDouble(fields[3], lineNumber);
        int statusValue = parseInt(fields[12], lineNumber);

        if (clientId <= 0)
            throw FileOperationException(std::format("Invalid client ID in campaign at line {}", lineNumber));

        if (statusValue < std::to_underlying(CampaignStatus::Planned) ||
            statusValue > std::to_underlying(CampaignStatus::Suspended))
            throw FileOperationException(std::format("Invalid campaign status at line {}", lineNumber));

        Budget budget(allocatedAmount, spentAmount);
        int startDay = parseInt(fields[6], lineNumber);
        int startMonth = parseInt(fields[7], lineNumber);
        int startYear = parseInt(fields[8], lineNumber);
        Date startDate(startDay, startMonth, startYear);

        int endDay = parseInt(fields[9], lineNumber);
        int endMonth = parseInt(fields[10], lineNumber);
        int endYear = parseInt(fields[11], lineNumber);
        Date endDate(endDay, endMonth, endYear);

        AdvertisingCampaign campaign = AdvertisingCampaign::restore(
            id,
            clientId,
            budget,
            fields[4],
            fields[5],
            startDate,
            endDate,
            static_cast<CampaignStatus>(statusValue)
        );

        if (!loadedCampaigns.add(std::move(campaign)))
            throw FileOperationException(std::format("Duplicate campaign ID {} at line {}", id, lineNumber));
    }

    if (in.bad())
        throw FileOperationException(std::format("Read error in file '{}'", pathCampaigns));

    campaigns = std::move(loadedCampaigns);
}
