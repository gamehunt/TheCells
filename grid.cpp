#include "grid.h"

#include <QPoint>
#include <qdebug.h>

Grid::Grid(QSize s, QObject *parent)
    : QObject{parent}
{
    setSize(s);
    setMaxInteractionRadius(100);
    frameCounter = 0;
    frameRate = 60;
    QObject::connect(&stepTimer, &QTimer::timeout, this, &Grid::step);
}

void Grid::setSize(QSize s)
{
    size = s;
}

QSize Grid::getSize() const
{
    return size;
}

void Grid::begin()
{
    stepTimer.start(1000.0 / frameRate);
    markUpdated();
}

void Grid::setUpdateRate(int updateRate)
{
    frameRate = updateRate;
    if(isRunning()) {
        stop();
        begin();
    }
}

void Grid::stop()
{
    stepTimer.stop();
    markUpdated();
}

void Grid::step()
{
#pragma omp parallel
{
    applyRules();
    doStep();
}

    frameCounter++;
    if(frameCounter > frameRate) {
        frameCounter = 0;
    }

    markUpdated();
}

void Grid::applyRules()
{
    QVector<QVector<QVector<Cell*>>> grid;
    grid.resize(gridSize.width());
    for(int i = 0; i < gridSize.width(); i++) {
        grid[i].resize(gridSize.height(), {});
    }

#pragma omp for
    for(auto c: cells) {
        int cx = c->getPosition().x() / cellSize;
        int cy = c->getPosition().y() / cellSize;
        grid[cx][cy].push_back(c);
    }

#pragma omp for
    for(auto c: cells) {
        int cx = c->getPosition().x() / cellSize;
        int cy = c->getPosition().y() / cellSize;

        for(auto neibourgh : grid[cx][cy]) {
            if(neibourgh == c) {
                continue;
            }

            float dist = QVector2D(c->getPosition())
                             .distanceToPoint(QVector2D(neibourgh->getPosition()));
            if (dist > c->getMinInteractionRadius() && dist < c->getMaxInteractionRadius()) {
                c->affect(neibourgh);
            }
        }
    }
}

void Grid::doStep()
{
#pragma omp for
    for(auto c: cells) {
        auto newPos = correctPosition(c->getPosition() + c->getImpulse().toPointF());
        c->setPosition(newPos);
        c->setImpulse(c->getImpulse() * 0.7);
    }
}

QPointF Grid::correctPosition(QPointF pos)
{
    if(pos.x() < 0) {
        pos.setX(0);
    } else if(pos.x() > size.width()) {
        pos.setX(size.width() - 1);
    }

    if(pos.y() < 0) {
        pos.setY(0);
    } else if(pos.y() > size.height()) {
        pos.setY(size.height() - 1);
    }

    return pos;
}

float Grid::getMaxInteractionRadius() const
{
    return maxInteractionRadius;
}

QVector<Cell*> Grid::getCells() const
{
    return cells;
}

void Grid::markUpdated()
{
    emit updated();
}

bool Grid::isRunning() const
{
    return stepTimer.isActive();
}

int Grid::getFrameCount() const
{
    return frameCounter;
}

int Grid::getUpdateRate() const
{
    return frameRate;
}

void Grid::addCell(Cell* c)
{
    c->setParent(this);
    cells.push_back(c);
}

#define MAX(a, b) ((a > b) ? (a) : (b))
void Grid::setMaxInteractionRadius(float v)
{
    maxInteractionRadius = v;
    cellSize = (int) std::ceil(maxInteractionRadius);
    gridSize = size / cellSize;
    gridSize += QSize(1, 1);
}
