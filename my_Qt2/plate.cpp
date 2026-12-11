#include "plate.h"
#include "ui_plate.h"
#include "v4l2.h"
#include "ui_v4l2.h"
#include "dialog.h"

plate::plate(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::plate)
{
    ui->setupUi(this);
    // 获取数据库连接（因为之前已经添加过，直接用 connection name）
    if (QSqlDatabase::contains("qt_sql_default_connection")) {
        sqlDatabase = QSqlDatabase::database("qt_sql_default_connection");
    } else {
        sqlDatabase = QSqlDatabase::addDatabase("QSQLITE");
        sqlDatabase.setDatabaseName("plate.db");
        sqlDatabase.open();
    }

    model = new QSqlTableModel(this, sqlDatabase);
    model->setTable("plate");
    model->setEditStrategy(QSqlTableModel::OnFieldChange);
    model->select();  // 先 select，再设置表头

    //设置表头标题
    model->setHeaderData(0, Qt::Horizontal, "ID");
    model->setHeaderData(1, Qt::Horizontal, "车牌号");
    model->setHeaderData(2, Qt::Horizontal, "时间");

    // 显示到视图
    ui->plateView->setModel(model);
    ui->plateView->horizontalHeader()->setSectionResizeMode(0, QHeaderView::ResizeToContents);
    ui->plateView->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Stretch);
    ui->plateView->horizontalHeader()->setSectionResizeMode(2, QHeaderView::Stretch);
}

plate::~plate()
{
    delete ui;
}

void plate::on_pushButton_clicked()
{
    this->hide();
    V4L2 *w = new V4L2;
    w->show();
}
