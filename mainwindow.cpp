#include "mainwindow.h"
#include "checkboxcombobox.h"
#include "./ui_mainwindow.h"
#include "simpledrawer.h"
#include <QPushButton>
#include <QLabel>
#include <QCheckBox>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    // 1. Создаём содержимое drawer'а
    QWidget *drawerContent = new QWidget;
    QVBoxLayout *contentLayout = new QVBoxLayout(drawerContent);
    contentLayout->addWidget(new QLabel("Фильтры:"));
    contentLayout->addWidget(new QCheckBox("Опция 1"));
    contentLayout->addWidget(new QCheckBox("Опция 2"));
    contentLayout->addStretch();

    // 2. Создаём drawer
    SimpleDrawer *drawer = new SimpleDrawer(this); // this — главное окно
    drawer->setContent(drawerContent);

    // 3. Кнопка для открытия
    QPushButton *menuButton = new QPushButton("☰", this);
    connect(menuButton, &QPushButton::clicked, drawer, &SimpleDrawer::showDrawer);
}

MainWindow::~MainWindow()
{
    delete ui;
}
