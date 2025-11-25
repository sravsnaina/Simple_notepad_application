#include "mainwindow.h"
#include "ui_mainwindow.h"
#include"QFileDialog"
#include"QTextStream"
#include"QMessageBox"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    this->setCentralWidget(ui->textEdit);
}

MainWindow::~MainWindow()
{
    delete ui;
}


void MainWindow::on_actionNew_file_triggered()
{
    file_path="";
    ui->textEdit->setText("");
}


void MainWindow::on_actionOpen_File_triggered()
{
   QString File_name=QFileDialog::getOpenFileName(this,"open a file");
   file_path=File_name;
   QFile file(File_name);
   if(!file.open(QFile::ReadOnly | QFile::Text))
   {
       QMessageBox::warning(this,"..","file does not open");
       return;
   }

   QTextStream in(&file);
   QString text=in.readAll();
   ui->textEdit->setText(text);
   file.close();
}


void MainWindow::on_actionSave_triggered()
{
    QFile file(file_path);
    if(!file.open(QFile::WriteOnly | QFile::Text))
    {
        QMessageBox::warning(this,"..","file does not open");
        return;
    }

    QTextStream out(&file);
    QString text=ui->textEdit->toPlainText();
    out<<text;
    file.flush();
    file.close();
}


void MainWindow::on_actionSave_as_triggered()
{
    QString File_name=QFileDialog::getSaveFileName(this,"open a file");
    QFile file(File_name);
    if(!file.open(QFile::WriteOnly | QFile::Text))
    {
        QMessageBox::warning(this,"..","file does not open");
        return;
    }

    QTextStream out(&file);
    QString text=ui->textEdit->toPlainText();
    out<<text;
    file.flush();
    file.close();
}


void MainWindow::on_actionCut_triggered()
{
    ui->textEdit->cut();
}


void MainWindow::on_actionCopy_triggered()
{
    ui->textEdit->copy();
}


void MainWindow::on_actionPaste_triggered()
{
    ui->textEdit->paste();
}


void MainWindow::on_actionRedo_triggered()
{
    ui->textEdit->redo();
}


void MainWindow::on_actionUndo_triggered()
{
    ui->textEdit->undo();
}


void MainWindow::on_actionAbout_triggered()
{
    QString about_text="Author : Sravani\n";
    about_text +="Created : 25/11/2025\n";
    about_text+="Notepad";
    QMessageBox::about(this,"about notepad",about_text);

}
