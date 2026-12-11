#include "http.h"

//http::http()
//{

//}

bool http::post_sync(QString Url, QMap<QString, QString> header, QByteArray &requestData, QByteArray &replyData)
{
    QNetworkAccessManager manager; // 发送请求的动作
    QNetworkRequest request;   //请求的内容 包含头和url
    request.setUrl(Url); //将url加进请求的内容
    QMapIterator<QString,QString> it(header);//将头加进去 头部在map容器中需要遍历加入
    while(it.hasNext())
    {
        it.next();
        request.setRawHeader(it.key().toLatin1(),it.value().toLatin1());
    }
    QNetworkReply *reply = manager.post(request,requestData); //发送请求
    QEventLoop l; //死循环接收回复的数据
    connect(reply,&QNetworkReply::finished,&l,&QEventLoop::quit);
    l.exec();

    if((reply !=NULL) && (reply->error() == QNetworkReply::NoError))
    {
        replyData = reply->readAll();
        return true;
    }else
    {
        return false;
    }

}
