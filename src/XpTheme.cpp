#include "XpTheme.h"

#include <QFont>
#include <QPalette>
#include <QStyleFactory>

void XpTheme::apply(QApplication& app) {
    // Use Fusion base so custom QSS renders consistently and cleanly on Windows 10/11
    if (QStyleFactory::keys().contains(QStringLiteral("Fusion"))) {
        app.setStyle(QStyleFactory::create(QStringLiteral("Fusion")));
    }

    QFont xpFont(QStringLiteral("Tahoma"), 9);
    xpFont.setStyleStrategy(QFont::PreferAntialias);
    app.setFont(xpFont);

    // Soft Windows XP Luna Silver / Classic Gray palette (never blinding white)
    QPalette pal;
    pal.setColor(QPalette::Window,          QColor(0xD6, 0xD8, 0xE0));
    pal.setColor(QPalette::WindowText,      QColor(0x18, 0x1D, 0x28));
    pal.setColor(QPalette::Base,            QColor(0xEB, 0xED, 0xF2));
    pal.setColor(QPalette::AlternateBase,   QColor(0xDF, 0xE2, 0xEA));
    pal.setColor(QPalette::ToolTipBase,     QColor(0xF5, 0xF3, 0xDC)); // classic XP pale yellow tooltip
    pal.setColor(QPalette::ToolTipText,     QColor(0x18, 0x1D, 0x28));
    pal.setColor(QPalette::Text,            QColor(0x18, 0x1D, 0x28));
    pal.setColor(QPalette::Button,          QColor(0xD8, 0xDB, 0xE4));
    pal.setColor(QPalette::ButtonText,      QColor(0x18, 0x1D, 0x28));
    pal.setColor(QPalette::Highlight,       QColor(0x31, 0x6A, 0xC5)); // classic XP selection blue
    pal.setColor(QPalette::HighlightedText, QColor(0xF4, 0xF6, 0xFA));
    pal.setColor(QPalette::PlaceholderText, QColor(0x6C, 0x73, 0x85));
    app.setPalette(pal);

    app.setStyleSheet(styleSheet());
}

QString XpTheme::styleSheet() {
    return QStringLiteral(R"QSS(
/* =========================================================
   Windows XP Luna Silver (Soft Eye-Friendly Gray) Theme
   ========================================================= */

QMainWindow, QWidget {
    background-color: #D6D8E0;
    color: #181D28;
    font-family: "Tahoma", "Segoe UI", sans-serif;
    font-size: 9.5pt;
}

/* ---- XP Metallic Silver Top Toolbar ---- */
QFrame#xpTopBar {
    background: qlineargradient(x1:0, y1:0, x2:0, y2:1,
        stop:0.00 #EAECF2,
        stop:0.44 #D5D8E3,
        stop:0.50 #C5C9D7,
        stop:1.00 #D9DCE6);
    border-top: 1px solid #F1F2F6;
    border-bottom: 1px solid #7F8598;
}

QFrame#xpBreadcrumbBar {
    background: qlineargradient(x1:0, y1:0, x2:0, y2:1,
        stop:0.00 #DFE1E8,
        stop:1.00 #CDD0DC);
    border-bottom: 1px solid #8E94A6;
}

QLabel#xpBreadcrumbLabel {
    background: transparent;
    color: #1C2E54;
    font-weight: bold;
    font-size: 8.5pt;
}

/* ---- XP Metallic Hero Banner (Home) ---- */
QFrame#xpHeroBanner {
    background: qlineargradient(x1:0, y1:0, x2:1, y2:0,
        stop:0.00 #53648E,
        stop:0.55 #7080A6,
        stop:1.00 #9AA4BE);
    border: 1px solid #48567A;
    border-radius: 4px;
}

QLabel#xpHeroTitle {
    background: transparent;
    color: #F2F4F8;
    font-size: 14pt;
    font-weight: bold;
}

QLabel#xpHeroSubtitle {
    background: transparent;
    color: #DFE4F0;
    font-size: 9pt;
}

/* ---- XP Task Pane Sidebar ---- */
QFrame#xpSidebar {
    background: qlineargradient(x1:0, y1:0, x2:0, y2:1,
        stop:0.00 #C9CDD9,
        stop:1.00 #B6BBCB);
    border-right: 1px solid #7E8497;
}

QFrame#xpTaskBox {
    background-color: #DCDFE7;
    border: 1px solid #8A90A4;
    border-top-left-radius: 5px;
    border-top-right-radius: 5px;
}

QLabel#xpTaskBoxHeader {
    background: qlineargradient(x1:0, y1:0, x2:0, y2:1,
        stop:0.00 #ECEDF3,
        stop:0.48 #CFD3E0,
        stop:0.52 #BFC4D4,
        stop:1.00 #D6D9E4);
    color: #1A2B52;
    font-weight: bold;
    font-size: 8.5pt;
    padding: 5px 8px;
    border-bottom: 1px solid #8E94A7;
    border-top-left-radius: 4px;
    border-top-right-radius: 4px;
}

