#pragma once

#include <string>
#include <iostream>
#include <string_view>

class Client
{
private:
    int id{};
    inline static int nextId{1};
    std::string name;
    std::string contactPerson;
    std::string phone;
    std::string email;

    Client(int idTemp, std::string_view nameTemp, std::string_view contactPersonTemp, std::string_view phoneTemp, std::string_view emailTemp);
public:
    Client();
    Client(std::string_view nameTemp, std::string_view contactPersonTemp, std::string_view phoneTemp, std::string_view emailTemp);

    int getId() const;
    std::string_view getName() const;
    std::string_view getContactPerson() const;
    std::string_view getPhone() const;
    std::string_view getEmail() const;

    void setName(std::string_view nameTemp);
    void setContactPerson(std::string_view contactPersonTemp);
    void setPhone(std::string_view phoneTemp);
    void setEmail(std::string_view emailTemp);

    void save(std::ostream& os) const;

    bool operator== (const Client& client) const;

    // Записывает данные объекта в поток вывода в согласованном формате.
    friend std::ostream& operator<< (std::ostream& os, const Client& client)
    {
        os << client.name << std::endl;
        os << client.contactPerson << std::endl;
        os << client.phone << std::endl;
        os << client.email << std::endl;
        return os;
    }
    // Считывает данные объекта из входного потока и заполняет его поля.
    friend std::istream& operator>> (std::istream& is, Client& client)
    {
        std::getline(is, client.name);
        std::getline(is, client.contactPerson);
        std::getline(is, client.phone);
        std::getline(is, client.email);
        return is;
    }

    // Восстанавливает объект из ранее сохранённых данных, повторно создавая его поля и параметры.
    inline static Client restore(int idTemp, std::string_view nameTemp, std::string_view contactPersonTemp, std::string_view phoneTemp, std::string_view emailTemp)
    {
        return Client(idTemp, nameTemp, contactPersonTemp, phoneTemp, emailTemp);
    }
};