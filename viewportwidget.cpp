#include "viewportwidget.h"

#include <QPaintEvent>
#include <QPainter>

#define MIN_ZOOM 0.1
#define MAX_ZOOM 4
#define ZOOM_STEP 0.1

ViewportWidget::ViewportWidget(QWidget *parent)
    : QWidget{parent}
{
    offset = QPoint(0, 0);
    scale = 1;
    grid = nullptr;
    cellSize = 8;
}

void ViewportWidget::setGrid(Grid *g)
{
    g->setParent(this);
    grid = g;
    QObject::connect(grid, &Grid::updated, this, &ViewportWidget::handleGridUpdate);
}

Grid *ViewportWidget::getGrid()
{
    return grid;
}

void ViewportWidget::setBaseCellSize(int size)
{
    cellSize = size;
    repaint();
}

void ViewportWidget::paintCells(QPainter& painter, const QRect& rect) {
    if(!grid) {
        return;
    }

    for(auto cell : grid->getCells()) {
        QRect cellRect(offset.x() + cell->getPosition().x() * scale,
                       offset.y() + cell->getPosition().y() * scale,
                       cellSize * scale, cellSize * scale);
        cell->draw(painter, cellRect);
    }
}

void ViewportWidget::paintLabels(QPainter &painter, const QRect &rect)
{
    painter.setPen(Qt::red);
    painter.setFont(QFont("sans", 14));

    painter.drawText(5, rect.bottom() - 5, QString("%1 %2 %3 %4 %5")
                                               .arg(offset.x())
                                               .arg(offset.y())
                                               .arg(scale)
                                               .arg(grid->isRunning() ? "Running" : "Stopped")
                                               .arg(grid->getFrameCount()));
}

void ViewportWidget::paintEvent(QPaintEvent *event)
{
    QWidget::paintEvent(event);

    QPainter painter;
    painter.begin(this);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.fillRect(event->rect(), Qt::black);

    paintCells(painter, event->rect());
    paintLabels(painter, event->rect());

    painter.end();
}

void ViewportWidget::mousePressEvent(QMouseEvent* event) {
    moveStartPoint = event->pos();
}

void ViewportWidget::mouseMoveEvent(QMouseEvent* event) {
    offset += event->pos() - moveStartPoint;
    moveStartPoint = event->pos();
    emit offsetChanged(offset);
    repaint();
}

void ViewportWidget::wheelEvent(QWheelEvent* event) {
    QPoint numPixels = event->pixelDelta();

    if (!numPixels.isNull()) {
        int direction = numPixels.y() > 0;
        if(direction) {
            if(scale < MAX_ZOOM) {
                scale += ZOOM_STEP;
                emit scaleChanged(scale);
                repaint();
            }
        } else if (scale > MIN_ZOOM) {
            scale -= ZOOM_STEP;
            emit scaleChanged(scale);
            repaint();
        }
    }

    event->accept();
}

void ViewportWidget::handleGridUpdate()
{
    repaint();
}