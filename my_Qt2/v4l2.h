#ifndef V4L2_H
#define V4L2_H

#include "ui_v4l2.h"
#include <QWidget>
#include <QUdpSocket>
#include <QLabel>
#include <QPushButton>
#include <QThread>
#include <QDebug>
#include "dialog.h"
#include "ai_all.h"
#include <QTimer>
#include "plate.h"
#include "ui_plate.h"
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlTableModel>
#include <QSqlError>
#include <QMessageBox>

class AiThread;

namespace Ui {
class V4L2;
}

class V4L2 : public QWidget
{
    Q_OBJECT

public:
    explicit V4L2(QWidget *parent = nullptr);
    ~V4L2();

    char SaveFlag;     //拍照标志位    0未拍  1已拍

private:
    /* 用于接收数据 */
    QUdpSocket *udpSocket;
    void resizeEvent(QResizeEvent *event) override;

    AiThread *aiThread;



private slots:
    /* 图像更新 */
    void videoUpdate();

    void on_pushButton1_clicked();

    void on_pushButton1_2_released();

    void on_pushButton1_3_released();

    void updateTextEditSlot(const QString &text);  //用来更新UI

    void on_pushButton1_4_released();

    void on_pushButton_released();

public slots:
    void showtimeSlot();
    void showCarONSlot(const QString &message);  //用于显示弹窗
    void showCarOFFSlot(const QString &title, const QString &message);
    void showCarNONESlot(void);  // 用于显示进入弹窗

private:
    Ui::V4L2 *ui;

    QSqlDatabase sqlDatabase;
    QSqlTableModel *model;
};

//利用线程进行识别
class AiThread : public QThread
{
    Q_OBJECT
public:
    // 构造函数，接受 filePath 参数
    explicit AiThread(const QString& path, QWidget *parent = nullptr)
        : QThread(parent), filePath(path)  // 初始化成员变量
    {
    }

    ~AiThread() {}

signals:
    void updateTextEdit(const QString &text);  // 信号：更新UI的文本
    void showCarNONE(void);  // 用于显示进入弹窗
    void showCarON(const QString &message);  // 用于显示进入弹窗
    void showCarOFF(const QString &title, const QString &message);

public:
    qint64 secs;  // 停放时长，单位为秒

protected:
    void run() override {
        qDebug() << "线程开启";
        ai_all getnum;
        QImage image;
        if (!image.load(filePath)) {
            qDebug() << "图片加载失败：" << filePath;
            return;
        }

        QString num = getnum.getLicense_plate(image);
        if (num.isEmpty()) {
            qDebug() << "没有识别到车牌";
            emit showCarNONE();
            emit updateTextEdit(num);
            return;
        }
        qDebug() << "识别到车牌：" << num;
        // 线程唯一连接名
        QString connName = "conn_" + QString::number((quintptr)QThread::currentThreadId());
        QSqlDatabase db = QSqlDatabase::addDatabase("QSQLITE", connName);
        db.setDatabaseName("plate.db");

        if (!db.open()) {
            qDebug() << "数据库打开失败：" << db.lastError().text();
            return;
        }

        QSqlQuery query(db);
        // 先查找是否存在该车牌
        query.prepare("SELECT time FROM plate WHERE carNumber = :num");
        query.bindValue(":num", num);
        if (!query.exec()) {
            qDebug() << "查询失败：" << query.lastError().text();
        } else if (query.next()) {
            // 车牌已存在，读取原来记录的时间
            QString oldTimeStr = query.value(0).toString();
            QDateTime oldDT = QDateTime::fromString(oldTimeStr, "yyyy-MM-dd HH:mm:ss");
            QDateTime nowDT = QDateTime::currentDateTime();

            // 计算停放时长（秒数差）
            secs = oldDT.secsTo(nowDT);
            qint64 h = secs / 3600;
            qint64 m = (secs % 3600) / 60;
            qint64 s = secs % 60;
            qDebug() << "车牌" << num << "停了"<< h << "时" << m << "分" << s << "秒";
            // 删除原记录
            QSqlQuery del(db);
            del.prepare("DELETE FROM plate WHERE carNumber = :num");
            del.bindValue(":num", num);
            if (!del.exec()) {
                qDebug() << "删除记录失败：" << del.lastError().text();
            } else {
                qDebug() << "已删除车牌" << num << "的记录";
                // 获取当前时间
                QDateTime nowDT = QDateTime::currentDateTime();
                QString formattedTime = nowDT.toString("yyyy-MM-dd HH:mm:ss");

                // 构造时长字符串
                QString duration = QString("%1时%2分%3秒").arg(h).arg(m).arg(s);

                // 计算费用（每分钟0.2元，不足1分钟按1分钟算）
                qint64 minutes = (secs + 59) / 60;  // 向上取整
                double cost = minutes * 0.2;
                QString costStr = QString::number(cost, 'f', 2);  // 保留两位小数
                // 弹窗标题
                QString title = "收费：" + costStr + "元";
                // 弹窗内容
                QString message = "车牌 " + num + " 的记录已删除！ 删除时间：" + formattedTime +
                                  "，停车时长：" + duration +
                                  "，应收费：" + costStr + "元";

                // 发射信号
                emit showCarOFF(title, message);
            }
        }
        else
        {
            // 车牌不存在，插入新记录
            QDateTime nowDT = QDateTime::currentDateTime();
            QString formattedTime = nowDT.toString("yyyy-MM-dd HH:mm:ss");

            QSqlQuery ins(db);
            ins.prepare("INSERT INTO plate (carNumber, time) VALUES (:num, :timeStr)");
            ins.bindValue(":num", num);
            ins.bindValue(":timeStr", formattedTime);
            if (!ins.exec())
            {
                qDebug() << "插入失败：" << ins.lastError().text();
            }
            else
            {
                qDebug() << "插入成功，记录时间：" << formattedTime;
                // 获取当前时间
                QDateTime nowDT = QDateTime::currentDateTime();
                QString formattedTime = nowDT.toString("yyyy-MM-dd HH:mm:ss");
                emit showCarON("车牌 " + num + " 已进入停车场！ 进入时间：" + formattedTime);  // 发射信号，通知主线程显示弹窗
            }
        }

        db.close();
        QSqlDatabase::removeDatabase(connName);

        emit updateTextEdit(num);
        qDebug() << "线程结束";
    }


private:
    QString filePath;  // 用来保存传入的文件路径
};



#endif // V4L2_H






