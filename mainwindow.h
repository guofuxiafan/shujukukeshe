#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QListWidget>
#include <QPushButton>
#include <QSplitter>

class AIChatWidget;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onAddCourse();
    void onOpenCourse(QListWidgetItem *item);
    void onDeleteCourse();
    void onConnectDB();

private:
    void loadCourseList();
    void setupUI();

    QListWidget   *m_courseList;
    QPushButton   *m_addCourseBtn;
    QPushButton   *m_deleteCourseBtn;
    AIChatWidget  *m_globalAI;
    QSplitter     *m_splitter;
};

#endif // MAINWINDOW_H
