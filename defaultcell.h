#ifndef DEFAULTCELL_H
#define DEFAULTCELL_H

#include "cell.h"

#include <QMap>

class DefaultCell : public Cell
{
public:
    DefaultCell(int color, QPointF pos, QObject *parent = nullptr);

    void setColor(int color);
    int  getColor() const;

    static void setRuleMatrix(QVector<QVector<float>> rules);
    static void setColorDefinitions(QMap<int, QColor> colors);

    // Cell interface
public:
    void draw(QPainter &painter, const QRect& rect);
    void affect(Cell* other);

private:
    static QVector<QVector<float>> rules;
    static QMap<int, QColor> colorDefinitions;

    int color;
};

#endif // DEFAULTCELL_H
