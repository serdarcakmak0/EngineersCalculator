#include "MainWindow.h"

#include "CalculatorPage.h"
#include "CalculatorRegistry.h"
#include "XpIcons.h"

#include <QComboBox>
#include <QEvent>
#include <QFrame>
#include <QGridLayout>
#include <QGroupBox>
#include <QHBoxLayout>
#include <QKeyEvent>
#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QPushButton>
#include <QScrollArea>
#include <QSettings>
#include <QStackedWidget>
#include <QStatusBar>
#include <QVBoxLayout>

namespace {
class ClickableFrame : public QFrame {
public:
    explicit ClickableFrame(std::function<void()> onClick, QWidget* parent = nullptr)
        : QFrame(parent), m_onClick(std::move(onClick))
    {
        setCursor(Qt::PointingHandCursor);
    }
protected:
    void mouseReleaseEvent(QMouseEvent* event) override {
        if (event->button() == Qt::LeftButton && rect().contains(event->pos()) && m_onClick) {
            m_onClick();
        }
        QFrame::mouseReleaseEvent(event);
    }
private:
    std::function<void()> m_onClick;
};
} // namespace

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent)
{
    CalculatorRegistry::instance().registerAllDefaults();

    // Default to English (EN), persist user's choice in QSettings
    QSettings settings;
    const QString savedLang = settings.value(QStringLiteral("ui/language"), QStringLiteral("en")).toString();
    m_lang = (savedLang == QStringLiteral("tr")) ? Lang::TR : Lang::EN;

    setWindowIcon(XpIcons::appIcon());
    resize(1120, 720);
    setMinimumSize(860, 560);

    auto* central = new QWidget(this);
    auto* rootLayout = new QVBoxLayout(central);
    rootLayout->setContentsMargins(0, 0, 0, 0);
    rootLayout->setSpacing(0);

    buildTopBar(rootLayout);

    m_mainStack = new QStackedWidget(central);
    m_homePage = new QWidget(this);
    m_homeOuterLayout = new QVBoxLayout(m_homePage);
    m_homeOuterLayout->setContentsMargins(0, 0, 0, 0);

    buildWorkspaceView();
    m_mainStack->addWidget(m_homePage);
    m_mainStack->addWidget(m_workspacePage);
    rootLayout->addWidget(m_mainStack, 1);

    setCentralWidget(central);

    // Classic XP Status Bar
    m_statusLeft = new QLabel(this);
    m_statusLeft->setObjectName(QStringLiteral("xpStatusPane"));
    m_statusUnit = new QLabel(this);
    m_statusUnit->setObjectName(QStringLiteral("xpStatusPane"));
    m_statusCount = new QLabel(this);
    m_statusCount->setObjectName(QStringLiteral("xpStatusPane"));

    statusBar()->addWidget(m_statusLeft, 1);
    statusBar()->addPermanentWidget(m_statusUnit);
    statusBar()->addPermanentWidget(m_statusCount);

    // Floating Search Popup
    m_searchPopup = new QListWidget(this);
    m_searchPopup->setObjectName(QStringLiteral("xpSearchPopup"));
    m_searchPopup->setVisible(false);
    m_searchPopup->setFocusPolicy(Qt::NoFocus);
    connect(m_searchPopup, &QListWidget::itemClicked, this, &MainWindow::onSearchItemActivated);

    m_searchEdit->installEventFilter(this);
    installEventFilter(this);

    updateChromeTexts();
    rebuildHomeView();
    showHome();
}

