#include <QApplication>
#include <QMainWindow>
#include <QWidget>
#include <QPainter>
#include <QMouseEvent>
#include <QTimer>
#include <QVector3D>
#include <QMatrix4x4>
#include <QKeyEvent>
#include <cmath>
#include <vector>
#include <algorithm>
#include <set>

// Структура вершины
struct Vertex {
    QVector3D position;          // Исходные координаты в 3D-пространстве
    QVector3D normal;            // Нормаль вершины
    float intensity;             // Интенсивность освещения в вершине (0..1)
    QPointF screenPos;           // Перспективная проекция на экран (2D координаты)
    QVector3D rotatedPosition;   // Позиция после применения вращения
    QVector3D rotatedNormal;     // Нормаль после вращения

    Vertex() : intensity(0.0f) {}
    Vertex(QVector3D pos) : position(pos), intensity(0.0f) {}
};

// Структура треугольника
struct Triangle {
    int v1, v2, v3;              // Индексы вершин
    QVector3D normal;            // Нормаль плоскости треугольника
    float avgZ;                  // Средняя Z-координата (для сортировки по глубине)
    float intensity;             // Интенсивность для плоского закрашивания

    Triangle(int a, int b, int c) : v1(a), v2(b), v3(c), intensity(0.0f) {}
};

// Структура ребра
struct Edge {
    int yStart, yEnd;            // Начальный и конечный Y сканирования
    float xStart, xEnd;          // X-координаты на границах ребра
    float intensityStart, intensityEnd; // Значения освещения на границах
    float dx;                    // Приращение X на один пиксель по Y
    float dIntensity;            // Приращение интенсивности на один пиксель по Y
    float currentX;              // Текущая X-координата при сканировании
    float currentIntensity;      // Текущая интенсивность при сканировании

    Edge() : yStart(0), yEnd(0), xStart(0), xEnd(0),
        intensityStart(0), intensityEnd(0), dx(0),
        dIntensity(0), currentX(0), currentIntensity(0) {}
};

// Класс фигуры вращения
class Figure {
private:
    std::vector<QVector3D> curve;          // Опорные точки профиля
    std::vector<Vertex> vertices;          // Массив всех вершин
    std::vector<Triangle> triangles;       // Массив треугольников
    int slices;                            // Количество сегментов по горизонтали (вращение)
    int stacks;                            // Количество сегментов по вертикали (профиль)

public:
    Figure() : slices(36), stacks(20) {
        createCurve();          // Создание исходного профиля
        triangulate();          // Триангуляция
        calculateNormals();     // Расчёт нормалей для освещения
    }

    // Создание кривой
    void createCurve() {
        curve.clear();
        int points = stacks + 1;

        for (int i = 0; i < points; i++) {
            float t = (float)i / stacks;
            float y = 2 * (1.0f - 2.0f * t);  // Y меняется от -2 до 2
            // Радиус вычисляется по синусоидальной функции для получения плавной формы
            float radius = 0.5f + 0.3f * -sin(y * 1.5f);

            curve.push_back(QVector3D(radius, y, 0.0f));
        }
    }

    // Построение треугольной сетки поверхности вращения
    void triangulate() {
        vertices.clear();
        triangles.clear();

        // Генерация вершин путём вращения профиля
        for (int i = 0; i <= slices; i++) {
            float angle = 2.0f * M_PI * i / slices; //(0..2pi)
            float cosA = cos(angle);
            float sinA = sin(angle);

            for (int j = 0; j <= stacks; j++) {
                QVector3D profilePoint = curve[j];
                // Преобразование координат кривой поворотом вокруг Y
                float x = profilePoint.x() * cosA;
                float z = profilePoint.x() * sinA;
                float y = profilePoint.y();

                Vertex v(QVector3D(x, y, z));
                vertices.push_back(v);
            }
        }

        // Построение треугольников (по два на каждый четырёхугольник сетки)
        for (int i = 0; i < slices; i++) {
            for (int j = 0; j < stacks; j++) {
                int v1 = i * (stacks + 1) + j; // индекс нижней левой вершины
                int v2 = v1 + 1; // индекс нижней правой вершины
                int v3 = (i + 1) * (stacks + 1) + j; // индекс верхней левой вершины
                int v4 = v3 + 1; // индекс верхней правой вершины

                // Первый треугольник четырёхугольника
                triangles.push_back(Triangle(v1, v3, v2));
                // Второй треугольник
                triangles.push_back(Triangle(v2, v3, v4));
            }
        }
    }

