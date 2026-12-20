#include "../src/SingleInstance.h"
#include "../src/ui/CalculatorWindow.h"

#include <QFile>
#include <QLineEdit>
#include <QListWidget>
#include <QProcess>
#include <QSettings>
#include <QTemporaryDir>
#include <QTest>

using namespace CalculatorUI;

class SingleInstanceTests : public QObject
{
    Q_OBJECT

    QTemporaryDir runtime{QDir::temp().filePath("oc-XXXXXX")};

private slots:
    void initTestCase()
    {
        QVERIFY(runtime.isValid());
        QVERIFY(qputenv("XDG_RUNTIME_DIR", QFile::encodeName(runtime.path())));
        QVERIFY(qputenv("XDG_CONFIG_HOME", QFile::encodeName(runtime.path())));
        QSettings::setPath(QSettings::IniFormat, QSettings::UserScope, runtime.path());
    }

    void relaunchRestoresWindowWithoutChangingSession()
    {
        CalculatorWindow window;
        QCOMPARE(setupSingleInstance(window, runtime.path()), InstanceStatus::Listening);
        window.show();
        auto* input = window.findChild<QLineEdit*>("expressionInput");
        auto* result = window.findChild<QLineEdit*>("resultDisplay");
        auto* history = window.findChild<QListWidget*>("historyList");
        QVERIFY(input && result && history);
        input->setText("6*7");
        QTest::keyClick(input, Qt::Key_Return);
        window.showMinimized();
        QVERIFY(window.isMinimized());

        const auto exe = QCoreApplication::applicationDirPath() + "/open-calculator";
        QProcess client;
        client.start(exe, {"--single-instance"});
        QTRY_COMPARE(client.state(), QProcess::NotRunning);
        QCOMPARE(client.error(), QProcess::UnknownError);
        QCOMPARE(client.exitStatus(), QProcess::NormalExit);
        QCOMPARE(client.exitCode(), 0);
        QVERIFY(!window.isMinimized());
        QCOMPARE(input->text(), QString("6*7"));
        QCOMPARE(result->text(), QString("42"));
        QCOMPARE(history->count(), 1);
        input->setText("Ans+1");
        QTest::keyClick(input, Qt::Key_Return);
        QCOMPARE(result->text(), QString("43"));

        window.showMinimized();
        QProcess independent;
        independent.start(exe);
        QVERIFY(independent.waitForStarted());
        QTest::qWait(500);
        QCOMPARE(independent.state(), QProcess::Running);
        QVERIFY(window.isMinimized());
        independent.terminate();
        QVERIFY(independent.waitForFinished(5000));
    }

    void cleanShutdownReleasesEndpoint()
    {
        QWidget window;
        QCOMPARE(setupSingleInstance(window, runtime.path()), InstanceStatus::Listening);
    }

    void unavailableEndpointPreservesFiles()
    {
        QWidget window;
        QCOMPARE(setupSingleInstance(window, {}), InstanceStatus::Unavailable);
        QFile sentinel(runtime.filePath("io.github.Franek2009.OpenCalculator.socket"));
        QVERIFY(sentinel.open(QIODevice::NewOnly | QIODevice::WriteOnly));
        QCOMPARE(sentinel.write("keep"), 4);
        sentinel.close();
        QCOMPARE(setupSingleInstance(window, runtime.path()), InstanceStatus::Unavailable);
        QVERIFY(sentinel.open(QIODevice::ReadOnly));
        QCOMPARE(sentinel.readAll(), QByteArray("keep"));
    }
};

QTEST_MAIN(SingleInstanceTests)
#include "SingleInstanceTests.moc"
