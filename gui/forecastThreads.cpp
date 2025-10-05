#include "forecastThreads.h"
#include "backend.h"

#include <QThread>

ForecastComputation::ForecastComputation(Backend& backend)
    : backend(backend)
{}

void ForecastComputation::process()
{
    auto interrupter = [](){
        return QThread::currentThread()->isInterruptionRequested();
    };
    backend.runForecaster(interrupter);
    emit finished();
}


ProgressBarAnimator::ProgressBarAnimator(int durationSec, int min, int max)
    : progress(min)
    , min(min)
    , max(max)
    , sleepTimeMsec(durationSec * 1000 / (max - min))
{}

void ProgressBarAnimator::process()
{
    while (not QThread::currentThread()->isInterruptionRequested())
    {
        if (progress == min or progress == max)
            dx = -dx;
        progress += dx;
        emit tick(progress);
        QThread::msleep(sleepTimeMsec);
    }
}
