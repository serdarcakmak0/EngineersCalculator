#include "Units.h"

#include <QLocale>
#include <cmath>

QVector<UnitOption> UnitSystem::optionsFor(UnitFamily family) {
    switch (family) {
    case UnitFamily::Resistance:
        return {
            { "µΩ", "µΩ (microohm)", 1e-6, 0.0 },
            { "mΩ", "mΩ (milliohm)", 1e-3, 0.0 },
            { "Ω",  "Ω (ohm)",       1.0,  0.0 },
            { "kΩ", "kΩ (kiloohm)",  1e3,  0.0 },
            { "MΩ", "MΩ (megaohm)",  1e6,  0.0 },
            { "GΩ", "GΩ (gigaohm)",  1e9,  0.0 }
        };
    case UnitFamily::Capacitance:
        return {
            { "fF", "fF (femtofarad)", 1e-15, 0.0 },
            { "pF", "pF (picofarad)",  1e-12, 0.0 },
            { "nF", "nF (nanofarad)",  1e-9,  0.0 },
            { "µF", "µF (microfarad)", 1e-6,  0.0 },
            { "mF", "mF (millifarad)", 1e-3,  0.0 },
            { "F",  "F (farad)",       1.0,   0.0 }
        };
    case UnitFamily::Inductance:
        return {
            { "pH", "pH (picohenry)",  1e-12, 0.0 },
            { "nH", "nH (nanohenry)",  1e-9,  0.0 },
            { "µH", "µH (microhenry)", 1e-6,  0.0 },
            { "mH", "mH (millihenry)", 1e-3,  0.0 },
            { "H",  "H (henry)",       1.0,   0.0 },
            { "kH", "kH (kilohenry)",  1e3,   0.0 }
        };
    case UnitFamily::Frequency:
        return {
            { "mHz", "mHz (millihertz)", 1e-3, 0.0 },
            { "Hz",  "Hz (hertz)",       1.0,  0.0 },
            { "kHz", "kHz (kilohertz)",  1e3,  0.0 },
            { "MHz", "MHz (megahertz)",  1e6,  0.0 },
            { "GHz", "GHz (gigahertz)",  1e9,  0.0 },
            { "THz", "THz (terahertz)",  1e12, 0.0 }
        };
    case UnitFamily::AngularFrequency:
        return {
            { "rad/s",  "rad/s",  1.0, 0.0 },
            { "krad/s", "krad/s", 1e3, 0.0 },
            { "Mrad/s", "Mrad/s", 1e6, 0.0 },
            { "Grad/s", "Grad/s", 1e9, 0.0 }
        };
    case UnitFamily::Voltage:
        return {
            { "nV", "nV (nanovolt)",  1e-9, 0.0 },
            { "µV", "µV (microvolt)", 1e-6, 0.0 },
            { "mV", "mV (millivolt)", 1e-3, 0.0 },
            { "V",  "V (volt)",       1.0,  0.0 },
            { "kV", "kV (kilovolt)",  1e3,  0.0 },
            { "MV", "MV (megavolt)",  1e6,  0.0 }
        };
    case UnitFamily::Current:
        return {
            { "pA", "pA (picoamp)",  1e-12, 0.0 },
            { "nA", "nA (nanoamp)",  1e-9,  0.0 },
            { "µA", "µA (microamp)", 1e-6,  0.0 },
            { "mA", "mA (milliamp)", 1e-3,  0.0 },
            { "A",  "A (ampere)",    1.0,   0.0 },
            { "kA", "kA (kiloamp)",  1e3,   0.0 }
        };
    case UnitFamily::Power:
        return {
            { "nW", "nW (nanowatt)",  1e-9, 0.0 },
            { "µW", "µW (microwatt)", 1e-6, 0.0 },
            { "mW", "mW (milliwatt)", 1e-3, 0.0 },
            { "W",  "W (watt)",       1.0,  0.0 },
            { "kW", "kW (kilowatt)",  1e3,  0.0 },
            { "MW", "MW (megawatt)",  1e6,  0.0 }
        };
    case UnitFamily::Time:
        return {
            { "ps",  "ps (picosecond)",  1e-12, 0.0 },
            { "ns",  "ns (nanosecond)",  1e-9,  0.0 },
            { "µs",  "µs (microsecond)", 1e-6,  0.0 },
            { "ms",  "ms (millisecond)", 1e-3,  0.0 },
            { "s",   "s (second)",       1.0,   0.0 },
            { "min", "min (minute)",     60.0,  0.0 }
        };
    case UnitFamily::Angle:
        return {
            { "°",   "° (deg)", 1.0, 0.0 },
            { "rad", "rad",     57.29577951308232, 0.0 }
        };
    case UnitFamily::Decibel:
        return {
            { "dB", "dB (decibel)", 1.0, 0.0 }
        };
    case UnitFamily::Force:
        return {
            { "mN", "mN (millinewton)", 1e-3, 0.0 },
            { "N",  "N (newton)",       1.0,  0.0 },
            { "kN", "kN (kilonewton)",  1e3,  0.0 },
            { "MN", "MN (meganewton)",  1e6,  0.0 }
        };
    case UnitFamily::Area:
        return {
            { "mm²", "mm²", 1e-6, 0.0 },
            { "cm²", "cm²", 1e-4, 0.0 },
            { "m²",  "m²",  1.0,  0.0 }
        };
    case UnitFamily::Pressure:
        return {
            { "Pa",  "Pa (pascal)",     1.0,      0.0 },
            { "kPa", "kPa (kilopascal)",1e3,      0.0 },
            { "MPa", "MPa (megapascal)",1e6,      0.0 },
            { "GPa", "GPa (gigapascal)",1e9,      0.0 },
            { "bar", "bar",             1e5,      0.0 },
            { "atm", "atm",             101325.0, 0.0 }
        };
    case UnitFamily::Torque:
        return {
            { "mN·m", "mN·m", 1e-3, 0.0 },
            { "N·m",  "N·m",  1.0,  0.0 },
            { "kN·m", "kN·m", 1e3,  0.0 }
        };
    case UnitFamily::SpeedRPM:
        return {
            { "RPM",   "RPM",   1.0, 0.0 },
            { "rad/s", "rad/s", 9.549296585513721, 0.0 }
        };
    case UnitFamily::Volume:
        return {
            { "µL", "µL (microliter)", 1e-6,   0.0 },
            { "mL", "mL (milliliter)", 1e-3,   0.0 },
            { "L",  "L (liter)",       1.0,    0.0 },
            { "m³", "m³",              1000.0, 0.0 }
        };
    case UnitFamily::Moles:
        return {
            { "µmol", "µmol", 1e-6, 0.0 },
            { "mmol", "mmol", 1e-3, 0.0 },
            { "mol",  "mol",  1.0,  0.0 },
            { "kmol", "kmol", 1e3,  0.0 }
        };
    case UnitFamily::Molarity:
        return {
            { "µM", "µM (micromolar)", 1e-6, 0.0 },
            { "mM", "mM (millimolar)", 1e-3, 0.0 },
            { "M",  "M (mol/L)",       1.0,  0.0 }
        };
    case UnitFamily::Temperature:
        return {
            { "K",  "K (Kelvin)",  1.0,       0.0 },
            { "°C", "°C (Celsius)",1.0,       273.15 },
            { "°F", "°F (Fahr.)",  5.0 / 9.0, 255.3722222222222 }
        };
    case UnitFamily::Count:
        return {
            { "pcs", "pcs", 1.0, 0.0 }
        };
    case UnitFamily::None:
    default:
        return {
            { "-", "-", 1.0, 0.0 }
        };
    }
}

