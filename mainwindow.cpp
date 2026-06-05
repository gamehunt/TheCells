#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <defaultcell.h>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    DefaultCell::setRuleMatrix({{-5, 5, -5.5},
                                {5, -5, 5.5},
                                {05.5, 5, 0}});

    grid = new Grid();
    ui->viewportWidget->setGrid(grid);

    fillGrid();

    QObject::connect(ui->runButton, &QPushButton::clicked, this, &MainWindow::toggleSimulation);
    QObject::connect(ui->refreshRateSpinBox, &QSpinBox::valueChanged, grid, &Grid::setUpdateRate);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::fillGrid()
{
    for(int i = 0; i < 1000; i++) {
        grid->addCell(new DefaultCell(rand() % 3, QPointF(rand() % grid->getSize().width(), rand() % grid->getSize().height())));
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
