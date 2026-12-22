#pragma once

#include <QIcon>
#include <QPixmap>

class XpIcons {
public:
    static QIcon appIcon();
    static QIcon electricalIcon(int size = 40);
    static QIcon mechanicalIcon(int size = 40);
    static QIcon chemicalIcon(int size = 40);
    static QIcon homeIcon(int size = 20);
    static QIcon backIcon(int size = 20);
    static QIcon searchIcon(int size = 18);
    static QIcon calculatorIcon(int size = 24);
};
