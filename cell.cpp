#include "cell.h"
#include <qdebug.h>

Cell::Cell(QPointF pos, QObject *parent)
    : QObject{parent}
{
    position = pos;
    impulse = QVector2D();
}

Cell::~Cell()
{

}

QVector2D Cell::getImpulse() const
{
    return impulse;
}

void Cell::setImpulse(QVector2D newImpulse)
{
    impulse = newImpulse;
}

void Cell::addImpulse(QVector2D newImpulse)
{
    impulse += newImpulse;
}

QPointF Cell::getPosition() const
{
    return position;
}

void Cell::setPosition(const QPointF &newPosition)
{
    position = newPosition;
}