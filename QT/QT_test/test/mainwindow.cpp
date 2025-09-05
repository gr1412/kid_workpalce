#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_login_btn_clicked()
{
    QString user,password;
    user=ui->zh_line->text();
    password=ui->mm_line->text();
    if(user=="root"&&password=="123456")
    {
        QMessageBox::information(this,"提示","登录成功");
        this->close();
        login *pic=new login();
        pic->show();
    }else {
        QMessageBox::information(this,"提示","账号或密码错误");
    }

}

