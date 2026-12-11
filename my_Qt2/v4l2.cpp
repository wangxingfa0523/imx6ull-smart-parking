#include "v4l2.h"

#include <QDir>
#include <QFileDialog>

V4L2::V4L2(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::V4L2)
{
    ui->setupUi(this);
    if (!ai_all::isConfigured()) {
        ui->pushButton1_2->setEnabled(false);
        ui->pushButton1_3->setEnabled(false);
        QMessageBox::warning(this, tr("车牌识别配置"),
                             tr("要启用测试和登记，请设置环境变量 BAIDU_OCR_API_KEY 和 BAIDU_OCR_SECRET_KEY，然后重新启动程序。"));
    }

    // 获取数据库连接（因为之前已经添加过，直接用 connection name）
    if (QSqlDatabase::contains("qt_sql_default_connection")) {
        sqlDatabase = QSqlDatabase::database("qt_sql_default_connection");
    } else {
        sqlDatabase = QSqlDatabase::addDatabase("QSQLITE");
        sqlDatabase.setDatabaseName("plate.db");
        sqlDatabase.open();  //打开数据库连接
    }

    SaveFlag = 0;
    /* 设置背景颜色为黑色 */
    QColor color = QColor(Qt::black);
    QPalette p;
    p.setColor(QPalette::Window, color);
    this->setPalette(p);

    udpSocket = new QUdpSocket(this);
    /* 绑定端口号 */
    udpSocket->bind(QHostAddress::Any, 8888);

    ui->pushButton1->setStyleSheet("font-size: 20px; font-weight: bold;");

    ui->videoLabel->setText("未获取到图像数据");
    ui->videoLabel->setStyleSheet("QWidget {color: white;}");
    ui->videoLabel->setAlignment(Qt::AlignCenter);
    connect(udpSocket, SIGNAL(readyRead()), this , SLOT(videoUpdate()));

    //创建定时器，用于显示当前实时时间
    QTimer *timer_calender;
    timer_calender = new QTimer(this);
    timer_calender->start(1000);        //设置1s进入一次
    connect(timer_calender, SIGNAL(timeout()), this , SLOT(showtimeSlot()));

    /* 信号槽连接 */
    connect(ui->pushButton1, SIGNAL(clicked()), this, SLOT(videoUpdate()));

    //创建线程
    //aiThread = new AiThread(this);
    // 连接信号和槽
    //connect(aiThread, &AiThread::updateTextEdit, this, &V4L2::updateTextEditSlot);
}

V4L2::~V4L2()
{
    delete ui;
}

void V4L2::resizeEvent(QResizeEvent *event)
{
    Q_UNUSED(event)
    ui->videoLabel->move((this->width() - 640) / 2, (this->height() - 480) / 2);
}

void V4L2::videoUpdate()
{
    QByteArray datagram;

    // 数据大小重置
    datagram.resize(udpSocket->pendingDatagramSize());

    // 数据存放到datagram中
    udpSocket->readDatagram(datagram.data(), datagram.size());

    QByteArray decryptedByte;
    decryptedByte = QByteArray::fromBase64(datagram.data());

    QImage image;
    image.loadFromData(decryptedByte);

    if (!image.isNull()) {
         qDebug() << "mirrored picture ok!!";
        // 左右反转图像（水平翻转）
        image = image.mirrored(true, false);  // true 表示反转 X 轴（水平翻转），false 表示不反转 Y 轴
        // 显示图像
        ui->videoLabel->setPixmap(QPixmap::fromImage(image));
    }
    if (SaveFlag != 0)
    {
        SaveFlag = 0;
        QDir workDir = QDir::current();
        const QString timeString = QDateTime::currentDateTime().toString("yyyy-MM-dd_hh-mm-ss-zzz");
        const QString filePath = workDir.filePath(QString("captures/%1.jpg").arg(timeString));
        if (!workDir.mkpath("captures") || !image.save(filePath, "jpg", 100)) {
            QMessageBox::warning(this, tr("抓拍失败"), tr("无法保存抓拍图像，请检查图像和工作目录的写入权限。"));
            return;
        }
        // 创建并启动线程，传递文件路径
        aiThread = new AiThread(filePath);  // 使用带参数的构造函数
        connect(aiThread, &AiThread::updateTextEdit, this, &V4L2::updateTextEditSlot);
        connect(aiThread, &AiThread::showCarON, this, &V4L2::showCarONSlot);  // 连接弹窗显示信号
        connect(aiThread, &AiThread::showCarOFF, this, &V4L2::showCarOFFSlot);  // 连接弹窗显示信号
        connect(aiThread, &AiThread::showCarNONE, this, &V4L2::showCarNONESlot);  // 连接弹窗显示信号
        aiThread->start();
    }
}

void V4L2::on_pushButton1_clicked()
{
    this->hide();
    dialog *w = new dialog;
    w->show();
    delete this; // 删除当前 V4L2 窗口实例，确保重新创建时能正常工作
}

void V4L2::on_pushButton1_2_released()
{
    const QString filePath = QFileDialog::getOpenFileName(this, tr("选择车牌图片"), QString(),
                                                          tr("图片 (*.jpg *.jpeg *.png *.bmp);;所有文件 (*)"));
    if (filePath.isEmpty()) {
        return;
    }
    const QImage image(filePath);
    if (image.isNull()) {
        QMessageBox::warning(this, tr("读取失败"), tr("无法读取所选图片。"));
        return;
    }
    ai_all recognizer;
    ui->textEdit->setText(recognizer.getLicense_plate(image));
}

void V4L2::on_pushButton1_3_released()
{
    qDebug() << "Save picture success!!!";
    SaveFlag = 1;   //拍照标志位
}

void V4L2::updateTextEditSlot(const QString &text)
{
    // 在主线程中更新 UI
    ui->textEdit->setText(text);  // 更新 textEdit 显示车牌号
}


void V4L2::showtimeSlot()
{
    QDateTime Time = QDateTime::currentDateTime();
    QString time = Time.toString("yyyy-MM-dd/hh:mm:ss");
    ui->timelabel->setText(time);
    // 设置字体大小和颜色
    ui->timelabel->setStyleSheet("font-size: 20px; color: red;");
    qDebug() << "当前时间为:" << time;
}

void V4L2::showCarONSlot(const QString &message)
{
    // 弹出消息框
    QMessageBox::information(this, "提示(每分钟0.2元，不足一分钟按一分钟算)", message);
}

void V4L2::showCarOFFSlot(const QString &title, const QString &message)
{
    QMessageBox::information(this, title, message);
}

void V4L2::showCarNONESlot()
{
    QMessageBox::information(this, "提示", "没有识别到车辆");    // 弹出消息框
}

void V4L2::on_pushButton1_4_released()
{
    this->hide();
    plate *w = new plate;
    w->show();
    delete this; // 删除当前窗口实例，确保重新创建时能正常工作
}

void V4L2::on_pushButton_released()
{
    /* 由udpSocket以广播的形式传输数据，端口号为8888 */
    udpSocket->writeDatagram("1", 1, QHostAddress::Broadcast, 9999);
    QThread::msleep(300);
    udpSocket->writeDatagram("0", 1, QHostAddress::Broadcast, 9999);
}
