#ifndef FITNESSTRACKER_H
#define FITNESSTRACKER_H

#include <QMainWindow>

QT_BEGIN_NAMESPACE
namespace Ui { class FitnessTracker; }
QT_END_NAMESPACE

class FitnessTracker : public QMainWindow
{
    Q_OBJECT

public:
    FitnessTracker(QWidget *parent = nullptr);
    ~FitnessTracker();

private:
    Ui::FitnessTracker *ui;
};
#endif // FITNESSTRACKER_H
