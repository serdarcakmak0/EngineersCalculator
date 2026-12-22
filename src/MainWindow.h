#pragma once

#include "CalculatorTypes.h"

#include <QMainWindow>
#include <QVector>

class QComboBox;
class QFrame;
class QLabel;
class QLineEdit;
class QListWidget;
class QListWidgetItem;
class QPushButton;
class QStackedWidget;
class QVBoxLayout;

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    explicit MainWindow(QWidget* parent = nullptr);

protected:
    bool eventFilter(QObject* watched, QEvent* event) override;
    void resizeEvent(QResizeEvent* event) override;

private slots:
    void showHome();
    void showCategory(EngineeringCategory cat);
    void openCalculator(const QString& calcId);
    void goBack();
    void onLanguageChanged(int index);
    void onSearchTextChanged(const QString& text);
    void onSearchItemActivated(QListWidgetItem* item);
    void setStatus(const QString& text);

private:
    enum class ViewType { Home, Category, Calculator };

    void buildTopBar(QVBoxLayout* rootLayout);
    void rebuildHomeView();
    void buildWorkspaceView();
    void rebuildSidebar();
    void rebuildCategoryCards();
    void updateBreadcrumb();
    void updateChromeTexts();
    void positionSearchPopup();
    void hideSearchPopup();

    Lang m_lang = Lang::EN;

    QPushButton* m_backBtn = nullptr;
    QPushButton* m_homeBtn = nullptr;
    QLineEdit* m_searchEdit = nullptr;
    QPushButton* m_searchClearBtn = nullptr;
    QComboBox* m_langCombo = nullptr;
    QListWidget* m_searchPopup = nullptr;
    QLabel* m_breadcrumbLabel = nullptr;

    QStackedWidget* m_mainStack = nullptr;
    QWidget* m_homePage = nullptr;
    QVBoxLayout* m_homeOuterLayout = nullptr;
    QWidget* m_workspacePage = nullptr;

    QLabel* m_sidebarCatHeader = nullptr;
    QVBoxLayout* m_sidebarCatLayout = nullptr;
    QVBoxLayout* m_sidebarToolsLayout = nullptr;
    QLabel* m_sidebarToolsHeader = nullptr;
    QStackedWidget* m_workspaceStack = nullptr;
    QWidget* m_categoryGridPage = nullptr;
    QVBoxLayout* m_categoryGridLayout = nullptr;
    QWidget* m_activeCalcContainer = nullptr;

    QLabel* m_statusLeft = nullptr;
    QLabel* m_statusUnit = nullptr;
    QLabel* m_statusCount = nullptr;

    ViewType m_currentView = ViewType::Home;
    EngineeringCategory m_currentCategory = EngineeringCategory::Electrical;
    QString m_currentCalcId;
};
