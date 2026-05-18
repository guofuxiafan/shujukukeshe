#ifndef LLM_LLMCONFIGDIALOG_H
#define LLM_LLMCONFIGDIALOG_H

#include <QDialog>
#include <QLineEdit>
#include <QString>

class LLMConfigDialog : public QDialog {
    Q_OBJECT
public:
    explicit LLMConfigDialog(QWidget *parent = nullptr);

    QString apiKey() const;
    QString endpoint() const;
    QString model() const;

    static void loadConfig(QString &key, QString &endpoint, QString &model);
    static void saveConfig(const QString &key, const QString &endpoint,
                           const QString &model);

private:
    QLineEdit *m_apiKeyEdit;
    QLineEdit *m_endpointEdit;
    QLineEdit *m_modelEdit;
};

#endif
