#include "model_view.h"
#include <cmath>
#include <QPainter>
#include <QTimer>

ModelView::ModelView(QWidget *parent) : QWidget(parent)
{
    setFixedSize(450, 450);
    centerX = width() / 2;
    centerY = height() / 2;

    // Матрица кабинетной проекции
    proection = {
        {1, 0, 0, 0},
        {0, -1, 0, 0},
        {-(float)(cos(M_PI/4))/2, (float)(sin(M_PI/4))/2, 0, 0},
        {static_cast<float>(centerX), static_cast<float>(centerY), 0, 1}
    };

    // Инициализация таймера для анимации
    rotationTimer = new QTimer(this);
    connect(rotationTimer, &QTimer::timeout, this, [this]() {
        performRotation(2.0f);
    });

    setDefaultPosition();
}

void ModelView::setDefaultPosition()
{
    if (rotationTimer->isActive()) {
        rotationTimer->stop();
    }
    rotationAngle = 0.0f;

    P = {
        {0, 0, 0, 1},      // A
        {0, 100, 0, 1},     // B
        {60, 100, 0, 1},    // C
        {60, 40, 0, 1},     // D
        {20, 40, 0, 1},     // E
        {20, 0, 0, 1},    // F
        {0, 0, 20, 1},     // A'
        {0, 100, 20, 1},    // B'
        {60, 100, 20, 1},   // C'
        {60, 40, 20, 1},    // D'
        {20, 40, 20, 1},    // E'
        {20, 0, 20, 1},   // F'
        {20, 60, 0, 1},    // G
        {20, 80, 0, 1},    // H
        {40, 80, 0, 1},    // I
        {40, 60, 0, 1},     // J
        {20, 60, 20, 1},   // G'
        {20, 80, 20, 1},   // H'
        {40, 80, 20, 1},   // I'
        {40, 60, 20, 1}     // J'
    };
    transformPoints();
    update();
}

QVector<QVector<float>> ModelView::mult(const QVector<QVector<float>> &X, const QVector<QVector<float>> &Y)
{
    QVector<QVector<float>> result(X.size(), QVector<float>(Y[0].size(), 0));
    for (int i = 0; i < X.size(); i++) {
        for (int j = 0; j < Y[0].size(); j++) {
            for (int k = 0; k < Y.size(); k++) {
                result[i][j] += X[i][k] * Y[k][j];
            }
        }
    }
    return result;
}

void ModelView::transformPoints()
{
    transformedPoints = mult(P, proection);
}

void ModelView::drawAxis(QPainter &painter)
{
    QVector<QVector<float>> Axis = {
        {0, 0, 0, 1},      // Начало координат
        {200, 0, 0, 1},    // Конец оси X
        {0, 200, 0, 1},    // Конец оси Y
        {0, 0, 200, 1},    // Конец оси Z
        {190, 10, 0, 1},     // Стрелка X - верх
        {190, -10, 0, 1},    // Стрелка X - низ
        {10, 190, 0, 1},     // Стрелка Y - право
        {-10, 190, 0, 1},    // Стрелка Y - лево
        {10, 0, 190, 1},     // Стрелка Z - право
        {-10, 0, 190, 1}     // Стрелка Z - лево
    };

    Axis = mult(Axis, proection);

    painter.setPen(Qt::red);
    // Ось X
    painter.drawLine(Axis[0][0], Axis[0][1], Axis[1][0], Axis[1][1]);
    painter.drawLine(Axis[1][0], Axis[1][1], Axis[4][0], Axis[4][1]);
    painter.drawLine(Axis[1][0], Axis[1][1], Axis[5][0], Axis[5][1]);

    painter.setPen(Qt::darkGray);
    // Ось Y
    painter.drawLine(Axis[0][0], Axis[0][1], Axis[2][0], Axis[2][1]);
    painter.drawLine(Axis[2][0], Axis[2][1], Axis[6][0], Axis[6][1]);
    painter.drawLine(Axis[2][0], Axis[2][1], Axis[7][0], Axis[7][1]);

    painter.setPen(Qt::blue);
    // Ось Z
    painter.drawLine(Axis[0][0], Axis[0][1], Axis[3][0], Axis[3][1]);
    painter.drawLine(Axis[3][0], Axis[3][1], Axis[8][0], Axis[8][1]);
    painter.drawLine(Axis[3][0], Axis[3][1], Axis[9][0], Axis[9][1]);
}

