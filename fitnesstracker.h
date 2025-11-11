#ifndef FITNESSTRACKER_H
#define FITNESSTRACKER_H

#include <QMainWindow>
#include <QException>


QT_BEGIN_NAMESPACE
namespace Ui { class FitnessTracker; }
QT_END_NAMESPACE

class InvalidStepException: public QException{
public:
    QString message;
    InvalidStepException(const QString& msg): message(msg){}
};

class FitnessTrackerModel: public QObject{
    Q_OBJECT
private:
    int steps;
    double distance;
    int calories;
    QString userName;

    void calculateDistance();
    void calculateCalories();
public:
    FitnessTrackerModel(QObject* parent = nullptr);

    void addSteps(int steps);
    void reset();
    QString getStatus() const;
    bool isGoalAchieved(int goalSteps) const;

    int getSteps() const { return steps; }
    double getDistance() const { return distance; }
    int getCalories() const { return calories; }
    QString getUserName() const { return userName; }

    void setUserName(const QString& name);

signals:
    void dataChanged();

};

class FitnessTracker : public QMainWindow
{
    Q_OBJECT

public:
    FitnessTracker(QWidget *parent = nullptr);
    ~FitnessTracker();

private slots:
    void onAddStepsClicked();
    void onResetClicked();
    void onCheckGoalClicked();
    void updateDisplay();
    void onRunTestsClicked();

private:
    Ui::FitnessTracker *ui;
    FitnessTrackerModel* model;

    void runAllTests();
};
#endif // FITNESSTRACKER_H