void MainWindow::buildTopBar(QVBoxLayout* rootLayout) {
    auto* topBar = new QFrame(this);
    topBar->setObjectName(QStringLiteral("xpTopBar"));
    auto* topLayout = new QHBoxLayout(topBar);
    topLayout->setContentsMargins(10, 7, 10, 7);
    topLayout->setSpacing(8);

    m_backBtn = new QPushButton(XpIcons::backIcon(18), QString(), topBar);
    connect(m_backBtn, &QPushButton::clicked, this, &MainWindow::goBack);

    m_homeBtn = new QPushButton(XpIcons::homeIcon(18), QString(), topBar);
    connect(m_homeBtn, &QPushButton::clicked, this, &MainWindow::showHome);

    auto* sep1 = new QFrame(topBar);
    sep1->setFrameShape(QFrame::VLine);
    sep1->setStyleSheet(QStringLiteral("color:#8E94A6;"));

    auto* searchIconLbl = new QLabel(topBar);
    searchIconLbl->setPixmap(XpIcons::searchIcon(18).pixmap(18, 18));
    searchIconLbl->setStyleSheet(QStringLiteral("background:transparent;"));

    m_searchEdit = new QLineEdit(topBar);
    m_searchEdit->setObjectName(QStringLiteral("xpSearchEdit"));
    connect(m_searchEdit, &QLineEdit::textChanged, this, &MainWindow::onSearchTextChanged);

    m_searchClearBtn = new QPushButton(QStringLiteral("✕"), topBar);
    m_searchClearBtn->setFixedWidth(26);
    m_searchClearBtn->setVisible(false);
    connect(m_searchClearBtn, &QPushButton::clicked, this, [this]() {
        m_searchEdit->clear();
        hideSearchPopup();
    });

    auto* sep2 = new QFrame(topBar);
    sep2->setFrameShape(QFrame::VLine);
    sep2->setStyleSheet(QStringLiteral("color:#8E94A6;"));

    m_langCombo = new QComboBox(topBar);
    m_langCombo->addItem(QStringLiteral("EN — English"), QStringLiteral("en"));
    m_langCombo->addItem(QStringLiteral("TR — Türkçe"),  QStringLiteral("tr"));
    m_langCombo->setCurrentIndex(m_lang == Lang::TR ? 1 : 0);
    m_langCombo->setMinimumWidth(118);
    connect(m_langCombo, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &MainWindow::onLanguageChanged);

    topLayout->addWidget(m_backBtn);
    topLayout->addWidget(m_homeBtn);
    topLayout->addWidget(sep1);
    topLayout->addWidget(searchIconLbl);
    topLayout->addWidget(m_searchEdit, 1);
    topLayout->addWidget(m_searchClearBtn);
    topLayout->addWidget(sep2);
    topLayout->addWidget(m_langCombo);

    rootLayout->addWidget(topBar);

    auto* bcBar = new QFrame(this);
    bcBar->setObjectName(QStringLiteral("xpBreadcrumbBar"));
    auto* bcLayout = new QHBoxLayout(bcBar);
    bcLayout->setContentsMargins(12, 4, 12, 4);
    m_breadcrumbLabel = new QLabel(bcBar);
    m_breadcrumbLabel->setObjectName(QStringLiteral("xpBreadcrumbLabel"));
    bcLayout->addWidget(m_breadcrumbLabel);
    bcLayout->addStretch();
    rootLayout->addWidget(bcBar);
}

void MainWindow::updateChromeTexts() {
    setWindowTitle(trUi(m_lang,
        "Engineering Calculator — XP Edition",
        "Mühendis Hesap Makinesi — XP Edition"));

    m_backBtn->setText(trUi(m_lang, " Back", " Geri"));
    m_backBtn->setToolTip(trUi(m_lang, "Return to previous view", "Önceki ekrana dön"));

    m_homeBtn->setText(trUi(m_lang, " Home", " Ana Menü"));
    m_homeBtn->setToolTip(trUi(m_lang, "Return to engineering disciplines", "Mühendislik alanlarına dön"));

    m_searchEdit->setPlaceholderText(trUi(m_lang,
        "Quick Search: type without browsing (e.g. LCR, resonance, ohm, filter, voltage, torque, gas...)",
        "Hızlı Ara: kategorilerde gezmeden yazın (örn. LCR, rezonans, ohm, filtre, gerilim, tork, gaz...)"));
    m_searchClearBtn->setToolTip(trUi(m_lang, "Clear search", "Aramayı temizle"));

    m_statusUnit->setText(trUi(m_lang,
        "SI Unit Engine (f · p · n · µ · m · k · M · G)",
        "SI Birim Motoru (f · p · n · µ · m · k · M · G)"));
    m_statusCount->setText(trUi(m_lang,
        "%1 Modules Loaded",
        "%1 Hesaplama Modülü Yüklü").arg(CalculatorRegistry::instance().all().size()));

    if (m_sidebarCatHeader) {
        m_sidebarCatHeader->setText(trUi(m_lang, "Engineering Disciplines", "Mühendislik Alanları"));
    }
    updateBreadcrumb();
}

