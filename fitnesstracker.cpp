#include "fitnesstracker.h"
#include "ui_fitnesstracker.h"
#include "test_fitnessTracker.h"
#include <QMessageBox>


FitnessTrackerModel::FitnessTrackerModel(QObject* parent)
    : QObject(parent), steps(0), distance(0.0), calories(0), userName("Пользователь") {
}

void FitnessTrackerModel::addSteps(int newSteps) {
    if (newSteps < 0) {
        throw InvalidStepException("Количество шагов не может быть отрицательным");
    }
    steps += newSteps;
    calculateDistance();
    calculateCalories();
    emit dataChanged();
}

void FitnessTrackerModel::reset() {
    steps = 0;
    distance = 0.0;
    calories = 0;
    emit dataChanged();
}

void FitnessTrackerModel::calculateDistance() {
    distance = steps * 0.75 / 1000;
}

void FitnessTrackerModel::calculateCalories() {
    calories = static_cast<int>(steps * 0.04);
}

QString FitnessTrackerModel::getStatus() const {
    return QString::fromUtf8("Шаги: %1\nДистанция: %2 км\nКалории: %3")
        .arg(steps)
        .arg(distance, 0, 'f', 2)
        .arg(calories);
}

bool FitnessTrackerModel::isGoalAchieved(int goalSteps) const {
    return steps >= goalSteps;
}

void FitnessTrackerModel::setUserName(const QString& name) {
    if (name.isEmpty()) {
        throw std::invalid_argument("Имя пользователя не может быть пустым");
    }
    userName = name;
    emit dataChanged();
}


FitnessTracker::FitnessTracker(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::FitnessTracker)
    , model(new FitnessTrackerModel(this))
{
    ui->setupUi(this);
    setWindowTitle("Фитнес-трекер");

    // Подключаем сигналы и слоты
    connect(ui->addStepsButton, &QPushButton::clicked, this, &FitnessTracker::onAddStepsClicked);
    connect(ui->resetButton, &QPushButton::clicked, this, &FitnessTracker::onResetClicked);
    connect(ui->checkGoalButton, &QPushButton::clicked, this, &FitnessTracker::onCheckGoalClicked);
    connect(model, &FitnessTrackerModel::dataChanged, this, &FitnessTracker::updateDisplay);

    connect(ui->testButton, &QPushButton::clicked, this, &FitnessTracker::onRunTestsClicked);

    updateDisplay();
}

void FitnessTracker::onRunTestsClicked() {
    runAllTests();
}

// Метод запуска тестов
void FitnessTracker::runAllTests() {
    TestFitnessTracker tester;

    // Запускаем тесты и получаем результат
    int result = QTest::qExec(&tester);

    // Показываем результат
    if (result == 0) {
        QMessageBox::information(this, "Тесты", "✅ Все тесты прошли успешно!");
    } else {
        QMessageBox::warning(this, "Тесты",
            QString("❌ Тесты не прошли. Код ошибки: %1").arg(result));
    }
}

FitnessTracker::~FitnessTracker()
{
    delete ui;
}


void FitnessTracker::onAddStepsClicked() {
    bool ok;
    int steps = ui->stepsInput->text().toInt(&ok);

    if (!ok || steps < 0) {
        QMessageBox::warning(this, "Ошибка", "Введите корректное количество шагов");
        return;
    }

    try {
        model->addSteps(steps);
        ui->stepsInput->clear();
    } catch (const InvalidStepException& e) {
        QMessageBox::warning(this, "Ошибка", e.message);
    }
}

void FitnessTracker::onResetClicked() {
    model->reset();
}

void FitnessTracker::onCheckGoalClicked() {
    bool ok;
    int goal = ui->goalInput->text().toInt(&ok);

    if (!ok || goal <= 0) {
        QMessageBox::warning(this, "Ошибка", "Введите корректную цель");
        return;
    }

    if (model->isGoalAchieved(goal)) {
        QMessageBox::information(this, "Цель достигнута",
            QString("Поздравляем! Вы достигли цели в %1 шагов!").arg(goal));
    } else {
        QMessageBox::information(this, "Цель не достигнута",
            QString("До цели осталось: %1 шагов").arg(goal - model->getSteps()));
    }
}

void FitnessTracker::updateDisplay() {
    ui->stepsLabel->setText(QString("Шаги: %1").arg(model->getSteps()));
    ui->distanceLabel->setText(QString("Дистанция: %1 км").arg(model->getDistance(), 0, 'f', 2));
    ui->caloriesLabel->setText(QString("Калории: %1").arg(model->getCalories()));
    ui->statusText->setText(model->getStatus());
}

