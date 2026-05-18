#ifndef LLM_LLMPROVIDER_H
#define LLM_LLMPROVIDER_H

#include <QString>
#include <functional>

class LLMProvider {
public:
    virtual ~LLMProvider() = default;

    virtual QString ask(const QString &dbSchema,
                        const QString &question,
                        std::function<QString(const QString&)> sqlExecutor) = 0;

    static LLMProvider* create(const QString &apiKey,
                                const QString &endpoint,
                                const QString &model = "gpt-3.5-turbo");
};

#endif
