#ifndef AI_ALL_H
#define AI_ALL_H

#include <QJsonObject>
#include <QJsonDocument>
#include <QDebug>
#include "http.h"

class ai_all
{
public:
    ai_all();
    static bool isConfigured();
    QString getLicense_plate(QImage Img);
};

#endif // AI_ALL_H
