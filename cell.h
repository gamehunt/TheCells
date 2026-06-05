#ifndef CELL_H
#define CELL_H

#include <QObject>
#include <QPainter>
#include <QVector2D>

class Grid;
class Cell : public QObject
{
    Q_OBJECT
public:
    Cell(QPointF pos, QObject *parent = nullptr);

    virtual void draw(QPainter& painter, const QRect& rect) = 0;
    virtual void affect(Cell* other) = 0;

    QVector2D getImpulse() const;
    void setImpulse(QVector2D newImpulse);
    void addImpulse(QVector2D newImpulse);

    QPointF getPosition() const;
    void setPosition(const QPointF &newPosition);

    float getMinInteractionRadius() const;
    void setMinInteractionRadius(float newMinInteractionRadius);
    float getMaxInteractionRadius() const;
    void setMaxInteractionRadius(float newMaxInteractionRadius);

protected:
    QVector2D impulse;
    QPointF position;
    float minInteractionRadius, maxInteractionRadius;
};

#endif // CELL_H
