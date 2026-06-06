#ifndef GRID_H
#define GRID_H

#include <QObject>
#include <QSize>
#include <QTimer>
#include <QPair>
#include <cell.h>

class Grid : public QObject
{
    Q_OBJECT
public:
    explicit Grid(QSize s = QSize(1000, 1000), QObject *parent = nullptr);

    void  setSize(QSize);
    QSize getSize() const;

    void markUpdated();
    bool isRunning() const;
    int  getFrameCount() const;
    int  getUpdateRate() const;

    void addCell(Cell*);

    QVector<Cell*> getCells() const;
    void clearCells();

    float getFriction() const;
    float getMaxInteractionRadius() const;
    float getForceMultiplier() const;
    float getRepelMultiplier() const;
    float getWallRepel() const;

public slots:
    void begin();
    void stop();
    void step();

    void setUpdateRate(int updateRate); //in Hz
    void setFriction(float newFriction);
    void setForceMultiplier(float force);
    void setRepelMultiplier(float repel);
    void setWallRepel(float wallRepel);

signals:
    void updated();

private:
    void applyRules();
    void doStep();

    void tryMove(Cell* cell);

    QSize size;
    QSize gridSize;
    int cellSize;
    QVector<Cell*> cells;
    QVector<QVector<QVector<Cell*>>> grid;

    QTimer stepTimer;

    int frameRate;
    int frameCounter;
    float friction, force, repel, wallRepel;
};

#endif // GRID_H