void MainWindow::onLanguageChanged(int index) {
    const QString code = m_langCombo->itemData(index).toString();
    m_lang = (code == QStringLiteral("tr")) ? Lang::TR : Lang::EN;

    QSettings settings;
    settings.setValue(QStringLiteral("ui/language"), code);

    updateChromeTexts();
    rebuildHomeView();

    if (m_currentView == ViewType::Home) {
        showHome();
    } else if (m_currentView == ViewType::Category) {
        showCategory(m_currentCategory);
    } else if (m_currentView == ViewType::Calculator && !m_currentCalcId.isEmpty()) {
        openCalculator(m_currentCalcId);
    }
}

void MainWindow::rebuildHomeView() {
    while (QLayoutItem* item = m_homeOuterLayout->takeAt(0)) {
        if (item->widget()) item->widget()->deleteLater();
        delete item;
    }

    auto* scroll = new QScrollArea(m_homePage);
    scroll->setWidgetResizable(true);
    scroll->setFrameShape(QFrame::NoFrame);

    auto* content = new QWidget(scroll);
    auto* layout = new QVBoxLayout(content);
    layout->setContentsMargins(20, 16, 20, 20);
    layout->setSpacing(16);

    auto* hero = new QFrame(content);
    hero->setObjectName(QStringLiteral("xpHeroBanner"));
    auto* heroLayout = new QHBoxLayout(hero);
    heroLayout->setContentsMargins(16, 12, 16, 12);
    heroLayout->setSpacing(14);

    auto* heroIcon = new QLabel(hero);
    heroIcon->setPixmap(XpIcons::appIcon().pixmap(48, 48));
    heroIcon->setStyleSheet(QStringLiteral("background:transparent;"));

    auto* heroTextLayout = new QVBoxLayout();
    heroTextLayout->setSpacing(3);
    auto* heroTitle = new QLabel(trUi(m_lang, "Engineering Calculator", "Mühendis Hesap Makinesi"), hero);
    heroTitle->setObjectName(QStringLiteral("xpHeroTitle"));
    auto* heroSub = new QLabel(trUi(m_lang,
        "Modular engineering toolkit for Electrical, Mechanical & Chemical disciplines • Full SI prefix support",
        "Elektrik, Makine ve Kimya mühendisliği için modüler hesaplama aracı • Tüm birimlerde SI önek desteği"), hero);
    heroSub->setObjectName(QStringLiteral("xpHeroSubtitle"));
    heroSub->setWordWrap(true);
    heroTextLayout->addWidget(heroTitle);
    heroTextLayout->addWidget(heroSub);

    heroLayout->addWidget(heroIcon);
    heroLayout->addLayout(heroTextLayout, 1);
    layout->addWidget(hero);

    auto* secTitle = new QLabel(trUi(m_lang, "Select an Engineering Discipline:", "Mühendislik Alanı Seçin:"), content);
    secTitle->setStyleSheet(QStringLiteral("font-size:10.5pt; font-weight:bold; color:#1B3263;"));
    layout->addWidget(secTitle);

    auto* cardsLayout = new QHBoxLayout();
    cardsLayout->setSpacing(14);

    const QVector<EngineeringCategory> cats = {
        EngineeringCategory::Electrical,
        EngineeringCategory::Mechanical,
        EngineeringCategory::Chemical
    };

    for (EngineeringCategory cat : cats) {
        auto* card = new ClickableFrame([this, cat]() { showCategory(cat); }, content);
        card->setObjectName(QStringLiteral("xpCategoryCard"));
        card->setMinimumHeight(185);

        auto* cardV = new QVBoxLayout(card);
        cardV->setContentsMargins(0, 0, 0, 10);
        cardV->setSpacing(8);

        auto* cardHeader = new QFrame(card);
        cardHeader->setObjectName(QStringLiteral("xpCardHeader"));
        auto* chLayout = new QHBoxLayout(cardHeader);
        chLayout->setContentsMargins(10, 6, 10, 6);

        auto* chTitle = new QLabel(categoryName(cat, m_lang), cardHeader);
        chTitle->setStyleSheet(QStringLiteral("background:transparent; font-weight:bold; font-size:10.5pt; color:#182C58;"));
        const int count = CalculatorRegistry::instance().byCategory(cat).size();
        auto* chBadge = new QLabel(trUi(m_lang, "%1 Tools", "%1 Araç").arg(count), cardHeader);
        chBadge->setStyleSheet(QStringLiteral(
            "background:#C8CDD9; border:1px solid #8E95AA; border-radius:2px; padding:1px 6px; font-size:8pt; color:#233152;"));

        chLayout->addWidget(chTitle);
        chLayout->addStretch();
        chLayout->addWidget(chBadge);
        cardV->addWidget(cardHeader);

        auto* bodyLayout = new QVBoxLayout();
        bodyLayout->setContentsMargins(12, 4, 12, 0);
        bodyLayout->setSpacing(8);

        auto* iconRow = new QHBoxLayout();
        auto* iconLbl = new QLabel(card);
        iconLbl->setStyleSheet(QStringLiteral("background:transparent;"));
        QIcon catIcon = (cat == EngineeringCategory::Electrical) ? XpIcons::electricalIcon(44)
                      : (cat == EngineeringCategory::Mechanical) ? XpIcons::mechanicalIcon(44)
                                                                 : XpIcons::chemicalIcon(44);
        iconLbl->setPixmap(catIcon.pixmap(44, 44));

        auto* descLbl = new QLabel(categorySubtitle(cat, m_lang), card);
        descLbl->setWordWrap(true);
        descLbl->setStyleSheet(QStringLiteral("background:transparent; color:#2B3347;"));

        iconRow->addWidget(iconLbl, 0, Qt::AlignTop);
        iconRow->addWidget(descLbl, 1);
        bodyLayout->addLayout(iconRow);
        bodyLayout->addStretch();

        auto* openBtn = new QPushButton(
            trUi(m_lang, "Open %1 Tools →", "%1 Araçlarını Aç →").arg(categoryName(cat, m_lang)), card);
        connect(openBtn, &QPushButton::clicked, this, [this, cat]() { showCategory(cat); });
        bodyLayout->addWidget(openBtn, 0, Qt::AlignRight);

        cardV->addLayout(bodyLayout, 1);
        cardsLayout->addWidget(card, 1);
    }
    layout->addLayout(cardsLayout);

    auto* quickBox = new QGroupBox(
        trUi(m_lang, "Quick Access — Popular Calculators", "Hızlı Erişim — Sık Kullanılan Hesaplayıcılar"), content);
    auto* quickGrid = new QGridLayout(quickBox);
    quickGrid->setSpacing(8);

    const QStringList featuredIds = {
        "elec_lcr_resonance",
        "elec_ohm_power",
        "elec_voltage_divider",
        "elec_rc_rl_filter",
        "elec_reactance_impedance",
        "elec_led_resistor"
    };

    int col = 0, row = 0;
    for (const QString& id : featuredIds) {
        const auto* spec = CalculatorRegistry::instance().findById(id);
        if (!spec) continue;
        auto* btn = new QPushButton(
            XpIcons::calculatorIcon(18),
            QStringLiteral("  %1").arg(escapeMnemonic(spec->name.get(m_lang))),
            quickBox);
        btn->setStyleSheet(QStringLiteral("text-align:left; padding:7px 10px; font-weight:bold;"));
        connect(btn, &QPushButton::clicked, this, [this, id]() { openCalculator(id); });
        quickGrid->addWidget(btn, row, col);
        col++;
        if (col >= 3) { col = 0; row++; }
    }
    layout->addWidget(quickBox);
    layout->addStretch();

    scroll->setWidget(content);
    m_homeOuterLayout->addWidget(scroll);
}

