#include "kg2.h"
#include "./ui_kg2.h"
#include <QPainter>
#include <QFile>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <QLabel>
#include <QGroupBox>
#include <QApplication>

// Реализация Polygon
Polygon::Polygon(int id, const std::vector<Point3D>& verts, const QColor& col, const QVector<QVector<float>>& projectionMatrix)
    : id(id), vertices(verts), color(col), active(false) {

    transformedVertices = vertices;
    applyProjection(projectionMatrix);

    calculatePlane();

    double minY = transformedVertices[0].y;
    double maxY = transformedVertices[0].y;
    for (const auto& v : transformedVertices) {
        if (v.y < minY) minY = v.y;
        if (v.y > maxY) maxY = v.y;
    }

    topScanLine = static_cast<int>(std::ceil(minY));
    int bottomScanLine = static_cast<int>(std::floor(maxY));
    deltaY = bottomScanLine - topScanLine + 1;
}

void Polygon::calculatePlane() {
    if (transformedVertices.size() < 3) return;

    Point3D v0 = transformedVertices[0];
    Point3D v1 = transformedVertices[1];
    Point3D v2 = transformedVertices[2];

    double A = (v1.y - v0.y) * (v2.z - v0.z) - (v1.z - v0.z) * (v2.y - v0.y);
    double B = (v1.z - v0.z) * (v2.x - v0.x) - (v1.x - v0.x) * (v2.z - v0.z);
    double C = (v1.x - v0.x) * (v2.y - v0.y) - (v1.y - v0.y) * (v2.x - v0.x);
    double D = -(A * v0.x + B * v0.y + C * v0.z);

    a = A; b = B; c = C; d = D;
}

double Polygon::getZ(double x, double y) const {
    if (std::abs(c) > 1e-10) {
        return (a * x + b * y + d) / c;
    }
    return 0;
}

void Polygon::applyProjection(const QVector<QVector<float>>& projectionMatrix) {
    for (auto& vertex : transformedVertices) {
        QVector<QVector<float>> pointMatrix = {
            {static_cast<float>(vertex.x), static_cast<float>(vertex.y), static_cast<float>(vertex.z), 1.0f}
        };

        QVector<QVector<float>> result = mult(pointMatrix, projectionMatrix);

        // Координаты вершины после проецирования
        vertex.x = result[0][0];
        vertex.y = result[0][1];
        vertex.z = result[0][2];
    }
}

QVector<QVector<float>> Polygon::mult(const QVector<QVector<float>> &A, const QVector<QVector<float>> &B) const {
    QVector<QVector<float>> result(A.size(), QVector<float>(B[0].size(), 0));

    for (int i = 0; i < A.size(); i++) {
        for (int j = 0; j < B[0].size(); j++) {
            for (int k = 0; k < A[0].size(); k++) {
                result[i][j] += A[i][k] * B[k][j];
            }
        }
    }
    return result;
}

// Реализация PolygonRenderer
PolygonRenderer::PolygonRenderer(QWidget* parent)
    : QWidget(parent), currentScanLine(0), isPaused(true), showStepByStep(false), backgroundColor(Qt::black) {
    setFixedSize(500, 500);
    centerX = 0;
    centerY = height();

    // Инициализация матрицы параллельной проекции на плоскость XY
    projectionMatrix = {
        {1, 0, 0, 0},
        {0, -1, 0, 0},
        {0, 0, 1, 0},
        {static_cast<float>(centerX), static_cast<float>(centerY), 0, 1}
    };
}

void PolygonRenderer::clearPolygons() {
    polygons.clear();
    activePolygons.clear();
    activeEdges.clear();
    drawnSegments.clear();
    polygonGroups.clear();
}

void PolygonRenderer::initializePolygonGroups() {
    polygonGroups.resize(height() + 1);
    for (auto& poly : polygons) {
        if (poly.topScanLine < polygonGroups.size()) {
            polygonGroups[poly.topScanLine].push_back(&poly);
        }
    }
}

