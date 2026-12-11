#ifndef PLATE_H
#define PLATE_H

#include <QWidget>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlTableModel>
#include <QSqlError>

namespace Ui {
class plate;
}

class plate : public QWidget
{
    Q_OBJECT

public:
    explicit plate(QWidget *parent = nullptr);
    ~plate();

private slots:
    void on_pushButton_clicked();

private:
    Ui::plate *ui;

    QSqlDatabase sqlDatabase;
    QSqlTableModel *model;
};

#endif // PLATE_H
