#include "ui/MainWindow.h"

#include <QApplication>
#include <QFile>

int main(int argc, char* argv[]) {
    QApplication application(argc, argv);
    QApplication::setApplicationName(QStringLiteral("CodeFlow"));
    QApplication::setOrganizationName(QStringLiteral("CodeFlow"));
    QApplication::setApplicationVersion(QStringLiteral(CODEFLOW_VERSION));

    QFile style(QStringLiteral(":/styles/codeflow.qss"));
    if (style.open(QIODevice::ReadOnly | QIODevice::Text)) {
        application.setStyleSheet(QString::fromUtf8(style.readAll()));
    }

    codeflow::MainWindow window;
    window.show();
    return application.exec();
}
