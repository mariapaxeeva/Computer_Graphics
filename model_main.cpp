#include "model_main.h"
#include "./ui_model_main.h"

Model_main::Model_main(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::Model_main)
{
    ui->setupUi(this);

    // Создаю виджет для отрисовки
    modelView = new ModelView(this);
    modelView->setGeometry(130, 20, 450, 450);

    // Подключаю сигналы к слотам
    connect(ui->moveMinXButton, &QPushButton::clicked, this, [this]() { modelView->moveX(-5); });
    connect(ui->movePlusXButton, &QPushButton::clicked, this, [this]() { modelView->moveX(5); });
    connect(ui->moveMinYButton, &QPushButton::clicked, this, [this]() { modelView->moveY(-5); });
    connect(ui->movePlusYButton, &QPushButton::clicked, this, [this]() { modelView->moveY(5); });
    connect(ui->moveMinZButton, &QPushButton::clicked, this, [this]() { modelView->moveZ(-5); });
    connect(ui->movePlusZButton, &QPushButton::clicked, this, [this]() { modelView->moveZ(5); });

    // Подключаю сигналы к слотам для вращения
    connect(ui->rotateLeftXButton, &QPushButton::clicked, this, [this]() { modelView->rotateX(-15); });
    connect(ui->rotateRightXButton, &QPushButton::clicked, this, [this]() { modelView->rotateX(15); });
    connect(ui->rotateLeftYButton, &QPushButton::clicked, this, [this]() { modelView->rotateY(-15); });
    connect(ui->rotateRightYButton, &QPushButton::clicked, this, [this]() { modelView->rotateY(15); });
    connect(ui->rotateLeftZButton, &QPushButton::clicked, this, [this]() { modelView->rotateZ(-15); });
    connect(ui->rotateRightZButton, &QPushButton::clicked, this, [this]() { modelView->rotateZ(15); });

    // Подключаю сигналы к слотам для масштабирования
    connect(ui->stretchButton, &QPushButton::clicked, this, [this]() { modelView->scale(1.2f, 1.2f, 1.2f); });
    connect(ui->compressButton, &QPushButton::clicked, this, [this]() { modelView->scale(0.8f, 0.8f, 0.8f); });

    // Подключаю сигналы к слотам для отражения
    connect(ui->reflectXYButton, &QPushButton::clicked, modelView, &ModelView::reflectXY);
    connect(ui->reflectXZButton, &QPushButton::clicked, modelView, &ModelView::reflectXZ);
    connect(ui->reflectYZButton, &QPushButton::clicked, modelView, &ModelView::reflectYZ);

    // Анимация (вращение отн. (0,0) и геометрического центра P)
    connect(ui->rotateCenterButton, &QPushButton::clicked, modelView, &ModelView::rotateCenter);

    // Центрирование
    connect(ui->setCenterPosButton_, &QPushButton::clicked, modelView, &ModelView::setDefaultPosition);
}

Model_main::~Model_main()
{
    delete ui;
}

