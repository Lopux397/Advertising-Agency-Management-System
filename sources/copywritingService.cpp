#include "../headers/copywritingService.h"
#include "../exceptions/validationException.h"

#include <cmath>
#include <format>

CopywritingService::CopywritingService(std::string_view nameTemp, std::string_view descriptionTemp, const std::vector<int>& specialistIdsTemp, double pricePerThousandWordsTemp, int wordCountTemp)
    : Service(nameTemp, descriptionTemp, specialistIdsTemp), pricePerThousandWords(pricePerThousandWordsTemp), wordCount(wordCountTemp)
{
    if (!std::isfinite(pricePerThousandWordsTemp) || pricePerThousandWordsTemp < 0)
        throw ValidationException("Price per thousand words cannot be negative or invalid");
    if (wordCountTemp < 1)
        throw ValidationException("Word count cannot be negative or equal to zero");
}
CopywritingService::CopywritingService(int idTemp, std::string_view nameTemp, std::string_view descriptionTemp, const std::vector<int>& specialistIdsTemp, double pricePerThousandWordsTemp, int wordCountTemp)
    : Service(idTemp, nameTemp, descriptionTemp, specialistIdsTemp), pricePerThousandWords(pricePerThousandWordsTemp), wordCount(wordCountTemp)
{
    if (!std::isfinite(pricePerThousandWordsTemp) || pricePerThousandWordsTemp < 0)
        throw ValidationException("Price per thousand words cannot be negative or invalid");
    if (wordCountTemp < 1)
        throw ValidationException("Word count cannot be negative or equal to zero");
}

std::unique_ptr<Service> CopywritingService::restore(int idTemp, std::string_view nameTemp, std::string_view descriptionTemp, const std::vector<int>& specialistIdsTemp, double pricePerThousandWordsTemp, int wordCountTemp)
{
    return std::unique_ptr<Service>(new CopywritingService(idTemp, nameTemp, descriptionTemp, specialistIdsTemp, pricePerThousandWordsTemp, wordCountTemp));
}

double CopywritingService::getPricePerThousandWords() const { return pricePerThousandWords; }
int CopywritingService::getWordCount() const { return wordCount; }

void CopywritingService::setPricePerThousandWords(double pricePerThousandWordsTemp)
{
    if (!std::isfinite(pricePerThousandWordsTemp) || pricePerThousandWordsTemp < 0)
        throw ValidationException("Price per thousand words cannot be negative or invalid");

    pricePerThousandWords = pricePerThousandWordsTemp;
}
void CopywritingService::setWordCount(int wordCountTemp)
{
    if (wordCountTemp < 1)
        throw ValidationException("Word count cannot be negative or equal to zero");

    wordCount = wordCountTemp;
}

double CopywritingService::calculateCost() const
{
    return (pricePerThousandWords * wordCount) / 1000;
}
std::string_view CopywritingService::getType() const { return "CopywritingService"; }

void CopywritingService::save(std::ostream& os) const
{
    os << "COPYWRITING#";

    Service::save(os);

    os << std::format("{}", pricePerThousandWords) << "#";
    os << wordCount << "#";
}
