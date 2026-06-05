#include "cell.h"

Cell::Cell(QPointF pos, QObject *parent)
    : QObject{parent}
{
    position = pos;
    minInteractionRadius = 1;
    maxInteractionRadius = 100;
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

float Cell::getMinInteractionRadius() const
{
    return minInteractionRadius;
}

void Cell::setMinInteractionRadius(float newMinInteractionRadius)
{
    minInteractionRadius = newMinInteractionRadius;
}

float Cell::getMaxInteractionRadius() const
{
    return maxInteractionRadius;
}

void Cell::setMaxInteractionRadius(float newMaxInteractionRadius)
{
    maxInteractionRadius = newMaxInteractionRadius;
}