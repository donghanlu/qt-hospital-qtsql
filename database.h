#ifndef DATABASE_H
#define DATABASE_H

#include <QObject>
#include <QString>

// 单例：全局只有一个数据库连接
class Database : public QObject
{
public:
    static Database *instance();   // 获取唯一实例

    bool open();                   // 连接并初始化表
    bool login(const QString &user, const QString &pwd); // 登录检测

private:
    Database(QObject *parent = nullptr);
    Q_DISABLE_COPY(Database)
};

#endif // DATABASE_H
