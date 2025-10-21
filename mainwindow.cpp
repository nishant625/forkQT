#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include <QMessageBox>
#include <QFileDialog>
#include <QProcess>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    connect(ui->btnOpenRepo, &QPushButton::clicked,this,&MainWindow::onButtonClicked);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::onButtonClicked()
{
    QString dir =QFileDialog::getExistingDirectory(this,"Select Git Repository");
    if(dir.isEmpty()){
        return;
    }
    repoPath=dir;
    ui->txtOutput->clear();
    ui->txtOutput->append("Repository:" + repoPath +"\n");
    ui->txtOutput->append("Running: git status\n\n");


                          QProcess *process = new QProcess(this);
                          process->setWorkingDirectory(repoPath);

                          connect(process, QOverload<int, QProcess::ExitStatus>::of(&QProcess::finished),
                                  [this, process](int exitCode, QProcess::ExitStatus status) {
                                      QString output = process->readAllStandardOutput();
                                      QString error = process->readAllStandardError();

                                      if (!output.isEmpty()) {
                                          ui->txtOutput->append(output);
                                      }
                                      if (!error.isEmpty()) {
                                          ui->txtOutput->append("ERROR:\n" + error);
                                      }

                                      process->deleteLater();
                                  });

                          process->start("git", QStringList() << "status");

}

