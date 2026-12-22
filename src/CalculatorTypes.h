#pragma once

#include "Localization.h"
#include "Units.h"

#include <QMap>
#include <QString>
#include <QStringList>
#include <QVector>
#include <functional>

enum class EngineeringCategory {
    Electrical,
    Mechanical,
    Chemical
};

inline QString categoryName(EngineeringCategory cat, Lang lang) {
    switch (cat) {
    case EngineeringCategory::Electrical: return trUi(lang, "Electrical", "Elektrik");
    case EngineeringCategory::Mechanical: return trUi(lang, "Mechanical", "Makine");
    case EngineeringCategory::Chemical:   return trUi(lang, "Chemical",   "Kimya");
    }
    return trUi(lang, "Other", "Diğer");
}

inline QString categorySubtitle(EngineeringCategory cat, Lang lang) {
    switch (cat) {
    case EngineeringCategory::Electrical:
        return trUi(lang,
            "Circuit analysis, LC/LCR resonance, filters, impedance, power & LEDs",
            "Devre analizi, LC/LCR rezonans, filtreler, empedans, güç ve LED");
    case EngineeringCategory::Mechanical:
        return trUi(lang,
            "Torque, power-RPM, axial stress and mechanical design tools",
            "Tork, güç-devir, eksenel gerilme ve mekanik tasarım araçları");
    case EngineeringCategory::Chemical:
        return trUi(lang,
            "Ideal gas law, molarity, solutions and thermochemistry tools",
            "İdeal gaz yasası, molarite, çözelti ve termokimya araçları");
    }
    return QString();
}

struct ModeOption {
    QString id;
    BiText label;
    QStringList visibleInputs; // empty = all inputs visible
};

struct InputFieldSpec {
    QString key;
    BiText label;
    QString symbol;
    UnitFamily unitFamily = UnitFamily::None;
    QString defaultUnit;
    QString defaultValue;
    bool optional = false;
    BiText placeholder;
};

struct OutputFieldSpec {
    QString key;
    BiText label;
    QString symbol;
    UnitFamily unitFamily = UnitFamily::None;
    QString preferredUnit; // empty = auto-scale
};

struct CalcResult {
    bool ok = true;
    QString errorMessage;
    QMap<QString, double> baseValues;
    QMap<QString, QString> textValues;
    QString note;
};

struct CalculatorSpec {
    QString id;
    EngineeringCategory category = EngineeringCategory::Electrical;
    BiText name;
    BiText shortDesc;
    QStringList keywords; // bilingual search keywords
    BiText formulaHtml;   // rich HTML math notation
    QVector<ModeOption> modes;
    QVector<InputFieldSpec> inputs;
    QVector<OutputFieldSpec> outputs;
    std::function<CalcResult(const QString& modeId, const QMap<QString, double>& baseInputs, Lang lang)> compute;
};