void PolygonRenderer::loadPolygonsFromFile(const QString& filename) {
    clearPolygons();

    QFile file(filename);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qDebug() << "Cannot open file:" << filename;
        return;
    }

    QTextStream in(&file);
    std::vector<QColor> colors = {Qt::red, Qt::green, Qt::blue, Qt::yellow, Qt::magenta, Qt::cyan};
    int polygonId = 0;

    while (!in.atEnd()) {
        QString line = in.readLine().trimmed();
        if (line.isEmpty() || line.startsWith("#")) continue;

        // Формат: x1,y1,z1;x2,y2,z2;x3,y3,z3
        QStringList verticesStr = line.split(";");
        std::vector<Point3D> vertices;

        for (const QString& vertexStr : verticesStr) {
            QStringList coords = vertexStr.split(",");
            if (coords.size() == 3) {
                double x = coords[0].toDouble();
                double y = coords[1].toDouble();
                double z = coords[2].toDouble();
                vertices.emplace_back(x, y, z);
            }
        }

        if (vertices.size() >= 3) {
            QColor color = colors[polygonId % colors.size()];
            polygons.emplace_back(polygonId, vertices, color, projectionMatrix);
            polygonId++;
        }
    }

    file.close();
    initializePolygonGroups();
    resetScan();
    update();
}

// Генерация 5 случайных многоугольников с 3-6 вершинами
void PolygonRenderer::generateRandomPolygons() {
    clearPolygons();

    std::vector<QColor> colors = {Qt::red, Qt::green, Qt::blue, Qt::yellow, Qt::magenta, Qt::cyan};

    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> vertexCountDist(3, 6);
    std::uniform_real_distribution<> coordDist(50.0, 300.0);
    std::uniform_real_distribution<> zDist(50.0, 150.0);
    std::uniform_real_distribution<> angleDist(0.0, M_PI / 3);
    std::uniform_real_distribution<> posDist(100.0, 400.0);

    for (int i = 0; i < 5; ++i) {
        int numVertices = vertexCountDist(gen);
        std::vector<Point3D> vertices;
        QColor color = colors[i % colors.size()];

        double fixedZ = zDist(gen);
        double centerX = posDist(gen);
        double centerY = posDist(gen);

        for (int j = 0; j < numVertices; ++j) {
            double angle = 2 * M_PI * j / numVertices;
            double radius = coordDist(gen) * 0.3 + 30.0;
            double x = centerX + radius * cos(angle);
            double y = centerY + radius * sin(angle);
            vertices.emplace_back(x, y, fixedZ);
        }

        double rotationAngleX = angleDist(gen);
        double rotationAngleY = angleDist(gen);
        double rotationAngleZ = angleDist(gen);

        applyRotation(vertices, rotationAngleX, rotationAngleY, rotationAngleZ);
        polygons.emplace_back(i, vertices, color, projectionMatrix);
    }

    initializePolygonGroups();
    resetScan();
    update();
}

void PolygonRenderer::applyRotation(std::vector<Point3D>& vertices, double angleX, double angleY, double angleZ) {
    // Вычисляем центр многоугольника
    double centerX = 0, centerY = 0, centerZ = 0;
    for (const auto& v : vertices) {
        centerX += v.x;
        centerY += v.y;
        centerZ += v.z;
    }
    centerX /= vertices.size();
    centerY /= vertices.size();
    centerZ /= vertices.size();

    // Суперпозиция матриц поворота (Z * Y * X)
    double cosX = cos(angleX), sinX = sin(angleX);
    double cosY = cos(angleY), sinY = sin(angleY);
    double cosZ = cos(angleZ), sinZ = sin(angleZ);

    QVector<QVector<float>> rotationMatrix = {
        {static_cast<float>(cosY * cosZ),
         static_cast<float>(cosX * sinZ + sinX * sinY * cosZ),
         static_cast<float>(sinX * sinZ - cosX * sinY * cosZ),
         0.0f},
        {static_cast<float>(-cosY * sinZ),
         static_cast<float>(cosX * cosZ - sinX * sinY * sinZ),
         static_cast<float>(sinX * cosZ + cosX * sinY * sinZ),
         0.0f},
        {static_cast<float>(sinY),
         static_cast<float>(-sinX * cosY),
         static_cast<float>(cosX * cosY),
         0.0f},
        {0.0f, 0.0f, 0.0f, 1.0f}
    };

    // Применяем поворот к каждой вершине
    for (auto& vertex : vertices) {
        // Смещаем к центру многоугольника и вращаем вокруг него
        double x = vertex.x - centerX;
        double y = vertex.y - centerY;
        double z = vertex.z - centerZ;

        QVector<QVector<float>> pointMatrix = {
            {static_cast<float>(x), static_cast<float>(y), static_cast<float>(z), 1.0f}
        };

        QVector<QVector<float>> result(pointMatrix.size(), QVector<float>(rotationMatrix[0].size(), 0));

        for (int i = 0; i < pointMatrix.size(); i++) {
            for (int j = 0; j < rotationMatrix[0].size(); j++) {
                for (int k = 0; k < pointMatrix[0].size(); k++) {
                    result[i][j] += pointMatrix[i][k] * rotationMatrix[k][j];
                }
            }
        }

        // Возвращаем на место и обновляем вершину
        vertex.x = result[0][0] + centerX;
        vertex.y = result[0][1] + centerY;
        vertex.z = result[0][2] + centerZ;
    }
}

