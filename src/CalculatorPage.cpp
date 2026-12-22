#include "CalculatorPage.h"

#include <QApplication>
#include <QClipboard>
#include <QComboBox>
#include <QFrame>
#include <QGridLayout>
#include <QGroupBox>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QScrollArea>
#include <QVBoxLayout>

CalculatorPage::CalculatorPage(const CalculatorSpec& spec, Lang lang, QWidget* parent)
    : QWidget(parent), m_spec(spec), m_lang(lang)
{
    auto* outerLayout = new QVBoxLayout(this);
    outerLayout->setContentsMargins(0, 0, 0, 0);

    auto* scroll = new QScrollArea(this);
    scroll->setWidgetResizable(true);
    scroll->setFrameShape(QFrame::NoFrame);

    auto* content = new QWidget(scroll);
    auto* pageWrapper = new QVBoxLayout(content);
    pageWrapper->setContentsMargins(14, 12, 14, 14);
    pageWrapper->setSpacing(10);

    // Header card
    auto* headerFrame = new QFrame(content);
    headerFrame->setObjectName(QStringLiteral("xpCalcCard"));
    auto* headerLayout = new QVBoxLayout(headerFrame);
    headerLayout->setContentsMargins(14, 9, 14, 9);
    headerLayout->setSpacing(3);

    auto* titleLbl = new QLabel(m_spec.name.get(m_lang), headerFrame);
    titleLbl->setStyleSheet(QStringLiteral("background:transparent; font-size:12.5pt; font-weight:bold; color:#182C58;"));
    auto* descLbl = new QLabel(m_spec.shortDesc.get(m_lang), headerFrame);
    descLbl->setWordWrap(true);
    descLbl->setStyleSheet(QStringLiteral("background:transparent; color:#333D52; font-size:9.5pt;"));
    headerLayout->addWidget(titleLbl);
    headerLayout->addWidget(descLbl);
    pageWrapper->addWidget(headerFrame);

    // 2-Column Side-by-Side Layout (Left: Mode + Inputs + Formulas | Right: Outputs)
    // Eliminates dead horizontal whitespace on wide screens while keeping everything readable.
    auto* columnsLayout = new QHBoxLayout();
    columnsLayout->setSpacing(12);
    columnsLayout->setContentsMargins(0, 0, 0, 0);

    auto* leftCol = new QVBoxLayout();
    leftCol->setSpacing(10);
    auto* rightCol = new QVBoxLayout();
    rightCol->setSpacing(10);

    // ---- LEFT COLUMN: Mode + Inputs + Formulas ----
    if (!m_spec.modes.isEmpty()) {
        auto* modeBox = new QGroupBox(trUi(m_lang, "Calculation Mode", "Hesaplama Modu"), content);
        auto* modeLayout = new QHBoxLayout(modeBox);
        modeLayout->setContentsMargins(10, 6, 10, 6);
        modeLayout->setSpacing(8);

        auto* modeLbl = new QLabel(trUi(m_lang, "Mode:", "Mod:"), modeBox);
        modeLbl->setStyleSheet(QStringLiteral("background:transparent; font-weight:normal;"));
        m_modeCombo = new QComboBox(modeBox);
        for (const auto& m : m_spec.modes) {
            m_modeCombo->addItem(m.label.get(m_lang), m.id);
        }
        connect(m_modeCombo, QOverload<int>::of(&QComboBox::currentIndexChanged),
                this, &CalculatorPage::onModeChanged);

        modeLayout->addWidget(modeLbl);
        modeLayout->addWidget(m_modeCombo, 1);
        leftCol->addWidget(modeBox);
    }

    auto* inputBox = new QGroupBox(
        trUi(m_lang, "Inputs (Selectable SI Prefix)", "Girdiler (Birim Düzeyi Seçilebilir)"), content);
    auto* inputBoxLayout = new QVBoxLayout(inputBox);
    inputBoxLayout->setContentsMargins(10, 8, 10, 10);
    inputBoxLayout->setSpacing(8);

    auto* inputGrid = new QGridLayout();
    inputGrid->setHorizontalSpacing(8);
    inputGrid->setVerticalSpacing(7);

    for (int i = 0; i < m_spec.inputs.size(); ++i) {
        const auto& field = m_spec.inputs[i];
        QString lblText = QStringLiteral("<b>%1</b> &mdash; %2:").arg(field.symbol, field.label.get(m_lang));
        auto* lbl = new QLabel(lblText, inputBox);
        lbl->setStyleSheet(QStringLiteral("background:transparent; font-weight:normal; color:#182133;"));

        auto* edit = new QLineEdit(inputBox);
        edit->setText(field.defaultValue);
        edit->setPlaceholderText(field.placeholder.get(m_lang));
        edit->setMinimumWidth(120);

        auto* unitCombo = new QComboBox(inputBox);
        unitCombo->setMinimumWidth(145);
        const auto opts = UnitSystem::optionsFor(field.unitFamily);
        for (const auto& u : opts) {
            unitCombo->addItem(u.label, u.symbol);
        }
        unitCombo->setCurrentIndex(UnitSystem::findUnitIndex(field.unitFamily, field.defaultUnit));
        if (opts.size() <= 1) {
            unitCombo->setEnabled(false);
        }

        connect(edit, &QLineEdit::textChanged, this, &CalculatorPage::recalculate);
        connect(unitCombo, QOverload<int>::of(&QComboBox::currentIndexChanged),
                this, &CalculatorPage::recalculate);

        inputGrid->addWidget(lbl, i, 0);
        inputGrid->addWidget(edit, i, 1);
        inputGrid->addWidget(unitCombo, i, 2);

        m_inputRows.push_back({ field, lbl, edit, unitCombo });
    }
    inputGrid->setColumnStretch(1, 1);
    inputBoxLayout->addLayout(inputGrid);

    // Compact action button bar directly aligned below inputs (no giant gap)
    auto* btnRow = new QHBoxLayout();
    btnRow->setContentsMargins(0, 4, 0, 0);
    btnRow->setSpacing(8);

    auto* calcBtn = new QPushButton(trUi(m_lang, "Calculate", "Hesapla"), inputBox);
    calcBtn->setObjectName(QStringLiteral("xpGreenBtn"));
    connect(calcBtn, &QPushButton::clicked, this, &CalculatorPage::recalculate);

    auto* resetBtn = new QPushButton(trUi(m_lang, "Sample Values", "Örnek Değerler"), inputBox);
    connect(resetBtn, &QPushButton::clicked, this, &CalculatorPage::resetDefaults);

    auto* clearBtn = new QPushButton(trUi(m_lang, "Clear", "Temizle"), inputBox);
    connect(clearBtn, &QPushButton::clicked, this, &CalculatorPage::clearInputs);

    btnRow->addWidget(calcBtn);
    btnRow->addWidget(resetBtn);
    btnRow->addWidget(clearBtn);
    btnRow->addStretch();
    inputBoxLayout->addLayout(btnRow);

    leftCol->addWidget(inputBox);

    // Error & Note banners
    m_errorLabel = new QLabel(content);
    m_errorLabel->setObjectName(QStringLiteral("xpErrorLabel"));
    m_errorLabel->setWordWrap(true);
    m_errorLabel->setVisible(false);
    leftCol->addWidget(m_errorLabel);

    m_noteLabel = new QLabel(content);
    m_noteLabel->setWordWrap(true);
    m_noteLabel->setStyleSheet(QStringLiteral(
        "background:#D8DFEC; border:1px solid #8A9BC0; border-radius:2px; padding:6px 10px; color:#1C315E;"));
    m_noteLabel->setVisible(false);
    leftCol->addWidget(m_noteLabel);

    // Clean textbook-style math Formulas box
    if (!m_spec.formulaHtml.isEmpty()) {
        auto* formulaBox = new QGroupBox(trUi(m_lang, "Formulas", "Kullanılan Formüller"), content);
        auto* fLayout = new QVBoxLayout(formulaBox);
        fLayout->setContentsMargins(10, 8, 10, 10);
        auto* fLbl = new QLabel(m_spec.formulaHtml.get(m_lang), formulaBox);
        fLbl->setObjectName(QStringLiteral("xpFormulaBox"));
        fLbl->setTextFormat(Qt::RichText);
        fLbl->setTextInteractionFlags(Qt::TextSelectableByMouse);
        fLbl->setWordWrap(true);
        fLayout->addWidget(fLbl);
        leftCol->addWidget(formulaBox);
    }
    leftCol->addStretch();

    // ---- RIGHT COLUMN: Outputs ----
    auto* outputBox = new QGroupBox(trUi(m_lang, "Results", "Sonuçlar"), content);
    auto* outputLayout = new QGridLayout(outputBox);
    outputLayout->setContentsMargins(10, 8, 10, 10);
    outputLayout->setHorizontalSpacing(8);
    outputLayout->setVerticalSpacing(7);

    for (int i = 0; i < m_spec.outputs.size(); ++i) {
        const auto& outField = m_spec.outputs[i];
        auto* lbl = new QLabel(
            QStringLiteral("<b>%1</b> &mdash; %2:").arg(outField.symbol, outField.label.get(m_lang)), outputBox);
        lbl->setStyleSheet(QStringLiteral("background:transparent; font-weight:normal; color:#182133;"));

        auto* valEdit = new QLineEdit(outputBox);
        valEdit->setObjectName(QStringLiteral("xpResultEdit"));
        valEdit->setReadOnly(true);
        valEdit->setMinimumWidth(135);

        auto* unitCombo = new QComboBox(outputBox);
        unitCombo->setMinimumWidth(118);
        const auto opts = UnitSystem::optionsFor(outField.unitFamily);
        if (opts.size() > 1) {
            unitCombo->addItem(trUi(m_lang, "Auto (SI)", "Otomatik (SI)"), QStringLiteral("__auto__"));
            for (const auto& u : opts) {
                unitCombo->addItem(u.symbol, u.symbol);
            }
            if (!outField.preferredUnit.isEmpty()) {
                int idx = unitCombo->findData(outField.preferredUnit);
                if (idx >= 0) unitCombo->setCurrentIndex(idx);
            }
        } else {
            unitCombo->addItem(opts[0].symbol, opts[0].symbol);
            unitCombo->setEnabled(false);
        }

        auto* copyBtn = new QPushButton(trUi(m_lang, "Copy", "Kopyala"), outputBox);
        copyBtn->setFixedWidth(68);

        outputLayout->addWidget(lbl, i, 0);
        outputLayout->addWidget(valEdit, i, 1);
        outputLayout->addWidget(unitCombo, i, 2);
        outputLayout->addWidget(copyBtn, i, 3);

        m_outputRows.push_back({ outField, valEdit, unitCombo, copyBtn });

        connect(unitCombo, QOverload<int>::of(&QComboBox::currentIndexChanged),
                this, &CalculatorPage::refreshOutputDisplay);

        connect(copyBtn, &QPushButton::clicked, this, [this, i]() {
            if (i < 0 || i >= m_outputRows.size()) return;
            const QString txt = m_outputRows[i].valueEdit->text();
            if (!txt.isEmpty()) {
                QApplication::clipboard()->setText(txt);
                emit statusMessage(trUi(m_lang, "Copied to clipboard: %1", "Panoya kopyalandı: %1").arg(txt));
            }
        });
    }
    outputLayout->setColumnStretch(1, 1);
    rightCol->addWidget(outputBox);
    rightCol->addStretch();

    columnsLayout->addLayout(leftCol, 5);
    columnsLayout->addLayout(rightCol, 6);

    pageWrapper->addLayout(columnsLayout, 1);
    scroll->setWidget(content);
    outerLayout->addWidget(scroll);

    updateVisibleInputs();
    recalculate();
}

