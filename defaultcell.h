#ifndef DEFAULTCELL_H
#define DEFAULTCELL_H

#include "cell.h"

#include <QMap>

class DefaultCellProperties : public QObject {
    Q_OBJECT
public:
    DefaultCellProperties();

    QVector<QVector<float> > getInteractionRules() const;
    QVector<QVector<QPair<float, float> > > getInteractionRadiuses() const;
    QMap<int, QColor> getColorDefinitions() const;

public slots:
    void randomize(int colorAmount);

    void setInteractionRuleMatrix(QVector<QVector<float>> rules);
    void setInteractionRadiusesMatrix(QVector<QVector<QPair<float, float>>> rules);
    void setColorDefinitions(QMap<int, QColor> colors);

private:
    QVector<QVector<float>> interactionRules;
    QVector<QVector<QPair<float, float>>> interactionRadiuses;
    QMap<int, QColor> colorDefinitions;
};

class DefaultCell : public Cell
{
public:

    DefaultCell(int color, QPointF pos, QObject *parent = nullptr);

    void setColor(int color);
    int  getColor() const;

    static DefaultCellProperties& getProperties();

    // Cell interface
public:
    void draw(QPainter &painter, const QRect& rect);
    void affect(Grid* grid,Cell* other);

private:
    static DefaultCellProperties properties;

    int color;
};

#endif // DEFAULTCELL_H
