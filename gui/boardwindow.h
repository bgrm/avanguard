#pragma once

#include "coorIterator.hpp"
#include "forecastThreads.h"

#include <QDialog>

namespace Ui
{
    class boardWindow;
}
class Backend;
class ClosedFieldMarkable;
class QThread;

class BoardWindow
    : public QDialog
    , public CoordinateIterable
{
    Q_OBJECT

    void setupFieldsMarkable();
    void setupStackedWidget();
    void setupWindowSize();
    void setupForecasterThreads();

    QWidget* getFieldWidget(int i, int j);
    void applyToAllClosed(std::function<void(ClosedFieldMarkable*)> op);
    
    void hideInteractiveWidgets();
    void setupFieldsWithForecast();
    void showForecastMode();
    void forecastRequested();

private slots:
    void markCertainCoins();
    void resetMarks();
    void onComputePbbs();

public slots:
    void updateLcd(int dx);
    void forecastProvided();

public:
    BoardWindow(Backend& backend, QWidget *parent = 0);
    ~BoardWindow();

    int height() const;
    int width() const;

private:
    Ui::boardWindow* ui;
    Backend& backend;

    bool gotForecast = false;
    bool needForecast = false;

    ForecastComputation forecastWorker;
    QThread* forecastThread;
    ProgressBarAnimator barWorker;
    QThread* barThread;
};
