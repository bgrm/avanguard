#pragma once

#include <QObject>

class Backend;

class ForecastComputation : public QObject
{
    Q_OBJECT

public:
    ForecastComputation(Backend& backend);

public slots:
    void process();

signals:
    void finished();

private:
    Backend& backend;
};


class ProgressBarAnimator : public QObject
{
    Q_OBJECT

public:
    ProgressBarAnimator(int durationSec = DURATION_DEFAULT, int min = MIN_DEFAULT, int max = MAX_DEFAULT);

public slots:
    void process();
    
signals:
    void tick(int dx);

private:
    static const int DURATION_DEFAULT = 4;
    static const int MIN_DEFAULT = 0;
    static const int MAX_DEFAULT = 100;

    int progress;
    int min, max;
    int sleepTimeMsec;
    int dx = -1;
};