    // Вычисление нормалей для вершин (взвешенных по площади треугольников)
    void calculateNormals() {
        // Сначала вычисляем нормали для каждого треугольника
        for (Triangle& tri : triangles) {
            QVector3D v1 = vertices[tri.v1].position;
            QVector3D v2 = vertices[tri.v2].position;
            QVector3D v3 = vertices[tri.v3].position;

            QVector3D edge1 = v2 - v1;
            QVector3D edge2 = v3 - v1;
            tri.normal = QVector3D::crossProduct(edge1, edge2).normalized();
        }

        // Накопление нормалей в вершинах с весом, пропорциональным площади треугольника
        std::vector<QVector3D> vertexNormals(vertices.size(), QVector3D(0, 0, 0));

        for (const Triangle& tri : triangles) {
            // Вычисление площади треугольника
            QVector3D v1 = vertices[tri.v1].position;
            QVector3D v2 = vertices[tri.v2].position;
            QVector3D v3 = vertices[tri.v3].position;

            QVector3D edge1 = v2 - v1;
            QVector3D edge2 = v3 - v1;
            float area = QVector3D::crossProduct(edge1, edge2).length() / 2.0f;

            // Взвешенное суммирование нормалей
            vertexNormals[tri.v1] += tri.normal * area;
            vertexNormals[tri.v2] += tri.normal * area;
            vertexNormals[tri.v3] += tri.normal * area;
        }

        // Нормализация результирующих нормалей вершин (деление на длину вектора)
        for (size_t i = 0; i < vertices.size(); i++) {
            if (vertexNormals[i].length() > 0.0f) {
                vertices[i].normal = vertexNormals[i].normalized();
            }
        }
    }

    // Применение матрицы вращения ко всем вершинам и нормалям
    void rotateFigure(const QMatrix4x4& rotationMatrix) {
        for (Vertex& v : vertices) {
            // Поворот позиции вершины
            v.rotatedPosition = rotationMatrix * v.position;
            // Поворот нормали (используется только вращательная часть матрицы 3x3)
            v.rotatedNormal = rotationMatrix.mapVector(v.normal).normalized();
        }

        // Обновление средней Z-координаты для каждого треугольника (нужно для сортировки)
        for (Triangle& tri : triangles) {
            tri.avgZ = (vertices[tri.v1].rotatedPosition.z() +
                        vertices[tri.v2].rotatedPosition.z() +
                        vertices[tri.v3].rotatedPosition.z()) / 3.0f;
        }
    }

    // Расчёт освещения в вершинах по методу Гуро (интерполяция освещения между вершинами)
    void calculateIntensityGouraud(const QVector3D& lightDir) {
        QVector3D lightDirection = lightDir.normalized();

        // Вычисление интенсивности в каждой вершине
        for (Vertex& v : vertices) {
            QVector3D N = v.rotatedNormal;           // Нормаль после вращения
            QVector3D L = lightDirection;            // Направление на источник света
            float I_light = 0.7;                    // Интенсивность света
            float K_diffuse = 0.7;                   // Коэффициент дифф. отражения

            // Диффузная составляющая (закон Ламберта I_d = I_l * K_d * cos(ψ))
            float diffuse = std::max(0.0f, QVector3D::dotProduct(N, L)) * I_light * K_diffuse;

            // Фоновое освещение (равномерная подсветка I_a * K_a)
            float ambient = 0.2f;

            // Итоговая интенсивность
            v.intensity = ambient + diffuse;
            // Ограничение диапазона
            v.intensity = std::min(1.0f, std::max(0.0f, v.intensity));
        }
    }

