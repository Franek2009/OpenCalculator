#include <QApplication>
#include <QIcon>
#include <QStandardPaths>

#include "SingleInstance.h"
#include "ui/CalculatorWindow.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    app.setApplicationName("OpenCalculator");
    app.setApplicationDisplayName("Open Calculator");
    app.setDesktopFileName("io.github.Franek2009.OpenCalculator");
    app.setWindowIcon(QIcon(":/branding/OpenCalculator.png"));

    CalculatorUI::CalculatorWindow window;
    if (app.arguments().contains("--single-instance"))
    {
#ifdef Q_OS_WIN
        const auto location = QStandardPaths::TempLocation;
#else
        const auto location = QStandardPaths::RuntimeLocation;
#endif
        const auto status = CalculatorUI::setupSingleInstance(
            window, QStandardPaths::writableLocation(location));
        if (status == CalculatorUI::InstanceStatus::Forwarded)
            return 0;
        if (status == CalculatorUI::InstanceStatus::Unavailable)
            qWarning("Cannot reach or start the local instance. Opening an independent window.");
    }
    window.show();

    return app.exec();
}
