#include "../headers/copywritingService.h"
#include "../exceptions/validationException.h"

#include <cmath>
#include <format>

// Создаёт услугу копирайтинга и проверяет цену и количество слов.
CopywritingService::CopywritingService(std::string_view nameTemp, std::string_view descriptionTemp, const std::vector<int>& specialistIdsTemp, double pricePerThousandWordsTemp, int wordCountTemp)
    : Service(nameTemp, descriptionTemp, specialistIdsTemp), pricePerThousandWords(pricePerThousandWordsTemp), wordCount(wordCountTemp)
{
    if (!std::isfinite(pricePerThousandWordsTemp) || pricePerThousandWordsTemp < 0)
        throw ValidationException("Price per thousand words cannot be negative or invalid");
    if (wordCountTemp < 1)
        throw ValidationException("Word count cannot be negative or equal to zero");
}
// Создаёт услугу копирайтинга и проверяет цену и количество слов.
CopywritingService::CopywritingService(const RestoreData& data)
    : Service(data.id, data.name, data.description, data.specialistIds), pricePerThousandWords(data.pricePerThousandWords), wordCount(data.wordCount)
{
    if (!std::isfinite(pricePerThousandWords) || pricePerThousandWords < 0)
        throw ValidationException("Price per thousand words cannot be negative or invalid");
    if (wordCount < 1)
        throw ValidationException("Word count cannot be negative or equal to zero");
}

// Восстанавливает объект из ранее сохранённых данных, повторно создавая его поля и параметры.
std::unique_ptr<Service> CopywritingService::restore(int idTemp, std::string_view nameTemp, std::string_view descriptionTemp, const std::vector<int>& specialistIdsTemp, double pricePerThousandWordsTemp, int wordCountTemp)
{
    return std::make_unique<CopywritingService>(RestoreData{
        idTemp,
        std::string(nameTemp),
        std::string(descriptionTemp),
        specialistIdsTemp,
        pricePerThousandWordsTemp,
        wordCountTemp
    });
}

// Возвращает цену за тысячу слов.
double CopywritingService::getPricePerThousandWords() const { return pricePerThousandWords; }
// Возвращает количество слов в услуге копирайтинга.
int CopywritingService::getWordCount() const { return wordCount; }

// Изменяет цену за тысячу слов.
void CopywritingService::setPricePerThousandWords(double pricePerThousandWordsTemp)
{
    if (!std::isfinite(pricePerThousandWordsTemp) || pricePerThousandWordsTemp < 0)
        throw ValidationException("Price per thousand words cannot be negative or invalid");

    pricePerThousandWords = pricePerThousandWordsTemp;
}
// Изменяет количество слов в услуге копирайтинга.
void CopywritingService::setWordCount(int wordCountTemp)
{
    if (wordCountTemp < 1)
        throw ValidationException("Word count cannot be negative or equal to zero");

    wordCount = wordCountTemp;
}

// Рассчитывает стоимость услуги по её собственным параметрам.
double CopywritingService::calculateCost() const
{
    return (pricePerThousandWords * wordCount) / 1000;
}
// Возвращает тип текущего объекта для дальнейшей обработки или отображения.
std::string_view CopywritingService::getType() const { return "CopywritingService"; }

// Сериализует поля объекта в выходной поток в формате, используемом при сохранении данных.
void CopywritingService::save(std::ostream& os) const
{
    os << "COPYWRITING#";

    Service::save(os);

    os << "#" << std::format("{}", pricePerThousandWords);
    os << "#" << wordCount;
}