void MainWindow::buildWorkspaceView() {
    m_workspacePage = new QWidget(this);
    auto* wsLayout = new QHBoxLayout(m_workspacePage);
    wsLayout->setContentsMargins(0, 0, 0, 0);
    wsLayout->setSpacing(0);

    auto* sidebar = new QFrame(m_workspacePage);
    sidebar->setObjectName(QStringLiteral("xpSidebar"));
    sidebar->setFixedWidth(250);
    auto* sbLayout = new QVBoxLayout(sidebar);
    sbLayout->setContentsMargins(10, 10, 10, 10);
    sbLayout->setSpacing(10);

    auto* catBox = new QFrame(sidebar);
    catBox->setObjectName(QStringLiteral("xpTaskBox"));
    auto* catBoxOuter = new QVBoxLayout(catBox);
    catBoxOuter->setContentsMargins(0, 0, 0, 6);
    catBoxOuter->setSpacing(4);
    m_sidebarCatHeader = new QLabel(catBox);
    m_sidebarCatHeader->setObjectName(QStringLiteral("xpTaskBoxHeader"));
    catBoxOuter->addWidget(m_sidebarCatHeader);

    m_sidebarCatLayout = new QVBoxLayout();
    m_sidebarCatLayout->setContentsMargins(6, 2, 6, 2);
    m_sidebarCatLayout->setSpacing(2);
    catBoxOuter->addLayout(m_sidebarCatLayout);
    sbLayout->addWidget(catBox);

    auto* toolsBox = new QFrame(sidebar);
    toolsBox->setObjectName(QStringLiteral("xpTaskBox"));
    auto* toolsBoxOuter = new QVBoxLayout(toolsBox);
    toolsBoxOuter->setContentsMargins(0, 0, 0, 6);
    toolsBoxOuter->setSpacing(4);

    m_sidebarToolsHeader = new QLabel(toolsBox);
    m_sidebarToolsHeader->setObjectName(QStringLiteral("xpTaskBoxHeader"));
    toolsBoxOuter->addWidget(m_sidebarToolsHeader);

    auto* toolsScroll = new QScrollArea(toolsBox);
    toolsScroll->setWidgetResizable(true);
    toolsScroll->setFrameShape(QFrame::NoFrame);
    auto* toolsContent = new QWidget(toolsScroll);
    toolsContent->setStyleSheet(QStringLiteral("background:transparent;"));
    m_sidebarToolsLayout = new QVBoxLayout(toolsContent);
    m_sidebarToolsLayout->setContentsMargins(6, 2, 6, 2);
    m_sidebarToolsLayout->setSpacing(3);
    toolsScroll->setWidget(toolsContent);
    toolsBoxOuter->addWidget(toolsScroll, 1);

    sbLayout->addWidget(toolsBox, 1);
    wsLayout->addWidget(sidebar);

    m_workspaceStack = new QStackedWidget(m_workspacePage);

    m_categoryGridPage = new QWidget(m_workspaceStack);
    auto* cgOuter = new QVBoxLayout(m_categoryGridPage);
    cgOuter->setContentsMargins(0, 0, 0, 0);
    auto* cgScroll = new QScrollArea(m_categoryGridPage);
    cgScroll->setWidgetResizable(true);
    cgScroll->setFrameShape(QFrame::NoFrame);
    auto* cgContent = new QWidget(cgScroll);
    m_categoryGridLayout = new QVBoxLayout(cgContent);
    m_categoryGridLayout->setContentsMargins(16, 14, 16, 16);
    m_categoryGridLayout->setSpacing(10);
    cgScroll->setWidget(cgContent);
    cgOuter->addWidget(cgScroll);

    m_activeCalcContainer = new QWidget(m_workspaceStack);
    auto* acLayout = new QVBoxLayout(m_activeCalcContainer);
    acLayout->setContentsMargins(0, 0, 0, 0);

    m_workspaceStack->addWidget(m_categoryGridPage);
    m_workspaceStack->addWidget(m_activeCalcContainer);

    wsLayout->addWidget(m_workspaceStack, 1);
}

