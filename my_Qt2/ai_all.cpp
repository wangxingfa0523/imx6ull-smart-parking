#include "ai_all.h"
#include "img.h"

ai_all::ai_all()
{

}

bool ai_all::isConfigured()
{
    return !qgetenv("BAIDU_OCR_API_KEY").isEmpty() && !qgetenv("BAIDU_OCR_SECRET_KEY").isEmpty();
}

QString ai_all::getLicense_plate(QImage Img)
{
    const QString baiduTokenUrl = "https://aip.baidubce.com/oauth/2.0/token?grant_type=client_credentials&client_id=%1&client_secret=%2&";
    if (!isConfigured()) {
        return QString();
    }
    const QString client_id = QString::fromLatin1(qgetenv("BAIDU_OCR_API_KEY").toPercentEncoding());
    const QString client_secret = QString::fromLatin1(qgetenv("BAIDU_OCR_SECRET_KEY").toPercentEncoding());
    const QString baiduImgUrl ="https://aip.baidubce.com/rest/2.0/ocr/v1/license_plate?access_token=%1";


    qDebug()<<"qDebug getLicese_plate start";
    QByteArray Image = img::ImagetoBase(Img);

    QByteArray imgData ="image="+Image; //请求的数据


    QByteArray replyData;       //用来保存函数回复的数据

    QString url = QString(baiduTokenUrl).arg(client_id).arg(client_secret);

    QMap<QString,QString>header;   //封装头部信息 map容器 提供一对一的键值对
    header.insert(QString("Content-Type"),QString("application/x-www-form-urlencoded"));

    QString access_token;
    bool ret = http::post_sync(url,header,imgData,replyData);//获取access_token  鉴权认证机制
    if(ret)
    {

        QJsonObject obj = QJsonDocument::fromJson(replyData).object();
        access_token=obj.value("access_token").toString();

    }

    if (access_token.isEmpty()) {
        return QString();
    }
    replyData.clear();
    QString name;
    QString imgUrl =baiduImgUrl.arg(access_token);
    ret = http::post_sync(imgUrl,header,imgData,replyData);//获取图片数据
    if(ret)
    {
        QJsonObject obj = QJsonDocument::fromJson(replyData).object();

        QJsonValue val = obj.value("words_result");



        name =val.toObject().value("number").toString();


    }

    qDebug()<<"qDebug getLicese_plate end";

    return name;
}
