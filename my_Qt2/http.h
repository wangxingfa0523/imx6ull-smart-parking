#ifndef HTTP_H
#define HTTP_H

#include <QString>
#include <QByteArray>
#include <QNetworkAccessManager> //发送请求动作
#include <QNetworkReply> //回复请求的内容
#include <QNetworkRequest> //发送请求的内容
#include <QMapIterator>
#include <QEventLoop>
#include <QObject>



class http:public QObject
{
    Q_OBJECT
public:
    http();
static bool post_sync(QString Url,QMap<QString,QString>header,QByteArray &requestData,QByteArray &replyData);

};

#endif // HTTP_H
