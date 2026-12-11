#pragma once

#include "../headers/date.h"

#include <optional>
#include <ostream>
#include <string>
#include <string_view>

enum class InteractionType
{
    PhoneCall,
    Meeting,
    Email,
    Negotiation,
    Note
};

class ClientInteraction
{
private:
    int id{};
    inline static int nextId{1};
    int clientId{};
    int userId{};
    InteractionType type{InteractionType::Note};
    Date date;
    std::string description;
    std::optional<Date> nextContactDate;

    ClientInteraction(int idTemp, int clientIdTemp, int userIdTemp, InteractionType typeTemp,
                      const Date& dateTemp, std::string_view descriptionTemp,
                      std::optional<Date> nextContactDateTemp);
public:
    ClientInteraction(int clientIdTemp, int userIdTemp, InteractionType typeTemp,
                      const Date& dateTemp, std::string_view descriptionTemp,
                      std::optional<Date> nextContactDateTemp = std::nullopt);

    int getId() const noexcept;
    int getClientId() const noexcept;
    int getUserId() const noexcept;
    InteractionType getType() const noexcept;
    const Date& getDate() const noexcept;
    std::string_view getDescription() const noexcept;
    const std::optional<Date>& getNextContactDate() const noexcept;
    void save(std::ostream& os) const;
    static ClientInteraction restore(int idTemp, int clientIdTemp, int userIdTemp,
                                     InteractionType typeTemp, const Date& dateTemp,
                                     std::string_view descriptionTemp,
                                     std::optional<Date> nextContactDateTemp);
};

bool isValidInteractionType(InteractionType type) noexcept;