    // Расчёт освещения для плоского закрашивания (единая интенсивность на весь треугольник)
    void calculateIntensityFlat(const QVector3D& lightDir) {
        QVector3D lightDirection = lightDir.normalized();

        for (Triangle& tri : triangles) {
            // Получаю вершины треугольника (после вращения)
            QVector3D v1 = vertices[tri.v1].rotatedPosition;
            QVector3D v2 = vertices[tri.v2].rotatedPosition;
            QVector3D v3 = vertices[tri.v3].rotatedPosition;

            // Вычисляю нормаль плоскости треугольника
            QVector3D edge1 = v2 - v1;
            QVector3D edge2 = v3 - v1;
            QVector3D faceNormal = QVector3D::crossProduct(edge1, edge2).normalized();

            float I_light = 0.7;                     // Интенсивность света
            float K_diffuse = 0.7;                   // Коэффициент дифф. отражения

            // Диффузная составляющая (закон Ламберта I_d = I_l * K_d * cos(ψ))
            float diffuse = std::max(0.0f, QVector3D::dotProduct(faceNormal, lightDirection))* I_light * K_diffuse;

            // Фоновое освещение (равномерная подсветка I_a * K_a)
            float ambient = 0.2f;

            // Итоговая интенсивность для всего треугольника
            tri.intensity = ambient + diffuse;

            // Ограничение и гамма-коррекция
            tri.intensity = std::min(1.0f, std::max(0.0f, tri.intensity));
        }
    }

    // Изменение детализации сетки (количество сегментов)
    void changeResolution(int deltaSlices, int deltaStacks) {
        int newSlices = slices + deltaSlices;
        int newStacks = stacks + deltaStacks;

        // Ограничение допустимого диапазона
        newSlices = std::max(4, std::min(100, newSlices));
        newStacks = std::max(3, std::min(50, newStacks));

        if (newSlices != slices || newStacks != stacks) {
            slices = newSlices;
            stacks = newStacks;

            // Перестроение геометрии с новыми параметрами
            createCurve();
            triangulate();
            calculateNormals();
        }
    }

    // Геттеры для статистики и параметров
    int getTotalTriangles() const { return triangles.size(); }
    int getSlicesValue() const { return slices; }
    int getStacksValue() const { return stacks; }
    std::vector<Vertex>& getVertices() { return vertices; }
    std::vector<Triangle>& getTriangles() { return triangles; }
    const std::vector<Triangle>& getTriangles() const { return triangles; }
};


// Основная сцена
class Scene : public QWidget {
private:
    Figure shape;                      // Геометрия фигуры
    QVector3D lightDirection;         // Направление на источник света в мировых координатах
    float rotationAngle;              // Текущий угол вращения вокруг оси Y
    bool showNormals;                 // Флаг отображения нормалей
    QMatrix4x4 currentRotation;       // Текущая матрица вращения фигуры
    QTimer* rotateTimer;              // Таймер для автоматического вращения
    bool isRotating;                  // Флаг активного автоматического вращения
    int displayMode;                  // Режим отображения: 0-Гуро, 1-каркас, 2-плоское

public:
    Scene(QWidget *parent = nullptr) : QWidget(parent),
        rotationAngle(0.0f),
        showNormals(false),
        isRotating(true),
        displayMode(0) {

        // Начальное направление света (по оси Z в мировых координатах)
        lightDirection = QVector3D(0.0f, 0.0f, 1.0f).normalized();

        // Настройка таймера для плавного вращения
        rotateTimer = new QTimer(this);
        connect(rotateTimer, &QTimer::timeout, this, [this]() {
            if (isRotating) {
                rotationAngle += 2.0f;
                if (rotationAngle > 360.0f) rotationAngle -= 360.0f;

                // Обновление матрицы вращения фигуры
                currentRotation.setToIdentity(); // сброс к единичной матрицы
                currentRotation.rotate(rotationAngle, QVector3D(0, 1, 0)); // currentRotation * матрица вращения на rotationAngle градусов вокруг оси Y
                update();
            }
        });
        rotateTimer->start(50);  // 20 кадров в секунду

        setMinimumSize(800, 600);
        setFocusPolicy(Qt::StrongFocus);  // Для обработки клавиатуры
    }

