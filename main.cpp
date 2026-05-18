#include "mainwindow.h"

#include <QApplication>
#include <QLocale>
#include <QTranslator>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    a.setStyleSheet(R"(
        * {
            font-family: "Microsoft YaHei", "Segoe UI", sans-serif;
            font-size: 13px;
        }
        QMainWindow, QDialog, QWidget#centralWidget {
            background-color: #FAFAFA;
        }
        QMenuBar {
            background-color: #FFFFFF;
            border-bottom: 1px solid #E0E0E0;
            padding: 2px 8px;
            color: #333333;
        }
        QMenuBar::item {
            padding: 4px 12px;
            border-radius: 4px;
            color: #333333;
        }
        QMenuBar::item:selected {
            background-color: #E8E8E8;
            color: #333333;
        }
        QMenu {
            background-color: #FFFFFF;
            border: 1px solid #E0E0E0;
            border-radius: 4px;
            padding: 4px;
            color: #333333;
        }
        QMenu::item {
            padding: 5px 28px 5px 12px;
            border-radius: 3px;
            color: #333333;
        }
        QMenu::item:selected {
            background-color: #E3F2FD;
            color: #1565C0;
        }
        QTabWidget::pane {
            border: 1px solid #E0E0E0;
            border-radius: 6px;
            background: #FFFFFF;
            padding: 8px;
        }
        QTabBar::tab {
            background: #F0F0F0;
            border: 1px solid #E0E0E0;
            border-bottom: none;
            border-top-left-radius: 6px;
            border-top-right-radius: 6px;
            padding: 6px 18px;
            margin-right: 2px;
            color: #666666;
        }
        QTabBar::tab:selected {
            background: #FFFFFF;
            color: #2979FF;
            font-weight: bold;
        }
        QPushButton {
            background-color: #FFFFFF;
            border: 1px solid #D0D0D0;
            border-radius: 5px;
            padding: 5px 16px;
            color: #333333;
            min-height: 22px;
        }
        QPushButton:hover {
            background-color: #F5F5F5;
            border-color: #B0B0B0;
        }
        QPushButton:pressed {
            background-color: #E8E8E8;
        }
        QPushButton:disabled {
            background-color: #F0F0F0;
            color: #B0B0B0;
            border-color: #E0E0E0;
        }
        QLineEdit {
            background-color: #FFFFFF;
            border: 1px solid #D0D0D0;
            border-radius: 5px;
            padding: 5px 10px;
            color: #333333;
            selection-background-color: #2979FF;
        }
        QLineEdit:focus {
            border-color: #2979FF;
        }
        QListWidget, QTreeWidget, QTableWidget, QTextBrowser {
            background-color: #FFFFFF;
            border: 1px solid #E0E0E0;
            border-radius: 5px;
            color: #333333;
            alternate-background-color: #F8F9FA;
        }
        QListWidget::item, QTreeWidget::item {
            padding: 4px 6px;
            border-radius: 3px;
        }
        QListWidget::item:selected, QTreeWidget::item:selected,
        QTableWidget::item:selected {
            background-color: #E3F2FD;
            color: #1565C0;
        }
        QListWidget::item:hover, QTreeWidget::item:hover {
            background-color: #F5F5F5;
        }
        QTableWidget {
            gridline-color: #EEEEEE;
        }
        QHeaderView::section {
            background-color: #FAFAFA;
            border: none;
            border-bottom: 2px solid #E0E0E0;
            padding: 6px 10px;
            color: #666666;
            font-weight: bold;
        }
        QComboBox {
            background-color: #FFFFFF;
            border: 1px solid #D0D0D0;
            border-radius: 5px;
            padding: 4px 10px;
            color: #333333;
            min-height: 22px;
        }
        QComboBox:hover {
            border-color: #B0B0B0;
        }
        QComboBox:focus {
            border-color: #2979FF;
        }
        QComboBox::drop-down {
            border: none;
            width: 24px;
        }
        QGroupBox {
            background-color: #FFFFFF;
            border: 1px solid #E0E0E0;
            border-radius: 6px;
            margin-top: 14px;
            padding-top: 14px;
            font-weight: bold;
            color: #555555;
        }
        QGroupBox::title {
            subcontrol-origin: margin;
            left: 12px;
            padding: 0 6px;
        }
        QSplitter::handle {
            background-color: #E0E0E0;
            width: 1px;
        }
        QLabel {
            color: #444444;
        }
        QScrollBar:vertical {
            background: #F5F5F5;
            width: 8px;
            border-radius: 4px;
        }
        QScrollBar::handle:vertical {
            background: #C0C0C0;
            border-radius: 4px;
            min-height: 30px;
        }
        QScrollBar::handle:vertical:hover {
            background: #A0A0A0;
        }
        QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical {
            height: 0px;
        }
        QScrollBar:horizontal {
            background: #F5F5F5;
            height: 8px;
            border-radius: 4px;
        }
        QScrollBar::handle:horizontal {
            background: #C0C0C0;
            border-radius: 4px;
            min-width: 30px;
        }
        QScrollBar::handle:horizontal:hover {
            background: #A0A0A0;
        }
        QScrollBar::add-line:horizontal, QScrollBar::sub-line:horizontal {
            width: 0px;
        }
    )");

    QTranslator translator;
    const QStringList uiLanguages = QLocale::system().uiLanguages();
    for (const QString &locale : uiLanguages) {
        const QString baseName = "groupwork_management_" + QLocale(locale).name();
        if (translator.load(":/i18n/" + baseName)) {
            a.installTranslator(&translator);
            break;
        }
    }
    MainWindow w;
    w.show();
    return a.exec();
}