int UnitSystem::findUnitIndex(UnitFamily family, const QString& symbol) {
    const auto opts = optionsFor(family);
    for (int i = 0; i < opts.size(); ++i) {
        if (opts[i].symbol == symbol) {
            return i;
        }
    }
    return 0;
}

int UnitSystem::bestAutoUnitIndex(UnitFamily family, double baseValue) {
    const auto opts = optionsFor(family);
    if (opts.size() <= 1) {
        return 0;
    }
    if (family == UnitFamily::Temperature) {
        // Default display in °C if reasonable, else K
        return findUnitIndex(family, "°C");
    }
    if (family == UnitFamily::Angle || family == UnitFamily::SpeedRPM) {
        return 0;
    }

    const double absVal = std::abs(baseValue);
    if (absVal == 0.0 || !std::isfinite(absVal)) {
        // Prefer base unit (factor == 1.0)
        for (int i = 0; i < opts.size(); ++i) {
            if (std::abs(opts[i].factor - 1.0) < 1e-12) {
                return i;
            }
        }
        return 0;
    }

    // For pressure, stick to SI Pascals (Pa, kPa, MPa, GPa) in auto mode
    int limit = opts.size();
    if (family == UnitFamily::Pressure) {
        limit = 4; // Pa, kPa, MPa, GPa
    } else if (family == UnitFamily::Time) {
        limit = 5; // ps..s
    }

    int bestIdx = 0;
    double bestScore = 1e30;
    for (int i = 0; i < limit; ++i) {
        if (opts[i].offset != 0.0) continue;
        double scaled = absVal / opts[i].factor;
        double score = 0.0;
        if (scaled >= 1.0 && scaled < 1000.0) {
            score = std::abs(std::log10(scaled) - 1.0); // ideal range [1, 1000)
        } else if (scaled >= 0.1 && scaled < 1.0) {
            score = 10.0 + (1.0 - scaled);
        } else {
            score = 100.0 + std::abs(std::log10(scaled));
        }
        if (score < bestScore) {
            bestScore = score;
            bestIdx = i;
        }
    }
    return bestIdx;
}

QString UnitSystem::formatNumber(double value, int significantDigits) {
    if (!std::isfinite(value)) {
        return QStringLiteral("Undefined");
    }
    if (std::abs(value) < 1e-18) {
        return QStringLiteral("0");
    }
    const double absVal = std::abs(value);
    if (absVal >= 1e9 || absVal < 1e-4) {
        return QString::number(value, 'g', significantDigits);
    }
    // Use fixed or general formatting without ugly trailing zeros
    QString s = QString::number(value, 'g', significantDigits);
    return s;
}

bool UnitSystem::parseNumber(const QString& text, double& outValue) {
    QString trimmed = text.trimmed();
    if (trimmed.isEmpty()) {
        return false;
    }
    trimmed.replace(',', '.');
    trimmed.remove(' ');
    bool ok = false;
    double v = trimmed.toDouble(&ok);
    if (!ok || !std::isfinite(v)) {
        return false;
    }
    outValue = v;
    return true;
}
