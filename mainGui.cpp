#include "gui/backend.h"
#include "gui/startwindow.h"
#include "gui/boardwindow.h"

#include <QApplication>

int main(int argc, char **argv)
{
    QApplication app (argc, argv);

    bool askForBoard = true;
    while (askForBoard)
    {
        Backend backend;
        StartWindow startWindow(backend);

        if (startWindow.exec())
        {
            BoardWindow boardWindow(backend);
            askForBoard = boardWindow.exec();
        }
        else
            askForBoard = false;
    }

    return app.exec();
}
