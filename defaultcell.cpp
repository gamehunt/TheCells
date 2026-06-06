#include "defaultcell.h"

#include <QVector2D>
#include <grid.h>
#include <qdebug.h>
#include <algorithm>

DefaultCell::DefaultCell(int c, QPointF pos, QObject *parent) : Cell{pos, parent}
{
    color = c;
}

void DefaultCell::setColor(int c)
{
    color = c;
}

int DefaultCell::getColor() const {
    return color;
}

DefaultCellProperties DefaultCell::properties;
DefaultCellProperties &DefaultCell::getProperties()
{
    return properties;
}

void DefaultCellProperties::setInteractionRuleMatrix(QVector<QVector<float> > rules)
{
    interactionRules = rules;
}

void DefaultCellProperties::setInteractionRadiusesMatrix(QVector<QVector<QPair<float, float> > > rules)
{
    interactionRadiuses = rules;
}

DefaultCellProperties::DefaultCellProperties()
{

}

void DefaultCellProperties::randomize(int colorAmount)
{
    interactionRules.clear();
    interactionRadiuses.clear();
    colorDefinitions.clear();

    for(int i = 0; i < colorAmount; i++) {
        colorDefinitions.insert(i, QColor(rand()%255, rand()%255, rand()%255));
        qDebug() << i << " --> " << colorDefinitions[i];
    }

    for(int i = 0; i < colorAmount; i++) {
        interactionRules.push_back(QVector<float>(colorAmount, 0));
        QDebug dbg = qDebug();
        for(int j = 0; j < colorAmount; j++) {
            interactionRules[i][j] = -1.0 + (2.0 * std::rand() / RAND_MAX);
            dbg << interactionRules[i][j];
        }
    }

    for(int i = 0; i < colorAmount; i++) {
        interactionRadiuses.push_back(QVector<QPair<float, float>>(colorAmount, {0, 0}));
        QDebug dbg = qDebug();
        for(int j = 0; j < colorAmount; j++) {
            interactionRadiuses[i][j].first = 30.0f + 30.0f * std::rand() / (float) RAND_MAX;
            interactionRadiuses[i][j].second = 90.0f + 60.0f * std::rand() / (float) RAND_MAX;
            dbg << "(" << interactionRadiuses[i][j].first  << "," << interactionRadiuses[i][j].second  << ")";
        }
    }
}

void DefaultCellProperties::setColorDefinitions(QMap<int, QColor> colors)
{
    colorDefinitions = colors;
}

QVector<QVector<float> > DefaultCellProperties::getInteractionRules() const
{
    return interactionRules;
}

QVector<QVector<QPair<float, float> > > DefaultCellProperties::getInteractionRadiuses() const
{
    return interactionRadiuses;
}

QMap<int, QColor> DefaultCellProperties::getColorDefinitions() const
{
    return colorDefinitions;
}

void DefaultCell::draw(QPainter &painter, const QRect& rect)
{
    painter.setBrush(properties.getColorDefinitions().value(color));
    painter.drawEllipse(rect);
}

void DefaultCell::affect(Grid* grid, Cell* other)
{
    DefaultCell* dCell = dynamic_cast<DefaultCell*>(other);
    if(!dCell) {
        return;
    }

    QVector2D diff = QVector2D(dCell->getPosition() - position);
    QVector2D dir  = diff.normalized();

    float dist = diff.length();
    auto [minRadius, maxRadius] = properties.getInteractionRadiuses().at(dCell->getColor())[color];
    float interactionMultiplier = properties.getInteractionRules().at(dCell->getColor())[color];

    if (dist < minRadius) {
        assert((grid->getRepelMultiplier() * (dist / minRadius - 1)) < 0);
        dCell->addImpulse(-dir * (grid->getRepelMultiplier() * (dist / minRadius - 1)));
    } else if (dist < maxRadius) {
        float mid   = (maxRadius - minRadius) / 2;
        float slope = interactionMultiplier / (mid - minRadius);
        dCell->addImpulse(-dir * (-(slope * fabs(dist - mid)) + interactionMultiplier) * grid->getForceMultiplier());
    }
}

