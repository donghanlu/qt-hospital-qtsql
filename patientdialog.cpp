#include "patientdialog.h"

#include <QFormLayout>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLineEdit>
#include <QComboBox>
#include <QPushButton>
#include <QMessageBox>
#include <QDateTime>

PatientDialog::PatientDialog(const QSqlRecord &r, QWidget *parent) : QDialog(parent)
{
    setWindowTitle(r.isEmpty() ? "添加患者" : "修改患者");
    m_id     = new QLineEdit(r.value("ID").toString());
    m_card   = new QLineEdit(r.value("ID_CARD").toString());
    m_name   = new QLineEdit(r.value("NAME").toString());
    m_dob    = new QLineEdit(r.value("DOB").toString());
    m_height = new QLineEdit(r.value("HEIGHT").toString());
    m_weight = new QLineEdit(r.value("WEIGHT").toString());
    m_mobile = new QLineEdit(r.value("MOBILEPHONE").toString());
    m_age    = new QLineEdit(r.value("AGE").toString());
    m_sex    = new QComboBox;
    m_sex->addItem("男", 0);
    m_sex->addItem("女", 1);
    m_sex->setCurrentIndex(r.value("SEX").toInt());

    if (!r.isEmpty()) m_id->setReadOnly(true);   // 修改时编号不可变

    auto *form = new QFormLayout;
    form->addRow("编号(ID)：", m_id);
    form->addRow("姓名：", m_name);
    form->addRow("身份证：", m_card);
    form->addRow("性别：", m_sex);
    form->addRow("出生日期：", m_dob);
    form->addRow("身高：", m_height);
    form->addRow("体重：", m_weight);
    form->addRow("手机号：", m_mobile);
    form->addRow("年龄：", m_age);

    auto *btns = new QHBoxLayout;
    auto *ok   = new QPushButton("保存");
    auto *cancel = new QPushButton("取消");
    btns->addStretch();
    btns->addWidget(ok);
    btns->addWidget(cancel);

    auto *lay = new QVBoxLayout(this);
    lay->addLayout(form);
    lay->addLayout(btns);
    connect(ok, &QPushButton::clicked, this, [this]() {
        if (m_id->text().trimmed().isEmpty() || m_name->text().trimmed().isEmpty()) {
            QMessageBox::warning(this, "输入不完整", "编号(ID)和姓名为必填项。");
            return;
        }
        accept();
    });
    connect(cancel, &QPushButton::clicked, this, &QDialog::reject);
}

QVariantList PatientDialog::values() const
{
    // 顺序与 INSERT 语句的 10 个占位符一一对应
    return {
        m_id->text().trimmed(),
        m_card->text().trimmed(),
        m_name->text().trimmed(),
        m_sex->currentData().toInt(),
        m_dob->text().trimmed(),
        m_height->text().toDouble(),
        m_weight->text().toDouble(),
        m_mobile->text().trimmed(),
        m_age->text().toInt(),
        QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss")
    };
}