void ModelView::drawP(QPainter &painter)
{
    painter.setPen(Qt::green);

    // Рисуем переднюю грань (основание буквы P)
    for (int i = 0; i < 5; i++) {
        painter.drawLine(transformedPoints[i][0], transformedPoints[i][1],
                         transformedPoints[i+1][0], transformedPoints[i+1][1]);
    }
    painter.drawLine(transformedPoints[5][0], transformedPoints[5][1],
                     transformedPoints[0][0], transformedPoints[0][1]);

    // Рисуем верхнюю часть передней грани (петля буквы P)
    for (int i = 12; i < 15; i++) {
        painter.drawLine(transformedPoints[i][0], transformedPoints[i][1],
                         transformedPoints[i+1][0], transformedPoints[i+1][1]);
    }
    painter.drawLine(transformedPoints[15][0], transformedPoints[15][1],
                     transformedPoints[12][0], transformedPoints[12][1]);

    // Рисуем заднюю грань (основание)
    for (int i = 6; i < 11; i++) {
        painter.drawLine(transformedPoints[i][0], transformedPoints[i][1],
                         transformedPoints[i+1][0], transformedPoints[i+1][1]);
    }
    painter.drawLine(transformedPoints[11][0], transformedPoints[11][1],
                     transformedPoints[6][0], transformedPoints[6][1]);

    // Рисуем верхнюю часть задней грани (петля)
    for (int i = 16; i < 19; i++) {
        painter.drawLine(transformedPoints[i][0], transformedPoints[i][1],
                         transformedPoints[i+1][0], transformedPoints[i+1][1]);
    }
    painter.drawLine(transformedPoints[19][0], transformedPoints[19][1],
                     transformedPoints[16][0], transformedPoints[16][1]);

    // Рисуем соединительные линии между передней и задней гранями
    for (int i = 0; i < 6; i++) {
        painter.drawLine(transformedPoints[i][0], transformedPoints[i][1],
                         transformedPoints[i+6][0], transformedPoints[i+6][1]);
    }

    // Рисуем соединительные линии для верхней части
    for (int i = 12; i < 16; i++) {
        painter.drawLine(transformedPoints[i][0], transformedPoints[i][1],
                         transformedPoints[i+4][0], transformedPoints[i+4][1]);
    }
}

void ModelView::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);

    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.fillRect(rect(), Qt::white);

    drawAxis(painter);
    drawP(painter);
}

// Реализация перемещения
void ModelView::moveX(float dx)
{
    QVector<QVector<float>> moving = {
        {1, 0, 0, 0},
        {0, 1, 0, 0},
        {0, 0, 1, 0},
        {dx, 0, 0, 1}
    };

    P = mult(P, moving);
    transformPoints();
    update();
}

void ModelView::moveY(float dy)
{
    QVector<QVector<float>> moving = {
        {1, 0, 0, 0},
        {0, 1, 0, 0},
        {0, 0, 1, 0},
        {0, dy, 0, 1}
    };

    P = mult(P, moving);
    transformPoints();
    update();
}

void ModelView::moveZ(float dz)
{
    QVector<QVector<float>> moving = {
        {1, 0, 0, 0},
        {0, 1, 0, 0},
        {0, 0, 1, 0},
        {0, 0, dz, 1}
    };

    P = mult(P, moving);
    transformPoints();
    update();
}

// Реализация вращения
void ModelView::rotateX(float angle)
{
    float rad = angle * M_PI / 180.0f;
    float cosA = cos(rad);
    float sinA = sin(rad);

    QVector<QVector<float>> rotation = {
        {1, 0, 0, 0},
        {0, cosA, sinA, 0},
        {0, -sinA, cosA, 0},
        {0, 0, 0, 1}
    };

    P = mult(P, rotation);
    transformPoints();
    update();
}

void ModelView::rotateY(float angle)
{
    float rad = angle * M_PI / 180.0f;
    float cosA = cos(rad);
    float sinA = sin(rad);

    QVector<QVector<float>> rotation = {
        {cosA, 0, -sinA, 0},
        {0, 1, 0, 0},
        {sinA, 0, cosA, 0},
        {0, 0, 0, 1}
    };

    P = mult(P, rotation);
    transformPoints();
    update();
}

