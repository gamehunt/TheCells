#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <defaultcell.h>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    grid = new Grid();
    ui->viewportWidget->setGrid(grid);

    fillGrid();

    QObject::connect(ui->runButton, &QPushButton::clicked, this, &MainWindow::toggleSimulation);
    QObject::connect(ui->refreshRateSpinBox, &QSpinBox::valueChanged, grid, &Grid::setUpdateRate);
    QObject::connect(ui->frictionSpinBox, &QDoubleSpinBox::valueChanged, grid, &Grid::setFriction);
    QObject::connect(ui->forceSpinBox, &QDoubleSpinBox::valueChanged, grid, &Grid::setForceMultiplier);
    QObject::connect(ui->repelSpinBox, &QDoubleSpinBox::valueChanged, grid, &Grid::setRepelMultiplier);
    QObject::connect(ui->cellSizeSpinBox, &QSpinBox::valueChanged, ui->viewportWidget, &ViewportWidget::setBaseCellSize);
    QObject::connect(ui->generateButton, &QPushButton::clicked, this, &MainWindow::fillGrid);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::fillGrid()
{
    grid->clearCells();
    int colAmount = ui->colorAmountSpinBox->value();
    grid->setSize(QSize(ui->widthSpinBox->value(), ui->heightSpinBox->value()));
    DefaultCell::getProperties().randomize(colAmount);
    for(int i = 0; i < ui->particleAmountSpinBox->value(); i++) {
        DefaultCell* cell = new DefaultCell(rand() % colAmount, QPointF(rand() % grid->getSize().width(), rand() % grid->getSize().height()));
        grid->addCell(cell);
    }
    grid->markUpdated();
}

void MainWindow::toggleSimulation()
{
    if(grid->isRunning()) {
        grid->stop();
        ui->runButton->setText("Run");
    } else {
        grid->begin();
        ui->runButton->setText("Stop");
    }
}
