#include "sonar_widget.h"
#include <QtWidgets/QApplication>
#include <QtGui/QPalette>
#include <QShortcut>
#include <QtWidgets/QStyleFactory>

#ifdef Q_OS_WIN
#include <windows.h>
#include <stdio.h>
#endif

void initializeConsole()
{
#ifdef Q_OS_WIN
    AllocConsole();
    FILE* dummy;
    freopen_s(&dummy, "CONOUT$", "w", stdout);
    freopen_s(&dummy, "CONOUT$", "w", stderr);
#endif
}

int main(int argc, char *argv[])
{
    initializeConsole();

#ifdef WIN32
    QCoreApplication::setAttribute(Qt::AA_UseDesktopOpenGL);
#endif

    QApplication a(argc, argv);

    a.setStyle(QStyleFactory::create("Fusion"));    // fusion look & feel of controls
    QPalette p (QColor(43, 43, 43));
    a.setPalette(p);

    // check for
    bool transparent = a.arguments().contains(QStringLiteral("-transparent"));
    bool frameless = a.arguments().contains(QStringLiteral("-frameless"));

    SonarWidget w(transparent, frameless);
    w.show();

    // set Escape key to exit (required for frameless windows)
    QObject::connect (new QShortcut(QKeySequence(Qt::Key_Escape), &w), &QShortcut::activated,
             &w, &SonarWidget::close);

    return a.exec();
}