    // Получение текущего направления света (повернутый нормализованный вектор)
    QVector3D getCurrentLightDirection() {
        return currentRotation.mapVector(lightDirection).normalized();
    }

    // Инициализация структуры ребра для работы сканирующей строки
    void initEdge(const Vertex& v1, const Vertex& v2, Edge& edge) {
        float y1 = v1.screenPos.y();
        float y2 = v2.screenPos.y();

        // Упорядочивание по Y (сверху вниз)
        if (y1 > y2) {
            // Если v1 ниже v2, меняю их местами
            edge.xStart = v2.screenPos.x();
            edge.xEnd = v1.screenPos.x();
            edge.intensityStart = v2.intensity;
            edge.intensityEnd = v1.intensity;
            edge.yStart = (int)std::floor(y2 + 0.5f);
            edge.yEnd = (int)std::floor(y1 + 0.5f);
        } else {
            edge.xStart = v1.screenPos.x();
            edge.xEnd = v2.screenPos.x();
            edge.intensityStart = v1.intensity;
            edge.intensityEnd = v2.intensity;
            edge.yStart = (int)std::floor(y1 + 0.5f);
            edge.yEnd = (int)std::floor(y2 + 0.5f);
        }

        // Вычисление приращений
        float dy = edge.yEnd - edge.yStart; // Высота ребра в пикселях
        if (dy > 0) {
            edge.dx = (edge.xEnd - edge.xStart) / dy; // Насколько изменяется X при перемещении на 1 пиксель по Y (угол наклона ребра)
            edge.dIntensity = (edge.intensityEnd - edge.intensityStart) / dy; // Насколько изменяется интенсивность при перемещении на 1 пиксель по Y
        } else {
            edge.dx = 0;
            edge.dIntensity = 0;
        }

        // Установка начальных координат сканирования
        edge.currentX = edge.xStart;
        edge.currentIntensity = edge.intensityStart;
    }

