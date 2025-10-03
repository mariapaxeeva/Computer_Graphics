/********************************************************************************
** Form generated from reading UI file 'kg2.ui'
**
** Created by: Qt User Interface Compiler version 6.9.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_KG2_H
#define UI_KG2_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_KG2
{
public:
    QWidget *centralwidget;
    QWidget *gridLayoutWidget;
    QGridLayout *gridLayout_2;
    QPushButton *example2Button;
    QPushButton *example3Button;
    QLabel *label;
    QSpacerItem *verticalSpacer;
    QPushButton *startButton;
    QPushButton *example4Button;
    QPushButton *handleStepButton;
    QSpacerItem *horizontalSpacer;
    QLabel *label_2;
    QPushButton *example1Button;
    QSpacerItem *horizontalSpacer_2;
    QPushButton *pauseButton;
    QPushButton *resetButton;
    QLabel *label_3;
    QPushButton *generationButton;
    QMenuBar *menubar;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *KG2)
    {
        if (KG2->objectName().isEmpty())
            KG2->setObjectName("KG2");
        KG2->resize(750, 600);
        centralwidget = new QWidget(KG2);
        centralwidget->setObjectName("centralwidget");
        gridLayoutWidget = new QWidget(centralwidget);
        gridLayoutWidget->setObjectName("gridLayoutWidget");
        gridLayoutWidget->setGeometry(QRect(9, 7, 781, 551));
        gridLayout_2 = new QGridLayout(gridLayoutWidget);
        gridLayout_2->setObjectName("gridLayout_2");
        gridLayout_2->setContentsMargins(0, 0, 0, 0);
        example2Button = new QPushButton(gridLayoutWidget);
        example2Button->setObjectName("example2Button");

        gridLayout_2->addWidget(example2Button, 4, 0, 1, 1);

        example3Button = new QPushButton(gridLayoutWidget);
        example3Button->setObjectName("example3Button");

        gridLayout_2->addWidget(example3Button, 5, 0, 1, 1);

        label = new QLabel(gridLayoutWidget);
        label->setObjectName("label");

        gridLayout_2->addWidget(label, 0, 0, 1, 1);

        verticalSpacer = new QSpacerItem(20, 40, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        gridLayout_2->addItem(verticalSpacer, 8, 0, 1, 1);

        startButton = new QPushButton(gridLayoutWidget);
        startButton->setObjectName("startButton");

        gridLayout_2->addWidget(startButton, 9, 2, 1, 1);

        example4Button = new QPushButton(gridLayoutWidget);
        example4Button->setObjectName("example4Button");

        gridLayout_2->addWidget(example4Button, 6, 0, 1, 1);

        handleStepButton = new QPushButton(gridLayoutWidget);
        handleStepButton->setObjectName("handleStepButton");

        gridLayout_2->addWidget(handleStepButton, 9, 4, 1, 1);

        horizontalSpacer = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        gridLayout_2->addItem(horizontalSpacer, 9, 1, 1, 1);

        label_2 = new QLabel(gridLayoutWidget);
        label_2->setObjectName("label_2");

        gridLayout_2->addWidget(label_2, 2, 0, 1, 1);

        example1Button = new QPushButton(gridLayoutWidget);
        example1Button->setObjectName("example1Button");

        gridLayout_2->addWidget(example1Button, 3, 0, 1, 1);

        horizontalSpacer_2 = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        gridLayout_2->addItem(horizontalSpacer_2, 9, 6, 1, 1);

        pauseButton = new QPushButton(gridLayoutWidget);
        pauseButton->setObjectName("pauseButton");
        pauseButton->setEnabled(false);

        gridLayout_2->addWidget(pauseButton, 9, 3, 1, 1);

        resetButton = new QPushButton(gridLayoutWidget);
        resetButton->setObjectName("resetButton");

        gridLayout_2->addWidget(resetButton, 9, 5, 1, 1);

        label_3 = new QLabel(gridLayoutWidget);
        label_3->setObjectName("label_3");

        gridLayout_2->addWidget(label_3, 1, 0, 1, 1);

        generationButton = new QPushButton(gridLayoutWidget);
        generationButton->setObjectName("generationButton");

        gridLayout_2->addWidget(generationButton, 7, 0, 1, 1);

        KG2->setCentralWidget(centralwidget);
        menubar = new QMenuBar(KG2);
        menubar->setObjectName("menubar");
        menubar->setGeometry(QRect(0, 0, 750, 22));
        KG2->setMenuBar(menubar);
        statusbar = new QStatusBar(KG2);
        statusbar->setObjectName("statusbar");
        KG2->setStatusBar(statusbar);

        retranslateUi(KG2);

        QMetaObject::connectSlotsByName(KG2);
    } // setupUi

    void retranslateUi(QMainWindow *KG2)
    {
        KG2->setWindowTitle(QCoreApplication::translate("KG2", "\320\230\320\275\321\202\320\265\321\200\320\262\320\260\320\273\321\214\320\275\321\213\320\271 \320\260\320\273\320\263\320\276\321\200\320\270\321\202\320\274 \320\277\320\276\321\201\321\202\321\200\320\276\321\207\320\275\320\276\320\263\320\276 \321\201\320\272\320\260\320\275\320\270\321\200\320\276\320\262\320\260\320\275\320\270\321\217", nullptr));
        example2Button->setText(QCoreApplication::translate("KG2", "\320\237\321\200\320\270\320\274\320\265\321\200 2", nullptr));
        example3Button->setText(QCoreApplication::translate("KG2", "\320\237\321\200\320\270\320\274\320\265\321\200 3", nullptr));
        label->setText(QCoreApplication::translate("KG2", "\320\242\320\265\320\272\321\203\321\211\320\260\321\217 \321\201\321\202\321\200\320\276\320\272\320\260: 0", nullptr));
        startButton->setText(QCoreApplication::translate("KG2", "\320\241\321\202\320\260\321\200\321\202", nullptr));
        example4Button->setText(QCoreApplication::translate("KG2", "\320\237\321\200\320\270\320\274\320\265\321\200 4", nullptr));
        handleStepButton->setText(QCoreApplication::translate("KG2", "\320\250\320\260\320\263", nullptr));
        label_2->setText(QCoreApplication::translate("KG2", "\320\220\320\272\321\202\320\270\320\262\320\275\321\213\321\205 \321\200\321\221\320\261\320\265\321\200: 0", nullptr));
        example1Button->setText(QCoreApplication::translate("KG2", "\320\237\321\200\320\270\320\274\320\265\321\200 1", nullptr));
        pauseButton->setText(QCoreApplication::translate("KG2", "\320\241\321\202\320\276\320\277", nullptr));
        resetButton->setText(QCoreApplication::translate("KG2", "\320\241\320\261\321\200\320\276\321\201", nullptr));
        label_3->setText(QCoreApplication::translate("KG2", "\320\220\320\272\321\202\320\270\320\262\320\275\321\213\321\205 \320\274\320\275\320\276\320\263\320\276\321\203\320\263\320\276\320\273\321\214\320\275\320\270\320\272\320\276\320\262: 0", nullptr));
        generationButton->setText(QCoreApplication::translate("KG2", "\320\223\320\265\320\275\320\265\321\200\320\260\321\206\320\270\321\217", nullptr));
    } // retranslateUi

};

namespace Ui {
    class KG2: public Ui_KG2 {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_KG2_H
