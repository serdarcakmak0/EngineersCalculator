#pragma once

#include <QApplication>
#include <QString>

class XpTheme {
public:
    static void apply(QApplication& app);
    static QString styleSheet();
};
