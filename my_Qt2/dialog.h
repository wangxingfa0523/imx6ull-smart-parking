#ifndef DIALOG_H
#define DIALOG_H

#include <QDialog>
#include <QSqlDatabase>
#include <QSqlTableModel>
#include <QSqlError>
#include <QLineEdit>
#include <QPushButton>
#include <QVector>
#include <QEvent>
#include "ui_dialog.h"

class dialog : public QDialog
{
    Q_OBJECT

public:
    explicit dialog(QWidget *parent = nullptr);
    ~dialog();

protected:
    bool eventFilter(QObject *obj, QEvent *event) override;

private slots:
    void on_pushButton_released();
    void on_checkBox_clicked();
    void on_pushButton_2_released();

    void on_pushButton_3_released();

    void on_pushButton_4_released();

    void on_pushButton_5_released();

    void on_pushButton_6_released();

    void on_pushButton_7_released();

    void on_pushButton_8_released();

    void on_pushButton_9_released();

    void on_pushButton_10_released();

    void on_pushButton_11_released();

    void on_pushButton_12_released();

private:
    void setupDatabase();
    void setupKeypad();

    Ui::dialog *ui;
    QSqlDatabase sqlDatabase;
    QSqlTableModel *model;

    QVector<QPushButton*> digitButtons;
    QPushButton *clearButton;
    QLineEdit *currentEdit;
};

#endif // DIALOG_H
