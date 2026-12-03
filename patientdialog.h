#ifndef PATIENTDIALOG_H
#define PATIENTDIALOG_H

#include <QDialog>
#include <QVariantList>
#include <QSqlRecord>

class QLineEdit;
class QComboBox;

// 新增 / 修改 患者对话框。传入空记录=新增，传入已有记录=修改
class PatientDialog : public QDialog
{
    Q_OBJECT
public:
    explicit PatientDialog(const QSqlRecord &record, QWidget *parent = nullptr);
    QVariantList values() const; // 按字段顺序取回用户填写的值（10 个）

private:
    QLineEdit *m_id, *m_card, *m_name, *m_dob;
    QLineEdit *m_height, *m_weight, *m_mobile, *m_age;
    QComboBox *m_sex;
};

#endif // PATIENTDIALOG_H
