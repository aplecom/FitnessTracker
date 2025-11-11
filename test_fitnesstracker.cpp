#include "test_fitnessTracker.h"

void TestFitnessTracker::init() {
    model = new FitnessTrackerModel();
}

void TestFitnessTracker::cleanup() {
    delete model;
}

void TestFitnessTracker::testModelInitialization() {
    QCOMPARE(model->getSteps(), 0);
    QCOMPARE(model->getDistance(), 0.0);
    QCOMPARE(model->getCalories(), 0);
    QCOMPARE(model->getUserName(), QString("Пользователь"));
}

void TestFitnessTracker::testAddStepsBasic() {
    model->addSteps(1000);
    QCOMPARE(model->getSteps(), 1000);
    QCOMPARE(model->getDistance(), 0.75);
    QCOMPARE(model->getCalories(), 40);
}

void TestFitnessTracker::testAddStepsNegative() {
    try {
        model->addSteps(-100);
        QFAIL("Должно было выброситься исключение");
    } catch (const InvalidStepException& e) {
        QCOMPARE(e.message, QString("Количество шагов не может быть отрицательным"));
    }
}

void TestFitnessTracker::testReset() {
    model->addSteps(500);
    model->reset();

    QCOMPARE(model->getSteps(), 0);
    QCOMPARE(model->getDistance(), 0.0);
    QCOMPARE(model->getCalories(), 0);
}

void TestFitnessTracker::testGetStatus() {
    model->addSteps(2000);
    QString status = model->getStatus();

    QVERIFY(status.contains("Шаги: 2000"));
    QVERIFY(status.contains("Дистанция: 1.50 км"));
    QVERIFY(status.contains("Калории: 80"));
}

void TestFitnessTracker::testIsGoalAchieved() {
    model->addSteps(3000);
    QVERIFY(model->isGoalAchieved(2000));  // цель достигнута
    QVERIFY(!model->isGoalAchieved(5000)); // цель не достигнута
}

void TestFitnessTracker::testSetUserName() {
    model->setUserName("Иван");
    QCOMPARE(model->getUserName(), QString("Иван"));
}

// Data-driven тесты
void TestFitnessTracker::testAddSteps_data() {
    QTest::addColumn<int>("inputSteps");
    QTest::addColumn<int>("expectedSteps");
    QTest::addColumn<double>("expectedDistance");
    QTest::addColumn<int>("expectedCalories");

    QTest::newRow("500 steps") << 500 << 500 << 0.375 << 20;
    QTest::newRow("1000 steps") << 1000 << 1000 << 0.75 << 40;
    QTest::newRow("10000 steps") << 10000 << 10000 << 7.5 << 400;
}

void TestFitnessTracker::testAddSteps() {
    QFETCH(int, inputSteps);
    QFETCH(int, expectedSteps);
    QFETCH(double, expectedDistance);
    QFETCH(int, expectedCalories);

    model->addSteps(inputSteps);

    QCOMPARE(model->getSteps(), expectedSteps);
    QCOMPARE(model->getDistance(), expectedDistance);
    QCOMPARE(model->getCalories(), expectedCalories);
}
