/********************************************************************************
** Form generated from reading UI file 'model_main.ui'
**
** Created by: Qt User Interface Compiler version 6.9.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MODEL_MAIN_H
#define UI_MODEL_MAIN_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_Model_main
{
public:
    QWidget *centralwidget;
    QGridLayout *gridLayout_2;
    QGridLayout *gridLayout;
    QLabel *moving_label;
    QVBoxLayout *verticalLayout_3;
    QPushButton *reflectXZButton;
    QPushButton *reflectXYButton;
    QPushButton *reflectYZButton;
    QSpacerItem *verticalSpacer;
    QSpacerItem *horizontalSpacer;
    QGridLayout *rotating_gridLayout;
    QPushButton *rotateLeftXButton;
    QLabel *label_5;
    QLabel *label_4;
    QPushButton *rotateLeftYButton;
    QLabel *label_6;
    QPushButton *rotateRightZButton;
    QPushButton *rotateLeftZButton;
    QPushButton *rotateRightXButton;
    QPushButton *rotateRightYButton;
    QWidget *axisFieldWidget;
    QVBoxLayout *verticalLayout_2;
    QPushButton *stretchButton;
    QPushButton *compressButton;
    QGridLayout *moving_gridLayout;
    QPushButton *moveMinYButton;
    QPushButton *movePlusYButton;
    QLabel *label;
    QPushButton *moveMinZButton;
    QLabel *label_2;
    QPushButton *movePlusZButton;
    QPushButton *moveMinXButton;
    QPushButton *movePlusXButton;
    QLabel *label_3;
    QPushButton *rotateCenterButton;
    QLabel *rotating_label;
    QPushButton *setCenterPosButton_;
    QMenuBar *menubar;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *Model_main)
    {
        if (Model_main->objectName().isEmpty())
            Model_main->setObjectName("Model_main");
        Model_main->resize(800, 500);
        centralwidget = new QWidget(Model_main);
        centralwidget->setObjectName("centralwidget");
        gridLayout_2 = new QGridLayout(centralwidget);
        gridLayout_2->setObjectName("gridLayout_2");
        gridLayout = new QGridLayout();
        gridLayout->setObjectName("gridLayout");
        moving_label = new QLabel(centralwidget);
        moving_label->setObjectName("moving_label");

        gridLayout->addWidget(moving_label, 1, 2, 1, 1);

        verticalLayout_3 = new QVBoxLayout();
        verticalLayout_3->setObjectName("verticalLayout_3");
        reflectXZButton = new QPushButton(centralwidget);
        reflectXZButton->setObjectName("reflectXZButton");

        verticalLayout_3->addWidget(reflectXZButton);

        reflectXYButton = new QPushButton(centralwidget);
        reflectXYButton->setObjectName("reflectXYButton");

        verticalLayout_3->addWidget(reflectXYButton);

        reflectYZButton = new QPushButton(centralwidget);
        reflectYZButton->setObjectName("reflectYZButton");

        verticalLayout_3->addWidget(reflectYZButton);

        verticalSpacer = new QSpacerItem(20, 40, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        verticalLayout_3->addItem(verticalSpacer);


        gridLayout->addLayout(verticalLayout_3, 6, 0, 1, 1);

        horizontalSpacer = new QSpacerItem(308, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        gridLayout->addItem(horizontalSpacer, 3, 1, 1, 1);

        rotating_gridLayout = new QGridLayout();
        rotating_gridLayout->setObjectName("rotating_gridLayout");
        rotateLeftXButton = new QPushButton(centralwidget);
        rotateLeftXButton->setObjectName("rotateLeftXButton");

        rotating_gridLayout->addWidget(rotateLeftXButton, 0, 1, 1, 1);

        label_5 = new QLabel(centralwidget);
        label_5->setObjectName("label_5");

        rotating_gridLayout->addWidget(label_5, 1, 0, 1, 1);

        label_4 = new QLabel(centralwidget);
        label_4->setObjectName("label_4");

        rotating_gridLayout->addWidget(label_4, 0, 0, 1, 1);

        rotateLeftYButton = new QPushButton(centralwidget);
        rotateLeftYButton->setObjectName("rotateLeftYButton");

        rotating_gridLayout->addWidget(rotateLeftYButton, 1, 1, 1, 1);

        label_6 = new QLabel(centralwidget);
        label_6->setObjectName("label_6");

        rotating_gridLayout->addWidget(label_6, 2, 0, 1, 1);

        rotateRightZButton = new QPushButton(centralwidget);
        rotateRightZButton->setObjectName("rotateRightZButton");

        rotating_gridLayout->addWidget(rotateRightZButton, 2, 2, 1, 1);

        rotateLeftZButton = new QPushButton(centralwidget);
        rotateLeftZButton->setObjectName("rotateLeftZButton");

        rotating_gridLayout->addWidget(rotateLeftZButton, 2, 1, 1, 1);

        rotateRightXButton = new QPushButton(centralwidget);
        rotateRightXButton->setObjectName("rotateRightXButton");

        rotating_gridLayout->addWidget(rotateRightXButton, 0, 2, 1, 1);

        rotateRightYButton = new QPushButton(centralwidget);
        rotateRightYButton->setObjectName("rotateRightYButton");

        rotating_gridLayout->addWidget(rotateRightYButton, 1, 2, 1, 1);


        gridLayout->addLayout(rotating_gridLayout, 5, 2, 1, 1);

        axisFieldWidget = new QWidget(centralwidget);
        axisFieldWidget->setObjectName("axisFieldWidget");

        gridLayout->addWidget(axisFieldWidget, 2, 1, 1, 1);

        verticalLayout_2 = new QVBoxLayout();
        verticalLayout_2->setObjectName("verticalLayout_2");
        stretchButton = new QPushButton(centralwidget);
        stretchButton->setObjectName("stretchButton");

        verticalLayout_2->addWidget(stretchButton);

        compressButton = new QPushButton(centralwidget);
        compressButton->setObjectName("compressButton");

        verticalLayout_2->addWidget(compressButton);


        gridLayout->addLayout(verticalLayout_2, 3, 0, 1, 1);

        moving_gridLayout = new QGridLayout();
        moving_gridLayout->setObjectName("moving_gridLayout");
        moveMinYButton = new QPushButton(centralwidget);
        moveMinYButton->setObjectName("moveMinYButton");

        moving_gridLayout->addWidget(moveMinYButton, 1, 1, 1, 1);

        movePlusYButton = new QPushButton(centralwidget);
        movePlusYButton->setObjectName("movePlusYButton");

        moving_gridLayout->addWidget(movePlusYButton, 1, 2, 1, 1);

        label = new QLabel(centralwidget);
        label->setObjectName("label");

        moving_gridLayout->addWidget(label, 0, 0, 1, 1);

        moveMinZButton = new QPushButton(centralwidget);
        moveMinZButton->setObjectName("moveMinZButton");

        moving_gridLayout->addWidget(moveMinZButton, 2, 1, 1, 1);

        label_2 = new QLabel(centralwidget);
        label_2->setObjectName("label_2");

        moving_gridLayout->addWidget(label_2, 1, 0, 1, 1);

        movePlusZButton = new QPushButton(centralwidget);
        movePlusZButton->setObjectName("movePlusZButton");

        moving_gridLayout->addWidget(movePlusZButton, 2, 2, 1, 1);

        moveMinXButton = new QPushButton(centralwidget);
        moveMinXButton->setObjectName("moveMinXButton");

        moving_gridLayout->addWidget(moveMinXButton, 0, 1, 1, 1);

        movePlusXButton = new QPushButton(centralwidget);
        movePlusXButton->setObjectName("movePlusXButton");

        moving_gridLayout->addWidget(movePlusXButton, 0, 2, 1, 1);

        label_3 = new QLabel(centralwidget);
        label_3->setObjectName("label_3");

        moving_gridLayout->addWidget(label_3, 2, 0, 1, 1);


        gridLayout->addLayout(moving_gridLayout, 2, 2, 1, 1);

        rotateCenterButton = new QPushButton(centralwidget);
        rotateCenterButton->setObjectName("rotateCenterButton");

        gridLayout->addWidget(rotateCenterButton, 6, 2, 1, 1);

        rotating_label = new QLabel(centralwidget);
        rotating_label->setObjectName("rotating_label");

        gridLayout->addWidget(rotating_label, 4, 2, 1, 1);

        setCenterPosButton_ = new QPushButton(centralwidget);
        setCenterPosButton_->setObjectName("setCenterPosButton_");

        gridLayout->addWidget(setCenterPosButton_, 1, 0, 1, 1);


        gridLayout_2->addLayout(gridLayout, 0, 0, 1, 1);

        Model_main->setCentralWidget(centralwidget);
        menubar = new QMenuBar(Model_main);
        menubar->setObjectName("menubar");
        menubar->setGeometry(QRect(0, 0, 800, 22));
        Model_main->setMenuBar(menubar);
        statusbar = new QStatusBar(Model_main);
        statusbar->setObjectName("statusbar");
        Model_main->setStatusBar(statusbar);

        retranslateUi(Model_main);

        QMetaObject::connectSlotsByName(Model_main);
    } // setupUi

    void retranslateUi(QMainWindow *Model_main)
    {
        Model_main->setWindowTitle(QCoreApplication::translate("Model_main", "\320\220\321\204\320\270\320\275\320\275\321\213\320\265 \320\277\321\200\320\265\320\276\320\261\321\200\320\260\320\267\320\276\320\262\320\260\320\275\320\270\321\217_\320\237\320\260\320\272\321\201\320\265\320\265\320\262\320\260 \320\237\320\230-21", nullptr));
        moving_label->setText(QCoreApplication::translate("Model_main", "\320\237\320\265\321\200\320\265\320\274\320\265\321\211\320\265\320\275\320\270\320\265", nullptr));
        reflectXZButton->setText(QCoreApplication::translate("Model_main", "\320\236\321\202\321\200\320\260\320\267\320\270\321\202\321\214 \320\276\321\202\320\275. XZ", nullptr));
        reflectXYButton->setText(QCoreApplication::translate("Model_main", "\320\236\321\202\321\200\320\260\320\267\320\270\321\202\321\214 \320\276\321\202\320\275. XY", nullptr));
        reflectYZButton->setText(QCoreApplication::translate("Model_main", "\320\236\321\202\321\200\320\260\320\267\320\270\321\202\321\214 \320\276\321\202\320\275. YZ", nullptr));
        rotateLeftXButton->setText(QCoreApplication::translate("Model_main", "L", nullptr));
        label_5->setText(QCoreApplication::translate("Model_main", "OY:", nullptr));
        label_4->setText(QCoreApplication::translate("Model_main", "OX:", nullptr));
        rotateLeftYButton->setText(QCoreApplication::translate("Model_main", "L", nullptr));
        label_6->setText(QCoreApplication::translate("Model_main", "OZ:", nullptr));
        rotateRightZButton->setText(QCoreApplication::translate("Model_main", "R", nullptr));
        rotateLeftZButton->setText(QCoreApplication::translate("Model_main", "L", nullptr));
        rotateRightXButton->setText(QCoreApplication::translate("Model_main", "R", nullptr));
        rotateRightYButton->setText(QCoreApplication::translate("Model_main", "R", nullptr));
        stretchButton->setText(QCoreApplication::translate("Model_main", "\320\240\320\260\321\201\321\202\321\217\320\275\321\203\321\202\321\214", nullptr));
        compressButton->setText(QCoreApplication::translate("Model_main", "\320\241\320\266\320\260\321\202\321\214", nullptr));
        moveMinYButton->setText(QCoreApplication::translate("Model_main", "-", nullptr));
        movePlusYButton->setText(QCoreApplication::translate("Model_main", "+", nullptr));
        label->setText(QCoreApplication::translate("Model_main", "OX:", nullptr));
        moveMinZButton->setText(QCoreApplication::translate("Model_main", "-", nullptr));
        label_2->setText(QCoreApplication::translate("Model_main", "OY:", nullptr));
        movePlusZButton->setText(QCoreApplication::translate("Model_main", "+", nullptr));
        moveMinXButton->setText(QCoreApplication::translate("Model_main", "-", nullptr));
        movePlusXButton->setText(QCoreApplication::translate("Model_main", "+", nullptr));
        label_3->setText(QCoreApplication::translate("Model_main", "OZ:", nullptr));
        rotateCenterButton->setText(QCoreApplication::translate("Model_main", "\320\222\321\200\320\260\321\211\320\260\321\202\321\214", nullptr));
        rotating_label->setText(QCoreApplication::translate("Model_main", "\320\222\321\200\320\260\321\211\320\265\320\275\320\270\320\265", nullptr));
        setCenterPosButton_->setText(QCoreApplication::translate("Model_main", "\320\222 \321\206\320\265\320\275\321\202\321\200", nullptr));
    } // retranslateUi

};

namespace Ui {
    class Model_main: public Ui_Model_main {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MODEL_MAIN_H
