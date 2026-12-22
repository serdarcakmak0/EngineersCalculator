#pragma once

#include "CalculatorTypes.h"

#include <QWidget>
#include <QMap>
#include <QVector>

class QComboBox;
class QLabel;
class QLineEdit;
class QPushButton;

class CalculatorPage : public QWidget {
    Q_OBJECT
public:
    explicit CalculatorPage(const CalculatorSpec& spec, Lang lang, QWidget* parent = nullptr);

    QString calculatorId() const { return m_spec.id; }

signals:
    void statusMessage(const QString& msg);

private slots:
    void onModeChanged();
    void recalculate();
    void resetDefaults();
    void clearInputs();

private:
    struct InputRow {
        InputFieldSpec spec;
        QLabel* label = nullptr;
        QLineEdit* edit = nullptr;
        QComboBox* unitCombo = nullptr;
    };

    struct OutputRow {
        OutputFieldSpec spec;
        QLineEdit* valueEdit = nullptr;
        QComboBox* unitCombo = nullptr;
        QPushButton* copyBtn = nullptr;
    };

    void updateVisibleInputs();
    void refreshOutputDisplay();
    QString formatOutputRow(const OutputRow& row, QString* outUnitSymbol = nullptr) const;

    CalculatorSpec m_spec;
    Lang m_lang = Lang::EN;
    QComboBox* m_modeCombo = nullptr;
    QLabel* m_errorLabel = nullptr;
    QLabel* m_noteLabel = nullptr;
    QVector<InputRow> m_inputRows;
    QVector<OutputRow> m_outputRows;
    CalcResult m_lastResult;
};