void MainWindow::rebuildSidebar() {
    auto clearLayout = [](QLayout* l) {
        while (QLayoutItem* item = l->takeAt(0)) {
            if (item->widget()) item->widget()->deleteLater();
            delete item;
        }
    };

    clearLayout(m_sidebarCatLayout);
    const QVector<EngineeringCategory> cats = {
        EngineeringCategory::Electrical,
        EngineeringCategory::Mechanical,
        EngineeringCategory::Chemical
    };
    for (EngineeringCategory cat : cats) {
        QIcon ic = (cat == EngineeringCategory::Electrical) ? XpIcons::electricalIcon(16)
                 : (cat == EngineeringCategory::Mechanical) ? XpIcons::mechanicalIcon(16)
                                                            : XpIcons::chemicalIcon(16);
        auto* btn = new QPushButton(ic, QStringLiteral("  %1").arg(escapeMnemonic(categoryName(cat, m_lang))), this);
        btn->setObjectName(cat == m_currentCategory
            ? QStringLiteral("xpTaskLinkActive")
            : QStringLiteral("xpTaskLink"));
        connect(btn, &QPushButton::clicked, this, [this, cat]() { showCategory(cat); });
        m_sidebarCatLayout->addWidget(btn);
    }

    clearLayout(m_sidebarToolsLayout);
    m_sidebarToolsHeader->setText(trUi(m_lang, "%1 Tools", "%1 Araçları").arg(categoryName(m_currentCategory, m_lang)));

    const auto tools = CalculatorRegistry::instance().byCategory(m_currentCategory);
    for (const auto& spec : tools) {
        const bool isActive = (m_currentView == ViewType::Calculator && spec.id == m_currentCalcId);
        auto* btn = new QPushButton(escapeMnemonic(spec.name.get(m_lang)), this);
        btn->setObjectName(isActive ? QStringLiteral("xpTaskLinkActive") : QStringLiteral("xpTaskLink"));
        btn->setToolTip(spec.shortDesc.get(m_lang));
        connect(btn, &QPushButton::clicked, this, [this, id = spec.id]() { openCalculator(id); });
        m_sidebarToolsLayout->addWidget(btn);
    }
    m_sidebarToolsLayout->addStretch();
}

