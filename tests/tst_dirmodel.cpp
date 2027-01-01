// SPDX-License-Identifier: BSD-3-Clause

#include <QFile>
#include <QLocale>
#include <QSignalSpy>
#include <QTemporaryDir>
#include <QtTest>

#include "dirmodel.h"

class tst_DirModel : public QObject
{
    Q_OBJECT

private slots:
    void initTestCase();
    void fileSize_data();
    void fileSize();
};

void tst_DirModel::initTestCase()
{
    QLocale::setDefault(QLocale::c());
}

void tst_DirModel::fileSize_data()
{
    QTest::addColumn<qint64>("size");
    QTest::addColumn<QString>("expected");

    QTest::newRow("bytes") << qint64(182) << QString("182 bytes");
    QTest::newRow("kibibytes") << qint64(1536) << QString("1.5 KiB");
    QTest::newRow("mebibytes") << qint64(23331459) << QString("22.3 MiB");
}

void tst_DirModel::fileSize()
{
    QFETCH(qint64, size);
    QFETCH(QString, expected);

    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    QFile file(dir.filePath("file.bin"));
    QVERIFY(file.open(QIODevice::WriteOnly));
    QVERIFY(file.resize(size));
    file.close();

    DirModel model;
    QSignalSpy spy(&model, &DirModel::awaitingResultsChanged);
    model.setPath(dir.path());
    QTRY_VERIFY(spy.count() > 0 && !model.awaitingResults());
    QCOMPARE(model.rowCount(QModelIndex()), 1);
    QAbstractItemModel *base = &model;
    base->roleNames(); // fills the role name map, as QML does
    QCOMPARE(model.data(0, "fileSize").toString(), expected);
}

QTEST_GUILESS_MAIN(tst_DirModel)

#include "tst_dirmodel.moc"
