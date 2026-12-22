#include "CalculatorRegistry.h"

#include "calculators/ChemicalCalculators.h"
#include "calculators/ElectricalCalculators.h"
#include "calculators/MechanicalCalculators.h"

#include <algorithm>

CalculatorRegistry& CalculatorRegistry::instance() {
    static CalculatorRegistry reg;
    return reg;
}

void CalculatorRegistry::registerCalculator(const CalculatorSpec& spec) {
    m_calculators.push_back(spec);
}

void CalculatorRegistry::registerAllDefaults() {
    if (m_initialized) return;
    m_initialized = true;

    registerElectricalCalculators(*this);
    registerMechanicalCalculators(*this);
    registerChemicalCalculators(*this);
}

QVector<CalculatorSpec> CalculatorRegistry::byCategory(EngineeringCategory cat) const {
    QVector<CalculatorSpec> out;
    for (const auto& c : m_calculators) {
        if (c.category == cat) {
            out.push_back(c);
        }
    }
    return out;
}

const CalculatorSpec* CalculatorRegistry::findById(const QString& id) const {
    for (const auto& c : m_calculators) {
        if (c.id == id) {
            return &c;
        }
    }
    return nullptr;
}

QString CalculatorRegistry::normalizeTurkish(const QString& input) {
    QString s = input.toLower();
    s.replace(QChar(0x0131), 'i');
    s.replace(QChar(0x0130), 'i');
    s.replace(QChar(0x00E7), 'c');
    s.replace(QChar(0x011F), 'g');
    s.replace(QChar(0x00F6), 'o');
    s.replace(QChar(0x015F), 's');
    s.replace(QChar(0x00FC), 'u');
    return s.trimmed();
}

QVector<CalculatorSpec> CalculatorRegistry::search(const QString& query) const {
    const QString normQuery = normalizeTurkish(query);
    if (normQuery.isEmpty()) {
        return m_calculators;
    }

    const QStringList tokens = normQuery.split(' ', Qt::SkipEmptyParts);
    struct Scored {
        int score;
        CalculatorSpec spec;
    };
    QVector<Scored> matches;

    for (const auto& c : m_calculators) {
        const QString normNameEn = normalizeTurkish(c.name.en);
        const QString normNameTr = normalizeTurkish(c.name.tr);
        const QString normDesc   = normalizeTurkish(c.shortDesc.en + ' ' + c.shortDesc.tr);
        const QString normCat    = normalizeTurkish(categoryName(c.category, Lang::EN) + ' ' + categoryName(c.category, Lang::TR));
        QString normKeywords;
        for (const auto& kw : c.keywords) {
            normKeywords += ' ' + normalizeTurkish(kw);
        }
        const QString combined = normNameEn + ' ' + normNameTr + ' ' + normDesc + ' ' + normCat + ' ' + normKeywords;

        bool allMatch = true;
        int score = 0;
        for (const auto& tok : tokens) {
            if (!combined.contains(tok)) {
                allMatch = false;
                break;
            }
            if (normNameEn.startsWith(tok) || normNameTr.startsWith(tok)) score += 30;
            else if (normNameEn.contains(tok) || normNameTr.contains(tok)) score += 20;
            if (normKeywords.contains(tok)) score += 15;
            if (normCat.contains(tok)) score += 8;
            if (normDesc.contains(tok)) score += 5;
        }

        if (allMatch) {
            matches.push_back({ score, c });
        }
    }

    std::sort(matches.begin(), matches.end(), [](const Scored& a, const Scored& b) {
        return a.score > b.score;
    });

    QVector<CalculatorSpec> result;
    result.reserve(matches.size());
    for (const auto& m : matches) {
        result.push_back(m.spec);
    }
    return result;
}
