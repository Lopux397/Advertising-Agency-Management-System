#pragma once

#include "../headers/service.h"

#include <memory>

#include <iostream>

class CopywritingService : public Service
{
private:
    double pricePerThousandWords;
    int wordCount;
        CopywritingService(int idTemp, std::string_view nameTemp, std::string_view descriptionTemp, const std::vector<int>& specialistIdsTemp, double pricePerThousandWordsTemp, int wordCountTemp);
public:
    CopywritingService(std::string_view nameTemp, std::string_view descriptionTemp, const std::vector<int>& specialistIdsTemp, double pricePerThousandWordsTemp, int wordCountTemp);

    double getPricePerThousandWords() const;
    int getWordCount() const;

    void setPricePerThousandWords(double pricePerThousandWordsTemp);
    void setWordCount(int wordCountTemp);

    double calculateCost() const override;
    std::string_view getType() const override;

    static std::unique_ptr<Service> restore(int idTemp, std::string_view nameTemp, std::string_view descriptionTemp, const std::vector<int>& specialistIdsTemp, double pricePerThousandWordsTemp, int wordCountTemp);

    void save(std::ostream& os) const override;
};