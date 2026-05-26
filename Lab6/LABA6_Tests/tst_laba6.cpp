#include <QtTest>
#include <QTemporaryDir>
#include <QFile>

#include "firmfilelogic.h"

class TestLABA6 : public QObject
{
    Q_OBJECT

private slots:
    void testCreateFirmFields();
    void testFirmPointerAccess();
    void testFirmReferenceAccess();
    void testFirmToString();
    void testWriteReadParagraphCharByChar();
    void testWriteReadCharArray();
    void testAppendReadFirmTextOneRecord();
    void testAppendReadFirmTextTwoRecords();
    void testAppendReadFirmBinaryOneRecord();
    void testAppendReadFirmBinaryTwoRecords();
    void testAppendReadLines();
    void testReadMissingFileThrows();
};

void TestLABA6::testCreateFirmFields()
{
    Firm firm = FirmFileLogic::createFirm(101, 5000.5, 'A', true, "OOO Romashka", 1, 2, 3);

    QCOMPARE(firm.id, 101);
    QCOMPARE(firm.budget, 5000.5);
    QCOMPARE(firm.rating, 'A');
    QVERIFY(firm.isOpen);
    QCOMPARE(QString(firm.name), QString("OOO Romashka"));
    QCOMPARE(firm.codes[0], 1);
    QCOMPARE(firm.codes[1], 2);
    QCOMPARE(firm.codes[2], 3);
}

void TestLABA6::testFirmPointerAccess()
{
    Firm firm = FirmFileLogic::createFirm(1, 100.0, 'B', false, "Pointer Firm", 4, 5, 6);
    Firm *ptr = &firm;

    ptr->id = 200;
    ptr->rating = 'S';

    QCOMPARE(firm.id, 200);
    QCOMPARE(firm.rating, 'S');
    QCOMPARE(QString(ptr->name), QString("Pointer Firm"));
}

void TestLABA6::testFirmReferenceAccess()
{
    Firm firm = FirmFileLogic::createFirm(1, 100.0, 'C', true, "Reference Firm", 7, 8, 9);
    Firm &ref = firm;

    ref.budget = 777.7;
    ref.isOpen = false;

    QCOMPARE(firm.budget, 777.7);
    QVERIFY(!firm.isOpen);
}

void TestLABA6::testFirmToString()
{
    Firm firm = FirmFileLogic::createFirm(10, 250.25, 'D', true, "Test Firm", 1, 5, 9);
    QString text = FirmFileLogic::firmToString(firm);

    QVERIFY(text.contains("ID=10"));
    QVERIFY(text.contains("Rating=D"));
    QVERIFY(text.contains("Name=Test Firm"));
    QVERIFY(text.contains("Codes=[1,5,9]"));
}

void TestLABA6::testWriteReadParagraphCharByChar()
{
    QTemporaryDir dir;
    QVERIFY(dir.isValid());

    QString path = dir.path() + "/paragraph.txt";
    QString text = "First line.\nSecond line.";

    FirmFileLogic::writeParagraphCharByChar(path, text);
    QCOMPARE(FirmFileLogic::readParagraphCharByChar(path), text);
}

void TestLABA6::testWriteReadCharArray()
{
    QTemporaryDir dir;
    QVERIFY(dir.isValid());

    QString path = dir.path() + "/array.txt";
    QByteArray data("abcdef");

    FirmFileLogic::writeCharArray(path, data);
    QCOMPARE(FirmFileLogic::readCharArray(path), data);
}

void TestLABA6::testAppendReadFirmTextOneRecord()
{
    QTemporaryDir dir;
    QVERIFY(dir.isValid());

    QString path = dir.path() + "/firms.txt";
    Firm firm = FirmFileLogic::createFirm(1, 1000.0, 'A', true, "Alpha", 1, 2, 3);

    FirmFileLogic::appendFirmText(path, firm);
    QVector<Firm> firms = FirmFileLogic::readFirmsText(path);

    QCOMPARE(firms.size(), 1);
    QCOMPARE(firms[0].id, 1);
    QCOMPARE(QString(firms[0].name), QString("Alpha"));
}

void TestLABA6::testAppendReadFirmTextTwoRecords()
{
    QTemporaryDir dir;
    QVERIFY(dir.isValid());

    QString path = dir.path() + "/firms.txt";
    Firm first = FirmFileLogic::createFirm(1, 1000.0, 'A', true, "Alpha", 1, 2, 3);
    Firm second = FirmFileLogic::createFirm(2, 2000.0, 'B', false, "Beta", 4, 5, 6);

    FirmFileLogic::appendFirmText(path, first);
    FirmFileLogic::appendFirmText(path, second);

    QVector<Firm> firms = FirmFileLogic::readFirmsText(path);

    QCOMPARE(firms.size(), 2);
    QCOMPARE(firms[0].id, 1);
    QCOMPARE(firms[1].id, 2);
    QVERIFY(!firms[1].isOpen);
}

void TestLABA6::testAppendReadFirmBinaryOneRecord()
{
    QTemporaryDir dir;
    QVERIFY(dir.isValid());

    QString path = dir.path() + "/firms.bin";
    Firm firm = FirmFileLogic::createFirm(5, 555.5, 'Z', true, "Binary", 9, 8, 7);

    FirmFileLogic::appendFirmBinary(path, firm);
    QVector<Firm> firms = FirmFileLogic::readFirmsBinary(path);

    QCOMPARE(firms.size(), 1);
    QCOMPARE(firms[0].id, 5);
    QCOMPARE(firms[0].rating, 'Z');
    QCOMPARE(QString(firms[0].name), QString("Binary"));
}

void TestLABA6::testAppendReadFirmBinaryTwoRecords()
{
    QTemporaryDir dir;
    QVERIFY(dir.isValid());

    QString path = dir.path() + "/firms.bin";
    Firm first = FirmFileLogic::createFirm(7, 700.0, 'A', true, "First", 1, 1, 1);
    Firm second = FirmFileLogic::createFirm(8, 800.0, 'B', false, "Second", 2, 2, 2);

    FirmFileLogic::appendFirmBinary(path, first);
    FirmFileLogic::appendFirmBinary(path, second);

    QVector<Firm> firms = FirmFileLogic::readFirmsBinary(path);

    QCOMPARE(firms.size(), 2);
    QCOMPARE(firms[0].id, 7);
    QCOMPARE(firms[1].id, 8);
    QCOMPARE(QString(firms[1].name), QString("Second"));
}

void TestLABA6::testAppendReadLines()
{
    QTemporaryDir dir;
    QVERIFY(dir.isValid());

    QString path = dir.path() + "/lines.txt";

    FirmFileLogic::appendLine(path, "First sentence");
    FirmFileLogic::appendLine(path, "Second sentence");

    QStringList lines = FirmFileLogic::readLines(path);

    QCOMPARE(lines.size(), 2);
    QCOMPARE(lines[0], QString("First sentence"));
    QCOMPARE(lines[1], QString("Second sentence"));
}

void TestLABA6::testReadMissingFileThrows()
{
    QVERIFY_EXCEPTION_THROWN(
        FirmFileLogic::readParagraphCharByChar("missing_file.txt"),
        std::runtime_error
    );
}

QTEST_MAIN(TestLABA6)

#include "tst_laba6.moc"
