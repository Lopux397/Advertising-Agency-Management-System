#include "../headers/passwordHash.h"
#include "../exceptions/validationException.h"

#include <QByteArray>
#include <QCryptographicHash>
#include <QPasswordDigestor>
#include <QRandomGenerator>
#include <QString>
#include <QList>

#include <algorithm>
#include <cstddef>
#include <span>

namespace
{
constexpr int iterations = 310000;
constexpr quint64 keyLength = 32;

// Получает криптографический ключ из пароля и соли с использованием PBKDF2-HMAC-SHA256.
QByteArray deriveKey(std::string_view password, const QByteArray& salt)
{
    const QByteArray passwordBytes(password.data(), static_cast<qsizetype>(password.size()));
    return QPasswordDigestor::deriveKeyPbkdf2(
        QCryptographicHash::Sha256, passwordBytes, salt, iterations, keyLength);
}


// Подсчитывает количество символов в строке UTF-8, учитывая многобайтовую кодировку.
std::size_t utf8CharacterCount(std::string_view value)
{
    const QByteArray original(value.data(), static_cast<qsizetype>(value.size()));
    const QString decoded = QString::fromUtf8(original);
    if (decoded.toUtf8() != original)
        throw ValidationException("Password must contain valid UTF-8 text");
    return static_cast<std::size_t>(decoded.toUcs4().size());
}

// Сравнивает два набора байтов за время, не зависящее от позиции первого различающегося байта.
bool constantTimeEquals(const QByteArray& first, const QByteArray& second) noexcept
{
    if (first.size() != second.size())
        return false;

    const auto firstBytes = std::as_bytes(std::span{first.constData(), static_cast<std::size_t>(first.size())});
    const auto secondBytes = std::as_bytes(std::span{second.constData(), static_cast<std::size_t>(second.size())});

    std::byte difference{};
    auto secondByte = secondBytes.begin();
    std::ranges::for_each(firstBytes, [&difference, &secondByte](std::byte firstByte)
    {
        difference |= firstByte ^ *secondByte;
        ++secondByte;
    });

    return difference == std::byte{};
}
}

namespace PasswordHash
{
// Формирует хеш пароля с индивидуальной солью и заданными параметрами PBKDF2.
std::pair<std::string, std::string> createHash(std::string_view password)
{
    if (password.size() > 1024)
        throw ValidationException("Password is too long");
    if (utf8CharacterCount(password) < 8)
        throw ValidationException("Password must contain at least 8 characters");

    QByteArray salt(16, Qt::Uninitialized);
    for (char& value : salt)
        value = static_cast<char>(QRandomGenerator::system()->generate() & 0xFFu);

    const QByteArray hash = deriveKey(password, salt);
    if (hash.isEmpty())
        throw ValidationException("Password hash could not be generated");

    return {hash.toHex().toStdString(), salt.toHex().toStdString()};
}

// Проверяет пароль, вычисляя его хеш и сравнивая результат с сохранённым значением.
bool verify(std::string_view password, std::string_view expectedHash,
                            std::string_view saltHex)
{
    if (expectedHash.empty() || saltHex.empty() || password.size() > 1024)
        return false;

    const QByteArray salt = QByteArray::fromHex(QByteArray(saltHex.data(), static_cast<qsizetype>(saltHex.size())));
    const QByteArray expected = QByteArray::fromHex(QByteArray(expectedHash.data(), static_cast<qsizetype>(expectedHash.size())));
    if (salt.size() != 16 || expected.size() != static_cast<qsizetype>(keyLength))
        return false;

    return constantTimeEquals(deriveKey(password, salt), expected);
}
} // namespace PasswordHash