QPushButton#xpTaskLink {
    background: transparent;
    border: 1px solid transparent;
    border-radius: 3px;
    text-align: left;
    padding: 6px 8px;
    color: #1E325C;
}

QPushButton#xpTaskLink:hover {
    background: #D0D5E3;
    border: 1px solid #E59700;
    color: #122347;
}

QPushButton#xpTaskLinkActive {
    background: qlineargradient(x1:0, y1:0, x2:0, y2:1,
        stop:0 #5D72A3, stop:1 #3F5382);
    border: 1px solid #2E3F69;
    border-radius: 3px;
    text-align: left;
    padding: 6px 8px;
    color: #F4F6FA;
    font-weight: bold;
}

QPushButton#xpTaskLinkActive:hover {
    border: 1px solid #E59700;
}

/* ---- XP Classic GroupBox ---- */
QGroupBox {
    background-color: #DFE1E8;
    border: 1px solid #969CAE;
    border-radius: 4px;
    margin-top: 10px;
    padding: 12px 10px 10px 10px;
    font-weight: bold;
    color: #1B3872;
}

QGroupBox::title {
    subcontrol-origin: margin;
    subcontrol-position: top left;
    left: 10px;
    padding: 0 6px;
    background-color: #DFE1E8;
    color: #1B3872;
}

/* ---- XP Classic PushButtons (Luna Silver + Orange Hover) ---- */
QPushButton {
    background: qlineargradient(x1:0, y1:0, x2:0, y2:1,
        stop:0.00 #F0F1F6,
        stop:0.46 #DCDEE7,
        stop:0.52 #CACEDB,
        stop:1.00 #E3E5ED);
    border: 1px solid #6E7488;
    border-radius: 3px;
    padding: 4px 12px;
    color: #181D28;
    min-height: 20px;
}

QPushButton:hover {
    background: qlineargradient(x1:0, y1:0, x2:0, y2:1,
        stop:0.00 #F6F7FA,
        stop:0.46 #E3E6F0,
        stop:0.52 #D4D8E6,
        stop:1.00 #ECEEF4);
    border: 1px solid #E59700;
}

QPushButton:pressed {
    background: qlineargradient(x1:0, y1:0, x2:0, y2:1,
        stop:0.00 #C4C8D6,
        stop:1.00 #DCE0EA);
    border: 1px solid #596075;
    padding-top: 5px;
    padding-bottom: 3px;
}

QPushButton:disabled {
    background: #D4D6DE;
    color: #7D8394;
    border: 1px solid #A2A7B5;
}

/* ---- XP Green Accent Button ("Hesapla") ---- */
QPushButton#xpGreenBtn {
    background: qlineargradient(x1:0, y1:0, x2:0, y2:1,
        stop:0.00 #6BB858,
        stop:0.48 #4A9B39,
        stop:0.52 #3C8B2C,
        stop:1.00 #56A844);
    border: 1px solid #2A661F;
    border-radius: 3px;
    color: #F5F8F4;
    font-weight: bold;
    padding: 5px 16px;
}

QPushButton#xpGreenBtn:hover {
    background: qlineargradient(x1:0, y1:0, x2:0, y2:1,
        stop:0.00 #7BC768,
        stop:0.48 #58AB47,
        stop:0.52 #489937,
        stop:1.00 #64B752);
    border: 1px solid #E59700;
}

QPushButton#xpGreenBtn:pressed {
    background: #3A822B;
}

/* ---- XP Search Bar ---- */
QLineEdit#xpSearchEdit {
    background-color: #ECEDF2;
    border: 1px solid #6B7E9E;
    border-radius: 2px;
    padding: 4px 8px;
    color: #161B26;
    selection-background-color: #316AC5;
    selection-color: #F4F6FA;
    font-size: 9.5pt;
}

QLineEdit#xpSearchEdit:focus {
    border: 1px solid #E59700;
    background-color: #F1F2F6;
}

/* ---- Inputs (Soft Off-White / Mist Gray, Easy on Eyes) ---- */
QLineEdit {
    background-color: #ECEDF2;
    border: 1px solid #7A89A3;
    border-radius: 2px;
    padding: 4px 7px;
    color: #161B26;
    selection-background-color: #316AC5;
    selection-color: #F4F6FA;
}

QLineEdit:focus {
    border: 1px solid #E59700;
    background-color: #F1F2F6;
}

QLineEdit#xpResultEdit {
    background-color: #D9DCE4;
    border-top: 1px solid #7C8294;
    border-left: 1px solid #7C8294;
    border-right: 1px solid #ECEDF2;
    border-bottom: 1px solid #ECEDF2;
    color: #10244D;
    font-family: "Segoe UI", "Tahoma", sans-serif;
    font-size: 10pt;
    font-weight: bold;
    padding: 4px 8px;
}

