#ifndef TEST_FITNESSTRACKER_H
#define TEST_FITNESSTRACKER_H

#include <QtTest>
#include <QCoreApplication>
#include "fitnessTracker.h"

class TestFitnessTracker : public QObject {
    Q_OBJECT

private slots:
    void init();
    void cleanup();

    // Тесты для FitnessTrackerModel
    void testModelInitialization();
    void testAddSteps();
    void testAddStepsNegative();
    void testReset();
    void testGetStatus();
    void testIsGoalAchieved();
    void testSetUserName();

    // Data-driven тесты
    void testAddSteps_data();

private:
    FitnessTrackerModel* model;
};

#endif // TEST_FITNESSTRACKER_H
