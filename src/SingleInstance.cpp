#include "SingleInstance.h"

#include <QApplication>
#include <QDir>
#include <QFile>
#include <QLocalServer>
#include <QLocalSocket>
#include <QLockFile>
#include <QTimer>
#include <QWidget>

#ifdef Q_OS_WIN
#include <QCryptographicHash>
#else
#include <sys/stat.h>
#endif

namespace CalculatorUI
{
    InstanceStatus setupSingleInstance(QWidget& window, const QString& runtimeDirectory)
    {
        constexpr int timeoutMs = 1500;
        if (runtimeDirectory.isEmpty() || !QDir(runtimeDirectory).exists())
            return InstanceStatus::Unavailable;

        const auto base = QDir(runtimeDirectory).filePath("io.github.Franek2009.OpenCalculator");
        // Serialize the initial probe and listen, including simultaneous key presses.
        QLockFile startupLock(base + ".lock");
        if (!startupLock.tryLock(timeoutMs))
            return InstanceStatus::Unavailable;

#ifdef Q_OS_WIN
        // Named pipes have a machine-wide namespace. Keep the profile path private.
        const auto id = QCryptographicHash::hash(base.toUtf8(), QCryptographicHash::Sha256);
        const auto name = QStringLiteral("OpenCalculator-") + QString::fromLatin1(id.toHex());
#else
        const auto name = base + ".socket";
#endif
        QLocalSocket peer;
        peer.connectToServer(name);
        if (peer.waitForConnected(timeoutMs))
        {
            startupLock.unlock();
            if (!peer.bytesAvailable())
                peer.waitForReadyRead(timeoutMs);
            return peer.read(1) == "1" ? InstanceStatus::Forwarded : InstanceStatus::Unavailable;
        }

#ifndef Q_OS_WIN
        // A crash can leave a Unix socket behind. Never unlink a file or symlink.
        struct stat info {};
        if (::lstat(QFile::encodeName(name).constData(), &info) == 0)
        {
            if (!S_ISSOCK(info.st_mode) || peer.error() != QLocalSocket::ConnectionRefusedError
                || !QLocalServer::removeServer(name))
                return InstanceStatus::Unavailable;
        }
#else
        if (peer.error() != QLocalSocket::ServerNotFoundError)
            return InstanceStatus::Unavailable;
#endif

        auto* server = new QLocalServer(&window);
        server->setSocketOptions(QLocalServer::UserAccessOption);
        QObject::connect(server, &QLocalServer::newConnection, &window, [server, &window]() {
            while (auto* connection = server->nextPendingConnection())
            {
                if (window.isMinimized())
                    window.setWindowState(window.windowState() & ~Qt::WindowMinimized);
                window.show();
                auto* target = QApplication::activeModalWidget();
                if (!target)
                    target = &window;
                target->raise();
                target->activateWindow();
                // Let the client close after reading the acknowledgement.
                QObject::connect(connection, &QLocalSocket::disconnected,
                                 connection, &QObject::deleteLater);
                QTimer::singleShot(timeoutMs, connection, &QObject::deleteLater);
                connection->write("1", 1);
                connection->flush();
            }
        });
        return server->listen(name) ? InstanceStatus::Listening : InstanceStatus::Unavailable;
    }
}