void MainWindow::rebuildCategoryCards() {
    while (QLayoutItem* item = m_categoryGridLayout->takeAt(0)) {
        if (item->widget()) item->widget()->deleteLater();
        delete item;
    }

    auto* header = new QFrame(m_categoryGridPage);
    header->setObjectName(QStringLiteral("xpHeroBanner"));
    auto* hLayout = new QHBoxLayout(header);
    hLayout->setContentsMargins(14, 10, 14, 10);
    hLayout->setSpacing(12);

    QIcon catIcon = (m_currentCategory == EngineeringCategory::Electrical) ? XpIcons::electricalIcon(36)
                  : (m_currentCategory == EngineeringCategory::Mechanical) ? XpIcons::mechanicalIcon(36)
                                                                           : XpIcons::chemicalIcon(36);
    auto* iconLbl = new QLabel(header);
    iconLbl->setPixmap(catIcon.pixmap(36, 36));
    iconLbl->setStyleSheet(QStringLiteral("background:transparent;"));

    auto* txtV = new QVBoxLayout();
    auto* tLbl = new QLabel(
        trUi(m_lang, "%1 Engineering", "%1 Mühendisliği").arg(categoryName(m_currentCategory, m_lang)), header);
    tLbl->setStyleSheet(QStringLiteral("background:transparent; color:#F2F4F8; font-size:12.5pt; font-weight:bold;"));
    auto* sLbl = new QLabel(categorySubtitle(m_currentCategory, m_lang), header);
    sLbl->setObjectName(QStringLiteral("xpHeroSubtitle"));
    txtV->addWidget(tLbl);
    txtV->addWidget(sLbl);

    hLayout->addWidget(iconLbl);
    hLayout->addLayout(txtV, 1);
    m_categoryGridLayout->addWidget(header);

    auto* gridHost = new QWidget(m_categoryGridPage);
    gridHost->setStyleSheet(QStringLiteral("background:transparent;"));
    auto* grid = new QGridLayout(gridHost);
    grid->setContentsMargins(0, 4, 0, 0);
    grid->setSpacing(10);

    const auto tools = CalculatorRegistry::instance().byCategory(m_currentCategory);
    int r = 0, c = 0;
    for (const auto& spec : tools) {
        auto* card = new ClickableFrame([this, id = spec.id]() { openCalculator(id); }, gridHost);
        card->setObjectName(QStringLiteral("xpCalcCard"));
        auto* cv = new QVBoxLayout(card);
        cv->setContentsMargins(12, 10, 12, 10);
        cv->setSpacing(6);

        auto* topRow = new QHBoxLayout();
        auto* ic = new QLabel(card);
        ic->setPixmap(XpIcons::calculatorIcon(22).pixmap(22, 22));
        ic->setStyleSheet(QStringLiteral("background:transparent;"));
        auto* nameLbl = new QLabel(spec.name.get(m_lang), card);
        nameLbl->setStyleSheet(QStringLiteral("background:transparent; font-weight:bold; font-size:10pt; color:#182C58;"));
        topRow->addWidget(ic);
        topRow->addWidget(nameLbl, 1);
        cv->addLayout(topRow);

        auto* descLbl = new QLabel(spec.shortDesc.get(m_lang), card);
        descLbl->setWordWrap(true);
        descLbl->setStyleSheet(QStringLiteral("background:transparent; color:#333C50;"));
        cv->addWidget(descLbl);

        auto* openBtn = new QPushButton(trUi(m_lang, "Open", "Aç"), card);
        openBtn->setMaximumWidth(74);
        connect(openBtn, &QPushButton::clicked, this, [this, id = spec.id]() { openCalculator(id); });
        cv->addWidget(openBtn, 0, Qt::AlignRight);

        grid->addWidget(card, r, c);
        c++;
        if (c >= 2) { c = 0; r++; }
    }
    grid->setColumnStretch(0, 1);
    grid->setColumnStretch(1, 1);

    m_categoryGridLayout->addWidget(gridHost);
    m_categoryGridLayout->addStretch();
}

