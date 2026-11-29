#pragma once

#include "../headers/service.h"

#include <memory>

#include <iostream>

class CopywritingService : public Service
{
private:
    struct RestoreData
    {
        int id;
        std::string name;
        std::string description;
        std::vector<int> specialistIds;
        double pricePerThousandWords;
        int wordCount;
    };
    double pricePerThousandWords;
    int wordCount;
public:
    explicit CopywritingService(const RestoreData& data);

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