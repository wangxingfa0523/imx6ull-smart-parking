#include "dialog.h"
#include "v4l2.h"
#include <QMessageBox>
#include <QDebug>
#include <QGridLayout>
#include <QVBoxLayout>
#include <QFocusEvent>
#include <QSqlQuery>

static const int SCREEN_WIDTH = 800;
static const int SCREEN_HEIGHT = 480;

dialog::dialog(QWidget *parent)
    : QDialog(parent), ui(new Ui::dialog), model(nullptr), clearButton(nullptr), currentEdit(nullptr)
{
    ui->setupUi(this);
    setFixedSize(SCREEN_WIDTH, SCREEN_HEIGHT);

    // 初始账号可见，密码隐藏
    ui->lineEdit_2->setEchoMode(QLineEdit::Normal);
    ui->lineEdit->setEchoMode(QLineEdit::Password);

    // 背景
    const QPixmap background("5.jpg");
    if (!background.isNull()) {
        QPalette pal = palette();
        pal.setBrush(backgroundRole(), background.scaled(size()));
        setPalette(pal);
        setAutoFillBackground(true);
    }

    // 焦点过滤
    ui->lineEdit->installEventFilter(this);
    ui->lineEdit_2->installEventFilter(this);

    setupDatabase();
 //   setupKeypad();
}

dialog::~dialog()
{
    delete model;
    delete ui;
}

bool dialog::eventFilter(QObject *obj, QEvent *event)
{
    if (event->type() == QEvent::FocusIn) {
        if (obj == ui->lineEdit) currentEdit = ui->lineEdit;
        else if (obj == ui->lineEdit_2) currentEdit = ui->lineEdit_2;
    }
    return QDialog::eventFilter(obj, event);
}

void dialog::setupDatabase()
{
    sqlDatabase = QSqlDatabase::addDatabase("QSQLITE");
    sqlDatabase.setDatabaseName("plate.db");
    if (!sqlDatabase.open()) qDebug() << "连接数据库错误" << sqlDatabase.lastError();
    else qDebug() << "连接数据库成功";
    QSqlQuery query(sqlDatabase);
    query.exec("CREATE TABLE IF NOT EXISTS plate (id INTEGER PRIMARY KEY, carNumber VARCHAR(15), time INTEGER)");
    model = new QSqlTableModel(this, sqlDatabase);
    model->setTable("plate");
    model->setEditStrategy(QSqlTableModel::OnFieldChange);
    model->select();
}

void dialog::on_pushButton_released()
{
    const QString username = QString::fromUtf8(qgetenv("PARKING_USERNAME"));
    const QString password = QString::fromUtf8(qgetenv("PARKING_PASSWORD"));
    if (username.isEmpty() || password.isEmpty()) {
        QMessageBox::warning(this, tr("登录配置"), tr("请设置环境变量 PARKING_USERNAME 和 PARKING_PASSWORD，然后重新启动程序。"));
        return;
    }
    if (ui->lineEdit_2->text() == username && ui->lineEdit->text() == password) {
        QMessageBox::information(this, tr("正确"), tr("点击OK进入系统"), QMessageBox::Ok);
        this->hide();
        V4L2 *w = new V4L2;
        w->show();
    } else {
        QMessageBox::warning(this, tr("错误"), tr("账号密码错误，请重新输入"));
        ui->lineEdit->clear();
        ui->lineEdit_2->clear();
    }
}

void dialog::on_checkBox_clicked()
{
    // 切换密码框可见性
    if (ui->checkBox->isChecked()) ui->lineEdit->setEchoMode(QLineEdit::Normal);
    else ui->lineEdit->setEchoMode(QLineEdit::Password);
}

void dialog::on_pushButton_2_released()
{
   currentEdit->insert("1");
}

void dialog::on_pushButton_3_released()
{
   currentEdit->insert("2");
}

void dialog::on_pushButton_4_released()
{
     currentEdit->insert("3");
}

void dialog::on_pushButton_5_released()
{
    currentEdit->insert("4");
}

void dialog::on_pushButton_6_released()
{
    currentEdit->insert("5");
}

void dialog::on_pushButton_7_released()
{
    currentEdit->insert("6");
}

void dialog::on_pushButton_8_released()
{
     currentEdit->insert("7");
}

void dialog::on_pushButton_9_released()
{
    currentEdit->insert("8");
}

void dialog::on_pushButton_10_released()
{
    currentEdit->insert("9");
}

void dialog::on_pushButton_11_released()
{
    currentEdit->insert("0");
}

void dialog::on_pushButton_12_released()
{
    currentEdit->clear();
}