    // Рисование треугольника с закраской по методу Гуро
    void drawTriangleGouraud(QPainter& painter, Vertex& vA, Vertex& vB, Vertex& vC) {
        // Сортировка вершин по возрастанию Y
        std::vector<Vertex*> sortedVertices = {&vA, &vB, &vC};
        std::sort(sortedVertices.begin(), sortedVertices.end(),
                  [](const Vertex* a, const Vertex* b) {
                      return a->screenPos.y() < b->screenPos.y();
                  });

        Vertex* top = sortedVertices[0];
        Vertex* middle = sortedVertices[1];
        Vertex* bottom = sortedVertices[2];

        // Проверка на вырожденный треугольник (всё на одной линии)
        if (qFuzzyCompare(top->screenPos.y(), bottom->screenPos.y())) {
            return;
        }

        // Определение, с какой стороны от ребра top-bottom находится вершина middle
        // t - параметр интерполяции (0 в точке top, 1 в точке bottom)
        float t = (middle->screenPos.y() - top->screenPos.y()) /
                  (bottom->screenPos.y() - top->screenPos.y());
        // xOnTopBottom - X-координата на ребре top-bottom на уровне Y вершины middle
        float xOnTopBottom = top->screenPos.x() +
                             t * (bottom->screenPos.x() - top->screenPos.x());

        Edge leftEdge, rightEdge;

        if (middle->screenPos.x() < xOnTopBottom - 0.001f) {
            // middle слева - верхняя часть: left=top-middle, right=top-bottom
            initEdge(*top, *middle, leftEdge);
            initEdge(*top, *bottom, rightEdge);
        } else {
            // middle справа - верхняя часть: left=top-bottom, right=top-middle
            initEdge(*top, *bottom, leftEdge);
            initEdge(*top, *middle, rightEdge);
        }

        // Отрисовка верхней части треугольника (от top до middle)
        int startY = std::max(0, leftEdge.yStart);
        int endY = std::min(height() - 1, (int)std::floor(middle->screenPos.y() + 0.5f));
        startY = std::min(startY, endY);

        // Для каждой строки Y проверяю, что текущая строка Y находится в пределах обоих ребер и
        // отрисовываю горизонтальный отрезок
        for (int y = startY; y <= endY; y++) {
            if (y >= leftEdge.yStart && y <= leftEdge.yEnd &&
                y >= rightEdge.yStart && y <= rightEdge.yEnd) {
                drawScanLine(painter, y, leftEdge.currentX, rightEdge.currentX,
                             leftEdge.currentIntensity, rightEdge.currentIntensity);
            }

            // Обновление текущих значений на рёбрах
            if (y >= leftEdge.yStart && y <= leftEdge.yEnd) {
                leftEdge.currentX += leftEdge.dx;
                leftEdge.currentIntensity += leftEdge.dIntensity;
            }
            if (y >= rightEdge.yStart && y <= rightEdge.yEnd) {
                rightEdge.currentX += rightEdge.dx;
                rightEdge.currentIntensity += rightEdge.dIntensity;
            }
        }

        // Перестройка рёбер для нижней части треугольника
        if (middle->screenPos.x() < xOnTopBottom - 0.001f) {
            // left ребро меняется на middle-bottom
            initEdge(*middle, *bottom, leftEdge);
            // right ребро продолжается, пропускаю отрисованные строки
            int skipRows = std::max(0, endY - rightEdge.yStart + 1);
            rightEdge.currentX = rightEdge.xStart + skipRows * rightEdge.dx;
            rightEdge.currentIntensity = rightEdge.intensityStart + skipRows * rightEdge.dIntensity;
        } else {
            // right ребро меняется на middle-bottom
            initEdge(*middle, *bottom, rightEdge);
            // left ребро продолжается, пропускаю отрисованные строки
            int skipRows = std::max(0, endY - leftEdge.yStart + 1);
            leftEdge.currentX = leftEdge.xStart + skipRows * leftEdge.dx;
            leftEdge.currentIntensity = leftEdge.intensityStart + skipRows * leftEdge.dIntensity;
        }

        // Отрисовка нижней части треугольника (от middle до bottom)
        startY = std::max(0, endY + 1); // начинаю со следующей строки после окончания верхней части
        endY = std::min(height() - 1, (int)std::floor(bottom->screenPos.y() + 0.5f));
        startY = std::min(startY, endY);

        for (int y = startY; y <= endY; y++) {
            if (y >= leftEdge.yStart && y <= leftEdge.yEnd &&
                y >= rightEdge.yStart && y <= rightEdge.yEnd) {
                drawScanLine(painter, y, leftEdge.currentX, rightEdge.currentX,
                             leftEdge.currentIntensity, rightEdge.currentIntensity);
            }

            if (y >= leftEdge.yStart && y <= leftEdge.yEnd) {
                leftEdge.currentX += leftEdge.dx;
                leftEdge.currentIntensity += leftEdge.dIntensity;
            }
            if (y >= rightEdge.yStart && y <= rightEdge.yEnd) {
                rightEdge.currentX += rightEdge.dx;
                rightEdge.currentIntensity += rightEdge.dIntensity;
            }
        }
    }

