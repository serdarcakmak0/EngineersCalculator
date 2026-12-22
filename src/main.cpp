#include "MainWindow.h"
#include "XpTheme.h"

#include <QApplication>

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);
    app.setApplicationName(QStringLiteral("MuhendisHesapMakinesi"));
    app.setOrganizationName(QStringLiteral("GEMINI"));

    XpTheme::apply(app);

    MainWindow w;
    w.show();
    return app.exec();
}