void ModelView::rotateZ(float angle)
{
    float rad = angle * M_PI / 180.0f;
    float cosA = cos(rad);
    float sinA = sin(rad);

    QVector<QVector<float>> rotation = {
        {cosA, sinA, 0, 0},
        {-sinA, cosA, 0, 0},
        {0, 0, 1, 0},
        {0, 0, 0, 1}
    };

    P = mult(P, rotation);
    transformPoints();
    update();
}

// Реализация масштабирования
void ModelView::scale(float sx, float sy, float sz)
{
    QVector<QVector<float>> scaling = {
        {sx, 0, 0, 0},
        {0, sy, 0, 0},
        {0, 0, sz, 0},
        {0, 0, 0, 1}
    };

    P = mult(P, scaling);
    transformPoints();
    update();
}

// Реализация отражения
void ModelView::reflectXY()
{
    QVector<QVector<float>> reflection = {
        {1, 0, 0, 0},
        {0, 1, 0, 0},
        {0, 0, -1, 0},
        {0, 0, 0, 1}
    };

    P = mult(P, reflection);
    transformPoints();
    update();
}

void ModelView::reflectXZ()
{
    QVector<QVector<float>> reflection = {
        {1, 0, 0, 0},
        {0, -1, 0, 0},
        {0, 0, 1, 0},
        {0, 0, 0, 1}
    };

    P = mult(P, reflection);
    transformPoints();
    update();
}

void ModelView::reflectYZ()
{
    QVector<QVector<float>> reflection = {
        {-1, 0, 0, 0},
        {0, 1, 0, 0},
        {0, 0, 1, 0},
        {0, 0, 0, 1}
    };

    P = mult(P, reflection);
    transformPoints();
    update();
}

void ModelView::calculateCenter(QVector<float> &center)
{
    center = {0, 0, 0, 1};
    for (const auto &point : P) {
        center[0] += point[0];
        center[1] += point[1];
        center[2] += point[2];
    }
    center[0] /= P.size();
    center[1] /= P.size();
    center[2] /= P.size();
}

void ModelView::performRotation(float angle)
{
    float rad = angle * M_PI / 180.0f;
    float cosA = cos(rad);
    float sinA = sin(rad);

    // Вычисляю геометрический центр
    QVector<float> center;
    calculateCenter(center);

    // Матрица переноса к началу координат
    QVector<QVector<float>> translateToOrigin = {
        {1, 0, 0, 0},
        {0, 1, 0, 0},
        {0, 0, 1, 0},
        {-center[0], -center[1], -center[2], 1}
    };

    // Матрица возврата из начала координат
    QVector<QVector<float>> translateBack = {
        {1, 0, 0, 0},
        {0, 1, 0, 0},
        {0, 0, 1, 0},
        {center[0], center[1], center[2], 1}
    };

    // Суперпозиция преобразований: вращение вокруг OX, OY и OZ
    QVector<QVector<float>> rotation = {
        { cosA*cosA,  sinA*cosA,  -sinA,  0},
        { sinA*sinA*cosA-sinA*cosA, sinA*sinA*sinA + cosA*cosA, sinA*cosA, 0},
        { sinA*cosA*cosA+sinA*sinA, sinA*sinA*cosA-sinA*cosA, cosA*cosA, 0},
        {0, 0, 0, 1}
    };

    // перенос к началу -> вращение вокруг геом. центра-> возврат -> вращение вокруг начала координат
    QVector<QVector<float>> combinedTransform = mult(translateToOrigin, rotation);
    combinedTransform = mult(combinedTransform, translateBack);
    combinedTransform = mult(combinedTransform, rotation);

    P = mult(P, combinedTransform);
    transformPoints();
    update();
}

// Вращение относительно геометрического центра и точки (0,0,0) одновременно
void ModelView::rotateCenter()
{
    if (rotationTimer->isActive()) {
        rotationTimer->stop();
    } else {
        rotationTimer->start(16);
    }
}

ModelView::~ModelView()
{
    if (rotationTimer->isActive()) {
        rotationTimer->stop();
    }
}