void PolygonRenderer::processScanLine() {
    if (isPaused) return;

    if (currentScanLine >= height()) {
        resetScan();
        return;
    }

    // Обновление активных многоугольников
    updateActivePolygons();

    // Обновление активных ребер
    updateActiveEdges();

    // Сортировка активных ребер
    sortActiveEdges();

    // Обработка интервалов сканирующей строки
    processScanLineIntervals();

    currentScanLine++;
    emit statsUpdated();
    update();
}

void PolygonRenderer::updateActivePolygons() {
    // Добавляем новые многоугольники из группы текущей строки
    if (currentScanLine < polygonGroups.size()) {
        for (auto* poly : polygonGroups[currentScanLine]) {
            if (!poly->active) {
                poly->active = true;
                activePolygons.push_back(poly);
            }
        }
    }

    // Удаляем завершенные многоугольники
    std::vector<Polygon*> newActivePolygons;
    for (auto* poly : activePolygons) {
        poly->deltaY--;
        if (poly->deltaY > 0) {
            newActivePolygons.push_back(poly);
        } else {
            poly->active = false;
        }
    }
    activePolygons = newActivePolygons;
}

void PolygonRenderer::updateActiveEdges() {
    // Обновляем координаты X для активных ребер
    for (auto& edge : activeEdges) {
        edge.currentX += edge.deltaX;
        edge.deltaY--;
    }

    // Удаляем завершенные ребра, когда достигли нижней вершины
    activeEdges.erase(
        std::remove_if(activeEdges.begin(), activeEdges.end(),
                       [](const Edge& e) { return e.deltaY <= 0; }),
        activeEdges.end()
        );

    // Добавляем новые активные ребра для многоугольников на текущей строке
    for (auto* poly : activePolygons) {
        addNewEdgesForPolygon(poly);
    }
}

void PolygonRenderer::addNewEdgesForPolygon(Polygon* poly) {
    for (size_t i = 0; i < poly->transformedVertices.size(); ++i) {
        const Point3D& start = poly->transformedVertices[i];
        const Point3D& end = poly->transformedVertices[(i + 1) % poly->transformedVertices.size()];

        // Пропускаем горизонтальные ребра
        if (std::abs(start.y - end.y) < 1e-6) continue;

        // Определяем, какая вершина верхняя
        const Point3D& top = (start.y < end.y) ? start : end;
        const Point3D& bottom = (start.y < end.y) ? end : start;

        // Ребро активируется, когда сканирующая строка достигает y верхней вершины
        // И удаляется из списка активных, когда достигает y нижней вершины
        if (currentScanLine >= std::floor(top.y) && currentScanLine < std::floor(bottom.y)) {

            // Проверяем, не добавлено ли уже это ребро в список активных
            bool edgeExists = false;
            for (const auto& existingEdge : activeEdges) {
                if (existingEdge.polygonId == poly->id &&
                    std::abs(existingEdge.startIndex - static_cast<int>(i)) == 0) {
                    edgeExists = true;
                    break;
                }
            }

            if (!edgeExists) {
                // Вычисляем начальную X-координату для текущей сканирующей строки
                double t = (currentScanLine + 0.5 - top.y) / (bottom.y - top.y); // +0.5 по соглашению о половине интервала между сканирующими строками
                double x = top.x + t * (bottom.x - top.x);
                double deltaX = (bottom.x - top.x) / (bottom.y - top.y);

                // Вычисляем оставшееся количество строк для этого ребра
                int deltaY = static_cast<int>(std::floor(bottom.y)) - currentScanLine;
                if (deltaY < 1) deltaY = 1;

                activeEdges.emplace_back(poly->id, static_cast<int>(i), x, deltaX, deltaY);
            }
        }
    }
}

