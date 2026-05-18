#ifndef UI_AICHATWIDGET_H
#define UI_AICHATWIDGET_H

#include <QWidget>
#include <QTextBrowser>
#include <QLineEdit>
#include <QPushButton>
#include "llm/llmprovider.h"

class AIChatWidget : public QWidget {
    Q_OBJECT
public:
    explicit AIChatWidget(QWidget *parent = nullptr);

    void setDbSchema(const QString &schema);
    void setSqlExecutor(std::function<QString(const QString&)> executor);

private slots:
    void onSend();
    void onConfig();

private:
    QTextBrowser *m_chatHistory;
    QLineEdit    *m_inputBox;
    QPushButton  *m_sendBtn;
    QPushButton  *m_configBtn;

    LLMProvider  *m_provider;
    QString       m_dbSchema;
    std::function<QString(const QString&)> m_sqlExecutor;
};

#endif
