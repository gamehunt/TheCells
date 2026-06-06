#include "grid.h"

#include <QPoint>
#include <qdebug.h>

#define MAX_INTERACTION_RADIUS 150

Grid::Grid(QSize s, QObject *parent)
    : QObject{parent}
{
    cellSize = 150;
    setSize(s);
    frameCounter = 0;
    frameRate = 60;
    friction = 0.3;
    force = 1.0;
    repel = 1.0;
    QObject::connect(&stepTimer, &QTimer::timeout, this, &Grid::step);
}

void Grid::setSize(QSize s)
{
    size = s;
    gridSize = size / cellSize + QSize(1, 1);
    grid.resize(gridSize.width());
    for(int i = 0; i < gridSize.width(); i++) {
        grid[i].resize(gridSize.height());
    }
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
    applyRules();
    doStep();

    frameCounter++;
    if(frameCounter > frameRate) {
        frameCounter = 0;
    }

    markUpdated();
}

void Grid::applyRules()
{
    for(int i = 0; i < gridSize.width(); i++) {
        for(int j = 0; j < gridSize.height(); j++) {
            grid[i][j].clear();
        }
    }

    for(auto c: cells) {
        int cx = c->getPosition().x() / cellSize;
        int cy = c->getPosition().y() / cellSize;
        assert(cx < gridSize.width() && cy < gridSize.height());
        grid[cx][cy].push_back(c);
    }

    int nxo[] = {-1, 0, 1};
    int nyo[] = {-1, 0, 1};
    for(auto c: cells) {
        int cx = c->getPosition().x() / cellSize;
        int cy = c->getPosition().y() / cellSize;

        for(int onx: nxo) {
            for(int ony: nyo) {
                int nx = cx + onx;
                int ny = cy + ony;
                if (nx < 0 || nx >= gridSize.width() ||
                    ny < 0 || ny >= gridSize.height()) {
                    continue;
                }
                for(auto neibourgh : grid[nx][ny]) {
                    if(neibourgh == c) {
                        continue;
                    }
                    c->affect(this, neibourgh);
                }
            }
        }
    }
}

void Grid::doStep()
{
//#pragma omp parallel for
    for(auto c: cells) {
        tryMove(c);
    }
}

void Grid::tryMove(Cell *cell)
{
    QVector2D vel = cell->getImpulse() * (1 - friction);
    QPointF   pos = cell->getPosition() + vel.toPointF();

    if(pos.x() < 0 || pos.x() >= size.width()) {
        pos.rx() -= vel.toPointF().x();
        vel.setX(vel.x() * -wallRepel);
    }

    if(pos.y() < 0 || pos.y() >= size.height()) {
        pos.ry() -= vel.toPointF().y();
        vel.setY(vel.y() * -wallRepel);
    }

    cell->setPosition(pos);
    cell->setImpulse(vel);
}

void Grid::setFriction(float newFriction)
{
    friction = newFriction;
}

void Grid::setForceMultiplier(float f)
{
    force = f;
}

void Grid::setRepelMultiplier(float r)
{
    repel = r;
}

void Grid::setWallRepel(float wr) {
    wallRepel = wr;
}

float Grid::getForceMultiplier() const
{
    return force;
}

float Grid::getRepelMultiplier() const
{
    return repel;
}

float Grid::getWallRepel() const {
    return wallRepel;
}

QVector<Cell*> Grid::getCells() const
{
    return cells;
}

void Grid::clearCells()
{
    for(auto c: cells) {
        delete c;
    }
    cells.clear();
}

float Grid::getFriction() const
{
    return friction;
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