void PolygonRenderer::sortActiveEdges() {
    std::sort(activeEdges.begin(), activeEdges.end(),
              [](const Edge& a, const Edge& b) { return a.currentX < b.currentX; });
}

void PolygonRenderer::processScanLineIntervals() {
    double x_left = 0;
    double x_max = width();

    std::stack<double> intersectionStack;
    size_t edgeIndex = 0;
    int polygonCounter = 0;
    int currentActivePolygon = -1;
    std::set<int> activePolygonsAtPoint;

    while (true) {
        // Проверка условий выхода
        if (edgeIndex >= activeEdges.size() && x_left >= x_max) {
            break;
        }

        if (edgeIndex >= activeEdges.size() && x_left < x_max) {
            // Нет активных ребер, но есть оставшаяся часть строки
            if (polygonCounter == 0) {
                // Фон
                drawnSegments.emplace_back(currentScanLine, x_left, x_max,
                                           -1, backgroundColor);
                break;
            }
        }

        double x_right = (edgeIndex < activeEdges.size()) ? activeEdges[edgeIndex].currentX : x_max;

        // Обработка интервала [x_left, x_right]
        if (polygonCounter == 0) {
            // Фон
            drawnSegments.emplace_back(currentScanLine, x_left, x_right,
                                       -1, backgroundColor);
        } else if (polygonCounter == 1 && currentActivePolygon != -1) {
            // Сохраняем сегмент для отрисовки
            drawnSegments.emplace_back(currentScanLine, x_left, x_right,
                                       currentActivePolygon, polygons[currentActivePolygon].color);
        } else if (polygonCounter > 1) {
            // Если есть пересечения в стеке, используем ближайшую точку пересечения
            if (!intersectionStack.empty() && intersectionStack.top() < x_right) {
                x_right = intersectionStack.top();
                intersectionStack.pop();
            }

            // Проверяем пересечения между активными многоугольниками
            bool hasIntersection = false;

            std::vector<int> polyList(activePolygonsAtPoint.begin(), activePolygonsAtPoint.end());

            for (size_t i = 0; i < polyList.size() && !hasIntersection; ++i) {
                for (size_t j = i + 1; j < polyList.size() && !hasIntersection; ++j) {
                    int poly1 = polyList[i];
                    int poly2 = polyList[j];

                    double z1_left = polygons[poly1].getZ(x_left, currentScanLine);
                    double z2_left = polygons[poly2].getZ(x_left, currentScanLine);
                    double z1_right = polygons[poly1].getZ(x_right, currentScanLine);
                    double z2_right = polygons[poly2].getZ(x_right, currentScanLine);

                    double diff_left = z1_left - z2_left;
                    double diff_right = z1_right - z2_right;

                    // Если знаки разные - есть пересечение
                    if ((diff_left < 0 && diff_right > 0) || (diff_left > 0 && diff_right < 0)) {
                        hasIntersection = true;

                        // Вычисляем точку пересечения
                        double t = std::abs(diff_left) / (std::abs(diff_left) + std::abs(diff_right));
                        double intersectionX = x_left + t * (x_right - x_left);

                        // Добавляем правый подынтервал в стек
                        intersectionStack.push(x_right);

                        // Устанавливаем новую правую границу
                        x_right = intersectionX;

                        // Обрабатываем левый подынтервал
                        if (polygonCounter == 0) {
                            // Фон
                            drawnSegments.emplace_back(currentScanLine, x_left, x_right,
                                                       -1, backgroundColor);
                        } else if (polygonCounter == 1 && currentActivePolygon != -1) {
                            drawnSegments.emplace_back(currentScanLine, x_left, x_right,
                                                       currentActivePolygon, polygons[currentActivePolygon].color);
                        } else {
                            // Определяем видимый многоугольник в середине левого подынтервала
                            double midX = (x_left + x_right) / 2.0;
                            int visiblePolyId = -1;
                            double minZ = std::numeric_limits<double>::max();

                            for (int polyId : activePolygonsAtPoint) {
                                double z = polygons[polyId].getZ(midX, currentScanLine);
                                if (z < minZ) {
                                    minZ = z;
                                    visiblePolyId = polyId;
                                }
                            }

                            if (visiblePolyId != -1) {
                                drawnSegments.emplace_back(currentScanLine, x_left, x_right,
                                                           visiblePolyId, polygons[visiblePolyId].color);
                            }
                        }
                        break;
                    }
                }
            }

            if (!hasIntersection) {
                // Пересечений нет - определяем видимый многоугольник в центре интервала
                double midX = (x_left + x_right) / 2.0;
                int visiblePolyId = -1;
                double minZ = std::numeric_limits<double>::max();

                for (int polyId : activePolygonsAtPoint) {
                    double z = polygons[polyId].getZ(midX, currentScanLine);
                    if (z < minZ) {
                        minZ = z;
                        visiblePolyId = polyId;
                    }
                }

                if (visiblePolyId != -1) {
                    drawnSegments.emplace_back(currentScanLine, x_left, x_right,
                                               visiblePolyId, polygons[visiblePolyId].color);
                }
            }
        }

        // Обновление признаков активности
        if (edgeIndex < activeEdges.size() && std::abs(x_right - activeEdges[edgeIndex].currentX) < 1e-6) {
            int polyId = activeEdges[edgeIndex].polygonId;

            if (activePolygonsAtPoint.count(polyId)) {
                activePolygonsAtPoint.erase(polyId);
                polygonCounter--;
            } else {
                activePolygonsAtPoint.insert(polyId);
                polygonCounter++;
            }

            if (polygonCounter == 1 && !activePolygonsAtPoint.empty()) {
                currentActivePolygon = *activePolygonsAtPoint.begin();
            } else {
                currentActivePolygon = -1;
            }

            edgeIndex++;
        }

        x_left = x_right;
    }
}

