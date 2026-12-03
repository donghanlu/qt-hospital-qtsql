#include "mainwindow.h"

#include "database.h"
#include "patientdialog.h"

#include <QStackedWidget>
#include <QSqlTableModel>
#include <QSqlQuery>
#include <QSqlError>
#include <QSqlRecord>
#include <QTableView>
#include <QHeaderView>
#include <QLineEdit>
#include <QPushButton>
#include <QToolBar>
#include <QMessageBox>
#include <QInputDialog>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QWidget>
#include <QLabel>
#include <QFont>

// 性别列自定义代理：用下拉框编辑（0=男 1=女）
#include <QStyledItemDelegate>
#include <QComboBox>
class SexDelegate : public QStyledItemDelegate
{
public:
    using QStyledItemDelegate::QStyledItemDelegate;  // 继承构造函数，可传 parent
    QWidget *createEditor(QWidget *parent, const QStyleOptionViewItem &,
                          const QModelIndex &) const override
    {
        auto *cb = new QComboBox(parent);
        cb->addItem("男", 0);
        cb->addItem("女", 1);
        return cb;
    }
    void setEditorData(QWidget *editor, const QModelIndex &index) const override
    {
        qobject_cast<QComboBox *>(editor)->setCurrentIndex(index.data().toInt());
    }
    void setModelData(QWidget *editor, QAbstractItemModel *model,
                      const QModelIndex &index) const override
    {
        model->setData(index, qobject_cast<QComboBox *>(editor)->currentData());
    }
};

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent)
{
    // 先连接数据库，失败给出明确提示
    if (!Database::instance()->open()) {
        QMessageBox::critical(this, "数据库错误", "无法连接数据库，程序即将退出。");
        exit(1);
    }

    m_stack = new QStackedWidget(this);

    // ---------- 第 0 页：登录 ----------
    QWidget *loginPage = new QWidget;
    auto *l0 = new QVBoxLayout(loginPage);
    l0->addStretch();
    auto *title = new QLabel("欢迎使用医院诊疗系统");
    title->setAlignment(Qt::AlignCenter);
    l0->addWidget(title);
    l0->addSpacing(20);

    auto *form = new QFormLayout;
    m_user = new QLineEdit;
    m_pass = new QLineEdit;
    m_pass->setEchoMode(QLineEdit::Password);
    form->addRow("用户名：", m_user);
    form->addRow("密码：", m_pass);
    l0->addLayout(form);

    auto *loginBtnRow = new QHBoxLayout;
    auto *loginBtn = new QPushButton("登录");
    loginBtnRow->addStretch();
    loginBtnRow->addWidget(loginBtn);
    loginBtnRow->addStretch();
    l0->addLayout(loginBtnRow);
    l0->addStretch();
    m_stack->addWidget(loginPage);
    connect(loginBtn, &QPushButton::clicked, this, &MainWindow::onLogin);
    connect(m_pass, &QLineEdit::returnPressed, this, &MainWindow::onLogin);

    // ---------- 第 1 页：欢迎（界面切换） ----------
    QWidget *homePage = new QWidget;
    auto *l1 = new QVBoxLayout(homePage);
    l1->addStretch();
    auto *homeTitle = new QLabel("欢迎");
    homeTitle->setAlignment(Qt::AlignCenter);
    l1->addWidget(homeTitle);
    l1->addSpacing(30);
    auto *patientBtn = new QPushButton("患者管理");
    l1->addWidget(patientBtn);
    l1->addStretch();
    m_stack->addWidget(homePage);
    // 只保留必做的“患者管理”，医生/科室为选做，未实现
    connect(patientBtn, &QPushButton::clicked, this, [this]() { m_stack->setCurrentIndex(2); });

    // ---------- 第 2 页：患者管理 ----------
    QWidget *managePage = new QWidget;
    auto *l2 = new QVBoxLayout(managePage);

    // 工具栏用代码添加（无图标，纯文字），放进本页布局，其他页不显示
    QToolBar *bar = new QToolBar("操作", managePage);
    m_key = new QLineEdit;
    m_key->setPlaceholderText("输入姓名关键字");
    m_key->setFixedWidth(180);
    bar->addWidget(m_key);
    bar->addAction("查找", this, &MainWindow::onFind);
    bar->addSeparator();
    bar->addAction("添加", this, &MainWindow::onAdd);
    bar->addAction("修改", this, &MainWindow::onEdit);
    bar->addAction("删除", this, &MainWindow::onRemove);
    bar->addSeparator();
    bar->addAction("返回", this, [this]() { m_stack->setCurrentIndex(1); });

    // Model / View
    m_model = new QSqlTableModel(this);
    m_model->setTable("Patient");
    m_model->setEditStrategy(QSqlTableModel::OnManualSubmit);
    m_model->select();                       // 先取表头
    m_model->setHeaderData(1, Qt::Horizontal, "身份证");
    m_model->setHeaderData(2, Qt::Horizontal, "姓名");
    m_model->setHeaderData(3, Qt::Horizontal, "性别");
    m_model->setHeaderData(4, Qt::Horizontal, "出生日期");
    m_model->setHeaderData(5, Qt::Horizontal, "身高");
    m_model->setHeaderData(6, Qt::Horizontal, "体重");
    m_model->setHeaderData(7, Qt::Horizontal, "手机号");
    m_model->setHeaderData(8, Qt::Horizontal, "年龄");
    m_model->setHeaderData(9, Qt::Horizontal, "创建时间");

    m_view = new QTableView;
    m_view->setModel(m_model);
    m_view->setItemDelegateForColumn(3, new SexDelegate(this)); // 性别列用代理编辑
    m_view->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    m_view->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_view->setEditTriggers(QAbstractItemView::NoEditTriggers); // 编辑走“修改”按钮
    m_view->verticalHeader()->hide();
    l2->addWidget(bar);
    l2->addWidget(m_view);
    m_stack->addWidget(managePage);

    // ---------- 底部开发者信息（小字） ----------
    auto *foot = new QLabel("开发者：董寒璐    学号：2024414290108", this);
    foot->setAlignment(Qt::AlignRight);
    QFont f = foot->font();
    f.setPointSize(8);
    foot->setFont(f);

    // 把署名固定在主窗口底部：中央部件用容器包住 stacked + 署名
    QWidget *center = new QWidget(this);
    auto *root = new QVBoxLayout(center);
    root->setContentsMargins(0, 0, 0, 0);
    root->addWidget(m_stack, 1);
    root->addWidget(foot);
    setCentralWidget(center);

    setWindowTitle("医院诊疗系统");
    resize(900, 560);
}

