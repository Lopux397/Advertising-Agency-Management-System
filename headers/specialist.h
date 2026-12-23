#pragma once

#include <string>
#include <string_view>

enum class SpecialistType
{
    Unspecified,
    Designer,
    Marketer,
    Copywriter
};

class Specialist
{
private:
    int id{};
    inline static int nextId{1};
    std::string name;
    SpecialistType specialization {SpecialistType::Unspecified};
    std::string phone;
    std::string email;
    bool active{true};
    int weeklyCapacityMinutes{2400};

    Specialist(int idTemp, std::string_view nameTemp, SpecialistType specializationTemp, std::string_view phoneTemp, std::string_view emailTemp, bool activeTemp, int weeklyCapacityMinutesTemp);
public:
    Specialist();
    Specialist(std::string_view nameTemp, SpecialistType specializationTemp, std::string_view phoneTemp, std::string_view emailTemp);

    int getId() const;
    std::string_view getName() const;
    SpecialistType getSpecialization() const;
    std::string_view getPhone() const;
    std::string_view getEmail() const;
    bool isActive() const noexcept;
    int getWeeklyCapacityMinutes() const noexcept;

    void setName(std::string_view nameTemp);
    void setSpecialization(SpecialistType specializationTemp);
    void setPhone(std::string_view phoneTemp);
    void setEmail(std::string_view emailTemp);
    void setActive(bool activeTemp) noexcept;
    void setWeeklyCapacityMinutes(int minutes);

    void save(std::ostream& os) const;
    static void reserveNextId(int minimumNextId) noexcept;

    // Восстанавливает объект из ранее сохранённых данных, повторно создавая его поля и параметры.
    inline static Specialist restore(int idTemp, std::string_view nameTemp, SpecialistType specializationTemp, std::string_view phoneTemp, std::string_view emailTemp)
    {
        return Specialist(idTemp, nameTemp, specializationTemp, phoneTemp, emailTemp, true, 2400);
    }

    // Восстанавливает объект из ранее сохранённых данных, повторно создавая его поля и параметры.
    inline static Specialist restore(int idTemp, std::string_view nameTemp, SpecialistType specializationTemp,
                                     std::string_view phoneTemp, std::string_view emailTemp,
                                     bool activeTemp, int weeklyCapacityMinutesTemp)
    {
        return Specialist(idTemp, nameTemp, specializationTemp, phoneTemp, emailTemp,
                          activeTemp, weeklyCapacityMinutesTemp);
    }
};