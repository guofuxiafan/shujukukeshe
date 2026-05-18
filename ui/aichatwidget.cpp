#include "aichatwidget.h"
#include "llm/llmconfigdialog.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QScrollBar>
#include <QLabel>

AIChatWidget::AIChatWidget(QWidget *parent)
    : QWidget(parent), m_provider(nullptr)
{
    auto *layout = new QVBoxLayout(this);

    auto *header = new QLabel("<b>AI 助手</b>");
    layout->addWidget(header);

    m_chatHistory = new QTextBrowser;
    m_chatHistory->setReadOnly(true);
    m_chatHistory->setMinimumHeight(150);
    layout->addWidget(m_chatHistory);

    auto *inputLayout = new QHBoxLayout;
    m_inputBox = new QLineEdit;
    m_inputBox->setPlaceholderText("输入问题，如：算法课还有谁没加入小组？");
    m_sendBtn = new QPushButton("发送");
    m_configBtn = new QPushButton("设置");
    inputLayout->addWidget(m_inputBox, 1);
    inputLayout->addWidget(m_sendBtn);
    inputLayout->addWidget(m_configBtn);
    layout->addLayout(inputLayout);

    connect(m_sendBtn, &QPushButton::clicked, this, &AIChatWidget::onSend);
    connect(m_inputBox, &QLineEdit::returnPressed, this, &AIChatWidget::onSend);
    connect(m_configBtn, &QPushButton::clicked, this, &AIChatWidget::onConfig);
}

void AIChatWidget::setDbSchema(const QString &schema) {
    m_dbSchema = schema;
}

void AIChatWidget::setSqlExecutor(std::function<QString(const QString&)> executor) {
    m_sqlExecutor = executor;
}

void AIChatWidget::onConfig() {
    LLMConfigDialog dlg(this);
    if (dlg.exec() == QDialog::Accepted) {
        delete m_provider;
        m_provider = LLMProvider::create(dlg.apiKey(), dlg.endpoint(), dlg.model());
        m_chatHistory->append("<i>API 配置已更新</i>");
    }
}

void AIChatWidget::onSend() {
    QString question = m_inputBox->text().trimmed();
    if (question.isEmpty()) return;

#if __GNUC__ >= 8
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wclass-memaccess"
#endif
    if (!m_provider) {
        QString key, ep, model;
        LLMConfigDialog::loadConfig(key, ep, model);
        m_provider = LLMProvider::create(key, ep, model);
    }
#if __GNUC__ >= 8
#pragma GCC diagnostic pop
#endif

    m_chatHistory->append("<b>你:</b> " + question);
    m_inputBox->clear();
    m_sendBtn->setEnabled(false);

    QString answer = m_provider->ask(m_dbSchema, question, m_sqlExecutor);

    m_chatHistory->append("<b>AI:</b> " + answer);
    m_chatHistory->verticalScrollBar()->setValue(
        m_chatHistory->verticalScrollBar()->maximum());
    m_sendBtn->setEnabled(true);
}