void PolygonRenderer::resetScan() {
    currentScanLine = 0;
    activePolygons.clear();
    activeEdges.clear();
    drawnSegments.clear();

    for (auto& poly : polygons) {
        poly.active = false;
        double minY = poly.transformedVertices[0].y;
        double maxY = poly.transformedVertices[0].y;
        for (const auto& v : poly.transformedVertices) {
            if (v.y < minY) minY = v.y;
            if (v.y > maxY) maxY = v.y;
        }
        poly.topScanLine = static_cast<int>(std::ceil(minY));
        int bottomScanLine = static_cast<int>(std::floor(maxY));
        poly.deltaY = bottomScanLine - poly.topScanLine + 1;
    }

    polygonGroups.clear();
    polygonGroups.resize(height() + 1);
    for (auto& poly : polygons) {
        if (poly.topScanLine < polygonGroups.size()) {
            polygonGroups[poly.topScanLine].push_back(&poly);
        }
    }

    emit statsUpdated();
    update();
}

void PolygonRenderer::setPaused(bool paused) {
    isPaused = paused;
}

void PolygonRenderer::paintEvent(QPaintEvent* event) {
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);

    // Белый фон
    painter.fillRect(rect(), Qt::white);

    // Рисуем уже обработанные сегменты
    for (const auto& segment : drawnSegments) {
        painter.setPen(QPen(segment.color, 2));
        painter.drawLine(QPointF(segment.x1, segment.scanLine),
                         QPointF(segment.x2, segment.scanLine));
    }

    // Оси X И Y
    painter.setPen(QPen(Qt::red, 3));
    painter.drawLine(0, 0, 0, height()); // Ось Y по левой границе
    painter.drawLine(0, height(), width(), height());  // Ось X по нижней границе

    // Стрелки для осей
    painter.setPen(QPen(Qt::red, 3));
    // Стрелка для оси Y (вверх)
    painter.drawLine(0, 0, -5, 10);
    painter.drawLine(0, 0, 5, 10);
    // Стрелка для оси X (вправо)
    painter.drawLine(width(), height(), width() - 10, height() - 5);
    painter.drawLine(width(), height(), width() - 10, height() + 5);

    // Подписи осей
    painter.setPen(QPen(Qt::red, 1));
    painter.drawText(10, 15, "Y");
    painter.drawText(width() - 15, height() - 10, "X");

    // Глубина в вершинах
    painter.setPen(QPen(QColor(100, 100, 100), 1));
    painter.setFont(QFont("Arial", 8));
    for (const auto& poly : polygons) {
        for (const auto& vertex : poly.transformedVertices) {
            QPointF textPos(vertex.x + 5, vertex.y - 5);
            painter.drawText(textPos, QString::number(static_cast<int>(vertex.z)));
        }
    }

    // Контуры многоугольников серым цветом
    painter.setBrush(Qt::NoBrush);
    painter.setPen(QPen(QColor(100, 100, 100, 100), 1));
    for (const auto& poly : polygons) {
        QPolygonF qpoly;
        for (const auto& vertex : poly.transformedVertices) {
            qpoly << QPointF(vertex.x, vertex.y);
        }
        painter.drawPolygon(qpoly);
    }

    // Текущая сканирующая строка зеленым
    painter.setPen(QPen(Qt::green, 1, Qt::DashLine));
    painter.drawLine(0, currentScanLine, width(), currentScanLine);

    // Точки пересечений сканирующей строки и активных ребер
    painter.setPen(QPen(Qt::cyan, 3));
    for (const auto& edge : activeEdges) {
        painter.drawPoint(QPointF(edge.currentX, currentScanLine));
    }
}

