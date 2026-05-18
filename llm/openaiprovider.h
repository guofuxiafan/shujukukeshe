#ifndef LLM_OPENAIPROVIDER_H
#define LLM_OPENAIPROVIDER_H

#include "llmprovider.h"
#include <QNetworkAccessManager>
#include <QJsonArray>

class OpenAIProvider : public LLMProvider {
public:
    OpenAIProvider(const QString &apiKey, const QString &endpoint,
                   const QString &model);

    QString ask(const QString &dbSchema,
                const QString &question,
                std::function<QString(const QString&)> sqlExecutor) override;

private:
    QString chatCompletion(const QJsonArray &messages);
    QString extractSql(const QString &response);
    QString extractFinalAnswer(const QString &response);

    QString m_apiKey;
    QString m_endpoint;
    QString m_model;
};

#endif
