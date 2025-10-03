#ifndef KG2_H
#define KG2_H

#include <QMainWindow>
#include <QTimer>
#include <vector>
#include <cmath>
#include <random>
#include <stack>
#include <algorithm>
#include <set>

QT_BEGIN_NAMESPACE
namespace Ui {
class KG2;
}
QT_END_NAMESPACE

struct Point3D {
    double x, y, z;
    Point3D(double x = 0, double y = 0, double z = 0) : x(x), y(y), z(z) {}
};

struct Edge {
    int polygonId;
    int startIndex; // Индекс начальной вершины ребра
    double currentX;
    double deltaX;
    int deltaY;

    Edge(int pid, int sid, double x, double dx, int dy)
        : polygonId(pid), startIndex(sid), currentX(x), deltaX(dx), deltaY(dy) {}
};

struct Polygon {
    int id;
    std::vector<Point3D> vertices;
    std::vector<Point3D> transformedVertices;
    QColor color;
    double a, b, c, d; // Коэффициенты плоскости
    int deltaY;
    bool active;
    int topScanLine;

    Polygon(int id, const std::vector<Point3D>& verts, const QColor& col, const QVector<QVector<float>>& projectionMatrix);
    double getZ(double x, double y) const;
    void calculatePlane();
    void applyProjection(const QVector<QVector<float>>& projectionMatrix);
    QVector<QVector<float>> mult(const QVector<QVector<float>> &X, const QVector<QVector<float>> &Y) const;
};

// Структура для хранения отрисованных сегментов
struct DrawnSegment {
    int scanLine;
    double x1, x2;
    int polygonId;
    QColor color;

    DrawnSegment(int sl, double x1, double x2, int polyId, const QColor& col)
        : scanLine(sl), x1(x1), x2(x2), polygonId(polyId), color(col) {}
};

class PolygonRenderer : public QWidget {
    Q_OBJECT

private:
    std::vector<Polygon> polygons;
    std::vector<Edge> activeEdges;
    std::vector<Polygon*> activePolygons;
    std::vector<std::vector<Polygon*>> polygonGroups;
    std::vector<DrawnSegment> drawnSegments;
    QColor backgroundColor;

    int currentScanLine;
    int centerX, centerY; // Начало координат
    bool isPaused;
    bool showStepByStep;

    QVector<QVector<float>> projectionMatrix; // Матрица проекции

    void applyRotation(std::vector<Point3D>& vertices, double angleX, double angleY, double angleZ);
    void clearPolygons();
    void initializePolygonGroups();
    void updateActivePolygons();
    void updateActiveEdges();
    void sortActiveEdges();
    void processScanLineIntervals();
    void addNewEdgesForPolygon(Polygon* poly);

public:
    explicit PolygonRenderer(QWidget* parent = nullptr);
    void processScanLine();
    void resetScan();
    void setPaused(bool paused);
    void setStepByStep(bool step) { showStepByStep = step; }
    void loadPolygonsFromFile(const QString& filename);
    void generateRandomPolygons();

    int getCurrentScanLine() const { return currentScanLine; }
    int getActivePolygonsCount() const { return activePolygons.size(); }
    int getActiveEdgesCount() const { return activeEdges.size(); }

protected:
    void paintEvent(QPaintEvent* event) override;

signals:
    void statsUpdated();
};

class KG2 : public QMainWindow
{
    Q_OBJECT

public:
    KG2(QWidget *parent = nullptr);
    ~KG2();

private slots:
    void on_startButton_clicked();
    void on_pauseButton_clicked();
    void on_resetButton_clicked();
    void on_stepButton_clicked();
    void updateStats();

    void on_example1Button_clicked();
    void on_example2Button_clicked();
    void on_example3Button_clicked();
    void on_example4Button_clicked();
    void on_generationButton_clicked();

private:
    Ui::KG2 *ui;
    PolygonRenderer* renderer;
    QTimer* timer;
};

#endif // KG2_H