void CalculatorPage::onModeChanged() {
    updateVisibleInputs();
    recalculate();
}

void CalculatorPage::updateVisibleInputs() {
    if (!m_modeCombo || m_spec.modes.isEmpty()) {
        return;
    }
    const QString modeId = m_modeCombo->currentData().toString();
    QStringList visible;
    for (const auto& m : m_spec.modes) {
        if (m.id == modeId) {
            visible = m.visibleInputs;
            break;
        }
    }
    for (auto& row : m_inputRows) {
        bool show = visible.isEmpty() || visible.contains(row.spec.key);
        row.label->setVisible(show);
        row.edit->setVisible(show);
        row.unitCombo->setVisible(show);
    }
}

void CalculatorPage::resetDefaults() {
    for (auto& row : m_inputRows) {
        row.edit->setText(row.spec.defaultValue);
        row.unitCombo->setCurrentIndex(UnitSystem::findUnitIndex(row.spec.unitFamily, row.spec.defaultUnit));
    }
    recalculate();
    emit statusMessage(trUi(m_lang, "Sample values loaded.", "Örnek değerler yüklendi."));
}

void CalculatorPage::clearInputs() {
    for (auto& row : m_inputRows) {
        row.edit->clear();
    }
    recalculate();
    emit statusMessage(trUi(m_lang, "Inputs cleared.", "Girdiler temizlendi."));
}

