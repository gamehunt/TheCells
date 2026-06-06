#ifndef VIEWPORTWIDGET_H
#define VIEWPORTWIDGET_H

#include <QVector2D>
#include <QWidget>
#include <grid.h>

class ViewportWidget : public QWidget
{
    Q_OBJECT
public:
    explicit ViewportWidget(QWidget *parent = nullptr);

    void  setGrid(Grid* grid);
    Grid* getGrid();

public slots:
    void setBaseCellSize(int size);

protected:
    void paintEvent(QPaintEvent* event) override;
    void paintCells(QPainter& painter, const QRect& rect);
    void paintLabels(QPainter& painter, const QRect& rect);

    void mousePressEvent(QMouseEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;

    void wheelEvent(QWheelEvent* event) override;

signals:
    void offsetChanged(const QPoint& offset);
    void scaleChanged(int scale);

protected slots:
    void handleGridUpdate();

private:
    QPoint moveStartPoint;
    QPoint offset;
    float  scale;
    int cellSize;

    Grid* grid;
};

#endif // VIEWPORTWIDGET_H
