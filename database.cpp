#include "database.h"

#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QDir>
#include <QCoreApplication>
#include <QDebug>

Database::Database(QObject *parent) : QObject(parent) {}

Database *Database::instance()
{
    static Database db;
    return &db;
}

bool Database::open()
{
    QSqlDatabase db = QSqlDatabase::addDatabase("QSQLITE");
    // 数据库文件放在程序所在目录，便于随项目一起查看
    db.setDatabaseName(QCoreApplication::applicationDirPath() + "/hospital.db");

    if (!db.open()) {
        qWarning() << "数据库打开失败：" << db.lastError().text();
        return false;
    }

    // 建表（IF NOT EXISTS：重复运行不会报错）
    QSqlQuery q;
    bool ok = q.exec(
        "CREATE TABLE IF NOT EXISTS Patient ("
        "ID TEXT PRIMARY KEY, ID_CARD TEXT, NAME TEXT, SEX INTEGER, "
        "DOB TEXT, HEIGHT REAL, WEIGHT REAL, MOBILEPHONE TEXT, "
        "AGE INTEGER, CREATEDTIMESTAMP TEXT)");
    if (!ok) { qWarning() << q.lastError().text(); return false; }

    ok = q.exec(
        "CREATE TABLE IF NOT EXISTS [User] ("
        "ID TEXT PRIMARY KEY, FULLNAME TEXT, USERNAME TEXT, PASSWORD TEXT)");
    if (!ok) { qWarning() << q.lastError().text(); return false; }

    // 默认管理员账号 admin / 123456（参考图里的凭据）
    q.prepare("INSERT OR IGNORE INTO [User] VALUES (?, ?, ?, ?)");
    q.addBindValue("1");
    q.addBindValue("系统管理员");
    q.addBindValue("admin");
    q.addBindValue("123456");
    q.exec();

    return true;
}

bool Database::login(const QString &user, const QString &pwd)
{
    QSqlQuery q;
    q.prepare("SELECT ID FROM [User] WHERE USERNAME = ? AND PASSWORD = ?");
    q.addBindValue(user);
    q.addBindValue(pwd);
    return q.exec() && q.next();   // 查到记录即登录成功
}