    // Отрисовка одной строки сканирования с интерполяцией интенсивности
    void drawScanLine(QPainter& painter, int y, float x1, float x2,
                      float intensity1, float intensity2) {
        // Гарантия порядка слева направо
        if (x1 > x2) {
            std::swap(x1, x2);
            std::swap(intensity1, intensity2);
        }

        // Ограничение координат экранными границами
        x1 = std::max(0.0f, std::min((float)width() - 1, x1));
        x2 = std::max(0.0f, std::min((float)width() - 1, x2));

        // Проверка на вырожденный отрезок (рисую точку)
        if (x2 - x1 < 0.5f) {
            int gray = qRound(intensity1 * 255);
            gray = std::min(255, std::max(0, gray));
            painter.setPen(QColor(gray, gray, gray));
            painter.drawPoint(qRound(x1), y);
            return;
        }

        // Определение диапазона целых пикселей для отрисовки
        int startX = (int)std::floor(x1 + 0.5f);
        int endX = (int)std::floor(x2 + 0.5f);
        startX = std::max(0, startX);
        endX = std::min(width() - 1, endX);

        // Отрисовка всех пикселей в строке
        for (int x = startX; x <= endX; x++) {
            // Параметр t от 0 (левая граница) до 1 (правая граница)
            float t = (x - x1) / (x2 - x1);
            t = std::max(0.0f, std::min(1.0f, t));

            // Интерполяция интенсивности
            float pixelIntensity = intensity1 + t * (intensity2 - intensity1);

            // Преобразование в градации серого
            int gray = qRound(pixelIntensity * 255);
            gray = std::min(255, std::max(0, gray));

            painter.setPen(QColor(gray, gray, gray));
            painter.drawPoint(x, y);
        }
    }

    // Отрисовка каркаса (только рёбра треугольников)
    void drawTriangulated(QPainter& painter, std::vector<Vertex>& vertices, std::vector<Triangle>& triangles) {
        // Устанавливаю белый цвет для всех рёбер
        painter.setPen(QPen(Qt::white, 1));

        // Множество для предотвращения дублирования рёбер
        std::set<std::pair<int, int>> drawnEdges;

        for (const Triangle& tri : triangles) {
            int indixesV[3] = {tri.v1, tri.v2, tri.v3};

            // Обработка трёх рёбер треугольника
            for (int i = 0; i < 3; i++) {
                int v1 = indixesV[i];
                int v2 = indixesV[(i + 1) % 3];

                // Упорядоченная пара для уникальности ребра
                std::pair<int, int> edge = (v1 < v2) ? std::make_pair(v1, v2) : std::make_pair(v2, v1);

                // Рисую ребро только если его ещё не было
                if (drawnEdges.find(edge) == drawnEdges.end()) {
                    drawnEdges.insert(edge);

                    const Vertex& vertex1 = vertices[v1];
                    const Vertex& vertex2 = vertices[v2];

                    painter.drawLine(vertex1.screenPos, vertex2.screenPos);
                }
            }
        }
    }

    // Отрисовка с плоским закрашиванием (по одной интенсивности на треугольник)
    void drawFlatShading(QPainter& painter, std::vector<Vertex>& vertices, std::vector<Triangle>& triangles) {
        // Сортировка треугольников по глубине (задние рисуются первыми)
        std::sort(triangles.begin(), triangles.end(),
                  [](const Triangle& a, const Triangle& b) {
                      return a.avgZ > b.avgZ;
                  });

        // Отрисовка треугольников
        for (const Triangle& tri : triangles) {
            const Vertex& v1 = vertices[tri.v1];
            const Vertex& v2 = vertices[tri.v2];
            const Vertex& v3 = vertices[tri.v3];

            // Преобразование интенсивности в цвет
            int gray = qRound(tri.intensity * 255);
            gray = std::min(255, std::max(0, gray));
            QColor triangleColor(gray, gray, gray);

            // Построение полигона
            QPolygonF polygon;
            polygon << v1.screenPos << v2.screenPos << v3.screenPos;

            painter.setBrush(triangleColor);
            painter.setPen(Qt::NoPen);
            painter.drawPolygon(polygon);
        }
    }

