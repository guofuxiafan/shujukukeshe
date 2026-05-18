#include "openaiprovider.h"
#include <QNetworkRequest>
#include <QNetworkReply>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QRegularExpression>
#include <QEventLoop>
#include <QTimer>

LLMProvider* LLMProvider::create(const QString &apiKey,
                                  const QString &endpoint,
                                  const QString &model) {
    return new OpenAIProvider(apiKey, endpoint, model);
}

OpenAIProvider::OpenAIProvider(const QString &apiKey,
                               const QString &endpoint,
                               const QString &model)
    : m_apiKey(apiKey), m_endpoint(endpoint), m_model(model) {}

QString OpenAIProvider::chatCompletion(const QJsonArray &messages) {
    QNetworkAccessManager manager;
    QUrl url(m_endpoint + "/v1/chat/completions");

    QJsonObject body;
    body["model"] = m_model;
    body["messages"] = messages;
    body["temperature"] = 0.1;

    QNetworkRequest request(url);
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
    request.setRawHeader("Authorization", ("Bearer " + m_apiKey).toUtf8());

    QNetworkReply *reply = manager.post(request, QJsonDocument(body).toJson());

    QEventLoop loop;
    QObject::connect(reply, &QNetworkReply::finished, &loop, &QEventLoop::quit);
    QTimer::singleShot(30000, &loop, &QEventLoop::quit);
    loop.exec();

    if (reply->error() != QNetworkReply::NoError) {
        QString err = reply->errorString();
        reply->deleteLater();
        return "错误: " + err;
    }

    QByteArray data = reply->readAll();
    reply->deleteLater();

    QJsonDocument doc = QJsonDocument::fromJson(data);
    QJsonObject obj = doc.object();
    QJsonArray choices = obj["choices"].toArray();
    if (choices.isEmpty())
        return "错误: 模型未返回结果";

    return choices[0].toObject()["message"].toObject()["content"].toString();
}

QString OpenAIProvider::extractSql(const QString &response) {
    static QRegularExpression re("```sql\\s*([\\s\\S]*?)\\s*```");
    auto match = re.match(response);
    if (match.hasMatch())
        return match.captured(1).trimmed();
    return QString();
}

QString OpenAIProvider::extractFinalAnswer(const QString &response) {
    static QRegularExpression re("ANSWER:\\s*([\\s\\S]*)");
    auto match = re.match(response);
    if (match.hasMatch())
        return match.captured(1).trimmed();
    return response;
}

QString OpenAIProvider::ask(const QString &dbSchema,
                             const QString &question,
                             std::function<QString(const QString&)> sqlExecutor) {
    QString systemPrompt = QString(
        "你是一个数据库查询助手。根据以下 MySQL 数据库 schema 回答用户问题。\n\n"
        "数据库表结构:\n%1\n\n"
        "规则:\n"
        "1. 先分析问题，生成一条 SELECT SQL 语句，用 ```sql ... ``` 包裹\n"
        "2. SQL 执行结果会用 <<RESULT>> 标记返回给你\n"
        "3. 根据执行结果，用自然语言回答用户，以 ANSWER: 开头\n"
    ).arg(dbSchema);

    QJsonArray messages;
    QJsonObject sysMsg;
    sysMsg["role"] = "system";
    sysMsg["content"] = systemPrompt;
    messages.append(sysMsg);

    QJsonObject userMsg;
    userMsg["role"] = "user";
    userMsg["content"] = question;
    messages.append(userMsg);

    QString response = chatCompletion(messages);
    QString sql = extractSql(response);

    if (sql.isEmpty()) {
        return "无法从问题中提取查询。请换个方式提问。\n\n[模型原始回复]\n" + response;
    }

    QString sqlResult = sqlExecutor(sql);

    QJsonObject followMsg;
    followMsg["role"] = "user";
    followMsg["content"] = QString("<<RESULT>>\n%1\n<<END_RESULT>>\n请根据以上结果回答用户问题。")
                               .arg(sqlResult);
    messages.append(followMsg);

    QString finalResponse = chatCompletion(messages);
    return extractFinalAnswer(finalResponse);
}
