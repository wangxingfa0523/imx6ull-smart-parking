#ifndef IMG_H
#define IMG_H

#include <QString>
#include <QByteArray> //转换格式
#include <QImage>
#include <QBuffer>
#include <QTextCodec> //字符串和字节流之间的相互转换

class img
{
public:
    img();
    static QByteArray ImagetoBase(QImage Img);//定义为静态 主界面可以直接通过类调用
};

#endif // IMG_H
