#pragma once

#include <QString>

enum class Lang {
    EN,
    TR
};

struct BiText {
    QString en;
    QString tr;

    BiText() = default;
    BiText(const QString& e, const QString& t) : en(e), tr(t) {}
    BiText(const char* e, const char* t) : en(QString::fromUtf8(e)), tr(QString::fromUtf8(t)) {}

    QString get(Lang lang) const { return (lang == Lang::TR) ? tr : en; }
    bool isEmpty() const { return en.isEmpty() && tr.isEmpty(); }
};

inline QString trUi(Lang lang, const char* en, const char* tr) {
    return (lang == Lang::TR) ? QString::fromUtf8(tr) : QString::fromUtf8(en);
}

// Escape single '&' for QPushButton so Qt does not turn it into a mnemonic underline
inline QString escapeMnemonic(QString s) {
    s.replace(QStringLiteral("&"), QStringLiteral("&&"));
    return s;
}
