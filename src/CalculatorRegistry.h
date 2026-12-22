#pragma once

#include "CalculatorTypes.h"

#include <QVector>

class CalculatorRegistry {
public:
    static CalculatorRegistry& instance();

    void registerCalculator(const CalculatorSpec& spec);
    void registerAllDefaults();

    const QVector<CalculatorSpec>& all() const { return m_calculators; }
    QVector<CalculatorSpec> byCategory(EngineeringCategory cat) const;
    const CalculatorSpec* findById(const QString& id) const;
    QVector<CalculatorSpec> search(const QString& query) const;

private:
    CalculatorRegistry() = default;
    static QString normalizeTurkish(const QString& input);

    QVector<CalculatorSpec> m_calculators;
    bool m_initialized = false;
};
