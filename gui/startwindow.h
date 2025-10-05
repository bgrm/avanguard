#pragma once

#include <QDialog>

class QRadioButton;
class QLineEdit;
class Backend;

namespace Ui
{
    class startWindow;
}

class StartWindow : public QDialog
{
    Q_OBJECT

public:
    StartWindow(Backend& backend, QWidget *parent = 0);

public slots:
    void onDirBrowserInvoked();
    void onFileBrowserInvoked();
    void setGobuttonEligibility();
    void verifyPath();

private:
    void prefillPaths();
    void presentPath(QRadioButton* radio, QLineEdit* line, const QString& path);
    bool verifyDirOption(const QString& dirPath) const;
    bool verifyFileOption(const QString& filePath) const;
    bool showErrorDialog(const QString& msg) const;

    static std::string lastAcceptedPath;

    Ui::startWindow* ui;
    Backend& backend;
};