    // Проекция 3D точки на экран (перспектива)
    QPointF projectPoint(const QVector3D& point) {
        float scale = 250.0f;
        QPoint center(width() / 2, height() / 2);

        // Перспективное преобразование
        float z = point.z() + 5.0f; // // Сдвиг камеры на 5 единиц вперед
        if (z <= 0.1f) z = 0.1f;  // Защита от деления на ноль

        float xProj = point.x() / z * scale;
        float yProj = -point.y() / z * scale;  // Инвертирую Y для привычной системы координат

        return QPointF(center.x() + xProj, center.y() + yProj);
    }

    // Переключение отображения нормалей
    void toggleNormals() {
        showNormals = !showNormals;
        update();
    }

    // Переключение автоматического вращения
    void toggleRotation() {
        isRotating = !isRotating;
        update();
    }

    // Смена режима отображения (Гуро -> каркас -> плоское -> Гуро...)
    void nextDisplayMode() {
        displayMode = (displayMode + 1) % 3;
        update();
    }

    // Увеличение детализации фигуры (больше сегментов)
    void increaseDetail() {
        shape.changeResolution(2, 1);
        update();
    }

    // Уменьшение детализации фигуры (меньше сегментов)
    void decreaseDetail() {
        shape.changeResolution(-2, -1);
        update();
    }

    // Ручное вращение фигуры (используется при выключенном автовращении)
    void rotateManual(float deltaAngle) {
        rotationAngle += deltaAngle;
        if (rotationAngle > 360.0f) rotationAngle -= 360.0f;
        if (rotationAngle < 0.0f) rotationAngle += 360.0f;

        currentRotation.setToIdentity();
        currentRotation.rotate(rotationAngle, QVector3D(0, 1, 0));
        update();
    }

    // Текстовое описание текущего режима отображения
    QString getDisplayModeName() const {
        switch (displayMode) {
        case 0: return "Метод Гуро";
        case 1: return "Каркас (после триангуляции)";
        case 2: return "Плоское закрашивание";
        default: return "Неизвестный режим";
        }
    }

protected:
    // Основной метод отрисовки
    void paintEvent(QPaintEvent* event) override {
        Q_UNUSED(event);

        QPainter painter(this);
        painter.setRenderHint(QPainter::Antialiasing, false);  // Отключаю сглаживание

        // Чёрный фон
        painter.fillRect(rect(), Qt::black);

        // Обновление позиций и нормалей с учётом текущего вращения
        shape.rotateFigure(currentRotation);

        // Проекция всех вершин на экран
        auto& vertices = shape.getVertices();
        for (auto& v : vertices) {
            v.screenPos = projectPoint(v.rotatedPosition);
        }

        // Обработка разных режимов отображения
        switch (displayMode) {
        case 0:  // Метод Гуро
            // Передаю текущее направление света
            shape.calculateIntensityGouraud(getCurrentLightDirection());
            {
                auto& triangles = shape.getTriangles();
                // Сортировка по глубине для корректного перекрытия
                std::sort(triangles.begin(), triangles.end(),
                          [](const Triangle& a, const Triangle& b) {
                              return a.avgZ > b.avgZ;
                          });
                // Отрисовка каждого треугольника
                for (const Triangle& tri : triangles) {
                    drawTriangleGouraud(painter, vertices[tri.v1], vertices[tri.v2], vertices[tri.v3]);
                }
            }
            break;

        case 1:  // Каркасный режим
            drawTriangulated(painter, vertices, shape.getTriangles());
            break;

        case 2:  // Плоское закрашивание
            // Передаю текущее направление света
            shape.calculateIntensityFlat(getCurrentLightDirection());
            drawFlatShading(painter, vertices, shape.getTriangles());
            break;
        }

        // Отрисовка нормалей
        if (showNormals) {
            drawNormals(painter, vertices);
        }

        // Отображение информационной панели
        painter.setPen(Qt::white);
        painter.drawText(10, 20, QString("Режим: %1").arg(getDisplayModeName()));
        painter.drawText(10, 40, QString("Треугольников: %1").arg(shape.getTotalTriangles()));
        painter.drawText(10, 60, QString("Вершин: %1").arg(vertices.size()));
        painter.drawText(10, 80, QString("Угол: %1°").arg((int)rotationAngle % 360));
        painter.drawText(10, 100, QString("Сегменты: %1×%2").arg(shape.getSlicesValue()).arg(shape.getStacksValue()));

        if (showNormals) {
            painter.drawText(10, 120, "Нормали: зелёные - вершины, красные - треугольники");
        }
    }

