#include "../headers/fileManager.h"
#include "../exceptions/fileOperationException.h"

#include "../headers/designService.h"
#include "../headers/copywritingService.h"
#include "../headers/promotionService.h"

#include <fstream>
#include <format>
#include <utility>
#include <unordered_set>
#include <ranges>

void FileManager::saveProjects(const Collection<Project>& projects) const
{
    std::ofstream out(pathProjects, std::ios::out);

    if (!out.is_open())
        throw FileOperationException(std::format("The file at the path '{}' could not be opened", pathProjects));

    for (const auto& project : projects)
    {
        project.save(out);
        out << std::endl;
    }

    if (!out)
        throw FileOperationException(std::format("The file at the path '{}' could not record", pathProjects));

    out.close();
}

void FileManager::loadProjects(Collection<Project>& projects) const
{
    std::ifstream in(pathProjects, std::ios::in);

    if (!in.is_open())
        throw FileOperationException(std::format("The file at the path '{}' could not be opened", pathProjects));

    Collection<Project> loadedProjects;
    std::unordered_set<int> serviceIds;

    std::string line;
    std::size_t lineNumber{};

    while (std::getline(in, line))
    {
        ++lineNumber;
        removeCarriageReturn(line);

        if (line.empty())
            continue;

        std::vector<std::string> fields = splitFields(line);

        if (!fields.empty() && fields.back().empty() && line.back() == '#')
            fields.pop_back();

        std::size_t position{};

        auto nextField = [&]() -> const std::string&
        {
            if (position >= fields.size())
                throw FileOperationException(std::format("Incomplete project record at line {}", lineNumber));

            return fields[position++];
        };

        auto nextInt = [&]()
        {
            return parseInt(nextField(), lineNumber);
        };

        auto nextDouble = [&]()
        {
            return parseDouble(nextField(), lineNumber);
        };

        int id = nextInt();
        int campaignId = nextInt();
        std::string name = nextField();
        std::string description = nextField();

        int startDay = nextInt();
        int startMonth = nextInt();
        int startYear = nextInt();
        Date startDate(startDay, startMonth, startYear);

        int plannedEndDay = nextInt();
        int plannedEndMonth = nextInt();
        int plannedEndYear = nextInt();
        Date plannedEndDate(plannedEndDay, plannedEndMonth, plannedEndYear);

        int hasActualEndDate = nextInt();
        std::optional<Date> actualEndDate;

        if (hasActualEndDate == 1)
        {
            int actualEndDay = nextInt();
            int actualEndMonth = nextInt();
            int actualEndYear = nextInt();
            actualEndDate.emplace(actualEndDay, actualEndMonth, actualEndYear);
        }
        else if (hasActualEndDate != 0)
            throw FileOperationException(std::format("Invalid actual end date flag at line {}", lineNumber));

        int statusValue = nextInt();

        if (statusValue < std::to_underlying(ProjectStatus::Planned) ||
            statusValue > std::to_underlying(ProjectStatus::Suspended))
            throw FileOperationException(std::format("Invalid project status at line {}", lineNumber));

        int serviceCount = nextInt();

        if (serviceCount < 0 || static_cast<std::size_t>(serviceCount) > fields.size() - position)
            throw FileOperationException(std::format("Invalid service count at line {}", lineNumber));

        ServiceList services;
        services.reserve(static_cast<std::size_t>(serviceCount));

        for (int i = 0; i < serviceCount; ++i)
        {
            std::string serviceType = nextField();
            int serviceId = nextInt();
            std::string serviceName = nextField();
            std::string serviceDescription = nextField();
            int specialistCount = nextInt();

            if (specialistCount < 0 || static_cast<std::size_t>(specialistCount) > fields.size() - position)
                throw FileOperationException(std::format("Invalid specialist count at line {}", lineNumber));

            std::vector<int> specialistIds;
            specialistIds.reserve(static_cast<std::size_t>(specialistCount));

            for (int j = 0; j < specialistCount; ++j)
            {
                int specialistId = nextInt();

                if (specialistId <= 0 || std::ranges::find(specialistIds, specialistId) != specialistIds.end())
                    throw FileOperationException(std::format("Invalid or duplicate specialist ID at line {}", lineNumber));

                specialistIds.push_back(specialistId);
            }

            if (serviceId <= 0 || !serviceIds.insert(serviceId).second)
                throw FileOperationException(std::format("Invalid or duplicate service ID {} at line {}", serviceId, lineNumber));

            ServicePtr service;

            if (serviceType == "DESIGN")
            {
                double pricePerUnit = nextDouble();
                int quantity = nextInt();
                int complexityValue = nextInt();

                service = DesignService::restore(
                    serviceId,
                    serviceName,
                    serviceDescription,
                    specialistIds,
                    pricePerUnit,
                    quantity,
                    static_cast<DifLevels>(complexityValue)
                );
            }
            else if (serviceType == "COPYWRITING")
            {
                double pricePerThousandWords = nextDouble();
                int wordCount = nextInt();

                service = CopywritingService::restore(
                    serviceId,
                    serviceName,
                    serviceDescription,
                    specialistIds,
                    pricePerThousandWords,
                    wordCount
                );
            }
            else if (serviceType == "PROMOTION")
            {
                double pricePerChannel = nextDouble();
                int channelCount = nextInt();
                int durationMonths = nextInt();

                service = PromotionService::restore(
                    serviceId,
                    serviceName,
                    serviceDescription,
                    specialistIds,
                    pricePerChannel,
                    channelCount,
                    durationMonths
                );
            }
            else
            {
                throw FileOperationException(std::format("Unknown service type '{}' at line {}", serviceType, lineNumber));
            }

            services.push_back(std::move(service));
        }

        if (position != fields.size())
            throw FileOperationException(std::format("Unexpected data in project record at line {}", lineNumber));

        Project project = Project::restore(
            id,
            campaignId,
            name,
            description,
            startDate,
            plannedEndDate,
            std::move(actualEndDate),
            static_cast<ProjectStatus>(statusValue),
            std::move(services)
        );

        if (!loadedProjects.add(std::move(project)))
            throw FileOperationException(std::format("Duplicate project ID {} at line {}", id, lineNumber));
    }

    if (in.bad())
        throw FileOperationException(std::format("Read error in file '{}'", pathProjects));

    projects = std::move(loadedProjects);
}
