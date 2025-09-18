#ifndef MODEL_VIEW_H
#define MODEL_VIEW_H

#include <QWidget>
#include <QPainter>

class ModelView : public QWidget
{
    Q_OBJECT

public:
    explicit ModelView(QWidget *parent = nullptr);
    ~ModelView();
    void drawAxis(QPainter &painter);
    void drawP(QPainter &painter);
    void transformPoints();
    void performRotation(float angle);
    void calculateCenter(QVector<float> &center);

    // Матричная операция
    QVector<QVector<float>> mult(const QVector<QVector<float>> &X, const QVector<QVector<float>> &Y);

public slots:
    void setDefaultPosition();
    void moveX(float dx);
    void moveY(float dy);
    void moveZ(float dz);
    void rotateX(float angle);
    void rotateY(float angle);
    void rotateZ(float angle);
    void rotateCenter();
    void scale(float sx, float sy, float sz);
    void reflectXY();
    void reflectXZ();
    void reflectYZ();

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    QVector<QVector<float>> P; // Вершины буквы
    QVector<QVector<float>> proection; // Матрица проекции
    QVector<QVector<float>> transformedPoints; // Преобразованные точки
    int centerX, centerY; // Начало координат
    QTimer* rotationTimer; // Таймер для реализации анимации
    float rotationAngle; // Угол поворота на тик таймера
};

#endif // MODEL_VIEW_H
