#pragma once

#include <string>
#include <string_view>
#include <vector>
#include <utility>

namespace TextFieldCodec
{
    // Кодирует текстовое поле, экранируя специальные символы, используемые форматом файла.
    inline std::string encode(std::string_view value)
    {
        std::string result;
        result.reserve(value.size());

        for (char ch : value)
        {
            switch (ch)
            {
                case '\\':
                    result += R"(\\)";
                    break;
                case '#':
                    result += "\\#";
                    break;
                case '\n':
                    result += "\\n";
                    break;
                case '\r':
                    result += "\\r";
                    break;
                default:
                    result += ch;
                    break;
            }
        }

        return result;
    }

    // Разделяет строку на поля с учётом правил экранирования формата хранения.
    inline std::vector<std::string> split(const std::string& line)
    {
        std::vector<std::string> fields;
        std::string field;
        bool escaped{};

        for (char ch : line)
        {
            if (escaped)
            {
                switch (ch)
                {
                    case '\\':
                        field += '\\';
                        break;
                    case '#':
                        field += '#';
                        break;
                    case 'n':
                        field += '\n';
                        break;
                    case 'r':
                        field += '\r';
                        break;
                    default:
                        field += '\\';
                        field += ch;
                        break;
                }

                escaped = false;
            }
            else if (ch == '\\')
                escaped = true;
            else if (ch == '#')
            {
                fields.push_back(std::move(field));
                field.clear();
            }
            else
                field += ch;
        }

        if (escaped)
            field += '\\';

        fields.push_back(std::move(field));
        return fields;
    }
} // namespace TextFieldCodec
