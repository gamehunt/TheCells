#include "defaultcell.h"

#include <QVector2D>
#include <grid.h>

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

QVector<QVector<float>> DefaultCell::rules;
void DefaultCell::setRuleMatrix(QVector<QVector<float>> r)
{
    rules = r;
}

QMap<int, QColor> DefaultCell::colorDefinitions = {{0, Qt::red}, {1, Qt::blue}, {2, Qt::green}};
void DefaultCell::setColorDefinitions(QMap<int, QColor> colors)
{
    colorDefinitions = colors;
}

void DefaultCell::draw(QPainter &painter, const QRect& rect)
{
    switch(color) {
    case 0:
        painter.setBrush(Qt::red);
        break;
    case 1:
        painter.setBrush(Qt::blue);
        break;
    case 2:
        painter.setBrush(Qt::green);
        break;
    }
    rect.marginsAdded(QMargins(maxInteractionRadius / 4, maxInteractionRadius / 4,
                              maxInteractionRadius / 4, maxInteractionRadius / 4));
    painter.drawEllipse(rect);
}

void DefaultCell::affect(Cell* other)
{
    DefaultCell* dCell = dynamic_cast<DefaultCell*>(other);
    if(!dCell) {
        return;
    }

    QVector2D dir = QVector2D(dCell->getPosition() - position).normalized();
    dCell->addImpulse(dir * rules[dCell->getColor()][color]);
}