/* ---- ComboBox (Unit Prefix Selectors) ---- */
QComboBox {
    background: qlineargradient(x1:0, y1:0, x2:0, y2:1,
        stop:0.00 #EFEFF4,
        stop:0.50 #DFE2EA,
        stop:1.00 #E8EAEF);
    border: 1px solid #7A89A3;
    border-radius: 2px;
    padding: 3px 22px 3px 7px;
    color: #161B26;
    min-height: 22px;
}

QComboBox:hover {
    border: 1px solid #E59700;
}

QComboBox::drop-down {
    subcontrol-origin: padding;
    subcontrol-position: top right;
    width: 20px;
    border-left: 1px solid #8A96AC;
    background: qlineargradient(x1:0, y1:0, x2:0, y2:1,
        stop:0.00 #E8EAF2,
        stop:0.50 #CBD0DF,
        stop:1.00 #DFE2EC);
}

QComboBox::down-arrow {
    width: 0px;
    height: 0px;
    border-left: 4px solid transparent;
    border-right: 4px solid transparent;
    border-top: 5px solid #2A354F;
}

QComboBox QAbstractItemView {
    background-color: #E9EBF0;
    border: 1px solid #6E768A;
    selection-background-color: #316AC5;
    selection-color: #F4F6FA;
    outline: 0;
}

/* ---- XP Category Cards & Calculator Cards ---- */
QFrame#xpCategoryCard, QFrame#xpCalcCard {
    background: qlineargradient(x1:0, y1:0, x2:0, y2:1,
        stop:0.00 #E7E9EF,
        stop:1.00 #D9DCE5);
    border: 1px solid #878DA2;
    border-radius: 4px;
}

QFrame#xpCategoryCard:hover, QFrame#xpCalcCard:hover {
    background: qlineargradient(x1:0, y1:0, x2:0, y2:1,
        stop:0.00 #EEF0F5,
        stop:1.00 #E1E4EE);
    border: 1px solid #E59700;
}

QFrame#xpCardHeader {
    background: qlineargradient(x1:0, y1:0, x2:0, y2:1,
        stop:0.00 #ECEEF4,
        stop:0.48 #CFD3E0,
        stop:0.52 #BFC4D4,
        stop:1.00 #D6D9E4);
    border-bottom: 1px solid #8E94A7;
    border-top-left-radius: 3px;
    border-top-right-radius: 3px;
}

/* ---- Search Popup List ---- */
QListWidget#xpSearchPopup {
    background-color: #E7E9EF;
    border: 2px solid #5B6A8C;
    border-radius: 2px;
    outline: 0;
}

QListWidget#xpSearchPopup::item {
    padding: 6px 8px;
    border-bottom: 1px solid #CFD3DF;
    color: #181D28;
}

QListWidget#xpSearchPopup::item:selected,
QListWidget#xpSearchPopup::item:hover {
    background-color: #316AC5;
    color: #F4F6FA;
}

/* ---- ScrollArea & ScrollBars (Classic XP Silver Scrollbar) ---- */
QScrollArea {
    background: transparent;
    border: none;
}

QScrollBar:vertical {
    background: #CFD2DC;
    width: 16px;
    border: 1px solid #969CAE;
}

QScrollBar::handle:vertical {
    background: qlineargradient(x1:0, y1:0, x2:1, y2:0,
        stop:0.00 #ECEEF3,
        stop:0.50 #CFD3E0,
        stop:1.00 #B8BDCE);
    border: 1px solid #7C8296;
    min-height: 24px;
    border-radius: 2px;
}

QScrollBar::handle:vertical:hover {
    border: 1px solid #E59700;
}

QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical {
    height: 15px;
    background: #D8DBE4;
    border: 1px solid #8E94A6;
}

/* ---- Classic XP StatusBar ---- */
QStatusBar {
    background: qlineargradient(x1:0, y1:0, x2:0, y2:1,
        stop:0.00 #D9DCE4,
        stop:1.00 #C8CCD7);
    border-top: 1px solid #868C9E;
    color: #202635;
}

QStatusBar::item {
    border: 1px solid #989EB0;
    border-radius: 1px;
}

QLabel#xpStatusPane {
    background: transparent;
    padding: 1px 8px;
    color: #202635;
    font-size: 8.5pt;
}

QLabel#xpFormulaBox {
    background-color: #D9DCE5;
    border-top: 1px solid #868C9E;
    border-left: 1px solid #868C9E;
    border-right: 1px solid #ECEEF3;
    border-bottom: 1px solid #ECEEF3;
    border-radius: 2px;
    padding: 10px 14px;
    color: #142342;
    font-family: "Cambria", "Georgia", "Times New Roman", serif;
    font-size: 11.5pt;
}

QLabel#xpErrorLabel {
    background-color: #E8D5D5;
    border: 1px solid #B25656;
    border-radius: 2px;
    padding: 5px 8px;
    color: #7A1818;
    font-weight: bold;
}
)QSS");
}