void CalculatorPage::recalculate() {
    QMap<QString, double> baseInputs;
    bool missingRequired = false;
    QString invalidField;

    for (const auto& row : m_inputRows) {
        if (!row.edit->isVisible()) continue;
        const QString text = row.edit->text().trimmed();
        if (text.isEmpty()) {
            if (!row.spec.optional) missingRequired = true;
            continue;
        }
        double rawVal = 0.0;
        if (!UnitSystem::parseNumber(text, rawVal)) {
            invalidField = row.spec.label.get(m_lang);
            break;
        }
        const auto opts = UnitSystem::optionsFor(row.spec.unitFamily);
        int uIdx = row.unitCombo->currentIndex();
        if (uIdx < 0 || uIdx >= opts.size()) uIdx = 0;
        baseInputs[row.spec.key] = opts[uIdx].toBase(rawVal);
    }

    if (!invalidField.isEmpty()) {
        m_lastResult = CalcResult{};
        m_lastResult.ok = false;
        m_errorLabel->setText(trUi(m_lang, "Invalid number format: %1", "Geçersiz sayı formatı: %1").arg(invalidField));
        m_errorLabel->setVisible(true);
        m_noteLabel->setVisible(false);
        for (auto& out : m_outputRows) out.valueEdit->setText(QStringLiteral("-"));
        return;
    }

    if (missingRequired) {
        m_lastResult = CalcResult{};
        m_lastResult.ok = false;
        m_errorLabel->setVisible(false);
        m_noteLabel->setText(trUi(m_lang, "Fill in all required fields to calculate.", "Hesaplama için gerekli alanları doldurun."));
        m_noteLabel->setVisible(true);
        for (auto& out : m_outputRows) out.valueEdit->setText(QStringLiteral("-"));
        return;
    }

    const QString modeId = m_modeCombo ? m_modeCombo->currentData().toString() : QString();
    m_lastResult = m_spec.compute(modeId, baseInputs, m_lang);

    if (!m_lastResult.ok) {
        m_errorLabel->setText(m_lastResult.errorMessage);
        m_errorLabel->setVisible(true);
        m_noteLabel->setVisible(false);
        for (auto& out : m_outputRows) out.valueEdit->setText(QStringLiteral("-"));
        return;
    }

    m_errorLabel->setVisible(false);
    if (!m_lastResult.note.isEmpty()) {
        m_noteLabel->setText(m_lastResult.note);
        m_noteLabel->setVisible(true);
    } else {
        m_noteLabel->setVisible(false);
    }

    refreshOutputDisplay();
    emit statusMessage(trUi(m_lang, "Calculated: %1", "Hesaplandı: %1").arg(m_spec.name.get(m_lang)));
}

