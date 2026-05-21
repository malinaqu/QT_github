#ifndef FIRMFILELOGIC_H
#define FIRMFILELOGIC_H

#include <QString>
#include <QVector>

struct Firm
{
    int id;
    double budget;
    char rating;
    bool isOpen;
    char name[50];
    int codes[3];
};

class FirmFileLogic
{
public:
    static Firm createFirm(int id,
                           double budget,
                           char rating,
                           bool isOpen,
                           const QString &name,
                           int c1,
                           int c2,
                           int c3);

    static QString firmToString(const Firm &firm);

    static void writeParagraphCharByChar(const QString &path, const QString &text);
    static QString readParagraphCharByChar(const QString &path);

    static void writeCharArray(const QString &path, const QByteArray &array);
    static QByteArray readCharArray(const QString &path);

    static void appendFirmText(const QString &path, const Firm &firm);
    static QVector<Firm> readFirmsText(const QString &path);

    static void appendFirmBinary(const QString &path, const Firm &firm);
    static QVector<Firm> readFirmsBinary(const QString &path);

    static void appendLine(const QString &path, const QString &line);
    static QStringList readLines(const QString &path);
};

#endif // FIRMFILELOGIC_H
