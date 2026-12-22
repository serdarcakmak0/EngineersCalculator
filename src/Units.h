#pragma once

#include <QString>
#include <QVector>

enum class UnitFamily {
    None,
    Resistance,
    Capacitance,
    Inductance,
    Frequency,
    AngularFrequency,
    Voltage,
    Current,
    Power,
    Time,
    Angle,
    Decibel,
    Force,
    Area,
    Pressure,
    Torque,
    SpeedRPM,
    Volume,
    Moles,
    Molarity,
    Temperature,
    Count
};

struct UnitOption {
    QString symbol;
    QString label;      // e.g. "µF (mikrofarad)"
    double factor = 1.0; // base = value * factor + offset
    double offset = 0.0;

    double toBase(double val) const { return val * factor + offset; }
    double fromBase(double baseVal) const { return (baseVal - offset) / factor; }
};

class UnitSystem {
public:
    static QVector<UnitOption> optionsFor(UnitFamily family);
    static int findUnitIndex(UnitFamily family, const QString& symbol);

    // Picks the best human-readable prefix for a base value
    static int bestAutoUnitIndex(UnitFamily family, double baseValue);

    // Formats a numeric value nicely (engineering precision, no ugly trailing zeros)
    static QString formatNumber(double value, int significantDigits = 6);

    // Parses user input supporting both '.' and ',' decimal separators
    static bool parseNumber(const QString& text, double& outValue);
};
