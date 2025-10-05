#include "startwindow.h"
#include "ui_startwindow.h"
#include "patherrordialog.h"
#include "backend.h"
#include "fsUtils.h"

#include <stdexcept>

#include <QWindow>
#include <QPushButton>
#include <QRadioButton>
#include <QFileDialog>
#include <QLineEdit>
#include <QLabel>


const std::set <std::string> VALID_EXTENSIONS {
    ".png"
};
std::string StartWindow::lastAcceptedPath = "";

StartWindow::StartWindow(Backend& backend, QWidget* parent)
    : QDialog(parent)
    , ui(new Ui::startWindow)
    , backend(backend)
{
    ui->setupUi(this);
    prefillPaths();
    winId();
    windowHandle()->setIcon(QIcon("icon.png"));
}

void StartWindow::prefillPaths()
{
    std::filesystem::directory_entry lastPath (lastAcceptedPath);
    std::string dirPathPrefill = "";

    if (lastPath.is_directory())
        dirPathPrefill = lastPath.path().string();

    else if (auto picturesDir = FSutils::getPicturesDir())
        dirPathPrefill = picturesDir.value();

    presentPath(ui->dirRadio, ui->dirLine, QString::fromStdString(dirPathPrefill));

    if (lastPath.is_regular_file())
        presentPath(ui->fileRadio, ui->fileLine, QString::fromStdString(lastPath.path().string()));
}

void StartWindow::presentPath(QRadioButton* radio, QLineEdit* line, const QString& path)
{
    if (path != "")
    {
        line->setText(path);
        radio->click();
    }
}

void StartWindow::onDirBrowserInvoked()
{
    QString path = QFileDialog::getExistingDirectory(nullptr, ui->dirLine->placeholderText());
    presentPath(ui->dirRadio, ui->dirLine, path);
}

void StartWindow::onFileBrowserInvoked()
{
    QString path = QFileDialog::getOpenFileName(nullptr, ui->fileLine->placeholderText());
    presentPath(ui->fileRadio, ui->fileLine, path);
}

void StartWindow::setGobuttonEligibility()
{
    bool eligibility = false;

    if (ui->dirRadio->isChecked() and not ui->dirLine->text().isEmpty())
        eligibility = true;
    if (ui->fileRadio->isChecked() and not ui->fileLine->text().isEmpty())
        eligibility = true;

    ui->goButton->setEnabled(eligibility);
}

bool StartWindow::showErrorDialog(const QString& msg) const
{
    PathErrorDialog dialog(msg);
    dialog.exec();
    return false;
}

bool StartWindow::verifyDirOption(const QString& dirPath) const
{
    std::string dirPathStd = dirPath.toStdString();

    if (not std::filesystem::exists(dirPathStd))
    {
        auto msg = QString("The provided path:\n%0\ndoes not exist.").arg(dirPath);
        return showErrorDialog(msg);
    }

    if (auto filePath = FSutils::getNewestFile(dirPathStd))
        return verifyFileOption(QString::fromStdString(*filePath));

    else
    {
        auto msg = QString("The provided path:\n%0\ndoes not contain any file.").arg(dirPath);
        return showErrorDialog(msg);
    }
}

bool StartWindow::verifyFileOption(const QString& filePath) const
{
    std::string filePathStd = filePath.toStdString();

    if (not std::filesystem::exists(filePathStd))
    {
        auto msg = QString("The provided file:\n%0\ndoes not exist.").arg(filePath);
        return showErrorDialog(msg);
    }

    auto fileExtension = FSutils::getFileExtension(filePathStd);

    if (VALID_EXTENSIONS.count(fileExtension) == 0)
    {
        auto lexicalSuffix = VALID_EXTENSIONS.size() > 1 ? "s are" : " is";
        auto msg = QString("The provided file:\n%0\n is of unsupported format '%1'.\nThe supported format%2: ").arg(filePath, fileExtension, lexicalSuffix);
        for (const std::string& ext : VALID_EXTENSIONS)
            msg += ext + " ";

        return showErrorDialog(msg);
    }

    try
    {
        backend.trySetup(filePathStd);
    }
    catch (const std::runtime_error& e)
    {
        auto msg = QString("An error occured during processing of the provided file:\n%0\n%1.").arg(filePath, e.what());
        return showErrorDialog(msg);
    }

    assert(backend.initilized());
    return true;
}

void StartWindow::verifyPath()
{
    bool success = false;

    if (ui->dirRadio->isChecked())
    {
        auto dirPath = ui->dirLine->text();
        if (verifyDirOption(dirPath))
        {
            success = true;
            lastAcceptedPath = dirPath.toStdString();
        }
    }

    if (ui->fileRadio->isChecked())
    {
        auto filePath = ui->fileLine->text();
        if (verifyFileOption(filePath))
        {
            success = true;
            lastAcceptedPath = filePath.toStdString();
        }
    }

    if (success)
        accept();
}
