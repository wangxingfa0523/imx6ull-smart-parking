#include "img.h"
#include <QDebug>
img::img()
{

}
//转换格式（byte有base64编码：传输8Bit字节码的编码方式之一）
QByteArray img ::ImagetoBase(QImage Img)
{


//    QImage Image(ImgPath);

    QByteArray byte;
    QBuffer buf(&byte); //用QbyteArray构造buf
    buf.open(QIODevice::WriteOnly);
    Img.save(&buf,"JPG");
    QByteArray base64=byte.toBase64();


    QTextCodec *codec =QTextCodec::codecForName("UTF-8");

    //对图片urlencode 统一资源标识符
    QByteArray ImageData = codec->fromUnicode(base64).toPercentEncoding();

    return ImageData;

}
