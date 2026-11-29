#pragma once

#include "../headers/service.h"

#include <memory>

#include <iostream>

enum class DifLevels
{
    Simple,
    Medium,
    Complex
};

class DesignService : public Service
{
private:
    struct RestoreData
    {
        int id;
        std::string name;
        std::string description;
        std::vector<int> specialistIds;
        double pricePerUnit;
        int quantity;
        DifLevels complexity;
    };
    double pricePerUnit;
    int quantity;
    DifLevels complexity;

    bool isValidComplexity(DifLevels level) const;
public:
    explicit DesignService(const RestoreData& data);

    DesignService(std::string_view nameTemp, std::string_view descriptionTemp, const std::vector<int>& specialistIdsTemp, double pricePerUnitTemp, int quantityTemp, DifLevels complexityTemp);

    double getPricePerUnit() const;
    int getQuantity() const;
    DifLevels getComplexity() const;

    void setPricePerUnit(double pricePerUnitTemp);
    void setQuantity(int quantityTemp);
    void setComplexity(DifLevels complexityTemp);

    double calculateCost() const override;
    std::string_view getType() const override;

    static std::unique_ptr<Service> restore(int idTemp, std::string_view nameTemp, std::string_view descriptionTemp, const std::vector<int>& specialistIdsTemp, double pricePerUnitTemp, int quantityTemp, DifLevels complexityTemp);

    void save(std::ostream& os) const override;
};