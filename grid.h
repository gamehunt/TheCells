#ifndef GRID_H
#define GRID_H

#include <QObject>
#include <QSize>
#include <QTimer>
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
    void setMaxInteractionRadius(float);
    QVector<Cell*> getCells() const;

    float getMaxInteractionRadius() const;

public slots:
    void begin();
    void stop();
    void step();

    void setUpdateRate(int updateRate); //in Hz

signals:
    void updated();

private:
    void applyRules();
    void doStep();

    QPointF correctPosition(QPointF pos);

    QSize size;
    QSize gridSize;
    int cellSize;
    QVector<Cell*> cells;

    QTimer stepTimer;
    int frameRate;
    int frameCounter;
    float maxInteractionRadius;
};

#endif // GRID_H
