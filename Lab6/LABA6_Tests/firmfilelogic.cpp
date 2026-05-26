#include "firmfilelogic.h"

#include <QFile>
#include <QTextStream>
#include <QDataStream>
#include <QStringList>
#include <cstring>
#include <stdexcept>

Firm FirmFileLogic::createFirm(int id,
                               double budget,
                               char rating,
                               bool isOpen,
                               const QString &name,
                               int c1,
                               int c2,
                               int c3)
{
    Firm firm{};
    firm.id = id;
    firm.budget = budget;
    firm.rating = rating;
    firm.isOpen = isOpen;

    QByteArray nameBytes = name.toUtf8();
    std::strncpy(firm.name, nameBytes.constData(), sizeof(firm.name) - 1);
    firm.name[sizeof(firm.name) - 1] = '\0';

    firm.codes[0] = c1;
    firm.codes[1] = c2;
    firm.codes[2] = c3;

    return firm;
}

QString FirmFileLogic::firmToString(const Firm &firm)
{
    return QString("ID=%1; Budget=%2; Rating=%3; Open=%4; Name=%5; Codes=[%6,%7,%8]")
            .arg(firm.id)
            .arg(firm.budget)
            .arg(firm.rating)
            .arg(firm.isOpen ? "Yes" : "No")
            .arg(firm.name)
            .arg(firm.codes[0])
            .arg(firm.codes[1])
            .arg(firm.codes[2]);
}

void FirmFileLogic::writeParagraphCharByChar(const QString &path, const QString &text)
{
    QFile file(path);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        throw std::runtime_error("Cannot open file for writing");
    }

    QTextStream out(&file);
    for (const QChar &ch : text) {
        out << ch;
    }
}

QString FirmFileLogic::readParagraphCharByChar(const QString &path)
{
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        throw std::runtime_error("Cannot open file for reading");
    }

    QTextStream in(&file);
    QString result;
    while (!in.atEnd()) {
        result += in.read(1);
    }
    return result;
}

void FirmFileLogic::writeCharArray(const QString &path, const QByteArray &array)
{
    QFile file(path);
    if (!file.open(QIODevice::WriteOnly)) {
        throw std::runtime_error("Cannot open file for writing");
    }
    file.write(array);
}

QByteArray FirmFileLogic::readCharArray(const QString &path)
{
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly)) {
        throw std::runtime_error("Cannot open file for reading");
    }
    return file.readAll();
}

void FirmFileLogic::appendFirmText(const QString &path, const Firm &firm)
{
    QFile file(path);
    if (!file.open(QIODevice::Append | QIODevice::Text)) {
        throw std::runtime_error("Cannot open text file for appending");
    }

    QTextStream out(&file);
    out << firm.id << ';'
        << firm.budget << ';'
        << firm.rating << ';'
        << (firm.isOpen ? 1 : 0) << ';'
        << firm.name << ';'
        << firm.codes[0] << ';'
        << firm.codes[1] << ';'
        << firm.codes[2] << '\n';
}

QVector<Firm> FirmFileLogic::readFirmsText(const QString &path)
{
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        throw std::runtime_error("Cannot open text file for reading");
    }

    QVector<Firm> firms;
    QTextStream in(&file);

    while (!in.atEnd()) {
        QString line = in.readLine().trimmed();
        if (line.isEmpty()) {
            continue;
        }

        QStringList parts = line.split(';');
        if (parts.size() != 8) {
            throw std::runtime_error("Invalid firm text line");
        }

        firms.append(createFirm(parts[0].toInt(),
                                parts[1].toDouble(),
                                parts[2].isEmpty() ? ' ' : parts[2][0].toLatin1(),
                                parts[3].toInt() != 0,
                                parts[4],
                                parts[5].toInt(),
                                parts[6].toInt(),
                                parts[7].toInt()));
    }

    return firms;
}

void FirmFileLogic::appendFirmBinary(const QString &path, const Firm &firm)
{
    QFile file(path);
    if (!file.open(QIODevice::Append)) {
        throw std::runtime_error("Cannot open binary file for appending");
    }

    file.write(reinterpret_cast<const char *>(&firm), sizeof(Firm));
}

QVector<Firm> FirmFileLogic::readFirmsBinary(const QString &path)
{
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly)) {
        throw std::runtime_error("Cannot open binary file for reading");
    }

    QVector<Firm> firms;
    while (!file.atEnd()) {
        Firm firm{};
        qint64 bytes = file.read(reinterpret_cast<char *>(&firm), sizeof(Firm));
        if (bytes == sizeof(Firm)) {
            firms.append(firm);
        }
    }

    return firms;
}

void FirmFileLogic::appendLine(const QString &path, const QString &line)
{
    QFile file(path);
    if (!file.open(QIODevice::Append | QIODevice::Text)) {
        throw std::runtime_error("Cannot open file for appending");
    }

    QTextStream out(&file);
    out << line << '\n';
}

QStringList FirmFileLogic::readLines(const QString &path)
{
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        throw std::runtime_error("Cannot open file for reading");
    }

    QStringList lines;
    QTextStream in(&file);
    while (!in.atEnd()) {
        lines << in.readLine();
    }
    return lines;
}