int MainWindow::selectedRow() const
{
    return m_view->currentIndex().row();
}

void MainWindow::onLogin()
{
    if (m_user->text().trimmed().isEmpty() || m_pass->text().isEmpty()) {
        QMessageBox::warning(this, "登录失败", "请输入用户名和密码。");
        return;
    }
    if (Database::instance()->login(m_user->text().trimmed(), m_pass->text())) {
        m_stack->setCurrentIndex(1);
    } else {
        QMessageBox::warning(this, "登录失败", "用户名或密码错误，请重试。");
        m_pass->clear();
    }
}

void MainWindow::onFind()
{
    QString key = m_key->text().trimmed();
    if (key.isEmpty()) {
        m_model->setFilter("");              // 空关键字显示所有
    } else {
        key.replace("'", "''");              // 防 SQL 注入
        m_model->setFilter(QString("NAME LIKE '%1%'").arg(key));
    }
    m_model->select();
    if (m_model->rowCount() == 0)
        QMessageBox::information(this, "查询", "未找到匹配的患者记录。");
}

void MainWindow::onAdd()
{
    PatientDialog dlg(QSqlRecord(), this);
    if (dlg.exec() != QDialog::Accepted) return;

    QVariantList v = dlg.values();
    QSqlQuery q;
    q.prepare("INSERT INTO Patient (ID,ID_CARD,NAME,SEX,DOB,HEIGHT,WEIGHT,MOBILEPHONE,AGE,CREATEDTIMESTAMP) "
              "VALUES (?,?,?,?,?,?,?,?,?,?)");
    for (const QVariant &x : v) q.addBindValue(x);
    if (!q.exec()) {
        QMessageBox::critical(this, "添加失败", q.lastError().text());
        return;
    }
    m_model->select();                       // 增后刷新
    QMessageBox::information(this, "添加", "患者记录已添加。");
}

void MainWindow::onEdit()
{
    int row = selectedRow();
    if (row < 0) {
        QMessageBox::information(this, "修改", "请先选中一条记录。");
        return;
    }
    PatientDialog dlg(m_model->record(row), this);
    if (dlg.exec() != QDialog::Accepted) return;

    QVariantList v = dlg.values();   // v[0]=ID ... v[9]=创建时间
    QSqlQuery q;
    q.prepare("UPDATE Patient SET ID_CARD=?,NAME=?,SEX=?,DOB=?,HEIGHT=?,WEIGHT=?,"
              "MOBILEPHONE=?,AGE=? WHERE ID=?");
    for (int i = 1; i <= 8; ++i) q.addBindValue(v[i]);  // 8 个待改字段
    q.addBindValue(v[0]);                                // WHERE ID=原编号
    if (!q.exec()) {
        QMessageBox::critical(this, "修改失败", q.lastError().text());
        return;
    }
    m_model->select();                       // 改后刷新
    QMessageBox::information(this, "修改", "患者记录已更新。");
}

void MainWindow::onRemove()
{
    int row = selectedRow();
    if (row < 0) {
        QMessageBox::information(this, "删除", "请先选中一条记录。");
        return;
    }
    QString name = m_model->index(row, 2).data().toString();
    if (QMessageBox::question(this, "删除确认",
                              QString("确定要删除患者「%1」的记录吗？").arg(name),
                              QMessageBox::Yes | QMessageBox::No) != QMessageBox::Yes)
        return;

    m_model->removeRow(row);
    if (!m_model->submitAll()) {
        QMessageBox::critical(this, "删除失败", m_model->lastError().text());
        m_model->revertAll();
        return;
    }
    m_model->select();                       // 删后刷新
    QMessageBox::information(this, "删除", "患者记录已删除。");
}