QString CalculatorPage::formatOutputRow(const OutputRow& row, QString* outUnitSymbol) const {
    if (!m_lastResult.ok) return QStringLiteral("-");
    if (m_lastResult.textValues.contains(row.spec.key)) {
        return m_lastResult.textValues.value(row.spec.key);
    }
    if (!m_lastResult.baseValues.contains(row.spec.key)) {
        return QStringLiteral("-");
    }

    const double baseVal = m_lastResult.baseValues.value(row.spec.key);
    const auto opts = UnitSystem::optionsFor(row.spec.unitFamily);
    const QString selectedData = row.unitCombo->currentData().toString();

    int unitIdx = 0;
    if (selectedData == QStringLiteral("__auto__")) {
        unitIdx = UnitSystem::bestAutoUnitIndex(row.spec.unitFamily, baseVal);
    } else {
        unitIdx = UnitSystem::findUnitIndex(row.spec.unitFamily, selectedData);
    }

    const UnitOption& u = opts[unitIdx];
    const double displayVal = u.fromBase(baseVal);
    if (outUnitSymbol) *outUnitSymbol = u.symbol;

    const QString numStr = UnitSystem::formatNumber(displayVal, 6);
    if (u.symbol == QStringLiteral("-")) return numStr;
    return QStringLiteral("%1 %2").arg(numStr, u.symbol);
}

void CalculatorPage::refreshOutputDisplay() {
    for (auto& row : m_outputRows) {
        row.valueEdit->setText(formatOutputRow(row));
    }
}