    // Отрисовка нормалей
    void drawNormals(QPainter& painter, const std::vector<Vertex>& vertices) {
        const auto& triangles = shape.getTriangles();

        // Нормали вершин (зелёные)
        painter.setPen(QPen(Qt::green, 1));
        painter.setBrush(Qt::green);

        for (size_t i = 0; i < vertices.size(); i += 1) {
            const Vertex& v = vertices[i];
            QPointF p1 = v.screenPos;
            QPointF p2 = projectPoint(v.rotatedPosition + v.rotatedNormal * 0.1f); // 0.1f - коэффициент масштаба отображения
            painter.drawLine(p1, p2);
            painter.drawEllipse(p1, 1, 1);
        }

        // Нормали треугольников (красные)
        painter.setPen(QPen(Qt::red, 1));
        painter.setBrush(Qt::red);

        for (size_t i = 0; i < triangles.size(); i += 1) {
            const Triangle& tri = triangles[i];

            // Центр треугольника
            QVector3D center = (vertices[tri.v1].rotatedPosition +
                                vertices[tri.v2].rotatedPosition +
                                vertices[tri.v3].rotatedPosition) / 3.0f;

            // Нормаль треугольника после вращения
            QVector3D triNormal = currentRotation.mapVector(tri.normal).normalized();

            QPointF p1 = projectPoint(center);
            QPointF p2 = projectPoint(center + triNormal * 0.1f);

            painter.drawLine(p1, p2);
            painter.drawEllipse(p1, 1, 1);
        }
    }

    // Обработка нажатий кнопок мыши
    void mousePressEvent(QMouseEvent* event) override {
        if (event->button() == Qt::LeftButton) {
            nextDisplayMode();      // ЛКМ - смена режима отображения
        } else if (event->button() == Qt::RightButton) {
            toggleNormals();        // ПКМ - переключение нормалей
        }
    }

    // Обработка нажатий клавиш
    void keyPressEvent(QKeyEvent* event) override {
        switch (event->key()) {
        case Qt::Key_Space:
            toggleRotation();      // Пробел - вкл/выкл вращение
            break;
        case Qt::Key_Left:
            if (!isRotating) rotateManual(-5.0f);  // Стрелка влево
            break;
        case Qt::Key_Right:
            if (!isRotating) rotateManual(5.0f);   // Стрелка вправо
            break;
        case Qt::Key_Up:
            increaseDetail();      // Стрелка вверх - больше деталей
            break;
        case Qt::Key_Down:
            decreaseDetail();      // Стрелка вниз - меньше деталей
            break;
        case Qt::Key_M:
            nextDisplayMode();     // M - смена режима отображения
            break;
        case Qt::Key_N:
            toggleNormals();       // N - нормали вкл/выкл
            break;
        case Qt::Key_Escape:
            qApp->quit();          // Esc - выход
            break;
        default:
            QWidget::keyPressEvent(event);
        }
    }
};

// Главное окно приложения
class MainWindow : public QMainWindow {
public:
    MainWindow() {
        Scene* scene = new Scene(this);
        setCentralWidget(scene);
        setWindowTitle("ЛР3_ПИ21_Паксеева");
        resize(800, 600);
    }
};

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);

    MainWindow window;
    window.show();

    return app.exec();
}
