#include "llmconfigdialog.h"
#include <QFormLayout>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <QLabel>
#include <QSettings>

LLMConfigDialog::LLMConfigDialog(QWidget *parent)
    : QDialog(parent)
{
    setWindowTitle("LLM API 配置");
    setMinimumWidth(420);

    auto *form = new QFormLayout;

    m_endpointEdit = new QLineEdit;
    m_endpointEdit->setPlaceholderText("https://api.openai.com");
    form->addRow("API Endpoint:", m_endpointEdit);

    m_apiKeyEdit = new QLineEdit;
    m_apiKeyEdit->setEchoMode(QLineEdit::Password);
    m_apiKeyEdit->setPlaceholderText("sk-...");
    form->addRow("API Key:", m_apiKeyEdit);

    m_modelEdit = new QLineEdit;
    m_modelEdit->setPlaceholderText("gpt-3.5-turbo");
    form->addRow("模型:", m_modelEdit);

    auto *btnLayout = new QHBoxLayout;
    auto *saveBtn = new QPushButton("保存");
    auto *cancelBtn = new QPushButton("取消");
    btnLayout->addStretch();
    btnLayout->addWidget(saveBtn);
    btnLayout->addWidget(cancelBtn);

    auto *mainLayout = new QVBoxLayout(this);
    mainLayout->addWidget(new QLabel("配置大模型 API 连接信息"));
    mainLayout->addSpacing(8);
    mainLayout->addLayout(form);
    mainLayout->addSpacing(12);
    mainLayout->addLayout(btnLayout);

    connect(saveBtn, &QPushButton::clicked, this, [this]() {
        saveConfig(m_apiKeyEdit->text(), m_endpointEdit->text(), m_modelEdit->text());
        accept();
    });
    connect(cancelBtn, &QPushButton::clicked, this, &QDialog::reject);

    QString key, ep, model;
    loadConfig(key, ep, model);
    m_apiKeyEdit->setText(key);
    m_endpointEdit->setText(ep);
    m_modelEdit->setText(model);
}

QString LLMConfigDialog::apiKey() const { return m_apiKeyEdit->text(); }
QString LLMConfigDialog::endpoint() const { return m_endpointEdit->text(); }
QString LLMConfigDialog::model() const { return m_modelEdit->text(); }

void LLMConfigDialog::loadConfig(QString &key, QString &endpoint, QString &model) {
    QSettings settings("GroupworkMgmt", "LLMConfig");
    key = settings.value("apiKey").toString();
    endpoint = settings.value("endpoint", "https://api.openai.com").toString();
    model = settings.value("model", "gpt-3.5-turbo").toString();
}

void LLMConfigDialog::saveConfig(const QString &key, const QString &endpoint,
                                  const QString &model) {
    QSettings settings("GroupworkMgmt", "LLMConfig");
    settings.setValue("apiKey", key);
    settings.setValue("endpoint", endpoint);
    settings.setValue("model", model);
}