// Реализация KG2
KG2::KG2(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::KG2)
{
    ui->setupUi(this);

    renderer = new PolygonRenderer(this);
    QWidget* rendererContainer = new QWidget(this);
    QVBoxLayout* containerLayout = new QVBoxLayout(rendererContainer);
    containerLayout->setContentsMargins(20, 0, 10, 10);
    containerLayout->addWidget(renderer);

    ui->gridLayout_2->addWidget(rendererContainer, 0, 1, 9, 6);

    timer = new QTimer(this);
    timer->setInterval(50);

    connect(ui->startButton, &QPushButton::clicked, this, &KG2::on_startButton_clicked);
    connect(ui->pauseButton, &QPushButton::clicked, this, &KG2::on_pauseButton_clicked);
    connect(ui->resetButton, &QPushButton::clicked, this, &KG2::on_resetButton_clicked);
    connect(ui->handleStepButton, &QPushButton::clicked, this, &KG2::on_stepButton_clicked);

    connect(ui->example1Button, &QPushButton::clicked, this, &KG2::on_example1Button_clicked);
    connect(ui->example2Button, &QPushButton::clicked, this, &KG2::on_example2Button_clicked);
    connect(ui->example3Button, &QPushButton::clicked, this, &KG2::on_example3Button_clicked);
    connect(ui->example4Button, &QPushButton::clicked, this, &KG2::on_example4Button_clicked);
    connect(ui->generationButton, &QPushButton::clicked, this, &KG2::on_generationButton_clicked);

    connect(timer, &QTimer::timeout, renderer, &PolygonRenderer::processScanLine);
    connect(renderer, &PolygonRenderer::statsUpdated, this, &KG2::updateStats);

    updateStats();
}

KG2::~KG2() {
    delete ui;
}

void KG2::on_startButton_clicked() {
    renderer->setPaused(false);
    renderer->setStepByStep(false);
    timer->start();
    ui->startButton->setEnabled(false);
    ui->pauseButton->setEnabled(true);
}

void KG2::on_pauseButton_clicked() {
    renderer->setPaused(true);
    timer->stop();
    ui->startButton->setEnabled(true);
    ui->pauseButton->setEnabled(false);
}

void KG2::on_resetButton_clicked() {
    timer->stop();
    renderer->resetScan();
    renderer->setPaused(true);
    ui->startButton->setEnabled(true);
    ui->pauseButton->setEnabled(false);
}

void KG2::on_stepButton_clicked() {
    renderer->setPaused(false);
    renderer->processScanLine();
    renderer->setPaused(true);
    ui->startButton->setEnabled(true);
    ui->pauseButton->setEnabled(false);
}

void KG2::updateStats() {
    ui->label->setText(QString("Текущая строка: %1").arg(renderer->height() - renderer->getCurrentScanLine()));
    ui->label_3->setText(QString("Активных многоугольников: %1").arg(renderer->getActivePolygonsCount()));
    ui->label_2->setText(QString("Активных рёбер: %1").arg(renderer->getActiveEdgesCount()));
}

void KG2::on_example1Button_clicked() {
    renderer->loadPolygonsFromFile("examples/example1.txt");
}

void KG2::on_example2Button_clicked() {
    renderer->loadPolygonsFromFile("examples/example2.txt");
}

void KG2::on_example3Button_clicked() {
    renderer->loadPolygonsFromFile("examples/example3.txt");
}

void KG2::on_example4Button_clicked() {
    renderer->loadPolygonsFromFile("examples/example4.txt");
}

void KG2::on_generationButton_clicked() {
    renderer->generateRandomPolygons();
}
