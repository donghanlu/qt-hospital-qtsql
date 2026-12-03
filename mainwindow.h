#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QSqlRecord>

class QStackedWidget;
class QSqlTableModel;
class QTableView;
class QLineEdit;

class MainWindow : public QMainWindow
{
    Q_OBJECT
public:
    MainWindow(QWidget *parent = nullptr);

private slots:
    void onLogin();          // 登录检测
    void onFind();           // 查询患者
    void onAdd();            // 添加患者
    void onEdit();           // 修改患者
    void onRemove();         // 删除患者

private:
    QStackedWidget *m_stack;
    QSqlTableModel *m_model;
    QTableView     *m_view;
    QLineEdit      *m_user, *m_pass, *m_key;
    int selectedRow() const; // 当前选中行，-1 表示未选
};

#endif // MAINWINDOW_H