void MainWindow::showHome() {
    hideSearchPopup();
    m_currentView = ViewType::Home;
    m_currentCalcId.clear();
    m_mainStack->setCurrentWidget(m_homePage);
    m_backBtn->setEnabled(false);
    updateBreadcrumb();
    setStatus(trUi(m_lang,
        "Home — Select an engineering discipline or search above.",
        "Ana Menü — Bir mühendislik alanı seçin veya üstten arayın."));
}

void MainWindow::showCategory(EngineeringCategory cat) {
    hideSearchPopup();
    m_currentCategory = cat;
    m_currentView = ViewType::Category;
    m_currentCalcId.clear();

    rebuildSidebar();
    rebuildCategoryCards();

    m_mainStack->setCurrentWidget(m_workspacePage);
    m_workspaceStack->setCurrentWidget(m_categoryGridPage);
    m_backBtn->setEnabled(true);
    updateBreadcrumb();
    setStatus(trUi(m_lang, "%1 category opened.", "%1 kategorisi açıldı.").arg(categoryName(cat, m_lang)));
}

void MainWindow::openCalculator(const QString& calcId) {
    const auto* spec = CalculatorRegistry::instance().findById(calcId);
    if (!spec) return;

    hideSearchPopup();
    m_searchEdit->clear();

    m_currentCategory = spec->category;
    m_currentCalcId = spec->id;
    m_currentView = ViewType::Calculator;

    auto* layout = m_activeCalcContainer->layout();
    while (QLayoutItem* item = layout->takeAt(0)) {
        if (item->widget()) item->widget()->deleteLater();
        delete item;
    }

    auto* page = new CalculatorPage(*spec, m_lang, m_activeCalcContainer);
    connect(page, &CalculatorPage::statusMessage, this, &MainWindow::setStatus);
    layout->addWidget(page);

    rebuildSidebar();
    m_mainStack->setCurrentWidget(m_workspacePage);
    m_workspaceStack->setCurrentWidget(m_activeCalcContainer);
    m_backBtn->setEnabled(true);
    updateBreadcrumb();
}

void MainWindow::goBack() {
    if (m_currentView == ViewType::Calculator) {
        showCategory(m_currentCategory);
    } else if (m_currentView == ViewType::Category) {
        showHome();
    }
}

void MainWindow::updateBreadcrumb() {
    QString path = trUi(m_lang, "Location:   Home", "Konum:   Ana Menü");
    if (m_currentView == ViewType::Category || m_currentView == ViewType::Calculator) {
        path += QStringLiteral("  ▸  %1").arg(categoryName(m_currentCategory, m_lang));
    }
    if (m_currentView == ViewType::Calculator) {
        if (const auto* spec = CalculatorRegistry::instance().findById(m_currentCalcId)) {
            path += QStringLiteral("  ▸  %1").arg(spec->name.get(m_lang));
        }
    }
    m_breadcrumbLabel->setText(path);
}

