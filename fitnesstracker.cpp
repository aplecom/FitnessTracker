#include "fitnesstracker.h"
#include "ui_fitnesstracker.h"

FitnessTracker::FitnessTracker(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::FitnessTracker)
{
    ui->setupUi(this);
}

FitnessTracker::~FitnessTracker()
{
    delete ui;
}