void MainWindow::onSearchTextChanged(const QString& text) {
    const QString trimmed = text.trimmed();
    m_searchClearBtn->setVisible(!trimmed.isEmpty());

    if (trimmed.isEmpty()) {
        hideSearchPopup();
        return;
    }

    const auto results = CalculatorRegistry::instance().search(trimmed);
    m_searchPopup->clear();

    if (results.isEmpty()) {
        auto* emptyItem = new QListWidgetItem(
            trUi(m_lang, "No results found for \"%1\"", "Sonuç bulunamadı: \"%1\"").arg(trimmed));
        emptyItem->setFlags(Qt::NoItemFlags);
        m_searchPopup->addItem(emptyItem);
    } else {
        for (const auto& spec : results) {
            QString label = QStringLiteral("[%1]  %2  —  %3")
                .arg(categoryName(spec.category, m_lang), spec.name.get(m_lang), spec.shortDesc.get(m_lang));
            auto* item = new QListWidgetItem(XpIcons::calculatorIcon(16), label);
            item->setData(Qt::UserRole, spec.id);
            m_searchPopup->addItem(item);
        }
        m_searchPopup->setCurrentRow(0);
    }

    positionSearchPopup();
    m_searchPopup->setVisible(true);
    m_searchPopup->raise();
}

void MainWindow::onSearchItemActivated(QListWidgetItem* item) {
    if (!item) return;
    const QString id = item->data(Qt::UserRole).toString();
    if (!id.isEmpty()) {
        openCalculator(id);
    }
}

void MainWindow::positionSearchPopup() {
    if (!m_searchEdit || !m_searchPopup) return;
    QPoint topLeft = m_searchEdit->mapTo(this, QPoint(0, m_searchEdit->height() + 2));
    int count = m_searchPopup->count();
    int popupHeight = std::min(280, std::max(44, count * 34 + 8));
    m_searchPopup->setGeometry(topLeft.x(), topLeft.y(), m_searchEdit->width(), popupHeight);
}

void MainWindow::hideSearchPopup() {
    if (m_searchPopup) m_searchPopup->setVisible(false);
}

void MainWindow::setStatus(const QString& text) {
    if (m_statusLeft) m_statusLeft->setText(text);
}

bool MainWindow::eventFilter(QObject* watched, QEvent* event) {
    if (watched == m_searchEdit && event->type() == QEvent::KeyPress) {
        auto* ke = static_cast<QKeyEvent*>(event);
        if (m_searchPopup->isVisible()) {
            if (ke->key() == Qt::Key_Down) {
                m_searchPopup->setCurrentRow(std::min(m_searchPopup->count() - 1, m_searchPopup->currentRow() + 1));
                return true;
            }
            if (ke->key() == Qt::Key_Up) {
                m_searchPopup->setCurrentRow(std::max(0, m_searchPopup->currentRow() - 1));
                return true;
            }
            if (ke->key() == Qt::Key_Return || ke->key() == Qt::Key_Enter) {
                if (auto* item = m_searchPopup->currentItem()) {
                    onSearchItemActivated(item);
                    return true;
                }
            }
            if (ke->key() == Qt::Key_Escape) {
                hideSearchPopup();
                return true;
            }
        }
    } else if (event->type() == QEvent::MouseButtonPress && m_searchPopup->isVisible()) {
        auto* me = static_cast<QMouseEvent*>(event);
        QPoint posInWin = mapFromGlobal(me->globalPosition().toPoint());
        if (!m_searchPopup->geometry().contains(posInWin) &&
            !QRect(m_searchEdit->mapTo(this, QPoint(0, 0)), m_searchEdit->size()).contains(posInWin)) {
            hideSearchPopup();
        }
    }
    return QMainWindow::eventFilter(watched, event);
}

void MainWindow::resizeEvent(QResizeEvent* event) {
    QMainWindow::resizeEvent(event);
    if (m_searchPopup && m_searchPopup->isVisible()) {
        positionSearchPopup();
    }
}
